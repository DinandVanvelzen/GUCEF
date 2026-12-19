/*
 *  pluginglueOGRE: Support library of the Ogre 1.x plugin set: Ogre Root setup, log, plugin loading
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#include "OgreTechnique.h"
#include "OgreMaterial.h"
#include "OgreResourceGroupManager.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreShaderSubRenderState.h"
#include "OgrePass.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The technique that stands for a material the subsurface pass does not draw; none when the material of it is not loaded */
Ogre::Technique*
GetHiddenTechnique( void )
{GUCEF_TRACE;

    Ogre::MaterialPtr hidden = Ogre::MaterialManager::getSingleton().getByName( CSubsurfaceSchemeSubRenderState::HiddenMaterialName(), Ogre::RGN_AUTODETECT );
    if ( hidden )
    {
        hidden->load();
        if ( hidden->getNumSupportedTechniques() > 0 )
            return hidden->getSupportedTechnique( 0 );
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderTechniqueResolver: the material " << CSubsurfaceSchemeSubRenderState::HiddenMaterialName() << " is not available" );
    return GUCEF_NULL;
}

/**
 *  Gives the techniques of a material for another scheme of the shader generator the render states that the material has of
 *  its own in the default scheme of the generator (the rtshader_system blocks of its script: normal maps, metal roughness
 *  lighting), as Ogre's ShaderGenerator::cloneShaderBasedTechniques() copies them between materials. Without them a scheme
 *  that adds something (shadow mapping) would draw the material with the plain lighting of the generator
 */
void
CopyCustomRenderStates( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& material, const Ogre::String& schemeName )
{GUCEF_TRACE;

    const Ogre::String& defaultScheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    if ( schemeName == defaultScheme || !generator.hasRenderState( defaultScheme ) )
        return;
    const Ogre::Technique* source = GUCEF_NULL;
    const Ogre::Material::Techniques& techniques = material.getTechniques();
    for ( size_t i=0; i<techniques.size() && GUCEF_NULL == source; ++i )
    {
        if ( techniques[ i ]->getSchemeName() == Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            source = techniques[ i ];
    }
    if ( GUCEF_NULL == source )
        return;
    for ( unsigned short pass=0; pass<source->getNumPasses(); ++pass )
    {
        // NULL when the material has no technique of the default scheme of the generator yet, so nothing of its own there
        const Ogre::RTShader::RenderState* own = generator.getRenderState( defaultScheme, material.getName(), material.getGroup(), pass );
        if ( GUCEF_NULL == own || own->getSubRenderStates().empty() )
            continue;
        Ogre::RTShader::RenderState* target = generator.getRenderState( schemeName, material.getName(), material.getGroup(), pass );
        if ( GUCEF_NULL == target || !target->getSubRenderStates().empty() )
            continue;
        const Ogre::RTShader::SubRenderStateList& subRenderStates = own->getSubRenderStates();
        for ( size_t i=0; i<subRenderStates.size(); ++i )
        {
            Ogre::RTShader::SubRenderState* copy = generator.createSubRenderState( subRenderStates[ i ]->getType() );
            (*copy) = (*subRenderStates[ i ]);
            target->addTemplateSubRenderState( copy );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreShaderTechniqueResolver::COgreShaderTechniqueResolver( Ogre::RTShader::ShaderGenerator& shaderGenerator )
    : Ogre::MaterialManager::Listener()
    , m_shaderGenerator( shaderGenerator )
    , m_techniquesCreated( 0 )
    , m_schemeSubRenderStates()
    , m_unexposedGroups()
    , m_schemeMaterials()
{GUCEF_TRACE;

    m_unexposedGroups.insert( Ogre::RGN_INTERNAL );
}

/*-------------------------------------------------------------------------*/

COgreShaderTechniqueResolver::~COgreShaderTechniqueResolver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Ogre::Technique*
COgreShaderTechniqueResolver::handleSchemeNotFound( unsigned short schemeIndex         ,
                                                    const Ogre::String& schemeName     ,
                                                    Ogre::Material* originalMaterial   ,
                                                    unsigned short lodIndex            ,
                                                    const Ogre::Renderable* renderable )
{GUCEF_TRACE;

    if ( GUCEF_NULL == originalMaterial || !m_shaderGenerator.hasRenderState( schemeName ) )
        return GUCEF_NULL;

    // the pass of the subsurface scheme draws the surfaces that scatter and nothing else: a material that the shader generator makes no technique
    // of, and a pass with shaders of its own (sky, decals, terrain, ...) that it does not generate, would write its colour into the outputs of
    // the subsurface pass, so they draw nothing
    TSchemeSubRenderStatesMap::const_iterator subsurface = m_schemeSubRenderStates.find( schemeName );
    const bool isSubsurface = subsurface != m_schemeSubRenderStates.end() &&
         std::find( (*subsurface).second.begin(), (*subsurface).second.end(), CSubsurfaceSchemeSubRenderState::GetTypeName() ) != (*subsurface).second.end();

    // a technique of the scheme with generated shaders, made from the technique of the default scheme
    if ( !m_shaderGenerator.createShaderBasedTechnique( *originalMaterial, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, schemeName ) )
        return isSubsurface ? GetHiddenTechnique() : GUCEF_NULL;

    const Ogre::Technique* source = GUCEF_NULL;
    if ( isSubsurface )
    {
        const Ogre::Material::Techniques& created = originalMaterial->getTechniques();
        for ( size_t t=0; t<created.size(); ++t )
        {
            if ( created[ t ]->getSchemeName() == Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            {
                source = created[ t ];
                break;
            }
        }
        for ( size_t t=0; t<created.size() && GUCEF_NULL != source; ++t )
        {
            if ( created[ t ]->getSchemeName() != schemeName || created[ t ]->getNumPasses() != source->getNumPasses() )
                continue;
            for ( unsigned short p=0; p<created[ t ]->getNumPasses(); ++p )
            {
                if ( source->getPass( p )->isProgrammable() )
                    CSubsurfaceSchemeSubRenderState::HidePass( *created[ t ]->getPass( p ) );
            }
        }
    }

    CopyCustomRenderStates( m_shaderGenerator, *originalMaterial, schemeName );

    m_schemeMaterials[ schemeName ][ originalMaterial->getGroup() ].insert( originalMaterial->getName() );
    TSchemeSubRenderStatesMap::const_iterator look = m_schemeSubRenderStates.find( schemeName );
    if ( look != m_schemeSubRenderStates.end() && !IsUnexposedResourceGroup( originalMaterial->getGroup() ) )
        ApplySubRenderStates( schemeName, originalMaterial->getName(), originalMaterial->getGroup(), (*look).second, true, false );

    // the shaders are made now, not at the first frame that draws the material
    if ( isSubsurface )
    {
        // a material that the lighting state refuses in the subsurface pass (a blended surface, a ninth profile, ...) is named by that state and
        // is not drawn by the pass, which must not stop the frame: the technique of the material "GucefSubsurface/Hidden" stands for it
        try
        {
            m_shaderGenerator.validateMaterial( schemeName, *originalMaterial );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderTechniqueResolver: the material " << originalMaterial->getName() << " is not drawn by the subsurface pass " <<
                             schemeName << ": " << e.getDescription() );
            // the state that refused it has named the reason; a failure of another kind is named here
            CSubsurfaceCompositor::TRefusedMaterialVector refused;
            CSubsurfaceCompositor::GetRefusedMaterials( refused );
            bool isNamed = false;
            for ( size_t r=0; r<refused.size() && !isNamed; ++r )
                isNamed = refused[ r ].material == originalMaterial->getName().c_str();
            if ( !isNamed )
                CSubsurfaceCompositor::NoteRefusedMaterial( originalMaterial->getName().c_str(), e.getDescription().c_str() );
            if ( GUCEF_NULL != source )
                m_shaderGenerator.removeShaderBasedTechnique( source, schemeName );
            return GetHiddenTechnique();
        }
    }
    else
        m_shaderGenerator.validateMaterial( schemeName, *originalMaterial );

    const Ogre::Material::Techniques& techniques = originalMaterial->getTechniques();
    for ( size_t i=0; i<techniques.size(); ++i )
    {
        if ( techniques[ i ]->getSchemeName() == schemeName )
        {
            ++m_techniquesCreated;
            return techniques[ i ];
        }
    }
    return isSubsurface ? GetHiddenTechnique() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreShaderTechniqueResolver::afterIlluminationPassesCreated( Ogre::Technique* technique )
{GUCEF_TRACE;

    if ( GUCEF_NULL == technique || !m_shaderGenerator.hasRenderState( technique->getSchemeName() ) )
        return false;

    const Ogre::Material* material = technique->getParent();
    m_shaderGenerator.validateMaterialIlluminationPasses( technique->getSchemeName(), material->getName(), material->getGroup() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreShaderTechniqueResolver::beforeIlluminationPassesCleared( Ogre::Technique* technique )
{GUCEF_TRACE;

    if ( GUCEF_NULL == technique || !m_shaderGenerator.hasRenderState( technique->getSchemeName() ) )
        return false;

    const Ogre::Material* material = technique->getParent();
    m_shaderGenerator.invalidateMaterialIlluminationPasses( technique->getSchemeName(), material->getName(), material->getGroup() );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreShaderTechniqueResolver::GetTechniquesCreated( void ) const
{GUCEF_TRACE;

    return m_techniquesCreated;
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::ApplySubRenderStates( const Ogre::String& schemeName   ,
                                                    const Ogre::String& materialName ,
                                                    const Ogre::String& groupName    ,
                                                    const TStringVector& types       ,
                                                    bool add                         ,
                                                    bool invalidate                  )
{GUCEF_TRACE;

    if ( !m_shaderGenerator.hasRenderState( schemeName ) )
        return;
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( materialName, groupName );
    if ( !material )
        return;
    // the generator makes the technique of the scheme when it builds the shaders: until then the passes are those of
    // the source technique of the default material scheme
    const Ogre::Technique* technique = GUCEF_NULL;
    const Ogre::Technique* source = GUCEF_NULL;
    const Ogre::Material::Techniques& techniques = material->getTechniques();
    for ( size_t i=0; i<techniques.size() && GUCEF_NULL == technique; ++i )
    {
        if ( techniques[ i ]->getSchemeName() == schemeName )
            technique = techniques[ i ];
        else
        if ( GUCEF_NULL == source && techniques[ i ]->getSchemeName() == Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            source = techniques[ i ];
    }
    if ( GUCEF_NULL == technique )
        technique = source;
    if ( GUCEF_NULL == technique )
        return;

    bool changed = false;
    for ( unsigned short pass=0; pass<technique->getNumPasses(); ++pass )
    {
        Ogre::RTShader::RenderState* renderState = m_shaderGenerator.getRenderState( schemeName, materialName, groupName, pass );
        if ( GUCEF_NULL == renderState )
            continue;
        for ( size_t i=0; i<types.size(); ++i )
        {
            Ogre::RTShader::SubRenderState* existing = renderState->getSubRenderState( types[ i ] );
            if ( add && GUCEF_NULL == existing )
            {
                renderState->addTemplateSubRenderState( m_shaderGenerator.createSubRenderState( types[ i ] ) );
                changed = true;
            }
            else
            if ( !add && GUCEF_NULL != existing )
            {
                renderState->removeSubRenderState( existing );
                changed = true;
            }
        }
    }
    if ( changed && invalidate )
        m_shaderGenerator.invalidateMaterial( schemeName, materialName, groupName );
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::ApplyToScheme( const Ogre::String& schemeName, const TStringVector& types, bool add )
{GUCEF_TRACE;

    TSchemeMaterialsMap::const_iterator scheme = m_schemeMaterials.find( schemeName );
    if ( scheme == m_schemeMaterials.end() )
        return;
    const TGroupMaterialsMap& groups = (*scheme).second;
    for ( TGroupMaterialsMap::const_iterator group = groups.begin(); group != groups.end(); ++group )
    {
        // a destroyed resource group took its materials with it
        if ( IsUnexposedResourceGroup( (*group).first ) || !Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( (*group).first ) )
            continue;
        const TNameSet& materials = (*group).second;
        for ( TNameSet::const_iterator material = materials.begin(); material != materials.end(); ++material )
            ApplySubRenderStates( schemeName, (*material), (*group).first, types, add, true );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::ApplyToGroup( const Ogre::String& groupName, bool add )
{GUCEF_TRACE;

    for ( TSchemeSubRenderStatesMap::const_iterator look = m_schemeSubRenderStates.begin(); look != m_schemeSubRenderStates.end(); ++look )
    {
        TSchemeMaterialsMap::const_iterator scheme = m_schemeMaterials.find( (*look).first );
        if ( scheme == m_schemeMaterials.end() )
            continue;
        TGroupMaterialsMap::const_iterator group = (*scheme).second.find( groupName );
        if ( group == (*scheme).second.end() )
            continue;
        const TNameSet& materials = (*group).second;
        for ( TNameSet::const_iterator material = materials.begin(); material != materials.end(); ++material )
            ApplySubRenderStates( (*look).first, (*material), groupName, (*look).second, add, true );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::SetSchemeSubRenderStates( const Ogre::String& schemeName, const TStringVector& subRenderStateTypes )
{GUCEF_TRACE;

    ClearSchemeSubRenderStates( schemeName );
    m_schemeSubRenderStates[ schemeName ] = subRenderStateTypes;
    ApplyToScheme( schemeName, subRenderStateTypes, true );
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::ClearSchemeSubRenderStates( const Ogre::String& schemeName )
{GUCEF_TRACE;

    TSchemeSubRenderStatesMap::iterator look = m_schemeSubRenderStates.find( schemeName );
    if ( look == m_schemeSubRenderStates.end() )
        return;
    const TStringVector types = (*look).second;
    m_schemeSubRenderStates.erase( look );
    ApplyToScheme( schemeName, types, false );
}

/*-------------------------------------------------------------------------*/

bool
COgreShaderTechniqueResolver::HasSchemeSubRenderStates( const Ogre::String& schemeName ) const
{GUCEF_TRACE;

    return m_schemeSubRenderStates.find( schemeName ) != m_schemeSubRenderStates.end();
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::GetSchemesWithSubRenderStates( TStringVector& schemeNames ) const
{GUCEF_TRACE;

    schemeNames.clear();
    for ( TSchemeSubRenderStatesMap::const_iterator i = m_schemeSubRenderStates.begin(); i != m_schemeSubRenderStates.end(); ++i )
        schemeNames.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::GetSchemeSubRenderStates( const Ogre::String& schemeName, TStringVector& subRenderStateTypes ) const
{GUCEF_TRACE;

    subRenderStateTypes.clear();
    TSchemeSubRenderStatesMap::const_iterator i = m_schemeSubRenderStates.find( schemeName );
    if ( i != m_schemeSubRenderStates.end() )
        subRenderStateTypes = (*i).second;
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::AddUnexposedResourceGroup( const Ogre::String& groupName )
{GUCEF_TRACE;

    if ( m_unexposedGroups.insert( groupName ).second )
        ApplyToGroup( groupName, false );
}

/*-------------------------------------------------------------------------*/

void
COgreShaderTechniqueResolver::RemoveUnexposedResourceGroup( const Ogre::String& groupName )
{GUCEF_TRACE;

    if ( 0 < m_unexposedGroups.erase( groupName ) )
        ApplyToGroup( groupName, true );
}

/*-------------------------------------------------------------------------*/

bool
COgreShaderTechniqueResolver::IsUnexposedResourceGroup( const Ogre::String& groupName ) const
{GUCEF_TRACE;

    return m_unexposedGroups.find( groupName ) != m_unexposedGroups.end();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

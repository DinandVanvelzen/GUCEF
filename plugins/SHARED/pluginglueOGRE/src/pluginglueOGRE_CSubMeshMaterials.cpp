/*
 *  pluginglueOGRE: The materials that replace those of a mesh, with what the triangles of the mesh need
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
//      INCLUDES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreSceneNode.h"
#include "OgreShaderExHardwareSkinning.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTechnique.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CVertexColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#include "pluginglueOGRE_CSubMeshMaterials.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSubMeshMaterials::MaterialListKey = "materials";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The user data of the first technique of a material in which the skinning of the shader generator keeps its bones and weights */
const char* const SkinningDataKey = "HS_SRS_DATA";

/*-------------------------------------------------------------------------*/

/** The states of the script of a pass; NULL when there are none */
const Ogre::RTShader::RenderState*
FindState( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& material, unsigned short pass )
{GUCEF_TRACE;

    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    try
    {
        return generator.hasRenderState( scheme ) ? generator.getRenderState( scheme, material.getName(), material.getGroup(), pass ) : GUCEF_NULL;
    }
    catch ( const Ogre::Exception& )
    {
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
HasState( const Ogre::RTShader::RenderState* states, const Ogre::String& type )
{GUCEF_TRACE;

    return GUCEF_NULL != states && GUCEF_NULL != states->getSubRenderState( type );
}

/*-------------------------------------------------------------------------*/

/** The states of the vertices that the first pass has and the replacement has not */
void
GetMissingStates( const Ogre::RTShader::RenderState* own, const Ogre::RTShader::RenderState* replacement, GUCEF::vector< const Ogre::RTShader::SubRenderState* >& missing )
{GUCEF_TRACE;

    if ( GUCEF_NULL == own )
        return;
    const bool isSkinned = HasState( replacement, Ogre::RTShader::SRS_HARDWARE_SKINNING ) || HasState( replacement, CGucefSkinningSubRenderState::GetTypeName() );
    const bool isTinted = HasState( replacement, CVertexColourSubRenderState::GetTypeName() ) || HasState( replacement, CMaterialGraphSubRenderState::GetTypeName() );
    const Ogre::RTShader::SubRenderStateList& states = own->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
    {
        const Ogre::String& type = states[ i ]->getType();
        const bool isSkinning = Ogre::RTShader::SRS_HARDWARE_SKINNING == type || CGucefSkinningSubRenderState::GetTypeName() == type;
        if ( ( isSkinning && !isSkinned ) || ( CVertexColourSubRenderState::GetTypeName() == type && !isTinted ) )
            missing.push_back( states[ i ] );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CSubMeshMaterials::Adapt( const Ogre::MaterialPtr& replacement, const Ogre::Material& own )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( !replacement || replacement.get() == &own || GUCEF_NULL == generator || 0 == replacement->getNumTechniques() )
        return replacement;
    GUCEF::vector< const Ogre::RTShader::SubRenderState* > missing;
    GetMissingStates( FindState( *generator, own, 0 ), FindState( *generator, *replacement, 0 ), missing );
    if ( missing.empty() )
        return replacement;

    const Ogre::String name = replacement->getName() + "/for/" + own.getName();
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::MaterialPtr existing = materials.getByName( name, replacement->getGroup() );
    if ( existing )
        return existing;

    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    Ogre::MaterialPtr clone = replacement->clone( name, replacement->getGroup() );
    // what the shader generator made for the original is not valid for the clone; it makes its own
    for ( size_t t=clone->getNumTechniques(); t>0; --t )
        if ( clone->getTechnique( (unsigned short) ( t - 1 ) )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            clone->removeTechnique( (unsigned short) ( t - 1 ) );
    generator->cloneShaderBasedTechniques( *replacement, *clone );
    if ( GUCEF_NULL == FindState( *generator, *clone, 0 ) && !generator->createShaderBasedTechnique( *clone, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, scheme ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSubMeshMaterials: The material " << CORE::CString( replacement->getName() ) << " has no technique for the shader generator: it is drawn without the states of the vertices" );
        materials.remove( clone );
        return replacement;
    }
    const Ogre::Any& skinning = own.getTechnique( 0 )->getUserObjectBindings().getUserAny( SkinningDataKey );
    if ( skinning.has_value() )
        clone->getTechnique( 0 )->getUserObjectBindings().setUserAny( SkinningDataKey, skinning );
    for ( unsigned short pass=0; pass<clone->getTechnique( 0 )->getNumPasses(); ++pass )
    {
        Ogre::RTShader::RenderState* state = generator->getRenderState( scheme, *clone, pass );
        for ( size_t m=0; m<missing.size() && GUCEF_NULL != state; ++m )
        {
            Ogre::RTShader::SubRenderState* copy = generator->createSubRenderState( missing[ m ]->getType() );
            (*copy) = (*missing[ m ]);
            state->addTemplateSubRenderState( copy );
        }
    }
    generator->invalidateMaterial( scheme, *clone );
    return clone;
}

/*-------------------------------------------------------------------------*/

UInt32
CSubMeshMaterials::Apply( Ogre::Entity& entity, const CORE::CString& group, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    const Ogre::Any& any = entity.getUserObjectBindings().getUserAny( MaterialListKey );
    const Ogre::String* list = any.has_value() ? Ogre::any_cast< Ogre::String >( &any ) : GUCEF_NULL;
    if ( GUCEF_NULL != list )
        names = CORE::CString( *list ).ParseElements( ';', true );

    UInt32 changed = 0;
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    for ( size_t s=0; s<entity.getNumSubEntities(); ++s )
    {
        Ogre::SubEntity* subEntity = entity.getSubEntity( s );
        Ogre::MaterialPtr material = subEntity->getMaterial();
        if ( s < names.size() && !names[ s ].IsNULLOrEmpty() )
        {
            const Ogre::MaterialPtr named = materials.getByName( names[ s ].STL_String(), group.STL_String() );
            if ( named )
                material = named;
            else
                problems.push_back( "The entity " + CORE::CString( entity.getName() ) + " names the material " + names[ s ] + ", which does not exist" );
        }
        const Ogre::MaterialPtr& own = subEntity->getSubMesh()->getMaterial();
        if ( own && material && own != material )
            material = Adapt( material, *own );
        if ( material == subEntity->getMaterial() )
            continue;
        subEntity->setMaterial( material );
        ++changed;
    }
    return changed;
}

/*-------------------------------------------------------------------------*/

UInt32
CSubMeshMaterials::ApplyScene( Ogre::SceneNode& root, const CORE::CString& group, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    UInt32 changed = 0;
    for ( size_t o=0; o<root.numAttachedObjects(); ++o )
    {
        Ogre::Entity* entity = dynamic_cast< Ogre::Entity* >( root.getAttachedObject( o ) );
        if ( GUCEF_NULL != entity )
            changed += Apply( *entity, group, problems );
    }
    const Ogre::Node::ChildNodeMap& children = root.getChildren();
    for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
        changed += ApplyScene( *static_cast< Ogre::SceneNode* >( *c ), group, problems );
    return changed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

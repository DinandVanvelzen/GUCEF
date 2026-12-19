/*
 *  animpluginOGRE: draws the strands of a groom that a COgreHairAttacher moves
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

#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreMesh.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreCamera.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureUnitState.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureManager.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreShaderFFPRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairBakedSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H ? */

#include "animpluginOGRE_COgreHairRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const BakedSuffix = "/gucefHairBaked";

UInt32 g_instanceCounter = 0;

}

/*-------------------------------------------------------------------------*/

COgreHairRenderer::COgreHairRenderer( void )
    : Ogre::MovableObject::Listener()
    , m_entity( GUCEF_NULL )
    , m_attacher( GUCEF_NULL )
    , m_renderables()
    , m_revision( 0 )
    , m_hasWritten( false )
    , m_isAutoLod( true )
    , m_isBakedShown( false )
    , m_isBakedRefused( false )
    , m_originalMaterial()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreHairRenderer::~COgreHairRenderer()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreHairRenderer::GetBakedMaterialName( const CORE::CString& material, const CORE::CString& texture )
{GUCEF_TRACE;

    return material + "/" + texture + BakedSuffix;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreHairRenderer::PrepareMaterial( UInt32 group, CORE::CString& problem )
{GUCEF_TRACE;

    using namespace PLUGINGLUE::OGRE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator )
    {
        problem = "the run time shader system is not running: the hair is drawn by its sub render states";
        return Ogre::MaterialPtr();
    }
    const ANIMATION::CHairStrandsDefinition::SContent& content = m_attacher->GetDefinition().GetContent();
    const ANIMATION::CHairStrandsDefinition::SGroup& definition = content.groups[ group ];
    const Ogre::String resourceGroup = m_entity->getMesh()->getGroup();
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();

    Ogre::MaterialPtr material;
    if ( !definition.material.IsNULLOrEmpty() )
    {
        material = materials.getByName( definition.material.STL_String(), Ogre::RGN_AUTODETECT );
        if ( !material )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreHairRenderer: the material \"" << definition.material << "\" of the group \"" << definition.name << "\" of the groom \""
                << content.name << "\" does not exist: the default hair material is used" );
    }
    if ( !material )
    {
        const CORE::CString name = "GucefHair/" + content.name + "/" + ( definition.name.IsNULLOrEmpty() ? CORE::UInt32ToString( group ) : definition.name );
        material = materials.getByName( name.STL_String(), resourceGroup );
        if ( !material )
        {
            material = materials.create( name.STL_String(), resourceGroup );
            Ogre::Pass* pass = material->getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 );
            pass->setLightingEnabled( true );
            pass->setCullingMode( Ogre::CULL_NONE );
            pass->setDiffuse( definition.colours.empty() ? Ogre::ColourValue( 0.4f, 0.25f, 0.12f, 1.0f ) : Ogre::ColourValue( 1.0f, 1.0f, 1.0f, 1.0f ) );
            material->load();
        }
    }

    // the first pass gets the states that draw hair when the material has none of them
    if ( material->getNumTechniques() < 1 || material->getTechnique( (unsigned short) 0 )->getNumPasses() < 1 )
    {
        problem = "the material " + CORE::CString( material->getName().c_str() ) + " has no pass";
        return Ogre::MaterialPtr();
    }
    if ( !generator->hasShaderBasedTechnique( *material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) &&
         !generator->createShaderBasedTechnique( *material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) )
    {
        problem = "the shader generator cannot make a technique of the material " + CORE::CString( material->getName().c_str() );
        return Ogre::MaterialPtr();
    }
    Ogre::RTShader::RenderState* state = generator->getRenderState( Ogre::MSN_SHADERGEN, *material, 0 );
    if ( GUCEF_NULL == state )
    {
        problem = "the material " + CORE::CString( material->getName().c_str() ) + " has no render state of the shader generator";
        return Ogre::MaterialPtr();
    }
    bool isChanged = false;
    if ( GUCEF_NULL == state->getSubRenderState( CHairRibbonSubRenderState::GetTypeName() ) )
    {
        state->addTemplateSubRenderState( generator->createSubRenderState( CHairRibbonSubRenderState::GetTypeName() ) );
        isChanged = true;
    }
    // the lighting: the hair state, or the lighting state of a material graph with the shading model hair
    const Ogre::RTShader::SubRenderState* graphLighting = state->getSubRenderState( CPbrLightingSubRenderState::GetTypeName() );
    if ( GUCEF_NULL != graphLighting && CPbrLightingSubRenderState::SHADING_MODEL_HAIR != static_cast< const CPbrLightingSubRenderState* >( graphLighting )->GetShadingModel() )
    {
        problem = "the material " + CORE::CString( material->getName().c_str() ) + " has the shading model " +
                  CPbrLightingSubRenderState::GetShadingModelName( static_cast< const CPbrLightingSubRenderState* >( graphLighting )->GetShadingModel() ) + ": a groom needs the shading model hair";
        return Ogre::MaterialPtr();
    }
    if ( GUCEF_NULL == graphLighting && GUCEF_NULL == state->getSubRenderState( CHairLightingSubRenderState::GetTypeName() ) )
    {
        state->addTemplateSubRenderState( generator->createSubRenderState( CHairLightingSubRenderState::GetTypeName() ) );
        isChanged = true;
    }
    // the hair receives the texture shadows of the scene (the state is skipped by the generator while the scene has no shadow textures);
    // the shadow density of the group scales them in the lighting state
    if ( GUCEF_NULL == state->getSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING ) )
    {
        state->addTemplateSubRenderState( generator->createSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING ) );
        isChanged = true;
    }
    if ( isChanged )
        generator->invalidateMaterial( Ogre::MSN_SHADERGEN, *material );

    CORE::CString casterProblem;
    if ( !CHairRibbonSubRenderState::EnsureShadowCaster( *material, casterProblem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreHairRenderer: the group \"" << definition.name << "\" has no shadow caster: " << casterProblem );
    return material;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::Create( Ogre::Entity& entity, COgreHairAttacher& attacher, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( !attacher.IsBound() )
    {
        problem = "the hair attacher is not bound";
        return false;
    }
    Ogre::SceneNode* node = entity.getParentSceneNode();
    if ( GUCEF_NULL == node )
    {
        problem = "the entity " + CORE::CString( entity.getName().c_str() ) + " is not attached to a scene node";
        return false;
    }
    m_entity = &entity;
    m_attacher = &attacher;
    const ANIMATION::CHairStrandsDefinition::SContent& content = attacher.GetDefinition().GetContent();
    for ( UInt32 g=0; g<content.groups.size(); ++g )
    {
        Ogre::MaterialPtr material = PrepareMaterial( g, problem );
        if ( !material )
        {
            Destroy();
            return false;
        }
        ++g_instanceCounter;
        const CORE::CString name = CORE::CString( entity.getName().c_str() ) + "/hair/" + CORE::UInt32ToString( g ) + "/" + CORE::UInt32ToString( g_instanceCounter );
        COgreHairGroupRenderable* renderable = OGRE_NEW COgreHairGroupRenderable( name );
        renderable->SetEmptyBounds( entity.getBoundingBox() );
        renderable->SetMaterial( material );
        renderable->SetShadowDensity( content.groups[ g ].shadowDensity );
        renderable->_notifyManager( node->getCreator() );
        node->attachObject( renderable );
        m_renderables.push_back( renderable );
    }
    if ( !m_renderables.empty() )
        m_renderables[ 0 ]->setListener( this );
    if ( !RefreshGroups( problem ) )
    {
        Destroy();
        return false;
    }
    m_revision = attacher.GetRevision();
    m_hasWritten = true;
    UpdateBakedTexture();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreHairRenderer::Destroy( void )
{GUCEF_TRACE;

    if ( m_isBakedShown && GUCEF_NULL != m_entity && m_originalMaterial )
    {
        const Int32 index = GUCEF_NULL != m_attacher ? m_attacher->GetDefinition().GetContent().bindSubMesh : -1;
        if ( index >= 0 && (size_t) index < m_entity->getNumSubEntities() )
            m_entity->getSubEntity( (unsigned int) index )->setMaterial( m_originalMaterial );
    }
    m_isBakedShown = false;
    m_isBakedRefused = false;
    m_originalMaterial.reset();
    for ( size_t i=0; i<m_renderables.size(); ++i )
    {
        COgreHairGroupRenderable* renderable = m_renderables[ i ];
        renderable->setListener( GUCEF_NULL );
        if ( GUCEF_NULL != renderable->getParentNode() )
            renderable->getParentSceneNode()->detachObject( renderable );
        OGRE_DELETE renderable;
    }
    m_renderables.clear();
    m_entity = GUCEF_NULL;
    m_attacher = GUCEF_NULL;
    m_hasWritten = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::RefreshGroups( CORE::CString& problem )
{GUCEF_TRACE;

    bool isOk = true;
    for ( UInt32 g=0; g<m_renderables.size() && g<m_attacher->GetGroupCount(); ++g )
        isOk = m_renderables[ g ]->Refresh( m_attacher->GetGroup( g ), problem ) && isOk;
    return isOk;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || !m_attacher->IsBound() )
        return false;
    if ( !m_hasWritten || m_revision != m_attacher->GetRevision() )
    {
        CORE::CString problem;
        if ( !RefreshGroups( problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreHairRenderer: " << problem );
        m_revision = m_attacher->GetRevision();
        m_hasWritten = true;
    }
    UpdateBakedTexture();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreHairRenderer::UpdateBakedTexture( void )
{GUCEF_TRACE;

    const ANIMATION::CHairStrandsDefinition::SContent& content = m_attacher->GetDefinition().GetContent();
    if ( content.bakedTexture.IsNULLOrEmpty() || content.bindSubMesh < 0 || (size_t) content.bindSubMesh >= m_entity->getNumSubEntities() )
        return;
    Ogre::SubEntity* sub = m_entity->getSubEntity( (unsigned int) content.bindSubMesh );
    const bool isWanted = m_attacher->GetSelectedLod() >= content.bakedTextureMinLod;
    if ( isWanted == m_isBakedShown )
        return;
    if ( !isWanted )
    {
        sub->setMaterial( m_originalMaterial );
        m_originalMaterial.reset();
        m_isBakedShown = false;
        return;
    }

    const Ogre::String resourceGroup = m_entity->getMesh()->getGroup();
    // a texture that is loaded or made already, or one that a resource location has
    if ( !Ogre::TextureManager::getSingleton().resourceExists( content.bakedTexture.STL_String(), Ogre::RGN_AUTODETECT ) &&
         !Ogre::ResourceGroupManager::getSingleton().resourceExists( resourceGroup, content.bakedTexture.STL_String() ) &&
         !Ogre::ResourceGroupManager::getSingleton().resourceExistsInAnyGroup( content.bakedTexture.STL_String() ) )
    {
        if ( !m_isBakedRefused )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreHairRenderer: the baked texture \"" << content.bakedTexture << "\" of the groom \"" << content.name
                << "\" does not exist: the material of the submesh " << content.bindSubMesh << " is not changed" );
        m_isBakedRefused = true;
        return;
    }
    Ogre::MaterialPtr original = sub->getMaterial();
    const CORE::CString bakedName = GetBakedMaterialName( CORE::CString( original->getName().c_str() ), content.bakedTexture );
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::MaterialPtr baked = materials.getByName( bakedName.STL_String(), original->getGroup() );
    if ( !baked )
    {
        baked = original->clone( bakedName.STL_String(), true, original->getGroup() );
        Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
        if ( GUCEF_NULL != generator )
        {
            // the baked texture is a state of the pass after its lighting, so every lighting of the head works with it; the generated
            // techniques of the original belong to its own shaders: the clone gets its own with the states of the original
            for ( unsigned short t=baked->getNumTechniques(); t>0; --t )
            {
                if ( baked->getTechnique( (unsigned short) ( t - 1 ) )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
                    baked->removeTechnique( (unsigned short) ( t - 1 ) );
            }
            bool isMade = false;
            if ( generator->hasShaderBasedTechnique( *original, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) )
                isMade = generator->cloneShaderBasedTechniques( *original, *baked );
            if ( !isMade )
                isMade = generator->createShaderBasedTechnique( *baked, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN );
            Ogre::RTShader::RenderState* state = isMade ? generator->getRenderState( Ogre::MSN_SHADERGEN, *baked, 0 ) : GUCEF_NULL;
            if ( GUCEF_NULL == state )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreHairRenderer: the shader generator cannot make the baked texture technique of the material " << original->getName()
                    << ": the material of the submesh " << content.bindSubMesh << " is not changed" );
                materials.remove( baked );
                m_isBakedRefused = true;
                return;
            }
            PLUGINGLUE::OGRE::CHairBakedSubRenderState* bakedState = static_cast< PLUGINGLUE::OGRE::CHairBakedSubRenderState* >( generator->createSubRenderState( PLUGINGLUE::OGRE::CHairBakedSubRenderState::GetTypeName() ) );
            bakedState->SetTexture( content.bakedTexture.STL_String() );
            state->addTemplateSubRenderState( bakedState );
            generator->invalidateMaterial( Ogre::MSN_SHADERGEN, *baked );
        }
        else
        {
            // no run time shader system: the fixed function pipeline replaces the base colour with the texture
            Ogre::Pass* pass = baked->getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 );
            Ogre::TextureUnitState* unit = pass->createTextureUnitState();
            unit->setTextureName( content.bakedTexture.STL_String() );
            unit->setColourOperation( Ogre::LBO_ALPHA_BLEND );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
        }
    }
    m_originalMaterial = original;
    sub->setMaterial( baked );
    m_isBakedShown = true;
}

/*-------------------------------------------------------------------------*/

void
COgreHairRenderer::SetAutoLod( bool isAuto )
{GUCEF_TRACE;

    m_isAutoLod = isAuto;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::IsAutoLod( void ) const
{GUCEF_TRACE;

    return m_isAutoLod;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairRenderer::GetGroupCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_renderables.size();
}

/*-------------------------------------------------------------------------*/

COgreHairGroupRenderable*
COgreHairRenderer::GetGroupRenderable( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_renderables.size() ? m_renderables[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreHairRenderer::GetGroupMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_renderables.size() ? m_renderables[ index ]->getMaterial() : Ogre::MaterialPtr();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairRenderer::GetWriteCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_renderables.size(); ++i )
        count += m_renderables[ i ]->GetWriteCount();
    return count;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::IsBakedTextureShown( void ) const
{GUCEF_TRACE;

    return m_isBakedShown;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairRenderer::objectRendering( const Ogre::MovableObject* object, const Ogre::Camera* camera )
{GUCEF_TRACE;

    // the first group renderable is the one that asks for the level: once per camera
    if ( GUCEF_NULL != m_entity && m_isAutoLod && GUCEF_NULL != camera && !m_renderables.empty() && object == m_renderables[ 0 ] )
    {
        const Ogre::Camera* lodCamera = camera->getLodCamera();
        if ( m_attacher->UpdateLod( GUCEF_NULL != lodCamera ? *lodCamera : *camera ) )
            Update();
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

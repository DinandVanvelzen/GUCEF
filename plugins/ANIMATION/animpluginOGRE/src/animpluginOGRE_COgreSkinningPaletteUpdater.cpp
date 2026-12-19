/*
 *  animpluginOGRE: Fills the bone matrix palette of a skinned entity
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
#include "OgreSkeletonInstance.h"
#include "OgreCamera.h"
#include "OgreMaterialManager.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#include "pluginglueOGRE_CSkinningLayout.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */

#include "animpluginOGRE_COgreSkinningPaletteUpdater.h"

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

COgreSkinningPaletteUpdater::COgreSkinningPaletteUpdater( void )
    : Ogre::MovableObject::Listener()
    , m_entity( GUCEF_NULL )
    , m_palette( GUCEF_NULL )
    , m_base( 0 )
    , m_boneCount( 0 )
    , m_matrices()
    , m_refusedScheme()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreSkinningPaletteUpdater::~COgreSkinningPaletteUpdater()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

void
COgreSkinningPaletteUpdater::SetBindings( Ogre::Entity& entity, bool isSet )
{GUCEF_TRACE;

    for ( unsigned int i=0; i<entity.getNumSubEntities(); ++i )
    {
        if ( isSet )
            PLUGINGLUE::OGRE::CGucefSkinningSubRenderState::SetPaletteBase( *entity.getSubEntity( i ), m_base );
        else
            PLUGINGLUE::OGRE::CGucefSkinningSubRenderState::ClearPaletteBase( *entity.getSubEntity( i ) );
    }
    // the manual levels of detail are entities of their own that share the skeleton
    for ( size_t l=0; l<entity.getNumManualLodLevels(); ++l )
    {
        Ogre::Entity* level = entity.getManualLodLevel( l );
        if ( GUCEF_NULL != level && level != &entity )
            SetBindings( *level, isSet );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::Bind( Ogre::Entity* entity, PLUGINGLUE::OGRE::CSkinningPaletteTexture& palette )
{GUCEF_TRACE;

    Unbind();
    if ( GUCEF_NULL == entity || !entity->hasSkeleton() || GUCEF_NULL == entity->getSkeleton() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinningPaletteUpdater: The entity has no skeleton" );
        return false;
    }
    if ( GUCEF_NULL != entity->getListener() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinningPaletteUpdater: The entity " << entity->getName() << " has a listener already: an entity has one" );
        return false;
    }
    const UInt32 bones = (UInt32) entity->getSkeleton()->getNumBones();
    if ( bones > (UInt32) PLUGINGLUE::OGRE::CSkinningLayout::MaxBones )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinningPaletteUpdater: The skeleton of the entity " << entity->getName() << " has " << bones
                         << " bones: the palette holds " << (UInt32) PLUGINGLUE::OGRE::CSkinningLayout::MaxBones << " per skeleton" );
        return false;
    }
    CORE::CString schemeProblem;
    if ( !HasShaderGeneratorTechniques( *entity, schemeProblem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinningPaletteUpdater: The entity " << entity->getName() << " is not bound: " << schemeProblem );
        return false;
    }
    if ( !palette.Allocate( bones, m_base ) )
        return false;
    EnsureShadowCasters( *entity );
    m_entity = entity;
    m_palette = &palette;
    m_boneCount = bones;
    m_matrices.assign( bones, Ogre::Affine3::IDENTITY );
    SetBindings( *entity, true );
    entity->setListener( this );
    if ( !Update() )
    {
        Unbind();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinningPaletteUpdater::Unbind( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_entity )
    {
        if ( m_entity->getListener() == this )
            m_entity->setListener( GUCEF_NULL );
        SetBindings( *m_entity, false );
    }
    if ( GUCEF_NULL != m_palette )
        m_palette->Release( m_base );
    m_entity = GUCEF_NULL;
    m_palette = GUCEF_NULL;
    m_base = 0;
    m_boneCount = 0;
    m_matrices.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinningPaletteUpdater::GetBase( void ) const
{GUCEF_TRACE;

    return m_base;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinningPaletteUpdater::GetBoneCount( void ) const
{GUCEF_TRACE;

    return m_boneCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreSkinningPaletteUpdater::GetRefusedScheme( void ) const
{GUCEF_TRACE;

    return m_refusedScheme;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_palette || 0 == m_boneCount )
        return false;
    // the animation states of the entity into the skeleton instance (the bones that are posed directly keep their pose), then
    // the matrices of all bones by handle; independent of the animation update of the entity, which Ogre does at render time
    m_entity->_updateSkeleton();
    m_entity->getSkeleton()->_getBoneMatrices( &m_matrices[ 0 ] );
    if ( !m_palette->SetMatrices( m_base, m_boneCount, &m_matrices[ 0 ] ) )
        return false;
    return m_palette->Upload();
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::IsSchemeSkinning( const Ogre::String& scheme )
{GUCEF_TRACE;

    // GUCEF_Skinning is a sub render state: only the viewports of a scheme of the shader generator run it. Any other scheme
    // renders the material of the entity without it, and Ogre then skins the vertices in software from a vertex layout it
    // does not know. Without a shader generator no scheme has the state, which the materials of the entity show at Bind()
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    return GUCEF_NULL == generator || generator->hasRenderState( scheme );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinningPaletteUpdater::EnsureShadowCasters( Ogre::Entity& entity )
{GUCEF_TRACE;

    // the default shadow caster of Ogre draws the vertices as they are in the mesh; the caster of a skinned material skins them
    for ( unsigned int i=0; i<entity.getNumSubEntities(); ++i )
    {
        const Ogre::MaterialPtr& material = entity.getSubEntity( i )->getMaterial();
        if ( !material )
            continue;
        CORE::CString problem;
        if ( !PLUGINGLUE::OGRE::CGucefSkinningSubRenderState::EnsureShadowCaster( *material, problem ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreSkinningPaletteUpdater: The sub entity " << i << " of the entity " << entity.getName()
                       << " has no skinned shadow caster: " << problem );
        }
    }
    for ( size_t l=0; l<entity.getNumManualLodLevels(); ++l )
    {
        Ogre::Entity* level = entity.getManualLodLevel( l );
        if ( GUCEF_NULL != level && level != &entity )
            EnsureShadowCasters( *level );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::HasShaderGeneratorTechniques( Ogre::Entity& entity, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator )
        return true;
    for ( unsigned int i=0; i<entity.getNumSubEntities(); ++i )
    {
        const Ogre::MaterialPtr& material = entity.getSubEntity( i )->getMaterial();
        if ( !material )
            continue;
        if ( !generator->hasShaderBasedTechnique( *material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) )
        {
            problem = "the material " + CORE::CString( material->getName().c_str() ) + " of the sub entity " + CORE::UInt32ToString( i )
                    + " has no technique of the shader generator scheme '" + CORE::CString( Ogre::MSN_SHADERGEN.c_str() )
                    + "': GUCEF_Skinning runs in the shader generator only, software skinning would read its vertex layout as garbage";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinningPaletteUpdater::objectRendering( const Ogre::MovableObject* /*object*/, const Ogre::Camera* /*camera*/ )
{GUCEF_TRACE;

    // the viewport that renders the entity set its material scheme as the active one: on a scheme without the shader generator the
    // entity would be skinned in software from the vertex layout of GUCEF_Skinning, so it is not drawn there; the log names the
    // scheme (once per scheme)
    const Ogre::String& scheme = Ogre::MaterialManager::getSingleton().getActiveScheme();
    if ( !IsSchemeSkinning( scheme ) )
    {
        if ( m_refusedScheme != scheme.c_str() )
        {
            m_refusedScheme = scheme.c_str();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinningPaletteUpdater: The entity " << ( GUCEF_NULL != m_entity ? m_entity->getName().c_str() : "" )
                             << " is not drawn in a viewport with the material scheme '" << m_refusedScheme << "': it is not a scheme of the shader generator, GUCEF_Skinning does not run there" );
        }
        return false;
    }
    Update();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANIMPLUGINOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

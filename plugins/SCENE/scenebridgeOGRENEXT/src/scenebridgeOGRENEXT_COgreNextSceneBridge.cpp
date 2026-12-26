/*
 *  scenebridgeOGRENEXT: GUCEF scene bridge plugin for OgreNext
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreLight.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

#include "scenebridgeOGRENEXT_COgreNextSceneBridge.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      COgreNextSceneRenderBridge                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSceneRenderBridge::COgreNextSceneRenderBridge( void )
    : m_sceneManager( GUCEF_NULL )
    , m_nextHandle( 1ULL )
    , m_handleToNode()
    , m_entityToHandle()
{
}

COgreNextSceneRenderBridge::~COgreNextSceneRenderBridge()
{
    Clear();
}

UInt64
COgreNextSceneRenderBridge::BindNode( SEntityId entity, Ogre::SceneNode* node )
{
    if ( !entity.IsValid() || GUCEF_NULL == node )
        return 0ULL;
    const UInt64 handle = m_nextHandle++;
    m_handleToNode[ handle ] = node;
    m_entityToHandle[ entity.ToPackedUInt64() ] = handle;
    return handle;
}

Ogre::SceneNode*
COgreNextSceneRenderBridge::FindNode( UInt64 handle ) const
{
    GUCEF::map< UInt64, Ogre::SceneNode* >::const_iterator it = m_handleToNode.find( handle );
    return it != m_handleToNode.end() ? it->second : GUCEF_NULL;
}

Ogre::SceneNode*
COgreNextSceneRenderBridge::FindNodeByEntity( SEntityId entity ) const
{
    if ( !entity.IsValid() )
        return GUCEF_NULL;
    GUCEF::map< UInt64, UInt64 >::const_iterator hit = m_entityToHandle.find( entity.ToPackedUInt64() );
    if ( hit == m_entityToHandle.end() )
        return GUCEF_NULL;
    return FindNode( hit->second );
}

void
COgreNextSceneRenderBridge::Clear( void )
{
    m_handleToNode.clear();
    m_entityToHandle.clear();
}

const char*
COgreNextSceneRenderBridge::GetBridgeName( void ) const
{
    return "COgreNextSceneRenderBridge";
}

void
COgreNextSceneRenderBridge::BeginFrameSync( const Float64[ 3 ] )
{
}

void
COgreNextSceneRenderBridge::PushTransformBatch( const SRenderTransformBatch& batch )
{
    if ( 0U == batch.count || GUCEF_NULL == batch.renderHandles )
        return;
    for ( UInt32 i = 0U; i < batch.count; ++i )
    {
        Ogre::SceneNode* node = FindNode( batch.renderHandles[ i ] );
        if ( GUCEF_NULL == node )
            continue;
        if ( GUCEF_NULL != batch.positions )
        {
            const Float32* p = batch.positions + ( i * 3U );
            node->setPosition( p[ 0 ], p[ 1 ], p[ 2 ] );
        }
        if ( GUCEF_NULL != batch.orientationsXYZW )
        {
            const Float32* q = batch.orientationsXYZW + ( i * 4U );
            node->setOrientation( Ogre::Quaternion( q[ 3 ], q[ 0 ], q[ 1 ], q[ 2 ] ) );
        }
        if ( GUCEF_NULL != batch.scales )
        {
            const Float32* s = batch.scales + ( i * 3U );
            node->setScale( s[ 0 ], s[ 1 ], s[ 2 ] );
        }
        if ( GUCEF_NULL != batch.visibleFlags )
            node->setVisible( 0U != batch.visibleFlags[ i ], false );
        if ( GUCEF_NULL != m_sceneManager && node->isStatic() )
            m_sceneManager->notifyStaticDirty( node );
    }
}

void
COgreNextSceneRenderBridge::OnEntityDestroyed( SEntityId entity )
{
    const UInt64 key = entity.ToPackedUInt64();
    GUCEF::map< UInt64, UInt64 >::iterator hit = m_entityToHandle.find( key );
    if ( hit != m_entityToHandle.end() )
    {
        m_handleToNode.erase( hit->second );
        m_entityToHandle.erase( hit );
    }
}

void
COgreNextSceneRenderBridge::EndFrameSync( void )
{
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COgreNextGupSceneLoader                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGupSceneLoader::COgreNextGupSceneLoader(
    const CORE::CString& meshGroup,
    CSceneWorld* world,
    COgreNextSceneRenderBridge* bridge )
    : m_meshGroup( meshGroup )
    , m_world( world )
    , m_bridge( bridge )
    , m_loadedMeshes()
{
}

COgreNextGupSceneLoader::~COgreNextGupSceneLoader()
{
}

bool
COgreNextGupSceneLoader::ImportScene(
    const CORE::CString& sceneName,
    const CORE::CString& group,
    Ogre::SceneManager& sceneManager,
    Ogre::SceneNode& dynamicRoot,
    Ogre::SceneNode& staticRoot,
    CORE::CString& problem )
{
    m_loadedMeshes.clear();

    CSceneWorld localWorld;
    CSceneWorld& world = ( GUCEF_NULL != m_world ) ? *m_world : localWorld;

    if ( GUCEF_NULL != m_bridge )
    {
        m_bridge->Clear();
        m_bridge->SetSceneManager( &sceneManager );
    }

    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( sceneName.STL_String(), group.STL_String() );
        if ( !stream )
        {
            problem = "cannot open scene resource " + sceneName;
            return false;
        }
        const Ogre::String content = stream->getAsString();
        CORE::CDynamicBuffer buffer;
        if ( !content.empty() )
            buffer.Append( content.data(), static_cast< UInt32 >( content.size() ) );

        if ( !CSceneSerializer::LoadWorldFromGupSceneBuffer( world, buffer, sceneName ) )
        {
            problem = "failed to parse .gupscene document " + sceneName;
            return false;
        }

        GUCEF::vector< SEntityId > alive;
        world.GetAliveEntities( alive );

        GUCEF::map< UInt64, Ogre::SceneNode* > entityNodes;
        GUCEF::map< UInt64, bool > entityIsStatic;

        /* Pass 1: determine static vs dynamic per entity and create nodes */
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            const SRenderableRefComponent* rc = world.GetComponent< SRenderableRefComponent >( entity, "RenderableRef" );
            const bool isStatic = ( GUCEF_NULL != rc && rc->isStatic );
            entityIsStatic[ entity.ToPackedUInt64() ] = isStatic;

            Ogre::SceneNode& parentRoot = isStatic ? staticRoot : dynamicRoot;
            Ogre::SceneNode* node = parentRoot.createChildSceneNode( isStatic ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC );

            const SNameTagComponent* nt = world.GetComponent< SNameTagComponent >( entity, "NameTag" );
            if ( GUCEF_NULL != nt && !nt->name.IsNULLOrEmpty() )
                node->setName( nt->name.STL_String() );

            const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( entity.index );
            node->setPosition(
                static_cast< Ogre::Real >( td.localPos.x ),
                static_cast< Ogre::Real >( td.localPos.y ),
                static_cast< Ogre::Real >( td.localPos.z ) );
            node->setOrientation( Ogre::Quaternion( td.localRot.w, td.localRot.x, td.localRot.y, td.localRot.z ) );
            node->setScale( td.localScale.x, td.localScale.y, td.localScale.z );

            entityNodes[ entity.ToPackedUInt64() ] = node;
            if ( GUCEF_NULL != m_bridge )
            {
                const UInt64 handle = m_bridge->BindNode( entity, node );
                SRenderableRefComponent* rcMut = world.GetComponent< SRenderableRefComponent >( entity, "RenderableRef" );
                if ( GUCEF_NULL != rcMut )
                    rcMut->renderHandle = handle;
            }
        }

        /* Pass 2: connect hierarchy (only when parent and child share SCENE_DYNAMIC/SCENE_STATIC) */
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            const SEntityId parent = world.GetParent( entity );
            if ( !parent.IsValid() )
                continue;
            const UInt64 ck = entity.ToPackedUInt64();
            const UInt64 pk = parent.ToPackedUInt64();
            if ( entityNodes.find( ck ) != entityNodes.end() &&
                 entityNodes.find( pk ) != entityNodes.end() &&
                 entityIsStatic[ ck ] == entityIsStatic[ pk ] )
            {
                Ogre::SceneNode* childNode = entityNodes[ ck ];
                Ogre::SceneNode* parentNode = entityNodes[ pk ];
                Ogre::SceneNode* oldParent = childNode->getParentSceneNode();
                if ( GUCEF_NULL != oldParent && oldParent != parentNode )
                {
                    oldParent->removeChild( childNode );
                    parentNode->addChild( childNode );
                }
            }
        }

        /* Pass 3: attach Items & Lights */
        const CORE::CString lookupGroup = m_meshGroup.IsNULLOrEmpty() ? group : m_meshGroup;
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            Ogre::SceneNode* node = entityNodes[ entity.ToPackedUInt64() ];
            if ( GUCEF_NULL == node )
                continue;
            const Ogre::SceneMemoryMgrTypes sceneType = entityIsStatic[ entity.ToPackedUInt64() ] ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC;

            const SRenderableRefComponent* rc = world.GetComponent< SRenderableRefComponent >( entity, "RenderableRef" );
            if ( GUCEF_NULL != rc && !rc->meshAsset.assetId.IsNULLOrEmpty() )
            {
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( rc->meshAsset.assetId.STL_String(), lookupGroup.STL_String() );
                m_loadedMeshes.push_back( rc->meshAsset.assetId );
                Ogre::Item* item = sceneManager.createItem( mesh, sceneType );
                item->setCastShadows( rc->castShadows );
                item->setRenderingDistance( rc->renderingDistance );
                item->setVisible( rc->visible );
                for ( size_t si = 0U; si < item->getNumSubItems() && si < rc->materialOverrides.size(); ++si )
                {
                    if ( !rc->materialOverrides[ si ].IsNULLOrEmpty() )
                        item->getSubItem( si )->setDatablockOrMaterialName( rc->materialOverrides[ si ].STL_String(), lookupGroup.STL_String() );
                }
                node->attachObject( item );
            }

            const SLightComponent* lc = world.GetComponent< SLightComponent >( entity, "Light" );
            if ( GUCEF_NULL != lc )
            {
                Ogre::Light* light = sceneManager.createLight();
                if ( 0U == lc->lightType )
                    light->setType( Ogre::Light::LT_DIRECTIONAL );
                else if ( 2U == lc->lightType )
                    light->setType( Ogre::Light::LT_SPOTLIGHT );
                else if ( 3U == lc->lightType )
                    light->setType( Ogre::Light::LT_AREA_LTC );
                else
                    light->setType( Ogre::Light::LT_POINT );

                const Ogre::ColourValue col( lc->color[ 0 ], lc->color[ 1 ], lc->color[ 2 ] );
                light->setDiffuseColour( col );
                light->setSpecularColour( col );
                light->setPowerScale( lc->intensity );
                light->setCastShadows( lc->castShadows );
                if ( 0U != lc->lightType )
                    light->setAttenuation( lc->range, lc->attenuationConst, lc->attenuationLinear, lc->attenuationQuad );
                if ( 2U == lc->lightType )
                    light->setSpotlightRange( Ogre::Degree( lc->innerAngleDeg ), Ogre::Degree( lc->outerAngleDeg ) );
                if ( 3U == lc->lightType && lc->rectSize[ 0 ] > 0.0f && lc->rectSize[ 1 ] > 0.0f )
                    light->setRectSize( Ogre::Vector2( lc->rectSize[ 0 ], lc->rectSize[ 1 ] ) );
                node->attachObject( light );
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextGupSceneLoader: " << problem );
        return false;
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace OGRENEXT */
} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  scenebridgeOGRE: GUCEF scene bridge plugin for Ogre 1.x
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

#include "scenebridgeOGRE_COgreSceneBridge.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
ApplyPropertyToBindings( Ogre::UserObjectBindings& bindings, const SScenePropertyEntry& entry )
{
    if ( entry.name.IsNULLOrEmpty() )
        return;
    const Ogre::String key = entry.name.STL_String();
    if ( entry.type.Equals( "bool", false ) )
    {
        const bool v = entry.value.Equals( "true", false ) || entry.value == "1";
        bindings.setUserAny( key, Ogre::Any( v ) );
    }
    else if ( entry.type.Equals( "int", false ) )
    {
        const int v = CORE::StringToInt32( entry.value );
        bindings.setUserAny( key, Ogre::Any( v ) );
    }
    else if ( entry.type.Equals( "float", false ) )
    {
        const Ogre::Real v = static_cast< Ogre::Real >( CORE::StringToFloat( entry.value ) );
        bindings.setUserAny( key, Ogre::Any( v ) );
    }
    else
    {
        bindings.setUserAny( key, Ogre::Any( Ogre::String( entry.value.STL_String() ) ) );
    }
}

static Ogre::String
MakeUniqueNodeName( Ogre::SceneManager& sceneManager, const CORE::CString& desired, const CORE::CString& prefix )
{
    Ogre::String base = ( prefix.IsNULLOrEmpty() ? desired : ( prefix + desired ) ).STL_String();
    if ( base.empty() )
        base = "gupscene_node";
    if ( !sceneManager.hasSceneNode( base ) )
        return base;
    for ( UInt32 i = 1U; i < 100000U; ++i )
    {
        const Ogre::String candidate = base + "_" + CORE::UInt32ToString( i ).STL_String();
        if ( !sceneManager.hasSceneNode( candidate ) )
            return candidate;
    }
    return base;
}

static Ogre::String
MakeUniqueMovableName( Ogre::SceneManager& sceneManager, const Ogre::String& movableType, const Ogre::String& base )
{
    if ( !sceneManager.hasMovableObject( base, movableType ) )
        return base;
    for ( UInt32 i = 1U; i < 100000U; ++i )
    {
        const Ogre::String candidate = base + "_" + CORE::UInt32ToString( i ).STL_String();
        if ( !sceneManager.hasMovableObject( candidate, movableType ) )
            return candidate;
    }
    return base;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COgreSceneRenderBridge                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreSceneRenderBridge::COgreSceneRenderBridge( void )
    : m_nextHandle( 1ULL )
    , m_handleToNode()
    , m_entityToHandle()
{
}

COgreSceneRenderBridge::~COgreSceneRenderBridge()
{
    Clear();
}

UInt64
COgreSceneRenderBridge::BindNode( SEntityId entity, Ogre::SceneNode* node )
{
    if ( !entity.IsValid() || GUCEF_NULL == node )
        return 0ULL;
    const UInt64 handle = m_nextHandle++;
    m_handleToNode[ handle ] = node;
    m_entityToHandle[ entity.ToPackedUInt64() ] = handle;
    return handle;
}

Ogre::SceneNode*
COgreSceneRenderBridge::FindNode( UInt64 handle ) const
{
    GUCEF::map< UInt64, Ogre::SceneNode* >::const_iterator it = m_handleToNode.find( handle );
    return it != m_handleToNode.end() ? it->second : GUCEF_NULL;
}

Ogre::SceneNode*
COgreSceneRenderBridge::FindNodeByEntity( SEntityId entity ) const
{
    if ( !entity.IsValid() )
        return GUCEF_NULL;
    GUCEF::map< UInt64, UInt64 >::const_iterator hit = m_entityToHandle.find( entity.ToPackedUInt64() );
    if ( hit == m_entityToHandle.end() )
        return GUCEF_NULL;
    return FindNode( hit->second );
}

void
COgreSceneRenderBridge::Clear( void )
{
    m_handleToNode.clear();
    m_entityToHandle.clear();
}

const char*
COgreSceneRenderBridge::GetBridgeName( void ) const
{
    return "COgreSceneRenderBridge";
}

void
COgreSceneRenderBridge::BeginFrameSync( const Float64[ 3 ] )
{
}

void
COgreSceneRenderBridge::PushTransformBatch( const SRenderTransformBatch& batch )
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
    }
}

void
COgreSceneRenderBridge::OnEntityDestroyed( SEntityId entity )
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
COgreSceneRenderBridge::EndFrameSync( void )
{
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COgreGupSceneLoader                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreGupSceneLoader::LoadIntoScene(
    CSceneWorld& world,
    COgreSceneRenderBridge* bridge,
    Ogre::SceneManager& sceneManager,
    Ogre::SceneNode& rootNode,
    const CORE::CString& group,
    const CORE::CString& fileName,
    CORE::CString& problem )
{
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        Ogre::DataStreamPtr stream = groups.openResource( fileName.STL_String(), group.STL_String() );
        if ( !stream )
        {
            problem = "cannot open scene resource " + fileName;
            return false;
        }
        const Ogre::String content = stream->getAsString();
        CORE::CDynamicBuffer buffer;
        if ( !content.empty() )
            buffer.Append( content.data(), static_cast< UInt32 >( content.size() ) );

        if ( !CSceneSerializer::LoadWorldFromGupSceneBuffer( world, buffer, fileName ) )
        {
            problem = "failed to parse .gupscene document " + fileName;
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( e.getDescription().c_str() );
        return false;
    }

    return PopulateFromWorld( world, bridge, sceneManager, rootNode, group, CORE::CString::Empty, problem );
}

bool
COgreGupSceneLoader::PopulateFromWorld(
    CSceneWorld& world,
    COgreSceneRenderBridge* bridge,
    Ogre::SceneManager& sceneManager,
    Ogre::SceneNode& rootNode,
    const CORE::CString& group,
    const CORE::CString& namePrefix,
    CORE::CString& problem )
{
    if ( GUCEF_NULL != bridge )
        bridge->Clear();

    /* Apply scene-level metadata onto rootNode so CSceneLoaderHooks reads them identically to DotScene */
    const GUCEF::vector< SScenePropertyEntry >& sceneProps = world.GetSceneProperties();
    for ( size_t i = 0U; i < sceneProps.size(); ++i )
        ApplyPropertyToBindings( rootNode.getUserObjectBindings(), sceneProps[ i ] );

    GUCEF::vector< SEntityId > alive;
    world.GetAliveEntities( alive );

    GUCEF::map< UInt64, Ogre::SceneNode* > entityNodes;

    try
    {
        /* Pass 1: create SceneNodes with local transforms */
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            const SNameTagComponent* nt = world.GetComponent< SNameTagComponent >( entity, "NameTag" );
            const CORE::CString desiredName = ( GUCEF_NULL != nt && !nt->name.IsNULLOrEmpty() )
                ? nt->name
                : ( "entity_" + CORE::UInt32ToString( entity.index ) );
            const Ogre::String nodeName = MakeUniqueNodeName( sceneManager, desiredName, namePrefix );
            Ogre::SceneNode* node = rootNode.createChildSceneNode( nodeName );

            const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( entity.index );
            node->setPosition(
                static_cast< Ogre::Real >( td.localPos.x ),
                static_cast< Ogre::Real >( td.localPos.y ),
                static_cast< Ogre::Real >( td.localPos.z ) );
            node->setOrientation( Ogre::Quaternion( td.localRot.w, td.localRot.x, td.localRot.y, td.localRot.z ) );
            node->setScale( td.localScale.x, td.localScale.y, td.localScale.z );

            entityNodes[ entity.ToPackedUInt64() ] = node;
            if ( GUCEF_NULL != bridge )
            {
                const UInt64 handle = bridge->BindNode( entity, node );
                SRenderableRefComponent* rc = world.GetComponent< SRenderableRefComponent >( entity, "RenderableRef" );
                if ( GUCEF_NULL != rc )
                    rc->renderHandle = handle;
            }
        }

        /* Pass 2: reparent according to world hierarchy */
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            const SEntityId parent = world.GetParent( entity );
            if ( !parent.IsValid() )
                continue;
            GUCEF::map< UInt64, Ogre::SceneNode* >::iterator cIt = entityNodes.find( entity.ToPackedUInt64() );
            GUCEF::map< UInt64, Ogre::SceneNode* >::iterator pIt = entityNodes.find( parent.ToPackedUInt64() );
            if ( cIt != entityNodes.end() && pIt != entityNodes.end() && cIt->second->getParentSceneNode() != pIt->second )
            {
                rootNode.removeChild( cIt->second );
                pIt->second->addChild( cIt->second );
            }
        }

        /* Pass 3: attach properties, entities, lights, cameras, particles */
        for ( size_t i = 0U; i < alive.size(); ++i )
        {
            const SEntityId entity = alive[ i ];
            Ogre::SceneNode* node = entityNodes[ entity.ToPackedUInt64() ];
            if ( GUCEF_NULL == node )
                continue;

            const SPropertyBagComponent* bag = world.GetComponent< SPropertyBagComponent >( entity, "PropertyBag" );
            if ( GUCEF_NULL != bag )
            {
                for ( size_t pi = 0U; pi < bag->entries.size(); ++pi )
                    ApplyPropertyToBindings( node->getUserObjectBindings(), bag->entries[ pi ] );
            }

            const SRenderableRefComponent* rc = world.GetComponent< SRenderableRefComponent >( entity, "RenderableRef" );
            if ( GUCEF_NULL != rc && !rc->meshAsset.assetId.IsNULLOrEmpty() )
            {
                const Ogre::String entName = MakeUniqueMovableName( sceneManager, "Entity", node->getName() );
                Ogre::Entity* ent = sceneManager.createEntity( entName, rc->meshAsset.assetId.STL_String(), group.STL_String() );
                ent->setCastShadows( rc->castShadows );
                ent->setRenderingDistance( rc->renderingDistance );
                ent->setVisible( rc->visible );
                if ( rc->materialOverrides.size() == 1U && !rc->materialOverrides[ 0 ].IsNULLOrEmpty() )
                {
                    ent->setMaterialName( rc->materialOverrides[ 0 ].STL_String(), group.STL_String() );
                }
                else if ( !rc->materialOverrides.empty() )
                {
                    const unsigned int subCount = ent->getNumSubEntities();
                    for ( unsigned int si = 0U; si < subCount && si < rc->materialOverrides.size(); ++si )
                    {
                        if ( !rc->materialOverrides[ si ].IsNULLOrEmpty() )
                            ent->getSubEntity( si )->setMaterialName( rc->materialOverrides[ si ].STL_String(), group.STL_String() );
                    }
                }
                node->attachObject( ent );
            }

            const SLightComponent* lc = world.GetComponent< SLightComponent >( entity, "Light" );
            if ( GUCEF_NULL != lc )
            {
                const Ogre::String lightName = MakeUniqueMovableName( sceneManager, "Light", node->getName() );
                Ogre::Light* light = sceneManager.createLight( lightName );
                if ( 0U == lc->lightType )
                    light->setType( Ogre::Light::LT_DIRECTIONAL );
                else if ( 2U == lc->lightType )
                    light->setType( Ogre::Light::LT_SPOTLIGHT );
                else if ( 3U == lc->lightType )
                    light->setType( Ogre::Light::LT_RECTLIGHT );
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
                if ( 3U == lc->lightType )
                    light->setSourceSize( lc->rectSize[ 0 ], lc->rectSize[ 1 ] );
                if ( !lc->lightProfile.IsNULLOrEmpty() )
                    light->getUserObjectBindings().setUserAny( "lightProfile", Ogre::Any( Ogre::String( lc->lightProfile.STL_String() ) ) );
                node->attachObject( light );
            }

            const SCameraComponent* cc = world.GetComponent< SCameraComponent >( entity, "Camera" );
            if ( GUCEF_NULL != cc )
            {
                const Ogre::String camName = MakeUniqueMovableName( sceneManager, "Camera", node->getName() );
                Ogre::Camera* cam = sceneManager.createCamera( camName );
                cam->setProjectionType( cc->isOrthographic ? Ogre::PT_ORTHOGRAPHIC : Ogre::PT_PERSPECTIVE );
                cam->setFOVy( Ogre::Degree( cc->fovYDeg ) );
                if ( cc->aspectRatio > 0.0f )
                    cam->setAspectRatio( cc->aspectRatio );
                cam->setNearClipDistance( cc->nearPlane );
                cam->setFarClipDistance( cc->farPlane );
                if ( cc->isOrthographic && cc->orthoWidth > 0.0f )
                    cam->setOrthoWindowWidth( cc->orthoWidth );
                node->attachObject( cam );
            }

            if ( GUCEF_NULL != bag )
            {
                CORE::CString particleTemplate;
                if ( bag->TryGetProperty( "particleTemplate", particleTemplate ) && !particleTemplate.IsNULLOrEmpty() )
                {
                    if ( Ogre::ParticleSystemManager::getSingleton().getTemplate( particleTemplate.STL_String() ) != GUCEF_NULL )
                    {
                        const Ogre::String psName = MakeUniqueMovableName( sceneManager, "ParticleSystem", node->getName() );
                        Ogre::ParticleSystem* ps = sceneManager.createParticleSystem( psName, particleTemplate.STL_String() );
                        node->attachObject( ps );
                    }
                }
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreGupSceneLoader: " << problem );
        return false;
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace OGRE */
} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

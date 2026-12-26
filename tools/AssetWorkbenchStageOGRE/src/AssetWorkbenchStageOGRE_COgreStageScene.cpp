/*
 *  AssetWorkbenchStageOGRE: the scene of the Ogre 1.x stage backend: a DotScene file as nodes below the content node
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

#include <math.h>

#include <algorithm>
#include <map>
#include <Ogre.h>
#include <OgreCodec.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#include "AssetWorkbenchStageOGRE_COgreMeshInspector.h"
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"
#include "AssetWorkbenchLib_CSceneView.h"

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageScene.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SelectionLines = "Selection";

/** A number of the user data of a node; 0 when the node has none with the name */
Ogre::Real
GetNodeNumber( const Ogre::SceneNode& node, const char* name )
{GUCEF_TRACE;

    const Ogre::Any& value = node.getUserObjectBindings().getUserAny( name );
    const float* const number = value.has_value() ? Ogre::any_cast< float >( &value ) : GUCEF_NULL;
    return GUCEF_NULL != number ? (Ogre::Real) *number : 0.0f;
}

/** The material scripts next to the cooked scene of a batch mesh must be parsed before the scene is */
void
ParseMaterialsOfBatchMesh( const CORE::CString& resourceGroup, const CORE::CString& meshResource, void* userData )
{
    COgreStageResourceLocations::GetDefault().LoadMaterialScriptsNear( resourceGroup, meshResource );
}

/** A number with at most three decimals and without the zeros that end them */
CORE::CString
Number( Float64 value )
{
    return GUI::CPropertyRowDescriptor::NumberToText( floor( value * 1000.0 + 0.5 ) / 1000.0, -1 );
}

CORE::CString
VectorText( const Ogre::Vector3& v )
{
    return Number( v.x ) + ", " + Number( v.y ) + ", " + Number( v.z );
}

GEOMETRY::CTAxisAlignedBox3D< Float32 >
ToBox( const Ogre::AxisAlignedBox& box )
{
    if ( box.isNull() || !box.isFinite() )
        return GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    return GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( box.getMinimum().x, box.getMinimum().y, box.getMinimum().z ),
                                                    MATH::CTPoint3D< Float32 >( box.getMaximum().x, box.getMaximum().y, box.getMaximum().z ) );
}

Ogre::AxisAlignedBox
ToOgreBox( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{
    Ogre::AxisAlignedBox result;
    if ( !box.IsEmpty() )
        result.setExtents( box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z );
    return result;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageScene::CTerrainEntry::CTerrainEntry( void )
    : m_node( GUCEF_NULL ), m_group( GUCEF_NULL ), m_box(), m_name(), m_pages( 0 ), m_layers( 0 ), m_columns( 0 ), m_rows( 0 ), m_isMeshPath( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageScene::CReferencedSceneEntry::CReferencedSceneEntry( void )
    : m_resource(), m_content(), m_problem(), m_usable( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageScene::COgreStageScene( COgreWorkbenchStage& stage )
    : CIStageScene()
    , m_stage( stage )
    , m_root( GUCEF_NULL )
    , m_groupName()
    , m_sceneName()
    , m_nodes()
    , m_parents()
    , m_tree()
    , m_meshNames()
    , m_referencedScenes()
    , m_referenceCount( 0 )
    , m_referenceProblems()
    , m_terrains()
    , m_terrainProblems()
    , m_instances()
    , m_hooks()
    , m_renderBridge()
    , m_sceneWorld()
    , m_hasGupScene( false )
    , m_visible( true )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageScene::~COgreStageScene()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Unload();
}

/*-------------------------------------------------------------------------*/

COgreStageScene*
COgreStageScene::From( CIStageScene* scene )
{GUCEF_TRACE;

    return dynamic_cast< COgreStageScene* >( scene );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::IsPlacementOfTerrain( const Ogre::Quaternion& orientation, const Ogre::Vector3& scale )
{GUCEF_TRACE;

    const Ogre::Real tolerance = 1e-4f;
    // q and -q are the same rotation
    const Ogre::Real turn = Ogre::Math::Abs( orientation.w ) > 1.0f ? 1.0f : Ogre::Math::Abs( orientation.w );
    return Ogre::Math::Abs( turn - 1.0f ) <= tolerance &&
           Ogre::Math::Abs( scale.x - 1.0f ) <= tolerance && Ogre::Math::Abs( scale.y - 1.0f ) <= tolerance && Ogre::Math::Abs( scale.z - 1.0f ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_root )
        return;
    m_root->setOrientation( Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ) );
    m_root->setPosition( Ogre::Vector3( transform.position.x, transform.position.y, transform.position.z ) );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::SetVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_visible = visible;
    if ( GUCEF_NULL == m_root )
        return;
    m_root->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    return GetNodeBounds( 0, bounds ) && !bounds.IsEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageScene::GetObjectKind( const Ogre::MovableObject& object )
{GUCEF_TRACE;

    const Ogre::String& type = object.getMovableType();
    if ( "Entity" == type )
        return "entity";
    if ( "Light" == type )
        return "light";
    if ( "Camera" == type )
        return "camera";
    if ( "ParticleSystem" == type )
        return "particles";
    return "object";
}

/*-------------------------------------------------------------------------*/

CStageSceneObjectInfo::EKind
COgreStageScene::GetObjectInfoKind( const Ogre::MovableObject& object )
{GUCEF_TRACE;

    const Ogre::String& type = object.getMovableType();
    if ( "Entity" == type )
        return CStageSceneObjectInfo::KIND_ENTITY;
    if ( "Light" == type )
        return CStageSceneObjectInfo::KIND_LIGHT;
    if ( "Camera" == type )
        return CStageSceneObjectInfo::KIND_CAMERA;
    if ( "ParticleSystem" == type )
        return CStageSceneObjectInfo::KIND_PARTICLESYSTEM;
    return CStageSceneObjectInfo::KIND_OTHER;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::DestroyTree( Ogre::SceneNode* node )
{GUCEF_TRACE;

    // the children first, then what is attached to the node
    const Ogre::Node::ChildNodeMap children = node->getChildren();
    Ogre::Node::ChildNodeMap::const_iterator c = children.begin();
    while ( c != children.end() )
    {
        DestroyTree( static_cast< Ogre::SceneNode* >( *c ) );
        ++c;
    }
    while ( node->numAttachedObjects() > 0 )
    {
        Ogre::MovableObject* object = node->getAttachedObject( (size_t) 0 );
        node->detachObject( object );
        m_stage.GetSceneManager()->destroyMovableObject( object );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::Unload( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    // detach render bridge and clear gucefSCENE world before tearing down Ogre nodes
    m_sceneWorld.RemoveRenderBridge( &m_renderBridge );
    m_renderBridge.Clear();
    m_sceneWorld.ClearAllEntities();
    m_hasGupScene = false;

    // what the cooked data started (sequences, grass, volumes, ...) goes before the nodes it works on
    m_hooks.Clear();
    if ( GUCEF_NULL != m_root && GUCEF_NULL != Ogre::Root::getSingletonPtr() && m_stage.IsInitialized() )
    {
        try
        {
            m_stage.ClearLineObjects();
            m_instances.Clear();
            DestroyTerrains();
            DestroyTree( m_root );
            m_stage.GetContentNode()->removeAndDestroyChild( m_root );
            for ( size_t i=0; i<m_meshNames.size(); ++i )
            {
                if ( !Ogre::MeshManager::getSingleton().resourceExists( m_meshNames[ i ].STL_String(), m_groupName.STL_String() ) )
                    continue;
                // the skeleton that a source model made goes with its mesh
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( m_meshNames[ i ].STL_String(), m_groupName.STL_String() );
                const Ogre::String skeletonName = mesh ? mesh->getSkeletonName() : Ogre::String();
                Ogre::MeshManager::getSingleton().remove( m_meshNames[ i ].STL_String(), m_groupName.STL_String() );
                if ( !skeletonName.empty() && Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, m_groupName.STL_String() ) )
                    Ogre::SkeletonManager::getSingleton().remove( skeletonName, m_groupName.STL_String() );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageScene: The scene cannot be taken out of the stage: " << e.getDescription() );
        }
    }
    m_root = GUCEF_NULL;
    m_terrains.clear();
    m_terrainProblems.clear();
    m_referencedScenes.clear();
    m_referenceCount = 0;
    m_referenceProblems.clear();
    m_meshNames.clear();
    m_nodes.clear();
    m_parents.clear();
    m_tree.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreStageScene::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetSingleSkinnedMesh( CORE::CString& meshName ) const
{GUCEF_TRACE;

    meshName.Clear();
    if ( GUCEF_NULL == m_root )
        return false;
    GUCEF::vector< Ogre::SceneNode* > nodes( 1, m_root );
    UInt32 entities = 0;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        Ogre::SceneNode* node = nodes[ n ];
        for ( size_t o=0; o<node->numAttachedObjects(); ++o )
        {
            Ogre::MovableObject* object = node->getAttachedObject( o );
            if ( "Entity" != object->getMovableType() )
                continue;
            ++entities;
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( object );
            if ( entity->getMesh() && entity->getMesh()->hasSkeleton() )
                meshName = CORE::CString( entity->getMesh()->getName().c_str() );
        }
        const Ogre::Node::ChildNodeMap children = node->getChildren();
        for ( Ogre::Node::ChildNodeMap::const_iterator child = children.begin(); child != children.end(); ++child )
            nodes.push_back( static_cast< Ogre::SceneNode* >( *child ) );
    }
    return 1 == entities && !meshName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetTree( CStageSceneTree& tree ) const
{GUCEF_TRACE;

    tree = m_tree;
    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreStageScene::GetNode( UInt32 nodeId ) const
{GUCEF_TRACE;

    return nodeId < m_nodes.size() ? m_nodes[ nodeId ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::AddNodeToList( Ogre::SceneNode* node, UInt32 parentId )
{GUCEF_TRACE;

    const UInt32 id = (UInt32) m_nodes.size();
    m_nodes.push_back( node );
    m_parents.push_back( parentId );

    CStageSceneNodeInfo info;
    info.SetId( id );
    info.SetParentId( parentId );
    info.SetName( CORE::CString( node->getName().c_str() ) );
    MATH::CTTransform3D< Float32 > local;
    local.position.x = node->getPosition().x;
    local.position.y = node->getPosition().y;
    local.position.z = node->getPosition().z;
    local.rotation.w = node->getOrientation().w;
    local.rotation.x = node->getOrientation().x;
    local.rotation.y = node->getOrientation().y;
    local.rotation.z = node->getOrientation().z;
    local.scale.x = node->getScale().x;
    local.scale.y = node->getScale().y;
    local.scale.z = node->getScale().z;
    info.SetLocalTransform( local );
    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        CStageSceneObjectInfo objectInfo;
        objectInfo.SetKind( GetObjectInfoKind( *object ) );
        objectInfo.SetName( CORE::CString( object->getName().c_str() ) );
        if ( "Entity" == object->getMovableType() )
        {
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( object );
            objectInfo.SetMeshName( CORE::CString( entity->getMesh()->getName().c_str() ) );
            m_meshNames.push_back( entity->getMesh()->getName() );
            CORE::CString::StringVector materials;
            for ( size_t s=0; s<entity->getNumSubEntities(); ++s )
                materials.push_back( CORE::CString( entity->getSubEntity( s )->getMaterialName().c_str() ) );
            objectInfo.SetMaterialNames( materials );
        }
        info.AddObject( objectInfo );
    }
    m_tree.AddNode( info );

    Ogre::Node::ChildNodeMap::const_iterator c = node->getChildren().begin();
    while ( c != node->getChildren().end() )
    {
        AddNodeToList( static_cast< Ogre::SceneNode* >( *c ), id );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

const COgreStageScene::CReferencedSceneEntry&
COgreStageScene::GetReferencedScene( const CORE::CString& resourceName, const CORE::CString& groupName )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_referencedScenes.size(); ++i )
        if ( m_referencedScenes[ i ].m_resource == resourceName )
            return m_referencedScenes[ i ];

    CReferencedSceneEntry scene;
    scene.m_resource = resourceName;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( resourceName.STL_String(), groupName.STL_String() );
        scene.m_content = stream->getAsString();
        scene.m_usable = !scene.m_content.empty();
        if ( scene.m_usable )
        {
            // the materials of the referenced asset must exist before its scene is decoded
            COgreStageResourceLocations::GetDefault().LoadMaterialScriptsNear( groupName, resourceName );
            COgreStageParticlePreview::ParseScriptsNear( groupName, resourceName );
        }
        else
            scene.m_problem = "the scene file is empty";
    }
    catch ( const Ogre::Exception& e )
    {
        scene.m_problem = CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: The referenced scene " << resourceName << " cannot be read: " << e.getDescription() );
    }
    m_referencedScenes.push_back( scene );
    return m_referencedScenes.back();
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::LoadReferencedScenes( Ogre::SceneNode* node, const CORE::CString& groupName, UInt32 depth )
{GUCEF_TRACE;

    // a referenced scene that refers to scenes again is followed up to this depth
    static const UInt32 maxDepth = 8;

    const Ogre::Any& binding = node->getUserObjectBindings().getUserAny( "prefabScene" );
    const Ogre::String* resource = binding.has_value() ? Ogre::any_cast< Ogre::String >( &binding ) : GUCEF_NULL;
    if ( GUCEF_NULL != resource && !resource->empty() )
    {
        bool hasEntity = false;
        for ( size_t o=0; o<node->numAttachedObjects() && !hasEntity; ++o )
            hasEntity = "Entity" == node->getAttachedObject( o )->getMovableType();
        if ( !hasEntity && depth >= maxDepth )
        {
            m_referenceProblems.push_back( CORE::CString( node->getName().c_str() ) + ": " + CORE::CString( resource->c_str() ) + ": referenced scenes are nested too deep" );
        }
        else if ( !hasEntity )
        {
            const CORE::CString resourceName( resource->c_str() );
            const CReferencedSceneEntry& scene = GetReferencedScene( resourceName, groupName );
            if ( scene.m_usable )
            {
                try
                {
                    if ( SCENE::CSceneSerializer::IsGupSceneFileName( resourceName ) )
                    {
                        SCENE::CSceneWorld refWorld;
                        CORE::CDynamicBuffer refBuf;
                        if ( !scene.m_content.empty() )
                            refBuf.Append( scene.m_content.data(), static_cast< UInt32 >( scene.m_content.size() ) );
                        CORE::CString refProblem;
                        if ( !SCENE::CSceneSerializer::LoadWorldFromGupSceneBuffer( refWorld, refBuf, resourceName ) ||
                             !SCENE::OGRE::COgreGupSceneLoader::PopulateFromWorld( refWorld, GUCEF_NULL, *m_stage.GetSceneManager(), *node, groupName, CORE::CString( node->getName().c_str() ) + ":", refProblem ) )
                        {
                            m_referenceProblems.push_back( CORE::CString( node->getName().c_str() ) + ": " + resourceName + ": " + ( refProblem.IsNULLOrEmpty() ? CORE::CString( "failed to load referenced .gupscene" ) : refProblem ) );
                        }
                        else
                        {
                            ++m_referenceCount;
                        }
                    }
                    else
                    {
                        // the names of what the scene makes get the name of the node as prefix: the same scene below several nodes does not collide
                        std::map< Ogre::String, Ogre::Any > options;
                        options[ "namePrefix" ] = Ogre::Any( Ogre::String( node->getName() + ":" ) );
                        node->getUserObjectBindings().setUserAny( "_DotSceneLoaderOptions", Ogre::Any( options ) );
                        Ogre::MemoryDataStream* memory = OGRE_NEW Ogre::MemoryDataStream( (void*) scene.m_content.data(), scene.m_content.size(), false, true );
                        Ogre::DataStreamPtr stream( memory );
                        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
                        const Ogre::String previousWorldGroup = groups.getWorldResourceGroupName();
                        groups.setWorldResourceGroupName( groupName.STL_String() );
                        try
                        {
                            Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( node ) );
                        }
                        catch ( ... )
                        {
                            groups.setWorldResourceGroupName( previousWorldGroup );
                            node->getUserObjectBindings().eraseUserAny( "_DotSceneLoaderOptions" );
                            throw;
                        }
                        groups.setWorldResourceGroupName( previousWorldGroup );
                        node->getUserObjectBindings().eraseUserAny( "_DotSceneLoaderOptions" );
                        ++m_referenceCount;
                    }
                }
                catch ( const Ogre::Exception& e )
                {
                    m_referenceProblems.push_back( CORE::CString( node->getName().c_str() ) + ": " + resourceName + ": " + CORE::CString( e.getDescription().c_str() ) );
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: The referenced scene " << resourceName << " cannot be loaded below node " << node->getName() << ": " << e.getDescription() );
                }
            }
            else
                m_referenceProblems.push_back( CORE::CString( node->getName().c_str() ) + ": " + resourceName + ": " + scene.m_problem );
            ++depth;
        }
    }

    const Ogre::Node::ChildNodeMap children = node->getChildren();
    Ogre::Node::ChildNodeMap::const_iterator c = children.begin();
    while ( c != children.end() )
    {
        LoadReferencedScenes( static_cast< Ogre::SceneNode* >( *c ), groupName, depth );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageScene::GetReferencedSceneCount( void ) const
{GUCEF_TRACE;

    return m_referenceCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreStageScene::GetReferenceProblems( void ) const
{GUCEF_TRACE;

    return m_referenceProblems;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::Load( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Unload();
    if ( !m_stage.IsInitialized() )
    {
        problem = "the stage is not initialized";
        return false;
    }
    const bool isGupScene = SCENE::CSceneSerializer::IsGupSceneFileName( fileName );
    if ( !isGupScene && !Ogre::Codec::isCodecRegistered( "scene" ) )
    {
        problem = "there is no codec for scenes (is the Ogre plugin OgrePlugin_DotScene loaded?)";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: " << problem );
        return false;
    }

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::String previousWorldGroup = groups.getWorldResourceGroupName();
    try
    {
        // the scripts of a cooked scene: the materials (and the templates of its particles) must exist before the scene
        COgreStageResourceLocations::GetDefault().LoadMaterialScriptsNear( group, fileName );
        COgreStageParticlePreview::ParseScriptsNear( group, fileName );
        // the groups and managers of the instance expansion must exist when the scene is decoded
        m_hooks.PrepareExpansion( *m_stage.GetSceneManager(), group, fileName );
        m_root = m_stage.GetContentNode()->createChildSceneNode();
        m_root->setVisible( m_visible );
        // the codec/loader looks the meshes up in the world resource group
        groups.setWorldResourceGroupName( group.STL_String() );
        if ( isGupScene )
        {
            if ( !SCENE::OGRE::COgreGupSceneLoader::LoadIntoScene( m_sceneWorld, &m_renderBridge, *m_stage.GetSceneManager(), *m_root, group, fileName, problem ) )
            {
                groups.setWorldResourceGroupName( previousWorldGroup );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: The .gupscene " << fileName << " cannot be loaded: " << problem );
                Unload();
                return false;
            }
            m_sceneWorld.AddRenderBridge( &m_renderBridge );
            m_hasGupScene = true;
        }
        else
        {
            Ogre::DataStreamPtr stream = groups.openResource( fileName.STL_String(), group.STL_String() );
            Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( m_root ) );
        }
        groups.setWorldResourceGroupName( previousWorldGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        groups.setWorldResourceGroupName( previousWorldGroup );
        problem = CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: The scene " << fileName << " cannot be loaded: " << e.getDescription() );
        Unload();
        return false;
    }

    m_groupName = group;
    m_sceneName = fileName;
    // the scenes that nodes refer to (assets of more than one mesh) go below their nodes before the tree is made
    LoadReferencedScenes( m_root, group, 0 );
    m_meshNames.clear();
    m_root->_update( true, false );
    AddNodeToList( m_root, CStageSceneNodeInfo::NoNodeId );
    // the instance batches that nodes name; they are not part of the node tree of the browser
    CORE::CString instanceProblem;
    m_instances.BuildFromSceneNodes( *m_stage.GetSceneManager(), *m_root, group, instanceProblem, &ParseMaterialsOfBatchMesh, GUCEF_NULL );
    m_root->_update( true, false );
    // the cooked data of the scene: parameter collections, wind, light profiles, instance expansion, level sequences, baked lighting
    m_hooks.SetInstanceBatches( &m_instances );
    m_hooks.ApplyScene( *m_stage.GetSceneManager(), *m_root, group, fileName );
    // the terrains that nodes name: the nodes have their final places now
    BuildTerrains( m_root, group );
    m_hooks.ApplyVolumes( *m_stage.GetSceneManager(), *m_root, group );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageScene: Loaded " << fileName << ": " << ( m_tree.GetNodeCount() - 1 ) << " nodes, " << m_tree.GetObjectCount() << " objects" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::BuildTerrains( Ogre::SceneNode* node, const CORE::CString& groupName )
{GUCEF_TRACE;

    const Ogre::Any& binding = node->getUserObjectBindings().getUserAny( "terrain" );
    const Ogre::String* resource = binding.has_value() ? Ogre::any_cast< Ogre::String >( &binding ) : GUCEF_NULL;
    if ( GUCEF_NULL != resource && !resource->empty() )
    {
        const CORE::CString resourceName( resource->c_str() );
        CORE::CString problem;
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        try
        {
            Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( resource->c_str(), groupName.STL_String() );
            const Ogre::String content = stream->getAsString();
            CORE::CDynamicBuffer buffer;
            if ( !content.empty() && content.size() != buffer.Append( content.data(), (UInt32) content.size() ) )
                problem = "the file is too large";
            else
            {
                CORE::CDynamicBufferAccess access( buffer );
                PLUGINGLUE::OGRE::CTerrainDefinition::Load( access, resourceName, definition, problem );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            problem = CORE::CString( e.getDescription().c_str() );
        }

        CTerrainEntry terrain;
        if ( problem.IsNULLOrEmpty() )
        {
            if ( !IsPlacementOfTerrain( node->_getDerivedOrientation(), node->_getDerivedScale() ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageScene: The node " << node->getName() << " rotates or scales its terrain, which an Ogre terrain cannot do: it is built unrotated and unscaled" );
            // a terrain that the cooker has read mirrored does not begin at its node
            const Ogre::Vector3 origin = node->_getDerivedPosition() + Ogre::Vector3( GetNodeNumber( *node, "terrainOffsetX" ), 0.0f, GetNodeNumber( *node, "terrainOffsetZ" ) );
            GUCEF::vector< UInt16 > samples;
            // the Ogre terrain component or the meshes of CTerrainMeshBuilder, by the settings of the hooks
            const PLUGINGLUE::OGRE::CSceneLoaderHooks::EBuiltPath path = m_hooks.ChooseTerrainPath( definition );
            const bool isMeshPath = PLUGINGLUE::OGRE::CSceneLoaderHooks::BUILTPATH_MESH == path;
            if ( PLUGINGLUE::OGRE::CTerrainBuilder::ReadHeights( definition, groupName, samples, problem ) &&
                 ( isMeshPath ? m_hooks.BuildMeshTerrain( *m_stage.GetSceneManager(), CORE::CString( node->getName().c_str() ), origin, definition, samples, groupName, problem )
                              : PLUGINGLUE::OGRE::CTerrainBuilder::Build( definition, samples, groupName, *m_stage.GetSceneManager(), origin, terrain.m_group, problem ) ) )
            {
                m_hooks.RegisterTerrain( *m_stage.GetSceneManager(), CORE::CString( node->getName().c_str() ), origin, definition, samples, groupName, path );
                terrain.m_isMeshPath = isMeshPath;
                Ogre::Vector3 low, high;
                PLUGINGLUE::OGRE::CTerrainBuilder::GetBounds( definition, samples, origin, low, high );
                terrain.m_box = Ogre::AxisAlignedBox( low, high );
                terrain.m_node = node;
                terrain.m_name = definition.name;
                terrain.m_pages = (UInt32) definition.pages.size();
                terrain.m_layers = (UInt32) definition.layers.size();
                terrain.m_columns = definition.columns;
                terrain.m_rows = definition.rows;
                node->getUserObjectBindings().setUserAny( "gucefTerrainGroup", Ogre::Any( terrain.m_group ) );
                m_terrains.push_back( terrain );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageScene: Built the terrain " << definition.name << " of node " << node->getName() << " with the " << ( isMeshPath ? "mesh" : "Ogre terrain" ) << " path: " << terrain.m_pages << " pages, " << terrain.m_layers << " layers" );
            }
        }
        if ( !problem.IsNULLOrEmpty() )
        {
            m_terrainProblems.push_back( CORE::CString( node->getName().c_str() ) + ": " + resourceName + ": " + problem );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageScene: The terrain of node " << node->getName() << " cannot be built: " << problem );
        }
    }

    const Ogre::Node::ChildNodeMap children = node->getChildren();
    Ogre::Node::ChildNodeMap::const_iterator c = children.begin();
    while ( c != children.end() )
    {
        BuildTerrains( static_cast< Ogre::SceneNode* >( *c ), groupName );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::DestroyTerrains( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_terrains.size(); ++i )
    {
        if ( GUCEF_NULL != m_terrains[ i ].m_node )
            m_terrains[ i ].m_node->getUserObjectBindings().eraseUserAny( "gucefTerrainGroup" );
        PLUGINGLUE::OGRE::CTerrainBuilder::Destroy( m_terrains[ i ].m_group );
    }
    m_terrains.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetTerrainBox( Ogre::AxisAlignedBox& box, Ogre::SceneNode* node ) const
{GUCEF_TRACE;

    bool found = false;
    for ( size_t i=0; i<m_terrains.size(); ++i )
    {
        // the terrain of a node, or of any node when 'node' is NULL
        if ( GUCEF_NULL != node && m_terrains[ i ].m_node != node )
            continue;
        if ( m_terrains[ i ].m_box.isFinite() && !m_terrains[ i ].m_box.isNull() )
        {
            box.merge( m_terrains[ i ].m_box );
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageScene::GetTerrainCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_terrains.size();
}

/*-------------------------------------------------------------------------*/

Ogre::TerrainGroup*
COgreStageScene::GetTerrainGroup( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrains.size() ? m_terrains[ index ].m_group : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::IsTerrainOnMeshPath( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrains.size() && m_terrains[ index ].m_isMeshPath;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CSceneLoaderHooks&
COgreStageScene::GetHooks( void )
{GUCEF_TRACE;

    return m_hooks;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CSceneLoaderHooks&
COgreStageScene::GetHooks( void ) const
{GUCEF_TRACE;

    return m_hooks;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_root )
        return;
    const Ogre::Camera* camera = m_stage.GetCamera();
    if ( GUCEF_NULL != camera )
        m_hooks.Update( *camera, deltaSeconds );
    else
        m_hooks.Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::Update( const Ogre::Camera& camera, Float32 deltaSeconds )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL != m_root )
        m_hooks.Update( camera, deltaSeconds );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreStageScene::GetTerrainProblems( void ) const
{GUCEF_TRACE;

    return m_terrainProblems;
}

/*-------------------------------------------------------------------------*/

Ogre::AxisAlignedBox
COgreStageScene::GetSubtreeBox( Ogre::SceneNode* node )
{GUCEF_TRACE;

    Ogre::AxisAlignedBox box;
    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        if ( "Light" == object->getMovableType() || "Camera" == object->getMovableType() )
            continue;
        const Ogre::AxisAlignedBox& objectBox = object->getWorldBoundingBox( true );
        if ( objectBox.isFinite() )
            box.merge( objectBox );
    }
    Ogre::Node::ChildNodeMap::const_iterator c = node->getChildren().begin();
    while ( c != node->getChildren().end() )
    {
        const Ogre::AxisAlignedBox childBox = GetSubtreeBox( static_cast< Ogre::SceneNode* >( *c ) );
        if ( childBox.isFinite() )
            box.merge( childBox );
        ++c;
    }
    return box;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::CollectObjectBoxes( Ogre::SceneNode* node, GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        if ( "Light" == object->getMovableType() || "Camera" == object->getMovableType() )
            continue;
        const Ogre::AxisAlignedBox& objectBox = object->getWorldBoundingBox( true );
        if ( !objectBox.isFinite() || objectBox.isNull() )
            continue;
        boxes.push_back( ToBox( objectBox ) );
        names.push_back( CORE::CString( object->getName() ) + "/" + CORE::CString( node->getName() ) );
    }
    Ogre::Node::ChildNodeMap::const_iterator c = node->getChildren().begin();
    while ( c != node->getChildren().end() )
    {
        CollectObjectBoxes( static_cast< Ogre::SceneNode* >( *c ), boxes, names );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetNodeBounds( UInt32 nodeId, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node )
        return false;
    Ogre::AxisAlignedBox box = GetSubtreeBox( node );
    // the terrains are not nodes of the tree: the scene as a whole has all of them
    GetTerrainBox( box, 0 == nodeId ? GUCEF_NULL : node );
    bounds = ToBox( box );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::GetFramingBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL == m_root )
        return false;
    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > > boxes;
    CORE::CString::StringVector names;
    CollectObjectBoxes( m_root, boxes, names );
    GEOMETRY::CTAxisAlignedBox3D< Float32 > framing;
    UInt32 left = 0;
    const bool framed = CSceneView::GetFramingBox( boxes, names, 20.0f, framing, left );
    Ogre::AxisAlignedBox box = ToOgreBox( framing );
    // a terrain is the ground of the scene, not a background object: it is always part of the frame
    Ogre::AxisAlignedBox terrainBox;
    if ( GetTerrainBox( terrainBox, GUCEF_NULL ) )
    {
        if ( framed )
            box.merge( terrainBox );
        else
            box = terrainBox;
    }
    else
    if ( !framed )
        return false;
    bounds = ToBox( box );
    return !bounds.IsEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::ShowBox( const Ogre::AxisAlignedBox& box )
{GUCEF_TRACE;

    Ogre::ManualObject* object = m_stage.GetLineObject( SelectionLines );
    if ( GUCEF_NULL == object )
        return;
    COgreWorkbenchStage::TLineVertexVector lines;
    COgreWorkbenchStage::AddBoxLines( lines, box, 1.0f, 0.55f, 0.1f );
    COgreWorkbenchStage::FillLineObject( *object, lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::SetHighlightedNode( UInt32 nodeId )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node )
    {
        // no node: the highlight goes
        ShowBox( Ogre::AxisAlignedBox() );
        return;
    }
    Ogre::AxisAlignedBox box = GetSubtreeBox( node );
    GetTerrainBox( box, 0 == nodeId ? GUCEF_NULL : node );
    ShowBox( box );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageScene::SetHighlightedObject( UInt32 nodeId, UInt32 objectIndex )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node || objectIndex >= node->numAttachedObjects() )
        return false;
    ShowBox( node->getAttachedObject( objectIndex )->getWorldBoundingBox( true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::GetStatistics( SMeshStatistics& statistics ) const
{GUCEF_TRACE;

    statistics = SMeshStatistics();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        Ogre::SceneNode* node = m_nodes[ n ];
        for ( size_t o=0; o<node->numAttachedObjects(); ++o )
        {
            Ogre::MovableObject* object = node->getAttachedObject( o );
            if ( "Entity" != object->getMovableType() )
                continue;
            SMeshStatistics mesh;
            COgreMeshInspector::GetStatistics( static_cast< Ogre::Entity* >( object )->getMesh(), mesh );
            statistics.subMeshCount += mesh.subMeshCount;
            statistics.vertexCount += mesh.vertexCount;
            statistics.triangleCount += mesh.triangleCount;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageScene::WriteInspectorData( UInt32 nodeId, Int32 objectIndex, CORE::CDataNode& root ) const
{GUCEF_TRACE;

    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node )
        return;

    if ( objectIndex < 0 )
    {
        CORE::CDataNode* properties = root.AddChild( "Node" );
        properties->SetAttribute( "Name", 0 == nodeId ? CORE::CString( "(scene)" ) : CORE::CString( node->getName() ) );
        properties->SetAttribute( "Position", VectorText( node->getPosition() ) );
        const Ogre::Quaternion& q = node->getOrientation();
        properties->SetAttribute( "Orientation", Number( q.w ) + ", " + Number( q.x ) + ", " + Number( q.y ) + ", " + Number( q.z ) );
        properties->SetAttribute( "Scale", VectorText( node->getScale() ) );
        properties->SetAttribute( "WorldPosition", VectorText( node->_getDerivedPosition() ) );
        properties->SetAttribute( "Children", CORE::UInt32ToString( (UInt32) node->getChildren().size() ) );
        for ( size_t t=0; t<m_terrains.size(); ++t )
            if ( m_terrains[ t ].m_node == node )
            {
                CORE::CDataNode* terrain = root.AddChild( "Terrain" );
                terrain->SetAttribute( "Name", m_terrains[ t ].m_name );
                terrain->SetAttribute( "Samples", CORE::UInt32ToString( m_terrains[ t ].m_columns ) + " x " + CORE::UInt32ToString( m_terrains[ t ].m_rows ) );
                terrain->SetAttribute( "Pages", CORE::UInt32ToString( m_terrains[ t ].m_pages ) );
                terrain->SetAttribute( "Layers", CORE::UInt32ToString( m_terrains[ t ].m_layers ) );
                terrain->SetAttribute( "Path", m_terrains[ t ].m_isMeshPath ? "mesh" : "Ogre terrain" );
                if ( m_terrains[ t ].m_box.isFinite() && !m_terrains[ t ].m_box.isNull() )
                    terrain->SetAttribute( "Size", VectorText( m_terrains[ t ].m_box.getSize() ) );
            }
        CORE::CDataNode* attached = root.AddChild( "Attached" );
        for ( size_t i=0; i<node->numAttachedObjects(); ++i )
            attached->SetAttribute( node->getAttachedObject( i )->getName(), GetObjectKind( *node->getAttachedObject( i ) ) );
        return;
    }

    if ( (size_t) objectIndex >= node->numAttachedObjects() )
        return;
    Ogre::MovableObject* object = node->getAttachedObject( (size_t) objectIndex );
    CORE::CDataNode* properties = root.AddChild( "Object" );
    properties->SetAttribute( "Name", CORE::CString( object->getName() ) );
    properties->SetAttribute( "Kind", GetObjectKind( *object ) );
    properties->SetAttribute( "Visible", object->getVisible() ? "true" : "false" );
    const Ogre::AxisAlignedBox& box = object->getWorldBoundingBox( true );
    if ( box.isFinite() && !box.isNull() )
        properties->SetAttribute( "Size", VectorText( box.getSize() ) );
    if ( "Entity" == object->getMovableType() )
    {
        Ogre::Entity* entity = static_cast< Ogre::Entity* >( object );
        properties->SetAttribute( "Mesh", CORE::CString( entity->getMesh()->getName() ) );
        properties->SetAttribute( "Submeshes", CORE::UInt32ToString( (UInt32) entity->getNumSubEntities() ) );
    }
    else
    if ( "Light" == object->getMovableType() )
    {
        Ogre::Light* light = static_cast< Ogre::Light* >( object );
        const char* const types[] = { "point", "directional", "spot" };
        properties->SetAttribute( "LightType", types[ (UInt32) light->getType() < 3 ? (UInt32) light->getType() : 0 ] );
        const Ogre::ColourValue& diffuse = light->getDiffuseColour();
        properties->SetAttribute( "Diffuse", Number( diffuse.r ) + ", " + Number( diffuse.g ) + ", " + Number( diffuse.b ) );
        properties->SetAttribute( "Range", Number( light->getAttenuationRange() ) );
    }
    else
    if ( "ParticleSystem" == object->getMovableType() )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( object );
        properties->SetAttribute( "Particles", CORE::UInt32ToString( (UInt32) system->getNumParticles() ) );
        properties->SetAttribute( "Quota", CORE::UInt32ToString( (UInt32) system->getParticleQuota() ) );
        properties->SetAttribute( "Emitters", CORE::UInt32ToString( (UInt32) system->getNumEmitters() ) );
        properties->SetAttribute( "Affectors", CORE::UInt32ToString( (UInt32) system->getNumAffectors() ) );
        properties->SetAttribute( "Material", CORE::CString( system->getMaterialName() ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

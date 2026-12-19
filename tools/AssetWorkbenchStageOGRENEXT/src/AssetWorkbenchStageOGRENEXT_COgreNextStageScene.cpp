/*
 *  AssetWorkbenchStageOGRENEXT: the scene of the cook target "ogrenext"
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreItem.h>
#include <OgreSubItem.h>
#include <OgreLight.h>
#include <OgreMesh2.h>
#include <OgreMeshManager2.h>
#include <OgreResourceGroupManager.h>
#include <OgreArchive.h>
#include <OgreSceneFormatImporter.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#define ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#include "AssetWorkbenchLib_CIStageLineSet.h"
#define ASSETWORKBENCHLIB_CISTAGELINESET_H
#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#include "pluginglueOGRECOMMON_COgreVfsArchive.h"
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextMeshInspector.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive TVfsArchive;

/** The scene that is open in this process, NULL when none is */
COgreNextStageScene* g_openScene = GUCEF_NULL;

const char* const SelectionLines = "Selection";

/** The archive type of OgreNextPlugin_GucefVFS that reads a folder of the VFS */
const char* const OgreNextArchiveType = "GucefVFS";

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

/** The box of a bounding volume of OgreNext; false for one that is empty or not finite */
bool
ToBox( const Ogre::Aabb& box, GEOMETRY::CTAxisAlignedBox3D< Float32 >& result )
{
    if ( box.mHalfSize.x < 0.0f || !( box.mCenter.x - box.mCenter.x == 0.0f ) || !( box.mHalfSize.x - box.mHalfSize.x == 0.0f ) )
        return false;
    result = GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( box.getMinimum().x, box.getMinimum().y, box.getMinimum().z ),
                                                      MATH::CTPoint3D< Float32 >( box.getMaximum().x, box.getMaximum().y, box.getMaximum().z ) );
    return !result.IsEmpty();
}

/** Whether the object adds to the box of the scene: lights and cameras have no geometry */
bool
HasGeometry( const Ogre::MovableObject& object )
{
    return "Item" == object.getMovableType();
}

CStageSceneObjectInfo::EKind
GetObjectInfoKind( const Ogre::MovableObject& object )
{
    const Ogre::String& type = object.getMovableType();
    if ( "Item" == type )
        return CStageSceneObjectInfo::KIND_ITEM;
    if ( "Light" == type )
        return CStageSceneObjectInfo::KIND_LIGHT;
    if ( "Camera" == type )
        return CStageSceneObjectInfo::KIND_CAMERA;
    return CStageSceneObjectInfo::KIND_OTHER;
}

CORE::CString
GetObjectKind( const Ogre::MovableObject& object )
{
    const Ogre::String& type = object.getMovableType();
    if ( "Item" == type )
        return "item";
    if ( "Light" == type )
        return "light";
    if ( "Camera" == type )
        return "camera";
    return "object";
}

/** The box of everything with geometry in the node and below it, in the world */
GEOMETRY::CTAxisAlignedBox3D< Float32 >
GetSubtreeBox( Ogre::SceneNode* node )
{
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        GEOMETRY::CTAxisAlignedBox3D< Float32 > objectBox;
        if ( HasGeometry( *object ) && ToBox( object->getWorldAabbUpdated(), objectBox ) )
            box = box.Merged( objectBox );
    }
    for ( size_t c=0; c<node->numChildren(); ++c )
        box = box.Merged( GetSubtreeBox( static_cast< Ogre::SceneNode* >( node->getChild( c ) ) ) );
    return box;
}

void
CollectObjectBoxes( Ogre::SceneNode* node, GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, CORE::CString::StringVector& names )
{
    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        GEOMETRY::CTAxisAlignedBox3D< Float32 > objectBox;
        if ( !HasGeometry( *object ) || !ToBox( object->getWorldAabbUpdated(), objectBox ) )
            continue;
        boxes.push_back( objectBox );
        names.push_back( CORE::CString( object->getName().c_str() ) + "/" + CORE::CString( node->getName().c_str() ) );
    }
    for ( size_t c=0; c<node->numChildren(); ++c )
        CollectObjectBoxes( static_cast< Ogre::SceneNode* >( node->getChild( c ) ), boxes, names );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextStageScene::ImporterGroupName = "SceneFormatImporter";

/*-------------------------------------------------------------------------*/

COgreNextStageScene::COgreNextStageScene( COgreNextWorkbenchStage& stage )
    : CIStageScene()
    , m_stage( stage )
    , m_root( GUCEF_NULL )
    , m_staticRoot( GUCEF_NULL )
    , m_sceneName()
    , m_nodes()
    , m_tree()
    , m_meshNames()
    , m_noProblems()
    , m_visible( true )
    , m_highlighted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageScene::~COgreNextStageScene()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

COgreNextStageScene*
COgreNextStageScene::From( CIStageScene* scene )
{GUCEF_TRACE;

    return dynamic_cast< COgreNextStageScene* >( scene );
}

/*-------------------------------------------------------------------------*/

const COgreNextWorkbenchStage*
COgreNextStageScene::GetOpenSceneStage( void )
{GUCEF_TRACE;

    return GUCEF_NULL == g_openScene ? GUCEF_NULL : &g_openScene->m_stage;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::OnStageShutdown( void )
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageScene::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
        return;
    m_root->setOrientation( Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ) );
    m_root->setPosition( Ogre::Vector3( transform.position.x, transform.position.y, transform.position.z ) );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    if ( GUCEF_NULL == m_root )
        return;
    m_root->setVisible( visible );
    if ( GUCEF_NULL != m_staticRoot )
        m_staticRoot->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    return GetNodeBounds( 0, bounds ) && !bounds.IsEmpty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::AddSceneLocations( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem )
{GUCEF_TRACE;

    // the folder of the file is the folder of the scene: the place of the file in the VFS is the root of its archive and its folder in it
    Ogre::FileInfoListPtr infos = Ogre::ResourceGroupManager::getSingleton().findResourceFileInfo( group.STL_String(), fileName.STL_String() );
    if ( !infos || infos->empty() || GUCEF_NULL == infos->front().archive || infos->front().archive->getType() != OgreNextArchiveType )
    {
        problem = "the scene file " + fileName + " is not in a folder of the VFS of the resource group " + group;
        return false;
    }
    const TVfsArchive* archive = static_cast< const TVfsArchive* >( infos->front().archive );
    const CORE::CString root = ASSETCONVERTER::CVfsPaths::Normalize( archive->GetRootPath().c_str() );
    const CORE::CString inArchive = ASSETCONVERTER::CVfsPaths::FolderOf( ASSETCONVERTER::CVfsPaths::Normalize( infos->front().filename.c_str() ) );
    const CORE::CString folder = inArchive.IsNULLOrEmpty() ? root : ASSETCONVERTER::CVfsPaths::Join( root, inArchive );

    // what the importer of OgreNext adds for the folder of a scene
    const char* const subFolders[] = { "", "v2", "v1", "textures" };
    CIStageResourceLocations& locations = m_stage.GetResourceLocations();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( UInt32 i=0; i<4; ++i )
    {
        const CORE::CString place = 0 == i ? folder : ASSETCONVERTER::CVfsPaths::Join( folder, subFolders[ i ] );
        if ( ( 0 == i || vfs.DirExists( place ) ) && !locations.AddLocation( ImporterGroupName, place, false ) )
        {
            problem = "the folder " + place + " cannot be a place of the resource group " + ImporterGroupName;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::Load( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() || GUCEF_NULL == m_stage.GetSceneManager() || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
    {
        problem = "the stage is not initialized";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
        return false;
    }
    if ( GUCEF_NULL != g_openScene )
    {
        problem = "a SceneFormat scene is open in " + g_openScene->m_stage.GetName() + "; close it there first";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
        return false;
    }

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( fileName.STL_String(), group.STL_String() );
        const Ogre::String json = stream->getAsString();
        if ( json.empty() )
        {
            problem = "the scene file is empty";
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
            return false;
        }
        if ( !AddSceneLocations( group, fileName, problem ) )
        {
            m_stage.GetResourceLocations().RemoveGroup( ImporterGroupName );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
            return false;
        }
        g_openScene = this;
        if ( !m_stage.GetResourceLocations().InitialiseGroup( ImporterGroupName ) )
        {
            problem = "the resource group " + ImporterGroupName + " cannot be initialised";
            Unload();
            return false;
        }

        m_root = m_stage.GetContentNode()->createChildSceneNode();
        m_root->setVisible( m_visible );
        m_staticRoot = sceneManager->getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
        m_staticRoot->setVisible( m_visible );

        // the scene settings (ambient light, sky, shadows) are the stage's, and the global illumination, decals and probes need what the stage has not
        const Ogre::uint32 flags = (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights );
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), sceneManager, Ogre::BLANKSTRING );
        importer.setRootNodes( m_root, m_staticRoot );
        importer.setParentlessRootNodes( m_root, m_staticRoot );
        importer.importScene( fileName.STL_String(), json.c_str(), flags );
        sceneManager->notifyStaticDirty( m_staticRoot );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( e.getDescription().c_str() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << e.getDescription() );
        Unload();
        return false;
    }

    m_sceneName = fileName;
    BuildTree();
    m_stage.MarkDirty();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageScene: Loaded " << fileName << ": " << ( m_tree.GetNodeCount() - 1 ) << " nodes, " << m_tree.GetObjectCount() << " objects" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::DestroyTree( Ogre::SceneNode* node )
{GUCEF_TRACE;

    for ( size_t c=0; c<node->numChildren(); ++c )
        DestroyTree( static_cast< Ogre::SceneNode* >( node->getChild( c ) ) );
    while ( node->numAttachedObjects() > 0 )
    {
        Ogre::MovableObject* object = node->getAttachedObject( (size_t) 0 );
        node->detachObject( object );
        m_stage.GetSceneManager()->destroyMovableObject( object );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::Unload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_root && GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != m_stage.GetSceneManager() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( m_highlighted )
                ShowBox( GEOMETRY::CTAxisAlignedBox3D< Float32 >() );
            DestroyTree( m_root );
            m_stage.GetContentNode()->removeAndDestroyChild( m_root );
            if ( GUCEF_NULL != m_staticRoot )
            {
                DestroyTree( m_staticRoot );
                m_stage.GetSceneManager()->getRootSceneNode( Ogre::SCENE_STATIC )->removeAndDestroyChild( m_staticRoot );
            }
            for ( size_t i=0; i<m_meshNames.size(); ++i )
            {
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( m_meshNames[ i ].STL_String(), ImporterGroupName.STL_String() );
                if ( mesh )
                    Ogre::MeshManager::getSingleton().remove( mesh );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageScene: The scene cannot be taken out of the stage: " << e.getDescription() );
        }
        m_stage.MarkDirty();
    }
    if ( this == g_openScene )
    {
        m_stage.GetResourceLocations().RemoveGroup( ImporterGroupName );
        g_openScene = GUCEF_NULL;
    }
    m_root = GUCEF_NULL;
    m_staticRoot = GUCEF_NULL;
    m_sceneName.Clear();
    m_meshNames.clear();
    m_nodes.clear();
    m_tree.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::GetTree( CStageSceneTree& tree ) const
{GUCEF_TRACE;

    tree = m_tree;
    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageScene::GetNode( UInt32 nodeId ) const
{GUCEF_TRACE;

    return nodeId < m_nodes.size() ? m_nodes[ nodeId ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::AddNodeToList( Ogre::SceneNode* node, UInt32 parentId )
{GUCEF_TRACE;

    const UInt32 id = (UInt32) m_nodes.size();
    m_nodes.push_back( node );

    CStageSceneNodeInfo info;
    info.SetId( id );
    info.SetParentId( parentId );
    info.SetName( node == m_root ? m_sceneName : CORE::CString( node->getName().c_str() ) );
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
        if ( "Item" == object->getMovableType() )
        {
            Ogre::Item* item = static_cast< Ogre::Item* >( object );
            const CORE::CString meshName( item->getMesh()->getName().c_str() );
            objectInfo.SetMeshName( meshName );
            bool known = false;
            for ( size_t m=0; m<m_meshNames.size() && !known; ++m )
                known = m_meshNames[ m ] == meshName;
            if ( !known )
                m_meshNames.push_back( meshName );
            CORE::CString::StringVector materials;
            for ( size_t s=0; s<item->getNumSubItems(); ++s )
                materials.push_back( CORE::CString( item->getSubItem( s )->getDatablockOrMaterialName().c_str() ) );
            objectInfo.SetMaterialNames( materials );
        }
        info.AddObject( objectInfo );
    }
    m_tree.AddNode( info );

    for ( size_t c=0; c<node->numChildren(); ++c )
        AddNodeToList( static_cast< Ogre::SceneNode* >( node->getChild( c ) ), id );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::BuildTree( void )
{GUCEF_TRACE;

    m_nodes.clear();
    m_tree.Clear();
    m_meshNames.clear();
    m_root->_getFullTransformUpdated();
    AddNodeToList( m_root, CStageSceneNodeInfo::NoNodeId );
    // the static part of the scene lists below the same node
    for ( size_t c=0; c<m_staticRoot->numChildren(); ++c )
        AddNodeToList( static_cast< Ogre::SceneNode* >( m_staticRoot->getChild( c ) ), 0 );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::GetNodeBounds( UInt32 nodeId, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node )
        return false;
    bounds = GetSubtreeBox( node );
    // the node of the scene has the static part of the scene below it as well
    if ( 0 == nodeId && GUCEF_NULL != m_staticRoot )
        bounds = bounds.Merged( GetSubtreeBox( m_staticRoot ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::GetFramingBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL == m_root )
        return false;
    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > > boxes;
    CORE::CString::StringVector names;
    CollectObjectBoxes( m_root, boxes, names );
    CollectObjectBoxes( m_staticRoot, boxes, names );
    UInt32 left = 0;
    if ( !CSceneView::GetFramingBox( boxes, names, 20.0f, bounds, left ) )
        return false;
    return !bounds.IsEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::ShowBox( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{GUCEF_TRACE;

    m_highlighted = !box.IsEmpty();
    CIStageLineSet* set = m_stage.GetLineSet( SelectionLines );
    if ( GUCEF_NULL == set )
        return;
    TStageLineVertexVector lines;
    if ( !box.IsEmpty() )
        CStageLineBuilder::AddBoxLines( lines, box, 1.0f, 0.55f, 0.1f );
    if ( lines.empty() )
        set->Clear();
    else
        set->SetLines( lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::SetHighlightedNode( UInt32 nodeId )
{GUCEF_TRACE;

    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    if ( GetNodeBounds( nodeId, box ) )
        ShowBox( box );
    else
        ShowBox( GEOMETRY::CTAxisAlignedBox3D< Float32 >() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::SetHighlightedObject( UInt32 nodeId, UInt32 objectIndex )
{GUCEF_TRACE;

    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node || objectIndex >= node->numAttachedObjects() )
        return false;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    if ( !ToBox( node->getAttachedObject( objectIndex )->getWorldAabbUpdated(), box ) )
        box = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    ShowBox( box );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::GetStatistics( SMeshStatistics& statistics ) const
{GUCEF_TRACE;

    statistics = SMeshStatistics();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        Ogre::SceneNode* node = m_nodes[ n ];
        for ( size_t o=0; o<node->numAttachedObjects(); ++o )
        {
            Ogre::MovableObject* object = node->getAttachedObject( o );
            if ( "Item" != object->getMovableType() )
                continue;
            SMeshStatistics mesh;
            COgreNextMeshInspector::GetStatistics( static_cast< Ogre::Item* >( object )->getMesh(), mesh );
            statistics.subMeshCount += mesh.subMeshCount;
            statistics.vertexCount += mesh.vertexCount;
            statistics.triangleCount += mesh.triangleCount;
        }
    }
}

/*-------------------------------------------------------------------------*/

CIStageModel*
COgreNextStageScene::GetModel( UInt32 nodeId )
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::GetSingleSkinnedMesh( CORE::CString& meshName ) const
{GUCEF_TRACE;

    meshName.Clear();
    UInt32 items = 0;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        Ogre::SceneNode* node = m_nodes[ n ];
        for ( size_t o=0; o<node->numAttachedObjects(); ++o )
        {
            Ogre::MovableObject* object = node->getAttachedObject( o );
            if ( "Item" != object->getMovableType() )
                continue;
            ++items;
            Ogre::Item* item = static_cast< Ogre::Item* >( object );
            if ( item->getMesh()->hasSkeleton() )
                meshName = CORE::CString( item->getMesh()->getName().c_str() );
        }
    }
    return 1 == items && !meshName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageScene::GetTerrainCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::IsTerrainOnMeshPath( UInt32 index ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextStageScene::GetTerrainProblems( void ) const
{GUCEF_TRACE;

    return m_noProblems;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageScene::GetReferencedSceneCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextStageScene::GetReferenceProblems( void ) const
{GUCEF_TRACE;

    return m_noProblems;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::WriteInspectorData( UInt32 nodeId, Int32 objectIndex, CORE::CDataNode& root ) const
{GUCEF_TRACE;

    Ogre::SceneNode* node = GetNode( nodeId );
    if ( GUCEF_NULL == node )
        return;

    if ( objectIndex < 0 )
    {
        CORE::CDataNode* properties = root.AddChild( "Node" );
        properties->SetAttribute( "Name", 0 == nodeId ? CORE::CString( "(scene)" ) : CORE::CString( node->getName().c_str() ) );
        properties->SetAttribute( "Position", VectorText( node->getPosition() ) );
        const Ogre::Quaternion q = node->getOrientation();
        properties->SetAttribute( "Orientation", Number( q.w ) + ", " + Number( q.x ) + ", " + Number( q.y ) + ", " + Number( q.z ) );
        properties->SetAttribute( "Scale", VectorText( node->getScale() ) );
        properties->SetAttribute( "WorldPosition", VectorText( node->_getDerivedPosition() ) );
        properties->SetAttribute( "Static", node->isStatic() ? "true" : "false" );
        properties->SetAttribute( "Children", CORE::UInt32ToString( (UInt32) node->numChildren() ) );
        CORE::CDataNode* attached = root.AddChild( "Attached" );
        for ( size_t i=0; i<node->numAttachedObjects(); ++i )
            attached->SetAttribute( node->getAttachedObject( i )->getName().c_str(), GetObjectKind( *node->getAttachedObject( i ) ) );
        return;
    }

    if ( (size_t) objectIndex >= node->numAttachedObjects() )
        return;
    Ogre::MovableObject* object = node->getAttachedObject( (size_t) objectIndex );
    CORE::CDataNode* properties = root.AddChild( "Object" );
    properties->SetAttribute( "Name", CORE::CString( object->getName().c_str() ) );
    properties->SetAttribute( "Kind", GetObjectKind( *object ) );
    properties->SetAttribute( "Visible", object->getVisible() ? "true" : "false" );
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    if ( HasGeometry( *object ) && ToBox( object->getWorldAabbUpdated(), box ) )
        properties->SetAttribute( "Size", Number( box.max.x - box.min.x ) + ", " + Number( box.max.y - box.min.y ) + ", " + Number( box.max.z - box.min.z ) );
    if ( "Item" == object->getMovableType() )
    {
        Ogre::Item* item = static_cast< Ogre::Item* >( object );
        properties->SetAttribute( "Mesh", CORE::CString( item->getMesh()->getName().c_str() ) );
        properties->SetAttribute( "Submeshes", CORE::UInt32ToString( (UInt32) item->getNumSubItems() ) );
        for ( size_t s=0; s<item->getNumSubItems(); ++s )
            properties->SetAttribute( "Datablock" + CORE::UInt32ToString( (UInt32) s ), CORE::CString( item->getSubItem( s )->getDatablockOrMaterialName().c_str() ) );
    }
    else
    if ( "Light" == object->getMovableType() )
    {
        Ogre::Light* light = static_cast< Ogre::Light* >( object );
        const char* const types[] = { "directional", "point", "spot", "vpl", "area", "area" };
        const UInt32 type = (UInt32) light->getType();
        properties->SetAttribute( "LightType", types[ type < 6 ? type : 0 ] );
        const Ogre::ColourValue& diffuse = light->getDiffuseColour();
        properties->SetAttribute( "Diffuse", Number( diffuse.r ) + ", " + Number( diffuse.g ) + ", " + Number( diffuse.b ) );
        properties->SetAttribute( "Range", Number( light->getAttenuationRange() ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

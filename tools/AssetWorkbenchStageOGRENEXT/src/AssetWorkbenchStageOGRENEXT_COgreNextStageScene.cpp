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
#include <OgreDecal.h>
#include <OgreForwardPlusBase.h>
#include <OgreRenderSystem.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>
#include <OgreParticleSystem.h>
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
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_CIOgreNextTerrain.h"
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextMeshInspector.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H ? */

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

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

/** The scenes that are open in this process, each at the index that its importer group has; NULL for a group that is free */
GUCEF::vector< COgreNextStageScene* > g_openScenes;

const char* const SelectionLines = "Selection";

/** The archive type of OgreNextPlugin_GucefVFS that reads a folder of the VFS */
const char* const OgreNextArchiveType = "GucefVFS";

/** Destroys the decals of a node and of the nodes below it. The number of them */
UInt32
DestroyDecals( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=node.numAttachedObjects(); i>0; --i )
    {
        Ogre::Decal* decal = dynamic_cast< Ogre::Decal* >( node.getAttachedObject( i-1 ) );
        if ( GUCEF_NULL == decal )
            continue;
        node.detachObject( decal );
        sceneManager.destroyDecal( decal );
        ++count;
    }
    for ( size_t c=0; c<node.numChildren(); ++c )
        count += DestroyDecals( sceneManager, *static_cast< Ogre::SceneNode* >( node.getChild( c ) ) );
    return count;
}

/** The three array textures that the decals of a scene manager are drawn from; the importer sets them for every file, prefabs included */
class CDecalTextures
{
    public:

    explicit CDecalTextures( const Ogre::SceneManager& sceneManager )
    {GUCEF_TRACE;

        m_textures[ 0 ] = sceneManager.getDecalsDiffuse();
        m_textures[ 1 ] = sceneManager.getDecalsNormals();
        m_textures[ 2 ] = sceneManager.getDecalsEmissive();
    }

    bool IsEmpty( void ) const
    {GUCEF_TRACE;

        return GUCEF_NULL == m_textures[ 0 ] && GUCEF_NULL == m_textures[ 1 ] && GUCEF_NULL == m_textures[ 2 ];
    }

    bool operator==( const CDecalTextures& other ) const
    {GUCEF_TRACE;

        return m_textures[ 0 ] == other.m_textures[ 0 ] && m_textures[ 1 ] == other.m_textures[ 1 ] && m_textures[ 2 ] == other.m_textures[ 2 ];
    }

    void ApplyTo( Ogre::SceneManager& sceneManager ) const
    {GUCEF_TRACE;

        sceneManager.setDecalsDiffuse( m_textures[ 0 ] );
        sceneManager.setDecalsNormals( m_textures[ 1 ] );
        sceneManager.setDecalsEmissive( m_textures[ 2 ] );
    }

    /** Takes the textures out of the scene manager and destroys them, except those that are in 'kept' too */
    void Destroy( Ogre::SceneManager& sceneManager, const CDecalTextures* kept = GUCEF_NULL )
    {GUCEF_TRACE;

        sceneManager.setDecalsDiffuse( GUCEF_NULL );
        sceneManager.setDecalsNormals( GUCEF_NULL );
        sceneManager.setDecalsEmissive( GUCEF_NULL );
        for ( UInt32 t=0; t<3; ++t )
        {
            bool isDone = GUCEF_NULL == m_textures[ t ];
            for ( UInt32 before=0; before<t; ++before )
                isDone = isDone || m_textures[ before ] == m_textures[ t ];
            for ( UInt32 k=0; k<3 && GUCEF_NULL != kept; ++k )
                isDone = isDone || kept->m_textures[ k ] == m_textures[ t ];
            if ( !isDone )
                sceneManager.getDestinationRenderSystem()->getTextureGpuManager()->destroyTexture( m_textures[ t ] );
        }
    }

    private:

    Ogre::TextureGpu* m_textures[ 3 ];
};

/** Imports the nodes, items, lights and decals of a scene file with the SceneFormat component of OgreNext */
class CSceneFormatFileImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    explicit CSceneFormatFileImporter( const CORE::CString& importerGroup )
        : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
        , m_importerGroup( importerGroup )
    {GUCEF_TRACE;

    }

    virtual ~CSceneFormatFileImporter() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual bool ImportScene( const CORE::CString& sceneName, const CORE::CString& group, Ogre::SceneManager& sceneManager,
                              Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( sceneName.STL_String(), group.STL_String() );
        const Ogre::String json = stream->getAsString();
        if ( json.empty() )
        {
            problem = "the scene file is empty";
            return false;
        }
        // the scene settings (ambient light, sky, shadows) are the stage's, and the global illumination and probes need what the stage has not
        const Ogre::uint32 flags = (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights | Ogre::SceneFlags::Decals );
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), &sceneManager, Ogre::BLANKSTRING );
        importer.setResourceGroup( m_importerGroup.STL_String() );
        importer.setRootNodes( &dynamicRoot, &staticRoot );
        importer.setParentlessRootNodes( &dynamicRoot, &staticRoot );
        // the importer sets the ambient light and the textures of the decals whatever the flags are
        const Ogre::ColourValue upper = sceneManager.getAmbientLightUpperHemisphere();
        const Ogre::ColourValue lower = sceneManager.getAmbientLightLowerHemisphere();
        const Ogre::Vector3 direction = sceneManager.getAmbientLightHemisphereDir();
        const CDecalTextures textures( sceneManager );
        importer.importScene( sceneName.STL_String(), json.c_str(), flags );
        sceneManager.setAmbientLight( upper, lower, direction, upper.a, sceneManager.getEnvFeatures() );

        // a scene manager draws all decals from one set of textures: the first file that has them keeps them
        CDecalTextures imported( sceneManager );
        if ( !textures.IsEmpty() && !( imported == textures ) )
        {
            const UInt32 count = imported.IsEmpty() ? 0 : DestroyDecals( sceneManager, dynamicRoot ) + DestroyDecals( sceneManager, staticRoot );
            imported.Destroy( sceneManager, &textures );
            textures.ApplyTo( sceneManager );
            if ( count > 0 )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageScene: " << count << " decals of " << sceneName << " are not shown: the scene has decals with other textures" );
        }
        if ( !CDecalTextures( sceneManager ).IsEmpty() && ( GUCEF_NULL == sceneManager.getForwardPlus() || !sceneManager.getForwardPlus()->getDecalsEnabled() ) )
        {
            // 16 x 8 cells of the view in 24 slices up to 500 units, 96 lights, 16 decals and 4 cubemap probes per cell
            sceneManager.setForwardClustered( true, 16, 8, 24, 96, 16, 4, 1.0f, 500.0f );
        }
        return true;
    }

    private:

    CORE::CString m_importerGroup;      /**< the resource group that the importer reads the meshes and textures from */
};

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
    if ( "ParticleSystem" == type )
        return CStageSceneObjectInfo::KIND_PARTICLESYSTEM;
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
    if ( "ParticleSystem" == type )
        return "particles";
    if ( "Decal" == type )
        return "decal";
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

/** The box of a terrain, whose movable objects are not below the nodes of the scene */
GEOMETRY::CTAxisAlignedBox3D< Float32 >
GetTerrainBox( const PLUGINGLUE::OGRENEXT::CIOgreNextTerrain& terrain )
{GUCEF_TRACE;

    Ogre::Vector3 lowest, highest;
    terrain.GetBounds( lowest, highest );
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    ToBox( Ogre::Aabb::newFromExtents( lowest, highest ), box );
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

/*-------------------------------------------------------------------------*/

/** Turns off what an environment variable switches off, and the look: the stage has the light, the background and the workspace */
void
SwitchSceneContent( PLUGINGLUE::OGRENEXT::COgreNextSceneBinder& binder )
{GUCEF_TRACE;

    typedef PLUGINGLUE::OGRENEXT::COgreNextSceneBinder TBinder;
    static const char* const switches[ TBinder::FEATURE_LOOK ] =
    {
        "GUCEF_ASSETWORKBENCH_OGRENEXT_COLLECTIONS",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_WIND",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_INSTANCES",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_BAKEDLIGHT",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_LIGHTPROFILES",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_SEQUENCES",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_TERRAINS",
        "GUCEF_ASSETWORKBENCH_OGRENEXT_VIRTUALTEXTURES"
    };
    for ( UInt32 f=0; f<TBinder::FEATURE_LOOK; ++f )
        binder.Enable( (TBinder::EFeature) f, !COgreNextStageBackend::IsSwitchedOff( switches[ f ] ) );
    binder.Enable( TBinder::FEATURE_LOOK, false );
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
    , m_staticPlace( GUCEF_NULL )
    , m_staticRoot( GUCEF_NULL )
    , m_sceneName()
    , m_nodes()
    , m_tree()
    , m_meshNames()
    , m_importerGroup()
    , m_binder()
    , m_renderBridge()
    , m_sceneWorld()
    , m_hasGupScene( false )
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

UInt32
COgreNextStageScene::GetOpenSceneCount( void )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t s=0; s<g_openScenes.size(); ++s )
        if ( GUCEF_NULL != g_openScenes[ s ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageScene::GetImporterGroup( void ) const
{GUCEF_TRACE;

    return m_importerGroup;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::OpenImporterGroup( void )
{GUCEF_TRACE;

    size_t place = 0;
    while ( place < g_openScenes.size() && GUCEF_NULL != g_openScenes[ place ] )
        ++place;
    if ( place == g_openScenes.size() )
        g_openScenes.push_back( GUCEF_NULL );
    g_openScenes[ place ] = this;
    m_importerGroup = 0 == place ? ImporterGroupName : ImporterGroupName + "/" + CORE::UInt32ToString( (UInt32) place + 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::CloseImporterGroup( void )
{GUCEF_TRACE;

    if ( m_importerGroup.IsNULLOrEmpty() )
        return;
    m_stage.GetResourceLocations().RemoveGroup( m_importerGroup );
    for ( size_t s=0; s<g_openScenes.size(); ++s )
        if ( this == g_openScenes[ s ] )
            g_openScenes[ s ] = GUCEF_NULL;
    m_importerGroup.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageScene::OwnsDecalTextures( void ) const
{GUCEF_TRACE;

    // the scenes of a stage share the textures of the first one that has decals
    for ( size_t s=0; s<g_openScenes.size(); ++s )
        if ( GUCEF_NULL != g_openScenes[ s ] && this != g_openScenes[ s ] && &m_stage == &g_openScenes[ s ]->m_stage )
            return false;
    return true;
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

PLUGINGLUE::OGRENEXT::COgreNextSceneExtras&
COgreNextStageScene::GetExtras( void )
{GUCEF_TRACE;

    return m_binder.GetExtras();
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::COgreNextSceneBinder&
COgreNextStageScene::GetBinder( void )
{GUCEF_TRACE;

    return m_binder;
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
    // the items of the instances are not below the roots
    const PLUGINGLUE::OGRENEXT::COgreNextInstanceBuilder* instances = m_binder.GetInstances();
    if ( GUCEF_NULL != instances )
        instances->SetVisible( visible );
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
        if ( ( 0 == i || vfs.DirExists( place ) ) && !locations.AddLocation( m_importerGroup, place, false ) )
        {
            problem = "the folder " + place + " cannot be a place of the resource group " + m_importerGroup;
            return false;
        }
    }

    // a cooked scene names its meshes from the folder above its pack, which is the root of one of the locations of the group
    const Ogre::ResourceGroupManager::LocationList& groupLocations = Ogre::ResourceGroupManager::getSingleton().getResourceLocationList( group.STL_String() );
    for ( Ogre::ResourceGroupManager::LocationList::const_iterator l = groupLocations.begin(); l != groupLocations.end(); ++l )
    {
        if ( OgreNextArchiveType != (*l)->archive->getType() )
            continue;
        const CORE::CString place = ASSETCONVERTER::CVfsPaths::Normalize( static_cast< const TVfsArchive* >( (*l)->archive )->GetRootPath().c_str() );
        if ( place != folder && !locations.AddLocation( m_importerGroup, place, false ) )
        {
            problem = "the folder " + place + " cannot be a place of the resource group " + m_importerGroup;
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

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    try
    {
        OpenImporterGroup();
        if ( !AddSceneLocations( group, fileName, problem ) )
        {
            CloseImporterGroup();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
            return false;
        }
        // the document of the cooker, whose problems GetReferenceProblems() tells: the scene without it is still a scene
        SwitchSceneContent( m_binder );
        m_binder.Load( fileName, group, m_importerGroup );
        CORE::CString::StringVector prefabs;
        m_binder.GetExtras().GetPrefabScenes( prefabs );
        for ( size_t p=0; p<prefabs.size(); ++p )
            m_stage.GetResourceLocations().LoadMaterialScriptsNear( group, prefabs[ p ] );
        if ( !m_stage.GetResourceLocations().InitialiseGroup( m_importerGroup ) )
        {
            problem = "the resource group " + m_importerGroup + " cannot be initialised";
            Unload();
            return false;
        }

        // the templates of the particle systems, with the materials that they name
        COgreStageParticlePreview::ParseScriptsNear( group, fileName );
        for ( size_t p=0; p<prefabs.size(); ++p )
            COgreStageParticlePreview::ParseScriptsNear( group, prefabs[ p ] );

        m_root = m_stage.GetContentNode()->createChildSceneNode();
        m_root->setVisible( m_visible );
        m_staticPlace = sceneManager->getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
        m_staticRoot = m_staticPlace->createChildSceneNode( Ogre::SCENE_STATIC );
        m_staticRoot->setVisible( m_visible );

        m_binder.GetExtras().ImportMeshes();
        if ( SCENE::CSceneSerializer::IsGupSceneFileName( fileName ) )
        {
            class CHybridOgreNextSceneImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
            {
                public:
                CHybridOgreNextSceneImporter( SCENE::OGRENEXT::COgreNextGupSceneLoader& gup, CSceneFormatFileImporter& legacy )
                    : m_gup( gup ), m_legacy( legacy ) {}
                virtual bool ImportScene( const CORE::CString& sName, const CORE::CString& sGroup, Ogre::SceneManager& sm, Ogre::SceneNode& dynRoot, Ogre::SceneNode& statRoot, CORE::CString& prob ) GUCEF_VIRTUAL_OVERRIDE
                {
                    if ( SCENE::CSceneSerializer::IsGupSceneFileName( sName ) )
                        return m_gup.ImportScene( sName, sGroup, sm, dynRoot, statRoot, prob );
                    return m_legacy.ImportScene( sName, sGroup, sm, dynRoot, statRoot, prob );
                }
                private:
                SCENE::OGRENEXT::COgreNextGupSceneLoader& m_gup;
                CSceneFormatFileImporter& m_legacy;
            };

            SCENE::OGRENEXT::COgreNextGupSceneLoader gupImporter( m_importerGroup, &m_sceneWorld, &m_renderBridge );
            CSceneFormatFileImporter legacyImporter( m_importerGroup );
            CHybridOgreNextSceneImporter hybridImporter( gupImporter, legacyImporter );
            if ( !gupImporter.ImportScene( fileName, group, *sceneManager, *m_root, *m_staticRoot, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The .gupscene " << fileName << " cannot be loaded: " << problem );
                Unload();
                return false;
            }
            const CORE::CString::StringVector& loaded = gupImporter.GetLoadedMeshNames();
            m_meshNames.insert( m_meshNames.end(), loaded.begin(), loaded.end() );
            m_sceneWorld.AddRenderBridge( &m_renderBridge );
            m_hasGupScene = true;
            m_binder.Apply( *sceneManager, *m_root, m_staticRoot, &hybridImporter );
        }
        else
        {
            CSceneFormatFileImporter importer( m_importerGroup );
            if ( !importer.ImportScene( fileName, group, *sceneManager, *m_root, *m_staticRoot, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageScene: The scene " << fileName << " cannot be loaded: " << problem );
                Unload();
                return false;
            }
            m_binder.Apply( *sceneManager, *m_root, m_staticRoot, &importer );
        }
        if ( !m_visible )
            SetVisible( false );
        PlaceStaticPart();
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

    m_sceneWorld.RemoveRenderBridge( &m_renderBridge );
    m_renderBridge.Clear();
    m_renderBridge.SetSceneManager( GUCEF_NULL );
    m_sceneWorld.ClearAllEntities();
    m_hasGupScene = false;

    if ( GUCEF_NULL != m_root && GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != m_stage.GetSceneManager() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( m_highlighted )
                ShowBox( GEOMETRY::CTAxisAlignedBox3D< Float32 >() );
            m_binder.Clear();
            DestroyTree( m_root );
            m_stage.GetContentNode()->removeAndDestroyChild( m_root );
            if ( GUCEF_NULL != m_staticPlace )
            {
                DestroyTree( m_staticPlace );
                m_stage.GetSceneManager()->getRootSceneNode( Ogre::SCENE_STATIC )->removeAndDestroyChild( m_staticPlace );
            }
            // another scene can have files of these names
            if ( OwnsDecalTextures() )
                CDecalTextures( *m_stage.GetSceneManager() ).Destroy( *m_stage.GetSceneManager() );
            for ( size_t i=0; i<m_meshNames.size(); ++i )
            {
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( m_meshNames[ i ].STL_String(), m_importerGroup.STL_String() );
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
    m_binder.Clear();
    CloseImporterGroup();
    m_root = GUCEF_NULL;
    m_staticPlace = GUCEF_NULL;
    m_staticRoot = GUCEF_NULL;
    m_sceneName.Clear();
    m_meshNames.clear();
    m_nodes.clear();
    m_tree.Clear();
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageScene::GetStaticRoot( void ) const
{GUCEF_TRACE;

    return m_staticRoot;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::PlaceStaticPart( void )
{GUCEF_TRACE;

    Ogre::SceneNode* content = m_stage.GetContentNode();
    if ( GUCEF_NULL == m_staticPlace || GUCEF_NULL == content || GUCEF_NULL == m_stage.GetSceneManager() )
        return;
    m_staticPlace->setPosition( content->_getDerivedPositionUpdated() );
    m_staticPlace->setOrientation( content->_getDerivedOrientationUpdated() );
    m_staticPlace->setScale( content->_getDerivedScaleUpdated() );
    m_stage.GetSceneManager()->notifyStaticDirty( m_staticPlace );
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
    for ( UInt32 t=0; t<m_binder.GetTerrainCount(); ++t )
    {
        const Ogre::Node* above = m_binder.GetTerrainNode( t );
        while ( GUCEF_NULL != above && node != above )
            above = above->getParent();
        if ( 0 == nodeId || GUCEF_NULL != above )
            bounds = bounds.Merged( GetTerrainBox( *m_binder.GetTerrain( t ) ) );
    }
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
    for ( UInt32 t=0; t<m_binder.GetTerrainCount(); ++t )
    {
        boxes.push_back( GetTerrainBox( *m_binder.GetTerrain( t ) ) );
        names.push_back( m_binder.GetTerrain( t )->GetName() );
    }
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

    return m_binder.GetTerrainCount();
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

    return m_binder.GetTerrainProblems();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageScene::GetReferencedSceneCount( void ) const
{GUCEF_TRACE;

    return m_binder.GetExtras().GetPrefabInstanceCount();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextStageScene::GetReferenceProblems( void ) const
{GUCEF_TRACE;

    return m_binder.GetProblems();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageScene::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
        return;
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    bool moves = m_binder.GetExtras().GetMorphs().IsPlaying();
    for ( UInt32 s=0; s<m_binder.GetSequenceCount(); ++s )
        moves = m_binder.GetSequencePlayer( s )->IsPlaying() || moves;
    m_binder.Update( m_stage.GetCamera(), deltaSeconds );
    if ( moves )
        m_stage.MarkDirty();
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
    else
    if ( "ParticleSystem" == object->getMovableType() )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( object );
        properties->SetAttribute( "Particles", CORE::UInt32ToString( (UInt32) system->getNumParticles() ) );
        properties->SetAttribute( "Quota", CORE::UInt32ToString( (UInt32) system->getParticleQuota() ) );
        properties->SetAttribute( "Emitters", CORE::UInt32ToString( (UInt32) system->getNumEmitters() ) );
        properties->SetAttribute( "Affectors", CORE::UInt32ToString( (UInt32) system->getNumAffectors() ) );
        properties->SetAttribute( "Material", CORE::CString( system->getMaterialName().c_str() ) );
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

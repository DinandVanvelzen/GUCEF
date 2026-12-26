/*
 *  assetcookerOGRENEXT_TestApp: a zoom through the levels of a tree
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
#include "OgreCamera.h"
#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneFormatImporter.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#include "TestCookerScenes.h"
#include "TestFoliageTrees.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextTreeZoom.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ZoomGroup = "SceneFormatImporter";
const char* const ZoomPlugins = "ogn_tree_zoom";
const UInt32 Side = 1080;                   /**< the height of the picture, on which the distances of the levels rest */
const Float32 Step = 0.004f;                /**< the part by which the distance grows from one picture to the next: 25 to 200 metres in 9 seconds */

/** How much more a picture may differ from the one before it than the most restless picture of one level does on the same way */
const Float32 MostExcess = 1.4f;

typedef GUCEF::vector< Float32 > TFloatVector;

/*-------------------------------------------------------------------------*/

/** The means of three channels of squares of pixels, over the part of the picture around the tree */
class CZoomPicture
{
    public:

    TFloatVector fine;      /**< every pixel */
    TFloatVector coarse;    /**< squares of 8 pixels: what is seen of a change of the cover or the brightness */

    void Read( const Ogre::Image2& image );

    /** The mean difference of the values, as a part of the pixels that the tree covers, 0 to 255 */
    static Float32 Compare( const TFloatVector& a, const TFloatVector& b, Float32 pixels, UInt32 square );
};

/*-------------------------------------------------------------------------*/

void
CZoomPicture::Read( const Ogre::Image2& image )
{GUCEF_TRACE;

    const Ogre::TextureBox box = image.getData( 0 );
    const UInt32 across = Side / 8;
    fine.resize( Side * Side * 3 );
    coarse.assign( across * across * 3, 0.0f );
    for ( UInt32 y=0; y<Side; ++y )
        for ( UInt32 x=0; x<Side; ++x )
        {
            const UInt8* const pixel = static_cast< const UInt8* >( box.at( x, y, 0 ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                fine[ ( y * Side + x ) * 3 + c ] = pixel[ c ];
                coarse[ ( ( y / 8 ) * across + x / 8 ) * 3 + c ] += (Float32) pixel[ c ] / 64.0f;
            }
        }
}

/*-------------------------------------------------------------------------*/

Float32
CZoomPicture::Compare( const TFloatVector& a, const TFloatVector& b, Float32 pixels, UInt32 square )
{GUCEF_TRACE;

    Float64 sum = 0.0;
    for ( size_t i=0; i<a.size(); ++i )
        sum += fabsf( a[ i ] - b[ i ] );
    return (Float32) ( sum / 3.0 * square * square / pixels );
}

/*-------------------------------------------------------------------------*/

/** A cooked scene on a ground below a directional light with shadows, drawn to a square picture by a camera that looks down at an angle */
class CZoomStage
{
    public:

    CZoomStage( void );

    ~CZoomStage();

    /** Loads the scene of the folder; false when it has no levels of its own */
    bool Load( const CORE::CString& folder, const CORE::CString& sceneName );

    /** Places a camera at a distance from the middle of the tree. 'turn' moves it sideways, for the shake */
    void Place( Ogre::Camera& camera, Float32 distance, Float32 turn = 0.0f ) const;

    /** Draws the picture; the levels are those that 'levelCamera' asks for */
    void Draw( const Ogre::Camera& levelCamera, Float32 seconds, CZoomPicture& picture );

    /** The pixels of the square around the tree */
    Float32 GetPixels( Float32 distance ) const;

    /** Writes the part of the picture around the tree to the folder of the environment variable GUCEF_TEST_PICTURES */
    void Save( const CORE::CString& name, UInt32 side ) const;

    Ogre::Camera& GetCamera( void ) { return *m_camera; }
    Ogre::Camera& GetLevelCamera( void ) { return *m_levelCamera; }
    Float32 GetPosition( void ) const { return m_extras.GetLevels().GetLevelPosition( 0 ); }
    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras& GetExtras( void ) { return m_extras; }

    private:

    CZoomStage( const CZoomStage& src );              /**< not implemented */
    CZoomStage& operator=( const CZoomStage& src );   /**< not implemented */

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_root;
    Ogre::Camera* m_camera;
    Ogre::Camera* m_levelCamera;
    Ogre::HlmsDatablock* m_ground;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras m_extras;
    Ogre::Image2 m_image;
    Ogre::Vector3 m_centre;
    Float32 m_radius;
};

/*-------------------------------------------------------------------------*/

CZoomStage::CZoomStage( void )
    : m_sceneManager( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_levelCamera( GUCEF_NULL )
    , m_ground( GUCEF_NULL )
    , m_texture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_extras()
    , m_image()
    , m_centre( Ogre::Vector3::ZERO )
    , m_radius( 1.0f )
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    m_sceneManager = root.createSceneManager( Ogre::ST_GENERIC, 1 );
    m_sceneManager->setAmbientLight( Ogre::ColourValue( 0.5f, 0.6f, 0.75f ) * 1.2f, Ogre::ColourValue( 0.25f, 0.22f, 0.18f ) * 1.2f, Ogre::Vector3::UNIT_Y );
    m_sceneManager->setShadowDirectionalLightExtrusionDistance( 60.0f );
    m_sceneManager->setShadowFarDistance( 260.0f );
    m_root = m_sceneManager->getRootSceneNode()->createChildSceneNode();
    Ogre::Camera* cameras[ 2 ];
    for ( UInt32 c=0; c<2; ++c )
    {
        cameras[ c ] = m_sceneManager->createCamera( 0 == c ? "ZoomCamera" : "ZoomLevelCamera" );
        cameras[ c ]->setFOVy( Ogre::Degree( 40.0f ) );
        cameras[ c ]->setAspectRatio( 1.0f );
        cameras[ c ]->setNearClipDistance( 1.0f );
        cameras[ c ]->setFarClipDistance( 400.0f );
    }
    m_camera = cameras[ 0 ];
    m_levelCamera = cameras[ 1 ];

    Ogre::Light* light = m_sceneManager->createLight();
    m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( light );
    light->setType( Ogre::Light::LT_DIRECTIONAL );
    light->setPowerScale( Ogre::Math::PI * 1.4f );
    light->setDirection( Ogre::Vector3( -0.5f, -0.75f, -0.42f ).normalisedCopy() );

    Ogre::HlmsPbsDatablock* ground = static_cast< Ogre::HlmsPbsDatablock* >( root.getHlmsManager()->getHlms( Ogre::HLMS_PBS )->createDatablock( "ZoomGround", "ZoomGround", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    m_ground = ground;
    ground->setDiffuse( Ogre::Vector3( 0.18f, 0.24f, 0.10f ) );
    ground->setSpecular( Ogre::Vector3::ZERO );
    Ogre::v1::MeshPtr plane = Ogre::v1::MeshManager::getSingleton().createPlane( "ZoomPlaneV1", ZoomGroup, Ogre::Plane( Ogre::Vector3::UNIT_Y, 0.0f ), 600.0f, 600.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Z );
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( "ZoomPlane", ZoomGroup, plane.get(), false, false, false );
    Ogre::Item* item = m_sceneManager->createItem( mesh );
    item->setDatablock( ground );
    item->setCastShadows( false );
    m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( item );

    Ogre::TextureGpuManager* textures = root.getRenderSystem()->getTextureGpuManager();
    m_texture = textures->createTexture( "ZoomPicture", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_texture->setResolution( Side, Side );
    m_texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    m_texture->setSampleDescription( Ogre::SampleDescription( 4 ) );
    m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );

    // three maps for the parts of the view, as games have them
    Ogre::ShadowNodeHelper::ShadowParamVec parameters;
    Ogre::ShadowNodeHelper::ShadowParam parameter;
    parameter.technique = Ogre::SHADOWMAP_PSSM;
    parameter.numPssmSplits = 3;
    parameter.atlasId = 0;
    for ( UInt32 s=0; s<3; ++s )
    {
        parameter.resolution[ s ] = Ogre::ShadowNodeHelper::Resolution( 1024, 1024 );
        parameter.atlasStart[ s ] = Ogre::ShadowNodeHelper::Resolution( 1024 * s, 0 );
    }
    parameter.supportedLightTypes = 0;
    parameter.addLightType( Ogre::Light::LT_DIRECTIONAL );
    parameters.push_back( parameter );
    Ogre::CompositorManager2* compositor = root.getCompositorManager2();
    if ( !compositor->hasWorkspaceDefinition( "ZoomWorkspace" ) )
        Ogre::ShadowNodeHelper::createShadowNodeWithSettings( compositor, root.getRenderSystem()->getCapabilities(), "ZoomShadows", parameters, false );
    if ( !compositor->hasWorkspaceDefinition( "ZoomWorkspace" ) )
        compositor->createBasicWorkspaceDef( "ZoomWorkspace", Ogre::ColourValue( 0.3f, 0.4f, 0.5f, 1.0f ), Ogre::IdString( "ZoomShadows" ) );
    m_workspace = compositor->addWorkspace( m_sceneManager, m_texture, m_camera, "ZoomWorkspace", true );
}

/*-------------------------------------------------------------------------*/

CZoomStage::~CZoomStage()
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    root.getCompositorManager2()->removeWorkspace( m_workspace );
    m_extras.Clear();
    m_sceneManager->clearScene( true );
    root.destroySceneManager( m_sceneManager );
    m_ground->getCreator()->destroyDatablock( "ZoomGround" );
    root.getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
}

/*-------------------------------------------------------------------------*/

bool
CZoomStage::Load( const CORE::CString& folder, const CORE::CString& sceneName )
{GUCEF_TRACE;

    const CORE::CString text = ReadTestText( folder + "/" + sceneName );
    {
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), m_sceneManager, Ogre::BLANKSTRING );
        importer.setRootNodes( m_root, m_sceneManager->getRootSceneNode( Ogre::SCENE_STATIC ) );
        importer.setParentlessRootNodes( m_root, m_sceneManager->getRootSceneNode( Ogre::SCENE_STATIC ) );
        importer.importScene( sceneName.STL_String(), text.C_String(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items ) );
    }
    if ( !m_extras.Load( sceneName, ZoomGroup, ZoomGroup ) )
        return false;
    m_extras.Apply( *m_sceneManager, *m_root, GUCEF_NULL, GUCEF_NULL );
    const CORE::CString::StringVector& problems = m_extras.GetProblems();
    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Tree zoom: " << problems[ p ] );
    m_sceneManager->updateSceneGraph();
    Ogre::SceneManager::MovableObjectIterator iterator = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    Ogre::Aabb bounds( Ogre::Aabb::BOX_ZERO );
    while ( iterator.hasMoreElements() )
    {
        Ogre::MovableObject* const object = iterator.getNext();
        if ( object->getWorldRadius() < 100.0f )
            bounds.merge( object->getWorldAabb() );
    }
    m_centre = bounds.mCenter;
    m_radius = (Float32) std::max( bounds.mHalfSize.x, std::max( bounds.mHalfSize.y, bounds.mHalfSize.z ) );
    return problems.empty() && 1 == m_extras.GetLevels().GetItemCount();
}

/*-------------------------------------------------------------------------*/

void
CZoomStage::Place( Ogre::Camera& camera, Float32 distance, Float32 turn ) const
{GUCEF_TRACE;

    const Ogre::Vector3 away( Ogre::Math::Sin( turn + 0.4f ) * 0.5736f, 0.8192f, Ogre::Math::Cos( turn + 0.4f ) * 0.5736f );
    camera.setPosition( m_centre + away * distance );
    camera.lookAt( m_centre );
    camera.getDerivedPosition();
}

/*-------------------------------------------------------------------------*/

void
CZoomStage::Draw( const Ogre::Camera& levelCamera, Float32 seconds, CZoomPicture& picture )
{GUCEF_TRACE;

    m_extras.Update( &levelCamera, seconds );
    Ogre::Root::getSingleton().renderOneFrame();
    m_image.convertFromTexture( m_texture, 0, 0 );
    picture.Read( m_image );
}

/*-------------------------------------------------------------------------*/

Float32
CZoomStage::GetPixels( Float32 distance ) const
{GUCEF_TRACE;

    const Float32 side = m_radius / ( distance * tanf( 0.349066f ) ) * (Float32) Side;
    return side * side;
}

/*-------------------------------------------------------------------------*/

void
CZoomStage::Save( const CORE::CString& name, UInt32 side ) const
{GUCEF_TRACE;

    CORE::CString path = CORE::GetEnv( "GUCEF_TEST_PICTURES" );
    if ( path.IsNULLOrEmpty() )
        return;
    CORE::AppendToPath( path, name + ".ppm" );
    CORE::CFileAccess file( path, "wb" );
    const CORE::CString header = "P6 " + CORE::ToString( side ) + " " + CORE::ToString( side ) + " 255\n";
    file.Write( header.C_String(), header.ByteSize() - 1, 1 );
    GUCEF::vector< UInt8 > row( (size_t) side * 3 );
    for ( UInt32 y=0; y<side; ++y )
    {
        const UInt8* const texels = static_cast< const UInt8* >( m_image.getData( 0 ).at( ( Side - side ) / 2, y + ( Side - side ) / 2, 0 ) );
        for ( size_t x=0; x<side; ++x )
            for ( size_t c=0; c<3; ++c )
                row[ x * 3 + c ] = texels[ x * 4 + c ];
        file.Write( &row[ 0 ], (UInt32) row.size(), 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** The differences from each picture to the next one of a slow zoom from 25 to 200 metres */
class CZoomRun
{
    public:

    TFloatVector fine;
    TFloatVector coarse;
    TFloatVector positions;
    TFloatVector distances;

    /** @param level the level that is shown at all distances, or -1 for the one that the distance asks for */
    void Run( CZoomStage& stage, Int32 level, const CORE::CString& pictures );
};

/*-------------------------------------------------------------------------*/

void
CZoomRun::Run( CZoomStage& stage, Int32 level, const CORE::CString& pictures )
{GUCEF_TRACE;

    static const Float32 distanceOfLevel[ 3 ] = { 10.0f, 88.0f, 1000.0f };
    CZoomPicture last[ 2 ];
    UInt32 frame = 0;
    for ( Float32 distance=25.0f; distance<200.0f; distance*=1.0f+Step, ++frame )
    {
        stage.Place( stage.GetCamera(), distance );
        if ( level >= 0 )
            stage.Place( stage.GetLevelCamera(), distanceOfLevel[ level ] );
        stage.Draw( level >= 0 ? stage.GetLevelCamera() : stage.GetCamera(), 0 == frame ? 1000.0f : 1.0f / 60.0f, last[ frame & 1 ] );
        positions.push_back( stage.GetPosition() );
        distances.push_back( distance );
        if ( frame > 0 )
        {
            const Float32 pixels = stage.GetPixels( distance );
            fine.push_back( CZoomPicture::Compare( last[ 0 ].fine, last[ 1 ].fine, pixels, 1 ) );
            coarse.push_back( CZoomPicture::Compare( last[ 0 ].coarse, last[ 1 ].coarse, pixels, 8 ) );
        }
        // every tenth picture of a fade, and the ones before and behind it
        const Float32 part = positions.back() - floorf( positions.back() );
        if ( !pictures.IsNULLOrEmpty() && 0 == frame % 8 )
            stage.Save( pictures + "_" + CORE::ToString( 1000 + frame ) + "_" + CORE::ToString( (UInt32) ( distance + 0.5f ) ) + "m_" + CORE::ToString( (UInt32) ( 100.0f * ( part + floorf( positions.back() ) ) ) ), 320 );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The largest factor by which a picture of the run differs more from the one before it than the pictures around it do on the same way with one level: the more restless
 *  one of the levels that the run shows there. 'worst' is where
 */
Float32
GetExcess( const TFloatVector& run, const TFloatVector levels[ 3 ], const TFloatVector& positions, UInt32& worst )
{GUCEF_TRACE;

    static const size_t around = 10;
    Float32 excess = 0.0f;
    for ( size_t i=0; i<run.size(); ++i )
    {
        const size_t from = (size_t) std::min( positions[ i ], positions[ i+1 ] ), to = (size_t) ceilf( std::max( positions[ i ], positions[ i+1 ] ) );
        const size_t first = i > around ? i - around : 0, last = std::min( run.size(), i + around + 1 );
        Float32 most = 0.0f;
        for ( size_t l=from; l<=to && l<3; ++l )
        {
            Float32 sum = 0.0f;
            for ( size_t k=first; k<last; ++k )
                sum += levels[ l ][ k ];
            most = std::max( most, sum / (Float32) ( last - first ) );
        }
        if ( run[ i ] > excess * most )
        {
            excess = run[ i ] / most;
            worst = (UInt32) i;
        }
    }
    return excess;
}

/*-------------------------------------------------------------------------*/

/** Zooms out from a tree with all levels, with each one alone and with levels that change at once, and compares how much the picture changes */
void
MeasureZoom( const CORE::CString& name, const CORE::CString& folder, const CORE::CString& sceneName, bool isLimited )
{GUCEF_TRACE;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( folder.STL_String(), "GucefVFS", ZoomGroup, true );
    groups.initialiseResourceGroup( ZoomGroup, false );
    {
        CZoomStage stage;
        ASSERT_TRUE( stage.Load( folder, sceneName ) );
        // the first picture waits for the textures
        CZoomPicture first;
        stage.Place( stage.GetCamera(), 25.0f );
        stage.Draw( stage.GetCamera(), 0.0f, first );
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();

        CZoomRun fade, hard, levels[ 3 ];
        fade.Run( stage, -1, name + "_zoom" );
        TFloatVector fine[ 3 ], coarse[ 3 ];
        for ( UInt32 l=0; l<3; ++l )
        {
            levels[ l ].Run( stage, (Int32) l, l < 2 ? name + "_level" + CORE::ToString( l ) : CORE::CString() );
            ASSERT_TRUE( fabsf( levels[ l ].positions.back() - (Float32) l ) < 0.001f );
            fine[ l ] = levels[ l ].fine;
            coarse[ l ] = levels[ l ].coarse;
        }
        PLUGINGLUE::OGRENEXT::COgreNextLevelMeshes& levelMeshes = const_cast< PLUGINGLUE::OGRENEXT::COgreNextLevelMeshes& >( stage.GetExtras().GetLevels() );
        levelMeshes.SetFade( 0.0f, 0.0f );
        hard.Run( stage, -1, CORE::CString() );
        levelMeshes.SetFade( PLUGINGLUE::OGRENEXT::COgreNextLevelMeshes::DefaultBand, PLUGINGLUE::OGRENEXT::COgreNextLevelMeshes::DefaultShortestSeconds );
        ASSERT_TRUE( 0.0f == fade.positions.front() && 2.0f == fade.positions.back() );
        for ( size_t i=0; i<fade.fine.size(); i+=6 )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "tree zoom " << name << " at " << fade.distances[ i ] << " level " << fade.positions[ i ] << ": fine " << fade.fine[ i ] << " (" << fine[ 0 ][ i ] << " " << fine[ 1 ][ i ] << " " << fine[ 2 ][ i ]
                       << ") coarse " << fade.coarse[ i ] << " (" << coarse[ 0 ][ i ] << " " << coarse[ 1 ][ i ] << " " << coarse[ 2 ][ i ] << ")" );
        UInt32 worst[ 4 ] = { 0, 0, 0, 0 };
        const Float32 excess[ 4 ] = { GetExcess( fade.fine, fine, fade.positions, worst[ 0 ] ), GetExcess( fade.coarse, coarse, fade.positions, worst[ 1 ] ),
                                      GetExcess( hard.fine, fine, hard.positions, worst[ 2 ] ), GetExcess( hard.coarse, coarse, hard.positions, worst[ 3 ] ) };
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "tree zoom result " << name << ": a picture changes at most " << excess[ 0 ] << " times as much as with one level (pixels, at " << fade.distances[ worst[ 0 ] ] << " m) and " << excess[ 1 ]
                   << " times (squares of 8 pixels, at " << fade.distances[ worst[ 1 ] ] << " m); with levels that change at once " << excess[ 2 ] << " and " << excess[ 3 ] );
        // how much the pictures of one level differ from those around them
        UInt32 place = 0;
        Float32 own[ 2 ] = { 0.0f, 0.0f };
        for ( UInt32 l=0; l<3; ++l )
        {
            own[ 0 ] = std::max( own[ 0 ], GetExcess( fine[ l ], fine, levels[ l ].positions, place ) );
            own[ 1 ] = std::max( own[ 1 ], GetExcess( coarse[ l ], coarse, levels[ l ].positions, place ) );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "tree zoom result " << name << ": with one level a picture changes at most " << own[ 0 ] << " times (pixels) and " << own[ 1 ] << " times (squares) as much as those around it" );
        if ( isLimited )
        {
            ASSERT_TRUE( excess[ 0 ] < MostExcess * own[ 0 ] && excess[ 1 ] < MostExcess * own[ 1 ] );
            ASSERT_TRUE( excess[ 2 ] > 3.0f * excess[ 0 ] && excess[ 3 ] > 3.0f * excess[ 1 ] );
        }
    }
    groups.destroyResourceGroup( ZoomGroup );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextTreeZoomTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.TreeZoom" );
    GUCEF_TESTFW_TESTCASE( "Tree zoom: a camera that goes from 25 to 200 metres sees no change of the levels of a tree: the picture changes little more than with one level" )
    try
    {
        LoadCookTestPlugin( "assetcookerOGRENEXT", ZoomPlugins );
        // the mipmaps of the cooker keep the cover of leaves
        LoadCookTestPlugin( "imgcompresspluginBC7ENC", ZoomPlugins );
        LoadCookTestPlugin( "imgcompresspluginSQUISH", ZoomPlugins );
        const char* const names[ 2 ] = { "broadleaf", "conifer" };
        CORE::CString folders[ 2 ], scenes[ 2 ];
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            const CORE::CString work = "work/zoom" + CORE::CString( names[ kind ] );
            folders[ kind ] = work + "/out";
            VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( work + "/src" );
            ASSERT_TRUE( SaveTestLeaves( work + "/src/leaves.png" ) );
            CAssetScene scene;
            MakeTestTree( scene, work + "/src/leaves.png", 0 == kind ? 900 : 600, 1 == kind );
            CConversionReport report;
            ASSERT_TRUE( 1 == CFoliageLevelsPostProcessor::AddLevels( scene, CFoliageLevelSettings(), work + "/inter", "tree", report ) );
            CCookSettings settings;
            settings.lodPolicy = "source";
            ASSERT_TRUE( WriteCookTestAsset( scene, "zoom" + CORE::CString( names[ kind ] ), "models/" + CORE::CString( names[ kind ] ) + ".fbx", settings ) && CookTestAssets( "ogrenext", "zoom" + CORE::CString( names[ kind ] ), "out", settings, report ) );
            ASSERT_TRUE( 0 == CountReportedErrors( report ) );
            scenes[ kind ] = FindCookedFile( report, folders[ kind ], ".scene.json" );
        }
        const bool isReady = CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) != "0" && StartTestOgreNext( ZoomPlugins, true );
        if ( isReady )
        {
            try
            {
                for ( UInt32 kind=0; kind<2; ++kind )
                    MeasureZoom( names[ kind ], folders[ kind ], scenes[ kind ], true );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Tree zoom: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( ZoomPlugins );
        if ( !isReady )
            GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

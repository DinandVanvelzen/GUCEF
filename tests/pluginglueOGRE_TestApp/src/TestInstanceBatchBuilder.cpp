/*
 *  pluginglueOGRE_TestApp: Tests of the instance cell partition, the instanced cell renderable and the instance batch builder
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

#include <stdlib.h>
#include <math.h>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreException.h"
#include "OgreMatrix4.h"
#include "OgreArchiveManager.h"
#include "OgreQuaternion.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"

#include "TestSupport.h"
#include "TestInstanceBatchBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CInstanceCellPartition    TPartition;
typedef PLUGINGLUE::OGRE::CInstanceBatchFile        TBatchFile;
typedef PLUGINGLUE::OGRE::CInstanceBatchBuilder     TBuilder;

const char* const OgrePluginGroup = "ogreinstancetests";
const char* const TestGroup = "pluginglueOGRE_TestApp.InstanceTests";     /**< the Ogre resource group of the quad mesh, its material and the files */
const char* const QuadMaterial = "pluginglueOGRE_TestApp/InstanceQuad";
const char* const QuadMesh = "pluginglueOGRE_TestApp/InstanceQuad.mesh";
const Float32 CameraDistance = 20.0f;
const Float32 FieldOfView = 0.78539816339f;     /* 45 degrees, vertical */

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-5f )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

void
AddInstance( TBatchFile::SBatch& batch, Float32 x, Float32 y, Float32 z, Float32 scale = 1.0f, Float32 angleAboutZ = 0.0f )
{GUCEF_TRACE;

    const Float32 position[ 3 ] = { x, y, z };
    const Float32 rotation[ 4 ] = { 0.0f, 0.0f, sinf( 0.5f * angleAboutZ ), cosf( 0.5f * angleAboutZ ) };
    const Float32 scales[ 3 ] = { scale, scale, scale };
    batch.AddInstance( position, rotation, scales );
}

/*-------------------------------------------------------------------------*/

void
TestCellSorting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceCellPartition: instances at x = 0, 10, 70, 130, 135 with cells of 64 metres make 3 cells of 2, 1 and 2 instances" )
        try
        {
            TBatchFile::SBatch batch;
            const Float32 xs[ 5 ] = { 0.0f, 10.0f, 70.0f, 130.0f, 135.0f };
            for ( UInt32 i=0; i<5; ++i )
                AddInstance( batch, xs[ i ], 1.0f, 2.0f );
            TPartition::TCellMap cells;
            ASSERT_TRUE( TPartition::SortIntoCells( batch, 64.0f, cells ) );
            ASSERT_TRUE( 3 == cells.size() );
            TPartition::TCellMap::const_iterator cell = cells.begin();
            ASSERT_TRUE( TPartition::SCellKey( 0, 0, 0 ) == cell->first && 2 == cell->second.size() && 0 == cell->second[ 0 ] && 1 == cell->second[ 1 ] );
            ++cell;
            ASSERT_TRUE( TPartition::SCellKey( 1, 0, 0 ) == cell->first && 1 == cell->second.size() && 2 == cell->second[ 0 ] );
            ++cell;
            ASSERT_TRUE( TPartition::SCellKey( 2, 0, 0 ) == cell->first && 2 == cell->second.size() && 3 == cell->second[ 0 ] && 4 == cell->second[ 1 ] );

            // a cell size that is no size, and negative positions: floor, not truncation
            ASSERT_FALSE( TPartition::SortIntoCells( batch, 0.0f, cells ) && !cells.empty() );
            ASSERT_TRUE( cells.empty() );
            TPartition::SCellKey key;
            const Float32 negative[ 3 ] = { -0.1f, -64.0f, 63.9f };
            ASSERT_TRUE( TPartition::GetCellKey( negative, 64.0f, key ) );
            ASSERT_TRUE( TPartition::SCellKey( -1, -1, 0 ) == key );
            ASSERT_FALSE( TPartition::GetCellKey( negative, -1.0f, key ) );
            Float32 centre[ 3 ];
            TPartition::GetCellCentre( key, 64.0f, centre );
            ASSERT_TRUE( Near( centre[ 0 ], -32.0f ) && Near( centre[ 1 ], -32.0f ) && Near( centre[ 2 ], 32.0f ) );

            TBatchFile::SBatch empty;
            ASSERT_TRUE( TPartition::SortIntoCells( empty, 64.0f, cells ) && cells.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestMatrices( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceCellPartition: the matrix rows of translation (1,2,3), a turn of 90 degrees about the up axis and scale 2 are those of Ogre::Matrix4::makeTransform, and multiply like it" )
        try
        {
            const Ogre::Quaternion turn( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y );
            const Float32 position[ 3 ] = { 1.0f, 2.0f, 3.0f };
            const Float32 rotation[ 4 ] = { turn.x, turn.y, turn.z, turn.w };
            const Float32 scale[ 3 ] = { 2.0f, 2.0f, 2.0f };
            Float32 rows[ 12 ];
            TPartition::MakeRows( position, rotation, scale, rows );
            Ogre::Matrix4 expected;
            expected.makeTransform( Ogre::Vector3( 1, 2, 3 ), Ogre::Vector3( 2, 2, 2 ), turn );
            for ( UInt32 r=0; r<3; ++r )
                for ( UInt32 c=0; c<4; ++c )
                    ASSERT_TRUE( Near( rows[ r * 4 + c ], expected[ r ][ c ] ) );

            // an uneven scale and a turn about another axis, then composed with the first
            const Ogre::Quaternion tilt( Ogre::Degree( 30.0f ), Ogre::Vector3( 1, 1, 0 ).normalisedCopy() );
            const Float32 position2[ 3 ] = { -4.0f, 0.5f, 7.0f };
            const Float32 rotation2[ 4 ] = { tilt.x, tilt.y, tilt.z, tilt.w };
            const Float32 scale2[ 3 ] = { 1.0f, 0.5f, 3.0f };
            Float32 rows2[ 12 ];
            TPartition::MakeRows( position2, rotation2, scale2, rows2 );
            Ogre::Matrix4 expected2;
            expected2.makeTransform( Ogre::Vector3( -4, 0.5f, 7 ), Ogre::Vector3( 1, 0.5f, 3 ), tilt );
            const Ogre::Matrix4 product = expected * expected2;
            Float32 multiplied[ 12 ];
            TPartition::MultiplyRows( rows, rows2, multiplied );
            for ( UInt32 r=0; r<3; ++r )
                for ( UInt32 c=0; c<4; ++c )
                {
                    ASSERT_TRUE( Near( rows2[ r * 4 + c ], expected2[ r ][ c ] ) );
                    ASSERT_TRUE( Near( multiplied[ r * 4 + c ], product[ r ][ c ], 1e-4f ) );
                }
            // in place
            Float32 inPlace[ 12 ];
            for ( UInt32 i=0; i<12; ++i )
                inPlace[ i ] = rows[ i ];
            TPartition::MultiplyRows( inPlace, rows2, inPlace );
            for ( UInt32 i=0; i<12; ++i )
                ASSERT_TRUE( Near( inPlace[ i ], multiplied[ i ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBoundsAndRanges( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceCellPartition: cell bounds grow with the mesh radius and instance scale, the visible range holds from and to, the level of detail is clamped" )
        try
        {
            TBatchFile::SBatch batch;
            AddInstance( batch, 1.0f, 0.0f, 0.0f, 2.0f );
            AddInstance( batch, -3.0f, 5.0f, 0.0f, 1.0f );
            TPartition::TIndexVector all;
            all.push_back( 0 );
            const Float32 identity[ 12 ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
            const Float32 centre[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 boundsMin[ 3 ], boundsMax[ 3 ];
            TPartition::ComputeCellBounds( batch, all, centre, 1.0f, identity, boundsMin, boundsMax );
            ASSERT_TRUE( Near( boundsMin[ 0 ], -1.0f ) && Near( boundsMin[ 1 ], -2.0f ) && Near( boundsMin[ 2 ], -2.0f ) );
            ASSERT_TRUE( Near( boundsMax[ 0 ], 3.0f ) && Near( boundsMax[ 1 ], 2.0f ) && Near( boundsMax[ 2 ], 2.0f ) );
            all.push_back( 1 );
            TPartition::ComputeCellBounds( batch, all, centre, 1.0f, identity, boundsMin, boundsMax );
            ASSERT_TRUE( Near( boundsMin[ 0 ], -4.0f ) && Near( boundsMax[ 1 ], 6.0f ) );
            // a mesh placed with scale 3 and offset (0,4,0) reaches 4 + 3 from the instance
            const Float32 placed[ 12 ] = { 3, 0, 0, 0, 0, 3, 0, 4, 0, 0, 3, 0 };
            TPartition::TIndexVector second( 1, 1 );
            TPartition::ComputeCellBounds( batch, second, centre, 1.0f, placed, boundsMin, boundsMax );
            ASSERT_TRUE( Near( boundsMax[ 1 ], 5.0f + 7.0f ) && Near( boundsMin[ 0 ], -3.0f - 7.0f ) );
            TPartition::TIndexVector none;
            TPartition::ComputeCellBounds( batch, none, centre, 1.0f, identity, boundsMin, boundsMax );
            ASSERT_TRUE( boundsMin[ 0 ] > boundsMax[ 0 ] );

            // the cell is 10 away from the camera and 2 in radius: it spans 8 to 12
            ASSERT_TRUE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 0.0f, 0.0f ) );
            ASSERT_FALSE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 0.0f, 7.0f ) );
            ASSERT_TRUE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 0.0f, 8.5f ) );
            ASSERT_FALSE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 13.0f, 0.0f ) );
            ASSERT_TRUE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 11.0f, 0.0f ) );
            ASSERT_TRUE( TPartition::IsInVisibleRange( 10.0f, 2.0f, 5.0f, 50.0f ) );

            ASSERT_TRUE( 0 == TPartition::ClampLodIndex( 0, 3 ) && 2 == TPartition::ClampLodIndex( 2, 3 ) && 2 == TPartition::ClampLodIndex( 9, 3 ) && 0 == TPartition::ClampLodIndex( 4, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems of the support library with the OpenGL 3+ render system, a headless window and the shader generator, and a red quad mesh of 2 by 2 metres */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_Instancing", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( QuadMaterial, TestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );

    Ogre::ManualObject quad( "quad" );
    quad.begin( QuadMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
    const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.colour( 1.0f, 0.0f, 0.0f, 1.0f );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    quad.convertToMesh( QuadMesh, TestGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() && Ogre::MeshManager::getSingleton().resourceExists( QuadMesh, TestGroup ) )
        Ogre::MeshManager::getSingleton().remove( QuadMesh, TestGroup );
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( QuadMaterial, TestGroup ) )
        Ogre::MaterialManager::getSingleton().remove( QuadMaterial, TestGroup );
    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** A scene seen from (0, 0, 10) down the negative z axis into a texture */
class CTestScene
{
    public:

    Ogre::SceneManager* sceneManager;
    Ogre::SceneNode* batchNode;
    UInt32 width;
    UInt32 height;
    GUCEF::vector< UInt8 > pixels;

    CTestScene( const char* textureName, UInt32 w, UInt32 h )
        : sceneManager( GUCEF_NULL ), batchNode( GUCEF_NULL ), width( w ), height( h ), pixels( (size_t) w * h * 4 ), m_texture(), m_target( GUCEF_NULL )
    {
        sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Camera* camera = sceneManager->createCamera( "camera" );
        camera->setNearClipDistance( 0.5f );
        camera->setFarClipDistance( 200.0f );
        camera->setFOVy( Ogre::Radian( FieldOfView ) );
        camera->setAspectRatio( (Ogre::Real) w / (Ogre::Real) h );
        Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 0, 0, CameraDistance );
        cameraNode->attachObject( camera );
        batchNode = sceneManager->getRootSceneNode()->createChildSceneNode();

        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, w, h, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CTestScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    void Draw( void )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    }

    /** Whether the point (in the plane z = 0) is seen red */
    bool SeesRed( Float32 x, Float32 y ) const
    {
        const Float32 tanHalf = tanf( 0.5f * FieldOfView );
        const Int32 px = (Int32) ( ( x / ( CameraDistance * tanHalf * (Float32) width / (Float32) height ) + 1.0f ) * 0.5f * (Float32) width );
        const Int32 py = (Int32) ( ( 1.0f - y / ( CameraDistance * tanHalf ) ) * 0.5f * (Float32) height );
        const UInt8* p = &pixels[ ( (size_t) py * width + px ) * 4 ];
        return p[ 0 ] > 200 && p[ 1 ] < 40 && p[ 2 ] < 40;
    }

    private:

    CTestScene( const CTestScene& src );
    CTestScene& operator=( const CTestScene& src );

    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

/*-------------------------------------------------------------------------*/

void
TestDrawing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceBatchBuilder: the instances of a batch are drawn in their cells with their scale, rotation and the transform of the node, culled by distance, and Clear() takes them out" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceBatch", 320, 240 );
            TBuilder builder;
            builder.SetCellSize( 4.0f );
            ASSERT_TRUE( 4.0f == builder.GetCellSize() );
            builder.SetCellSize( 0.0f );
            ASSERT_TRUE( 4.0f == builder.GetCellSize() );

            TBatchFile::SBatch batch;
            batch.name = "quads";
            batch.mesh = QuadMesh;
            AddInstance( batch, -6.0f, 0.0f, 0.0f );                    // a 2x2 quad
            AddInstance( batch, 0.0f, 3.0f, 0.0f, 2.0f );               // scale 2: 4x4
            AddInstance( batch, 6.0f, 0.0f, 0.0f, 1.0f, 0.785398163f ); // turned 45 degrees: a diamond
            AddInstance( batch, 0.0f, -3.0f, -30.0f );                  // far behind, in view along the axis but tiny
            TBatchFile::ComputeOriginAndBounds( batch );

            CORE::CString problem;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
            ASSERT_TRUE( 1 == builder.GetBatchCount() && 4 == builder.GetInstanceCount() && 4 == builder.GetCellCount() && 4 == builder.GetObjectCount() );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -6.0f, 0.0f ) && scene.SeesRed( -6.8f, 0.8f ) );
            ASSERT_FALSE( scene.SeesRed( -3.0f, 0.0f ) );
            ASSERT_TRUE( scene.SeesRed( 0.0f, 3.0f ) && scene.SeesRed( 1.7f, 4.7f ) && scene.SeesRed( -1.7f, 1.3f ) );
            ASSERT_FALSE( scene.SeesRed( 2.3f, 3.0f ) );
            // the diamond reaches 1.41 from its centre along the axes and not into the corners of the unturned square
            ASSERT_TRUE( scene.SeesRed( 6.0f, 0.0f ) && scene.SeesRed( 7.2f, 0.0f ) );
            ASSERT_FALSE( scene.SeesRed( 6.9f, 0.9f ) );

            // the node of the batch moves what is drawn, and the matrices are written again
            scene.batchNode->setPosition( 0.0f, -1.0f, 0.0f );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -6.0f, -1.0f ) && !scene.SeesRed( -6.0f, 0.5f ) );
            scene.batchNode->setPosition( 0.0f, 0.0f, 0.0f );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -6.0f, 0.0f ) );

            // the cells keep to their range: a batch with a visible range of 22 metres draws what is 20 from the camera and not what is 80 away
            builder.Clear();
            ASSERT_TRUE( 0 == builder.GetBatchCount() && 0 == builder.GetCellCount() && 0 == builder.GetObjectCount() );
            scene.Draw();
            ASSERT_FALSE( scene.SeesRed( -6.0f, 0.0f ) || scene.SeesRed( 0.0f, 3.0f ) );
            ASSERT_FALSE( Ogre::MaterialManager::getSingleton().resourceExists( "pluginglueOGRE_TestApp/InstanceQuad/instanced1", TestGroup ) );

            TBatchFile::SBatch ranged;
            ranged.name = "ranged";
            ranged.mesh = QuadMesh;
            ranged.visibleTo = 22.0f;
            AddInstance( ranged, 0.0f, 0.0f, 0.0f );
            AddInstance( ranged, 0.0f, 0.0f, -60.0f, 20.0f );         // 70 metres away, as large as 40 by 40
            TBatchFile::ComputeOriginAndBounds( ranged );
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, ranged, TestGroup, problem ) );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( 0.0f, 0.0f ) );
            ASSERT_FALSE( scene.SeesRed( 0.5f, 2.0f ) );      // the far one is out of its range
            builder.Clear();
            ranged.visibleTo = 0.0f;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, ranged, TestGroup, problem ) );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( 0.5f, 2.0f ) );
            builder.Clear();

            // what cannot be built says why
            TBatchFile::SBatch missing;
            missing.mesh = "no/such/Mesh.mesh";
            AddInstance( missing, 0.0f, 0.0f, 0.0f );
            problem.Clear();
            ASSERT_FALSE( builder.Build( *scene.sceneManager, *scene.batchNode, missing, TestGroup, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            TBatchFile::SBatch nothing;
            nothing.mesh = QuadMesh;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, nothing, TestGroup, problem ) && 0 == builder.GetObjectCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceBatchBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSceneNodes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceBatchBuilder: batches named by the user data of scene nodes are read from a .gupinst file of the resource group and built under those nodes" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceNodes", 320, 240 );
            TBuilder builder;
            builder.SetCellSize( 4.0f );

            // a file with two batches in a directory that is a location of the resource group: the first has one instance, the second two
            TBatchFile file;
            file.batches.resize( 2 );
            file.batches[ 0 ].mesh = QuadMesh;
            AddInstance( file.batches[ 0 ], -6.0f, 0.0f, 0.0f );
            file.batches[ 1 ].mesh = QuadMesh;
            AddInstance( file.batches[ 1 ], 0.0f, 0.0f, 0.0f );
            AddInstance( file.batches[ 1 ], 6.0f, 0.0f, 0.0f );
            CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( true );
            CORE::IOAccessPtr resource( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
            ASSERT_TRUE( file.Save( *resource ) );
            Ogre::Archive* archive = Ogre::ArchiveManager::getSingleton().load( "instancebatches", "GucefIOAccess", true );
            COgreIOAccessArchive* memory = COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
            ASSERT_TRUE( GUCEF_NULL != memory && memory->AddResource( "Instances.gupinst", resource ) );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "instancebatches", "GucefIOAccess", TestGroup, true );

            CORE::CString problem;
            TBatchFile loaded;
            ASSERT_TRUE( TBuilder::LoadBatchFile( TestGroup, "Instances.gupinst", loaded, problem ) );
            ASSERT_TRUE( 2 == loaded.batches.size() && 1 == loaded.batches[ 0 ].GetInstanceCount() && 2 == loaded.batches[ 1 ].GetInstanceCount() );
            ASSERT_FALSE( TBuilder::LoadBatchFile( TestGroup, "no/such/Instances.gupinst", loaded, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );

            // two nodes of the scene name the file, a third does not
            Ogre::SceneNode* nodeA = scene.batchNode->createChildSceneNode();
            nodeA->getUserObjectBindings().setUserAny( "instanceBatchFile", Ogre::Any( Ogre::String( "Instances.gupinst" ) ) );
            nodeA->getUserObjectBindings().setUserAny( "instanceBatch", Ogre::Any( 0 ) );
            Ogre::SceneNode* nodeB = scene.batchNode->createChildSceneNode();
            nodeB->setPosition( 0.0f, 3.0f, 0.0f );
            nodeB->getUserObjectBindings().setUserAny( "instanceBatchFile", Ogre::Any( Ogre::String( "Instances.gupinst" ) ) );
            nodeB->getUserObjectBindings().setUserAny( "instanceBatch", Ogre::Any( 1 ) );
            Ogre::SceneNode* plain = scene.batchNode->createChildSceneNode();
            plain->setPosition( 0.0f, -3.0f, 0.0f );
            problem.Clear();
            ASSERT_TRUE( 2 == builder.BuildFromSceneNodes( *scene.sceneManager, *scene.batchNode, TestGroup, problem ) );
            ASSERT_TRUE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 2 == builder.GetBatchCount() && 3 == builder.GetInstanceCount() && 3 == builder.GetCellCount() );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -6.0f, 0.0f ) );
            ASSERT_TRUE( scene.SeesRed( 0.0f, 3.0f ) && scene.SeesRed( 6.0f, 3.0f ) );
            ASSERT_FALSE( scene.SeesRed( 0.0f, 0.0f ) || scene.SeesRed( 0.0f, -3.0f ) );
            builder.Clear();

            // a node that names a batch the file does not have, or a file that is not there, reports it and builds nothing
            nodeB->getUserObjectBindings().setUserAny( "instanceBatch", Ogre::Any( 5 ) );
            nodeA->getUserObjectBindings().setUserAny( "instanceBatchFile", Ogre::Any( Ogre::String( "no/such/Instances.gupinst" ) ) );
            problem.Clear();
            ASSERT_TRUE( 0 == builder.BuildFromSceneNodes( *scene.sceneManager, *scene.batchNode, TestGroup, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == builder.GetBatchCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceBatchBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInstanceBatchBuilderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.InstanceBatchBuilder" );

    TestCellSorting();
    TestMatrices();
    TestBoundsAndRanges();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "InstanceBatchBuilder: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceBatchBuilder tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestDrawing();
        TestSceneNodes();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/

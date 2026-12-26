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
#include <exception>
#include <limits>
#include <algorithm>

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
#include "OgreEntity.h"
#include "OgreScriptCompiler.h"
#include "OgreMaterialSerializer.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgrePixelCountLodStrategy.h"
#include "OgreHardwareBufferManager.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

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
typedef SFX::CInstanceBatchFile        TBatchFile;
typedef PLUGINGLUE::OGRE::CInstanceBatchBuilder     TBuilder;
typedef PLUGINGLUE::OGRE::CInstancedCellRenderable  TCellObject;
typedef PLUGINGLUE::OGRE::CTransformSubRenderState  TTransform;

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
TestLodSelection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceCellPartition: the screen ratio value of Ogre's strategy, the level of a value, instances sorted by level with the dither band, its crossfade and the distance tolerance" )
        try
        {
            const Float32 pi = (Float32) MATH::CTMathConstants< Float64 >::Pi();
            // 0.25 pi r r p00 p11 / d d with r 1, p00 = p11 = 2, d = 10
            ASSERT_TRUE( Near( TPartition::ComputeScreenRatio( 1.0f, 100.0f, 2.0f, 2.0f ), pi / 100.0f, 1e-6f ) );
            ASSERT_TRUE( std::numeric_limits< Float32 >::max() == TPartition::ComputeScreenRatio( 1.0f, 0.0f, 2.0f, 2.0f ) );

            TPartition::TFloatVector lodValues;
            ASSERT_TRUE( 0 == TPartition::SelectLod( 0.5f, lodValues ) );
            lodValues.push_back( std::numeric_limits< Float32 >::max() );
            lodValues.push_back( 0.05f );
            lodValues.push_back( 0.01f );
            ASSERT_TRUE( 0 == TPartition::SelectLod( 0.1f, lodValues ) );
            ASSERT_TRUE( 1 == TPartition::SelectLod( 0.05f, lodValues ) );
            ASSERT_TRUE( 1 == TPartition::SelectLod( 0.03f, lodValues ) );
            ASSERT_TRUE( 2 == TPartition::SelectLod( 0.001f, lodValues ) );

            const Float32 scaled[ 12 ] = { 2, 0, 0, 5, 0, 3, 0, 6, 0, 0, 4, 7 };
            ASSERT_TRUE( Near( TPartition::GetLargestScale( scaled ), 4.0f ) );

            // along the x axis from the camera at the origin: the value of a unit sphere is pi / d d
            // 1 m: level 0; 10 m: level 1; 30 m and 100 m: level 2; and one whose value is half way into the band above 0.05
            const Float32 band = 0.1f;
            const Float32 bandValue = 0.05f * ( 1.0f + 0.5f * band );
            const Float32 distances[ 5 ] = { 1.0f, 10.0f, 30.0f, 100.0f, sqrtf( pi / bandValue ) };
            Float32 rows[ 5 * 12 ];
            for ( UInt32 i=0; i<5; ++i )
            {
                const Float32 row[ 12 ] = { 1, 0, 0, distances[ i ], 0, 1, 0, 0, 0, 0, 1, 0 };
                for ( UInt32 k=0; k<12; ++k )
                    rows[ i * 12 + k ] = row[ k ];
            }
            const Float32 camera[ 3 ] = { 0.0f, 0.0f, 0.0f };
            TPartition::TIndexVectorVector bins;
            TPartition::TFloatVector fades;
            TPartition::BinByLod( rows, 5, camera, 1.0f, 2.0f, 2.0f, lodValues, band, bins, fades );
            ASSERT_TRUE( 3 == bins.size() && 5 == fades.size() );
            if ( 3 != bins.size() || 5 != fades.size() )
                throw std::exception();
            ASSERT_TRUE( 2 == bins[ 0 ].size() && 0 == bins[ 0 ][ 0 ] && 4 == bins[ 0 ][ 1 ] );
            ASSERT_TRUE( 2 == bins[ 1 ].size() && 1 == bins[ 1 ][ 0 ] && 4 == bins[ 1 ][ 1 ] );
            ASSERT_TRUE( 2 == bins[ 2 ].size() && 2 == bins[ 2 ][ 0 ] && 3 == bins[ 2 ][ 1 ] );
            ASSERT_TRUE( Near( fades[ 4 ], 0.5f, 1e-3f ) );
            ASSERT_TRUE( 1.0f == fades[ 0 ] && 1.0f == fades[ 1 ] && 1.0f == fades[ 2 ] && 1.0f == fades[ 3 ] );

            // without a band every instance is in exactly one level
            TPartition::BinByLod( rows, 5, camera, 1.0f, 2.0f, 2.0f, lodValues, 0.0f, bins, fades );
            ASSERT_TRUE( 2 == bins[ 0 ].size() && 1 == bins[ 1 ].size() && 2 == bins[ 2 ].size() );

            // a camera up to 5 m away could see the one at 10 m between 5 and 15 m: levels 0 and 1, not 2
            TPartition::BinByLod( rows, 5, camera, 1.0f, 2.0f, 2.0f, lodValues, 0.0f, bins, fades, 5.0f );
            ASSERT_TRUE( 3 == bins.size() );
            if ( 3 != bins.size() )
                throw std::exception();
            ASSERT_TRUE( std::find( bins[ 0 ].begin(), bins[ 0 ].end(), 1 ) != bins[ 0 ].end() );
            ASSERT_TRUE( std::find( bins[ 1 ].begin(), bins[ 1 ].end(), 1 ) != bins[ 1 ].end() );
            ASSERT_TRUE( std::find( bins[ 2 ].begin(), bins[ 2 ].end(), 1 ) == bins[ 2 ].end() );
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

/*-------------------------------------------------------------------------*/

/** The point of the plane z = 0 seen in the same pixel as a world point at 'distance' metres in front of the camera at x, y */
void
AddInstanceAtDistance( TBatchFile::SBatch& batch, const Float32 origin[ 3 ], Float32 planeX, Float32 planeY, Float32 distance )
{GUCEF_TRACE;

    // the camera is at z = CameraDistance looking down -z: a point at depth d appears where the point d / CameraDistance closer
    // to the axis in the plane z = 0 does; the scale keeps the 2 by 2 quad as large on the screen as one in the plane
    const Float32 factor = distance / CameraDistance;
    AddInstance( batch, planeX * factor - origin[ 0 ], planeY * factor - origin[ 1 ], CameraDistance - distance - origin[ 2 ], factor );
}

/*-------------------------------------------------------------------------*/

/** Whether the vertex program of the generated technique of a material contains a text */
bool
GeneratedVertexProgramHas( const Ogre::String& material, const Ogre::String& text )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return false;
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() != Ogre::MSN_SHADERGEN || 0 == technique->getNumPasses() )
            continue;
        const Ogre::GpuProgramPtr& program = technique->getPass( 0 )->getVertexProgram();
        if ( program && Ogre::String::npos != program->getSource().find( text ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
TestPerInstanceRange( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform: instances at 5, 50 and 150 metres in one cell of 256 metres are culled one by one by their visible range on the GPU, the instanced material carries GUCEF_InstanceCull and a shadow caster" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceRange", 320, 240 );
            TBuilder builder;
            builder.SetCellSize( 256.0f );

            // the origin puts the three in the cell 0, 0, 0 (the cube from the origin to 256 metres)
            TBatchFile::SBatch batch;
            batch.name = "ranged";
            batch.mesh = QuadMesh;
            batch.origin[ 0 ] = -100.0;
            batch.origin[ 1 ] = -100.0;
            batch.origin[ 2 ] = -140.0;
            const Float32 origin[ 3 ] = { -100.0f, -100.0f, -140.0f };
            AddInstanceAtDistance( batch, origin, -6.0f, 0.0f, 5.0f );
            AddInstanceAtDistance( batch, origin, 0.0f, 0.0f, 50.0f );
            AddInstanceAtDistance( batch, origin, 6.0f, 0.0f, 150.0f );
            batch.visibleTo = 100.0f;

            CORE::CString problem;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
            ASSERT_TRUE( 1 == builder.GetCellCount() && 1 == builder.GetObjectCount() );
            scene.Draw();
            // the cell reaches into the range, so the old rule per cell would draw all three
            ASSERT_TRUE( scene.SeesRed( -6.0f, 0.0f ) );
            ASSERT_TRUE( scene.SeesRed( 0.0f, 0.0f ) );
            ASSERT_FALSE( scene.SeesRed( 6.0f, 0.0f ) );

            const Ogre::String instanced = "pluginglueOGRE_TestApp/InstanceQuad/instanced1";
            ASSERT_TRUE( GeneratedVertexProgramHas( instanced, "GUCEF_InstanceCull" ) );
            ASSERT_FALSE( GeneratedVertexProgramHas( instanced, "FFP_Transform(" ) );
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( instanced, TestGroup );
            ASSERT_TRUE( material && material->getTechnique( 0 )->getShadowCasterMaterial() );
            ASSERT_TRUE( Ogre::MaterialManager::getSingleton().resourceExists( instanced + "/caster", TestGroup ) );
            const Ogre::RTShader::RenderState* state = Ogre::RTShader::ShaderGenerator::getSingleton().getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *material, 0 );
            const TTransform* transform = GUCEF_NULL != state ? static_cast< const TTransform* >( state->getSubRenderState( TTransform::GetTypeName() ) ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != transform && 1 == transform->GetInstanceTexCoord() && !transform->IsLodDithered() );
            builder.Clear();
            ASSERT_FALSE( Ogre::MaterialManager::getSingleton().resourceExists( instanced + "/caster", TestGroup ) );

            // 'visible from' 20 leaves out the one at 5 metres
            batch.visibleFrom = 20.0f;
            batch.visibleTo = 0.0f;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
            scene.Draw();
            ASSERT_FALSE( scene.SeesRed( -6.0f, 0.0f ) );
            ASSERT_TRUE( scene.SeesRed( 0.0f, 0.0f ) );
            ASSERT_TRUE( scene.SeesRed( 6.0f, 0.0f ) );
            builder.Clear();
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

/** Parses a material script into the test group */
void
ParseMaterialScript( const Ogre::String& script )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
}

/*-------------------------------------------------------------------------*/

void
TestTransformScriptAndPlainTransform( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform: the material script form sets the parameters, refuses wrong ones, and without instancing the state draws the same pixels as FFP_Transform" )
        try
        {
            const Ogre::String header = "material pluginglueOGRE_TestApp/Transform";
            const Ogre::String body = "\n{\n technique\n {\n  pass\n  {\n   lighting off\n   diffuse vertexcolour\n   ambient vertexcolour\n   cull_hardware none\n";
            ParseMaterialScript( header + "Ffp" + body + "  }\n }\n}\n" );
            ParseMaterialScript( header + "Plain" + body + "   rtshader_system\n   {\n    gucef_transform lod_dither false\n   }\n  }\n }\n}\n" );
            ParseMaterialScript( header + "Settings" + body + "   rtshader_system\n   {\n    gucef_transform instanced 2 instance_data 6 wind_disable 25 lod_dither true graph \"Wind.gupshadergraph\"\n   }\n  }\n }\n}\n" );
            ParseMaterialScript( header + "Wrong" + body + "   rtshader_system\n   {\n    gucef_transform instanced 9\n   }\n  }\n }\n}\n" );

            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
            const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
            Ogre::MaterialPtr settings = materials.getByName( "pluginglueOGRE_TestApp/TransformSettings", TestGroup );
            ASSERT_TRUE( settings );
            const Ogre::RTShader::RenderState* state = settings ? generator.getRenderState( scheme, *settings, 0 ) : GUCEF_NULL;
            const TTransform* transform = GUCEF_NULL != state ? static_cast< const TTransform* >( state->getSubRenderState( TTransform::GetTypeName() ) ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != transform );
            if ( GUCEF_NULL != transform )
            {
                ASSERT_TRUE( 2 == transform->GetInstanceTexCoord() && 6 == transform->GetInstanceDataTexCoord() );
                ASSERT_TRUE( 25.0f == transform->GetWindDisableDistance() && transform->IsLodDithered() );
                ASSERT_TRUE( "Wind.gupshadergraph" == transform->GetGraph() );
            }
            Ogre::MaterialPtr wrong = materials.getByName( "pluginglueOGRE_TestApp/TransformWrong", TestGroup );
            const Ogre::RTShader::RenderState* wrongState = GUCEF_NULL;
            if ( wrong )
            {
                try
                {
                    wrongState = generator.getRenderState( scheme, *wrong, 0 );
                }
                catch ( const Ogre::Exception& )
                {
                    // no render state: the refused property made none
                }
            }
            ASSERT_TRUE( GUCEF_NULL == wrongState || GUCEF_NULL == wrongState->getSubRenderState( TTransform::GetTypeName() ) );

            // the same quad, turned and scaled, with FFP_Transform and with GUCEF_Transform without instancing
            CTestScene scene( "pluginglueOGRE_TestApp/TransformPlain", 160, 120 );
            Ogre::Entity* entity = scene.sceneManager->createEntity( "transformQuad", QuadMesh, TestGroup );
            Ogre::SceneNode* node = scene.batchNode->createChildSceneNode( Ogre::Vector3( 1.0f, -0.5f, -3.0f ) );
            node->setOrientation( Ogre::Quaternion( Ogre::Radian( 0.5f ), Ogre::Vector3( 0.3f, 0.2f, 1.0f ).normalisedCopy() ) );
            node->setScale( 3.0f, 2.0f, 1.0f );
            node->attachObject( entity );
            entity->setMaterialName( "pluginglueOGRE_TestApp/TransformFfp", TestGroup );
            scene.Draw();
            scene.Draw();
            const GUCEF::vector< UInt8 > ffp = scene.pixels;
            entity->setMaterialName( "pluginglueOGRE_TestApp/TransformPlain", TestGroup );
            scene.Draw();
            scene.Draw();
            ASSERT_TRUE( GeneratedVertexProgramHas( "pluginglueOGRE_TestApp/TransformPlain", "GUCEF_ObjectToWorld" ) );
            UInt32 red = 0, different = 0;
            for ( size_t i=0; i<ffp.size(); ++i )
            {
                if ( 0 == i % 4 && ffp[ i ] > 200 )
                    ++red;
                if ( abs( (int) ffp[ i ] - (int) scene.pixels[ i ] ) > 1 )
                    ++different;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: plain GUCEF_Transform: " << red << " red pixels, " << different << " values differ from FFP_Transform by more than 1" );
            ASSERT_TRUE( red > 500 );
            ASSERT_TRUE( 0 == different );
            // the material script the serializer writes holds the same parameters
            if ( settings )
            {
                // the serializer writes the passes the generator made, which validation makes
                generator.validateMaterial( scheme, *settings );
                Ogre::MaterialSerializer serializer;
                serializer.addListener( generator.getMaterialSerializerListener() );
                serializer.queueForExport( settings );
                const Ogre::String written = serializer.getQueuedAsString();
                ASSERT_TRUE( Ogre::String::npos != written.find( "gucef_transform instanced 2 instance_data 6 graph \"Wind.gupshadergraph\" wind_disable 25 lod_dither true" ) );
            }
            node->detachObject( entity );
            scene.sceneManager->destroyEntity( entity );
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
TestInstanceAttributes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstancedCellRenderable: per instance attributes are placed after the matrix on the next texture coordinates, replaced, refused with the wrong count and removed" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceAttributes", 160, 120 );
            TBuilder builder;
            builder.SetCellSize( 64.0f );
            TBatchFile::SBatch batch;
            batch.name = "attributes";
            batch.mesh = QuadMesh;
            // both in one cell: the positions are relative to the origin
            for ( UInt32 i=0; i<3; ++i )
                batch.origin[ i ] = -32.0;
            AddInstance( batch, 29.0f, 32.0f, 32.0f );
            AddInstance( batch, 35.0f, 32.0f, 32.0f );
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
            ASSERT_TRUE( 0 == builder.FindBuiltBatch( "attributes" ) && -1 == builder.FindBuiltBatch( "nothing" ) );
            ASSERT_TRUE( 1 == builder.GetBuiltObjectCount( 0 ) );
            const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
            TCellObject* object = builder.GetBuiltObject( 0, 0, instances );
            ASSERT_TRUE( GUCEF_NULL != object && GUCEF_NULL != instances && 2 == instances->size() );
            if ( GUCEF_NULL == object )
                throw std::exception();
            ASSERT_TRUE( GUCEF_NULL == builder.GetBuiltObject( 0, 1, instances ) );
            ASSERT_TRUE( 1 == object->GetInstanceTexCoord() );

            TCellObject::TFloatVector values( 8, 0.5f );
            UInt32 texCoord = 0;
            ASSERT_TRUE( object->SetInstanceAttribute( "a", values, texCoord, problem ) && 4 == texCoord );
            ASSERT_TRUE( object->SetInstanceAttribute( "b", values, texCoord, problem ) && 5 == texCoord );
            ASSERT_TRUE( object->SetInstanceAttribute( "a", values, texCoord, problem ) && 4 == texCoord );
            TCellObject::TFloatVector wrong( 7, 0.5f );
            problem.Clear();
            ASSERT_FALSE( object->SetInstanceAttribute( "c", wrong, texCoord, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( object->SetInstanceAttribute( "c", values, texCoord, problem ) && 6 == texCoord );
            ASSERT_TRUE( object->SetInstanceAttribute( "d", values, texCoord, problem ) && 7 == texCoord );
            ASSERT_FALSE( object->SetInstanceAttribute( "e", values, texCoord, problem ) );
            // drawn with the wider instance vertex
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -3.0f, 0.0f ) && scene.SeesRed( 3.0f, 0.0f ) );
            ASSERT_TRUE( object->RemoveInstanceAttribute( "a" ) && !object->RemoveInstanceAttribute( "a" ) );
            ASSERT_TRUE( object->GetInstanceAttributeTexCoord( "b", texCoord ) && 4 == texCoord );
            ASSERT_TRUE( 3 == object->GetInstanceAttributeCount() );
            scene.Draw();
            ASSERT_TRUE( scene.SeesRed( -3.0f, 0.0f ) && scene.SeesRed( 3.0f, 0.0f ) );
            builder.Clear();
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

const char* const LodQuadMesh = "pluginglueOGRE_TestApp/InstanceQuadLod.mesh";
const char* const LevelQuadMesh = "pluginglueOGRE_TestApp/InstanceLevelQuad.mesh";
const char* const LevelMaterials[ 2 ] = { "pluginglueOGRE_TestApp/InstanceCutOut", "pluginglueOGRE_TestApp/InstanceLevelCutOut" };

/** One triangle of the quad as the index data of a level of detail */
Ogre::IndexData*
MakeTriangle( UInt16 a, UInt16 b, UInt16 c )
{GUCEF_TRACE;

    Ogre::IndexData* data = OGRE_NEW Ogre::IndexData();
    data->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 3, Ogre::HBU_GPU_ONLY );
    const UInt16 indices[ 3 ] = { a, b, c };
    data->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
    data->indexStart = 0;
    data->indexCount = 3;
    return data;
}

/**
 *  The red quad with three levels of the screen ratio strategy: level 0 the quad, level 1 its lower right triangle (below
 *  the diagonal y = x), level 2 its upper left triangle; level 1 from the value 'lod1', level 2 from 'lod2'
 */
Ogre::MeshPtr
MakeLodQuad( Float32 lod1, Float32 lod2 )
{GUCEF_TRACE;

    if ( Ogre::MeshManager::getSingleton().resourceExists( LodQuadMesh, TestGroup ) )
        Ogre::MeshManager::getSingleton().remove( LodQuadMesh, TestGroup );
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( QuadMesh, TestGroup )->clone( LodQuadMesh, TestGroup );
    mesh->_setLodInfo( 3 );
    Ogre::MeshLodUsage usage;
    usage.userValue = lod1;
    mesh->_setLodUsage( 1, usage );
    usage.userValue = lod2;
    mesh->_setLodUsage( 2, usage );
    mesh->_setSubMeshLodFaceList( 0, 1, MakeTriangle( 0, 1, 2 ) );
    mesh->_setSubMeshLodFaceList( 0, 2, MakeTriangle( 0, 2, 3 ) );
    mesh->setLodStrategy( Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** The screen ratio value of the LOD quad at a world position, for the camera of a test scene */
Float32
LodValueAt( const CTestScene& scene, const Ogre::MeshPtr& mesh, const Ogre::Vector3& position )
{GUCEF_TRACE;

    const Ogre::Camera* camera = scene.sceneManager->getCamera( "camera" );
    const Ogre::Matrix4& projection = camera->getProjectionMatrix();
    const Float32 d2 = ( position - Ogre::Vector3( 0.0f, 0.0f, CameraDistance ) ).squaredLength();
    return TPartition::ComputeScreenRatio( mesh->getBoundingSphereRadius(), d2, projection[ 0 ][ 0 ], projection[ 1 ][ 1 ] );
}

/*-------------------------------------------------------------------------*/

/** The part of a square of the plane z = 0 (centre x, y, half size) seen red, one sample per pixel */
Float32
RedFraction( const CTestScene& scene, Float32 x, Float32 y, Float32 halfSize )
{GUCEF_TRACE;

    const Float32 pixel = 2.0f * CameraDistance * tanf( 0.5f * FieldOfView ) / (Float32) scene.height;
    const Int32 steps = (Int32) ( halfSize / pixel );
    UInt32 red = 0, all = 0;
    for ( Int32 i=-steps; i<=steps; ++i )
    {
        for ( Int32 j=-steps; j<=steps; ++j )
        {
            ++all;
            if ( scene.SeesRed( x + i * pixel, y + j * pixel ) )
                ++red;
        }
    }
    return 0 == all ? 0.0f : (Float32) red / (Float32) all;
}

/*-------------------------------------------------------------------------*/

void
TestPerInstanceLod( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Per instance level of detail: three instances in one cell at 5, 20 and 60 metres draw levels 0, 1 and 2 of a mesh with the screen ratio strategy, one level per instance on the GPU" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceLod", 320, 240 );
            const Float32 origin[ 3 ] = { -100.0f, -100.0f, -140.0f };
            const Float32 planeX[ 3 ] = { -6.0f, 0.0f, 6.0f };
            const Float32 distances[ 3 ] = { 5.0f, 20.0f, 60.0f };
            Float32 values[ 3 ];
            Ogre::MeshPtr mesh = MakeLodQuad( 1.0f, 0.5f );
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float32 factor = distances[ i ] / CameraDistance;
                values[ i ] = LodValueAt( scene, mesh, Ogre::Vector3( planeX[ i ] * factor, 0.0f, CameraDistance - distances[ i ] ) );
            }
            // the boundaries half way (geometric) between the values of the instances
            mesh = MakeLodQuad( sqrtf( values[ 0 ] * values[ 1 ] ), sqrtf( values[ 1 ] * values[ 2 ] ) );

            TBuilder builder;
            builder.SetCellSize( 256.0f );
            TBatchFile::SBatch batch;
            batch.name = "lod";
            batch.mesh = LodQuadMesh;
            for ( UInt32 i=0; i<3; ++i )
                batch.origin[ i ] = origin[ i ];
            for ( UInt32 i=0; i<3; ++i )
            {
                // unscaled: the scale would cancel the distance in the value
                const Float32 factor = distances[ i ] / CameraDistance;
                AddInstance( batch, planeX[ i ] * factor - origin[ 0 ], -origin[ 1 ], CameraDistance - distances[ i ] - origin[ 2 ] );
            }
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
            ASSERT_TRUE( 1 == builder.GetObjectCount() );
            scene.Draw();

            const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
            TCellObject* object = builder.GetBuiltObject( 0, 0, instances );
            ASSERT_TRUE( GUCEF_NULL != object );
            if ( GUCEF_NULL == object )
                throw std::exception();
            ASSERT_TRUE( 3 == object->GetLodCount() && object->IsLodPerInstance() );
            TCellObject::TUInt32Vector counts;
            object->GetLodInstanceCounts( counts );
            ASSERT_TRUE( 3 == counts.size() );
            if ( 3 == counts.size() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: per instance LOD counts " << counts[ 0 ] << " " << counts[ 1 ] << " " << counts[ 2 ] );
                ASSERT_TRUE( 1 == counts[ 0 ] && 1 == counts[ 1 ] && 1 == counts[ 2 ] );
            }

            // a point of each triangle: lower right ( 0.5, -0.5 ) and upper left ( -0.5, 0.5 ) of the quad
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float32 offset = 0.5f * CameraDistance / distances[ i ];
                const bool lowerRight = scene.SeesRed( planeX[ i ] + offset, -offset );
                const bool upperLeft = scene.SeesRed( planeX[ i ] - offset, offset );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: instance at " << distances[ i ] << " m: lower right " << lowerRight << ", upper left " << upperLeft );
                ASSERT_TRUE( lowerRight == ( 2 != i ) );
                ASSERT_TRUE( upperLeft == ( 1 != i ) );
            }
            builder.Clear();
            Ogre::MeshManager::getSingleton().remove( LodQuadMesh, TestGroup );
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

/** The red quad with a level that is a mesh of its own: a green quad ("InstanceLevelQuad") that is cut out by its opacity, from the value 'lod1' */
Ogre::MeshPtr
MakeLevelMeshQuad( Float32 lod1 )
{GUCEF_TRACE;

    Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
    if ( meshes.resourceExists( LodQuadMesh, TestGroup ) )
        meshes.remove( LodQuadMesh, TestGroup );
    if ( !meshes.resourceExists( LevelQuadMesh, TestGroup ) )
    {
        for ( UInt32 m=0; m<2; ++m )
        {
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( QuadMaterial, TestGroup )->clone( LevelMaterials[ m ], true, TestGroup );
            Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
            pass->setAlphaRejectSettings( Ogre::CMPF_GREATER, 100 );
        }
        Ogre::ManualObject quad( "levelquad" );
        quad.begin( LevelMaterials[ 1 ], Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
        const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
        for ( UInt32 i=0; i<4; ++i )
        {
            quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
            quad.colour( 0.0f, 1.0f, 0.0f, 1.0f );
        }
        quad.triangle( 0, 1, 2 );
        quad.triangle( 0, 2, 3 );
        quad.end();
        quad.convertToMesh( LevelQuadMesh, TestGroup );
    }
    Ogre::MeshPtr mesh = meshes.getByName( QuadMesh, TestGroup )->clone( LodQuadMesh, TestGroup );
    mesh->getSubMesh( 0 )->setMaterialName( LevelMaterials[ 0 ], TestGroup );
    mesh->_setLodInfo( 2 );
    Ogre::MeshLodUsage usage;
    usage.userValue = lod1;
    usage.manualName = LevelQuadMesh;
    mesh->_setLodUsage( 1, usage );
    mesh->setLodStrategy( Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** The pixels that are red, green and both: a pixel of two levels at once or of none */
void
CountLevelPixels( const CTestScene& scene, UInt32& red, UInt32& green, Float32& middle )
{GUCEF_TRACE;

    red = green = 0;
    Float64 sum = 0.0;
    for ( size_t i=0; i<scene.pixels.size(); i+=4 )
    {
        const bool isRed = scene.pixels[ i ] > 200, isGreen = scene.pixels[ i + 1 ] > 200;
        red += isRed ? 1 : 0;
        green += isGreen ? 1 : 0;
        if ( isRed || isGreen )
            sum += (Float64) ( ( i / 4 ) % scene.width );
    }
    middle = red + green > 0 ? (Float32) ( sum / ( red + green ) ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
TestLevelMeshes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level meshes: an instance fades from its mesh to a level that is a mesh of its own, every pixel shows one of the two, and both bend alike in the wind" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceLevelMesh", 320, 240 );
            const Ogre::Vector3 position( 0.0f, 0.0f, CameraDistance - 10.0f );
            const Float32 band = TCellObject::DefaultLevelMeshDitherBand;
            const Float32 value = LodValueAt( scene, MakeLevelMeshQuad( 1.0f ), position );
            TBatchFile::SBatch batch;
            batch.name = "levels";
            batch.mesh = LodQuadMesh;
            AddInstance( batch, position.x, position.y, position.z );
            TBatchFile::ComputeOriginAndBounds( batch );
            UInt32 whole = 0;
            Float32 last = 1.0f;
            // the boundary moves past the instance in 41 steps: the part of the band goes from above 1 to below 0
            for ( UInt32 step=0; step<=40; ++step )
            {
                const Float32 part = 1.1f - 0.03f * step;
                MakeLevelMeshQuad( value / ( 1.0f + part * band ) );
                TBuilder builder;
                CORE::CString problem;
                ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem, true ) );
                ASSERT_TRUE( 1 == builder.GetObjectCount() && 0 == builder.GetPlacedEntityCount() );
                const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
                TCellObject* object = builder.GetBuiltObject( 0, 0, instances );
                ASSERT_TRUE( GUCEF_NULL != object && 2 == object->GetLodCount() && 1 == object->GetShadowLevel() && object->GetSway() > 0.0f );
                scene.Draw();
                UInt32 red = 0, green = 0;
                Float32 middle = 0.0f;
                CountLevelPixels( scene, red, green, middle );
                if ( 0 == step )
                {
                    whole = red;
                    ASSERT_TRUE( whole > 1000 && 0 == green );
                }
                const Float32 shown = (Float32) red / (Float32) whole;
                const Float32 asked = part < 0.0f ? 0.0f : ( part > 1.0f ? 1.0f : part );
                if ( red + green != whole || fabsf( shown - asked ) > 0.01f || last - shown > 0.04f )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: level meshes at " << part << " of the band: " << red << " + " << green << " of " << whole << " pixels" );
                    ERRORHERE;
                }
                last = shown;
                builder.Clear();
            }

            // the wind
            PLUGINGLUE::OGRE::CWindSettings& wind = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetWindSettings();
            const Float32 strength = wind.GetStrength();
            Float32 middles[ 2 ][ 2 ];
            for ( UInt32 blows=0; blows<2; ++blows )
            {
                wind.SetStrength( 0 == blows ? 0.0f : 20.0f );
                for ( UInt32 level=0; level<2; ++level )
                {
                    MakeLevelMeshQuad( 0 == level ? 0.01f * value : 100.0f * value );
                    TBuilder builder;
                    CORE::CString problem;
                    ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem, true ) );
                    scene.Draw();
                    UInt32 red = 0, green = 0;
                    CountLevelPixels( scene, red, green, middles[ blows ][ level ] );
                    ASSERT_TRUE( 0 == ( 0 == level ? green : red ) && red + green > 1000 );
                    builder.Clear();
                }
            }
            wind.SetStrength( strength );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: the middle of the levels in the wind " << middles[ 1 ][ 0 ] << " and " << middles[ 1 ][ 1 ] << ", without it " << middles[ 0 ][ 0 ] );
            ASSERT_TRUE( fabsf( middles[ 1 ][ 0 ] - middles[ 1 ][ 1 ] ) < 0.05f && fabsf( middles[ 1 ][ 0 ] - middles[ 0 ][ 0 ] ) > 1.0f && middles[ 0 ][ 0 ] == middles[ 0 ][ 1 ] );
            Ogre::MeshManager::getSingleton().remove( LodQuadMesh, TestGroup );
            Ogre::MeshManager::getSingleton().remove( LevelQuadMesh, TestGroup );
            for ( UInt32 m=0; m<2; ++m )
                Ogre::MaterialManager::getSingleton().remove( LevelMaterials[ m ], TestGroup );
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
TestLodDither( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level of detail dither: an instance half way into the band above a level boundary draws half the pixels of each level in complementary patterns; without a band it draws one level whole" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/InstanceLodDither", 320, 240 );
            const Float32 band = 0.2f;
            const Ogre::Vector3 position( 0.0f, 0.0f, CameraDistance - 10.0f );
            Ogre::MeshPtr mesh = MakeLodQuad( 1.0f, 0.5f );
            const Float32 value = LodValueAt( scene, mesh, position );
            // level 1 from value / ( 1 + band / 2 ): the instance is half way into the band, level 2 far below
            mesh = MakeLodQuad( value / ( 1.0f + 0.5f * band ), 0.01f * value );

            TBatchFile::SBatch batch;
            batch.name = "dither";
            batch.mesh = LodQuadMesh;
            AddInstance( batch, position.x, position.y, position.z );
            TBatchFile::ComputeOriginAndBounds( batch );
            CORE::CString problem;
            // the quad covers plane -2..2; the upper left triangle has only level 0, the lower right both levels
            const Float32 window = 0.4f;
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                TBuilder builder;
                builder.SetLodDitherBand( 0 == pass ? 0.0f : band );
                ASSERT_TRUE( builder.Build( *scene.sceneManager, *scene.batchNode, batch, TestGroup, problem ) );
                scene.Draw();
                const Float32 upperLeft = RedFraction( scene, -1.0f, 1.0f, window );
                const Float32 lowerRight = RedFraction( scene, 1.0f, -1.0f, window );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstanceBatchBuilder tests: LOD dither band " << builder.GetLodDitherBand() << ": upper left " << upperLeft << " red, lower right " << lowerRight << " red" );
                ASSERT_TRUE( lowerRight > 0.99f );
                if ( 0 == pass )
                {
                    ASSERT_TRUE( upperLeft > 0.99f );
                    ASSERT_FALSE( GeneratedVertexProgramHas( "pluginglueOGRE_TestApp/InstanceQuad/instanced1/dither", "GUCEF_InstanceCull" ) );
                }
                else
                {
                    ASSERT_TRUE( upperLeft > 0.35f && upperLeft < 0.65f );
                    ASSERT_TRUE( GeneratedVertexProgramHas( "pluginglueOGRE_TestApp/InstanceQuad/instanced1/dither", "GUCEF_InstanceCull" ) );
                }
                builder.Clear();
            }
            Ogre::MeshManager::getSingleton().remove( LodQuadMesh, TestGroup );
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
    TestLodSelection();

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
        TestPerInstanceRange();
        TestTransformScriptAndPlainTransform();
        TestInstanceAttributes();
        TestPerInstanceLod();
        TestLevelMeshes();
        TestLodDither();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/

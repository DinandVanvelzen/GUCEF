/*
 *  AssetWorkbenchStageOGRE_TestApp: Test application for the stage backend of the asset workbench on Ogre 1.x (AssetWorkbenchStageOGRE)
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

#include <limits>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#include "AssetWorkbenchLib_CIStageObject.h"
#include "AssetWorkbenchLib_CIStageModel.h"
#include "AssetWorkbenchLib_CIStageScene.h"
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#include "AssetWorkbenchLib_CIStageLineSet.h"
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#include "AssetWorkbenchLib_CStageCapabilities.h"
#include "AssetWorkbenchLib_CStageCameraState.h"
#include "AssetWorkbenchLib_CStageContentInfo.h"
#include "AssetWorkbenchLib_CStageSceneTree.h"
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#include "AssetWorkbenchLib_CStageVertexColours.h"
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#include "AssetWorkbenchLib_SMeshStatistics.h"
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchLib_CTextureView.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_CBlockDecoder.h"

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchStageSeamOgre.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

bool
SameVertices( const TStageLineVertexVector& neutral, const COgreWorkbenchStage::TLineVertexVector& stage )
{
    if ( neutral.size() != stage.size() )
        return false;
    for ( size_t i=0; i<neutral.size(); ++i )
    {
        if ( neutral[ i ].x != stage[ i ].x || neutral[ i ].y != stage[ i ].y || neutral[ i ].z != stage[ i ].z ||
             neutral[ i ].r != stage[ i ].r || neutral[ i ].g != stage[ i ].g || neutral[ i ].b != stage[ i ].b )
            return false;
    }
    return true;
}

/** The same box for both line helpers: the neutral box and the one of the stage */
bool
BoxLinesAgree( Float32 x0, Float32 y0, Float32 z0, Float32 x1, Float32 y1, Float32 z1, UInt32& segments )
{
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box( MATH::CTPoint3D< Float32 >( x0, y0, z0 ), MATH::CTPoint3D< Float32 >( x1, y1, z1 ) );
    TStageLineVertexVector neutral;
    CStageLineBuilder::AddBoxLines( neutral, box, 1.0f, 0.55f, 0.1f );

    Ogre::AxisAlignedBox ogreBox( x0, y0, z0, x1, y1, z1 );
    COgreWorkbenchStage::TLineVertexVector stage;
    COgreWorkbenchStage::AddBoxLines( stage, ogreBox, 1.0f, 0.55f, 0.1f );
    segments = (UInt32) ( neutral.size() / 2 );
    return SameVertices( neutral, stage );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestLineHelpers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage line helpers: the box lines are the vertices of the AddBoxLines of the stage (also for a flat, a null and an infinite box), the grid and the axes are the lines the stage draws" )
    try
    {
        UInt32 segments = 0;
        ASSERT_TRUE( BoxLinesAgree( -1.0f, -2.0f, -3.0f, 4.0f, 5.0f, 6.0f, segments ) && 12 == segments );
        ASSERT_TRUE( BoxLinesAgree( 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, segments ) && 12 == segments );
        ASSERT_TRUE( BoxLinesAgree( 2.5f, -0.5f, 1.0f, 2.5f, 7.5f, 1.0f, segments ) && 12 == segments );

        // a null box and an infinite box have no lines in either
        TStageLineVertexVector lines;
        CStageLineBuilder::AddBoxLines( lines, GEOMETRY::CTAxisAlignedBox3D< Float32 >(), 1.0f, 1.0f, 1.0f );
        ASSERT_TRUE( lines.empty() );
        COgreWorkbenchStage::TLineVertexVector stageLines;
        COgreWorkbenchStage::AddBoxLines( stageLines, Ogre::AxisAlignedBox(), 1.0f, 1.0f, 1.0f );
        ASSERT_TRUE( stageLines.empty() );
        const Float32 infinity = std::numeric_limits< Float32 >::infinity();
        CStageLineBuilder::AddBoxLines( lines, GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( -infinity, -1.0f, -1.0f ), MATH::CTPoint3D< Float32 >( infinity, 1.0f, 1.0f ) ), 1.0f, 1.0f, 1.0f );
        ASSERT_TRUE( lines.empty() );
        COgreWorkbenchStage::AddBoxLines( stageLines, Ogre::AxisAlignedBox( Ogre::AxisAlignedBox::EXTENT_INFINITE ), 1.0f, 1.0f, 1.0f );
        ASSERT_TRUE( stageLines.empty() );

        // lines are appended to what is there
        CStageLineBuilder::AddLine( lines, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f, 0.1f, 0.2f, 0.3f );
        CStageLineBuilder::AddBoxLines( lines, GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTPoint3D< Float32 >( 1.0f, 1.0f, 1.0f ) ), 1.0f, 1.0f, 1.0f );
        ASSERT_TRUE( 2 + 24 == lines.size() && 3.0f == lines[ 1 ].z && 0.3f == lines[ 1 ].b );

        // the grid: 8 cells on either side, the two middle lines left out, every fifth line lighter
        TStageLineVertexVector grid;
        CStageLineBuilder::AddGridLines( grid, 2.0f, (UInt32) CStageLineBuilder::DefaultGridHalfCells );
        ASSERT_TRUE( 64 == grid.size() );
        UInt32 light = 0;
        for ( size_t i=0; i<grid.size(); i+=2 )
        {
            const SStageLineVertex& from = grid[ i ];
            const SStageLineVertex& to = grid[ i + 1 ];
            ASSERT_TRUE( 0.0f == from.y && 0.0f == to.y );
            ASSERT_TRUE( from.r == from.g && from.g == from.b && to.r == from.r );
            if ( from.z == to.z )
            {
                // along x at a z that is a multiple of the cell size, not the middle line
                ASSERT_TRUE( -16.0f == from.x && 16.0f == to.x && 0.0f != from.z && 16.0f >= from.z && -16.0f <= from.z );
            }
            else
            {
                ASSERT_TRUE( from.x == to.x && -16.0f == from.z && 16.0f == to.z && 0.0f != from.x );
            }
            if ( 0.48f == from.r )
            {
                ++light;
            }
            else
            {
                ASSERT_TRUE( 0.30f == from.r );
            }
        }
        ASSERT_TRUE( 4 == light );  // the lines 5 and -5, along x and along z
        ASSERT_TRUE( -16.0f == grid[ 0 ].z && 0.30f == grid[ 0 ].r );   // the first line is the one at -8 cells

        // the axes: x red, z blue, y green and half as long
        TStageLineVertexVector axes;
        CStageLineBuilder::AddAxesLines( axes, 2.0f, 8 );
        ASSERT_TRUE( 6 == axes.size() );
        ASSERT_TRUE( -16.0f == axes[ 0 ].x && 16.0f == axes[ 1 ].x && 0.75f == axes[ 0 ].r );
        ASSERT_TRUE( -16.0f == axes[ 2 ].z && 16.0f == axes[ 3 ].z && 0.8f == axes[ 2 ].b );
        ASSERT_TRUE( 0.0f == axes[ 4 ].y && 8.0f == axes[ 5 ].y && 0.8f == axes[ 5 ].g );

        // no cells, no grid lines
        TStageLineVertexVector none;
        CStageLineBuilder::AddGridLines( none, 1.0f, 0 );
        ASSERT_TRUE( none.empty() );

        // the visibility masks are those of the stage
        ASSERT_TRUE( COgreWorkbenchStage::GetCaptureMask( false ) == CStageVisibilityMask::GetCaptureMask( false ) );
        ASSERT_TRUE( COgreWorkbenchStage::GetCaptureMask( true ) == CStageVisibilityMask::GetCaptureMask( true ) );
        ASSERT_TRUE( (UInt32) COgreWorkbenchStage::VISIBILITY_GRID == (UInt32) STAGEVISIBILITY_GRID );
        ASSERT_TRUE( (UInt32) COgreWorkbenchStage::VISIBILITY_AXES == (UInt32) STAGEVISIBILITY_AXES );
        ASSERT_TRUE( (UInt32) COgreWorkbenchStage::VISIBILITY_BOUNDS == (UInt32) STAGEVISIBILITY_BOUNDS );
        ASSERT_TRUE( (UInt32) COgreWorkbenchStage::VISIBILITY_OVERLAY == (UInt32) STAGEVISIBILITY_OVERLAY );
        ASSERT_TRUE( (UInt32) COgreWorkbenchStage::VISIBILITY_BACKGROUNDIMAGE == (UInt32) STAGEVISIBILITY_BACKGROUNDIMAGE );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageSeamOgreTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageSeam" );

    TestLineHelpers();
}

/*-------------------------------------------------------------------------*/

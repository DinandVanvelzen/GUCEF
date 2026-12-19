/*
 *  assetcookerOGRENEXT_TestApp: tests of the small types and the order of the vertices of cooked meshes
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
#include <string.h>
#include <algorithm>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreMesh2.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextReadMesh.h"
#include "TestOgreNextVertices.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef GUCEF::vector< UInt32 > TNodes;

const Float32 DegreesPerRadian = 57.29578f;

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
NamesOfMaterials( const CAssetScene& scene )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    for ( size_t m=0; m<scene.materials.size(); ++m )
        names.push_back( "pack/" + scene.materials[ m ].name );
    return names;
}

/*-------------------------------------------------------------------------*/

/** Cooks the first mesh of the scene to a file; 'profile' is null for a cooker that is not told one */
bool
CookMesh( const COgreNextCookEnvironment& environment, const CAssetScene& scene, const CCookProfile* profile, const CORE::CString& path, CConversionReport& report )
{GUCEF_TRACE;

    const CMaterialPlanTable plans( scene, report );
    CMeshCooker cooker( environment, scene, plans, report );
    if ( GUCEF_NULL != profile )
        cooker.SetProfile( *profile );
    return cooker.Build( 0, "ball/Ball.mesh", NamesOfMaterials( scene ), "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes() ) && cooker.Save( path );
}

/*-------------------------------------------------------------------------*/

/** Vertices that the hardware transforms per triangle */
Float32
GetMissRatio( const GUCEF::vector< UInt32 >& indices, UInt32 vertexCount )
{GUCEF_TRACE;

    return indices.empty() ? 1000.0f : (Float32) CIndexOrderOptimiser::GetCacheMisses( indices, vertexCount ) * 3.0f / (Float32) indices.size();
}

/*-------------------------------------------------------------------------*/

Float32
AngleBetween( const Ogre::Vector3& a, const Ogre::Vector3& b )
{GUCEF_TRACE;

    return a.crossProduct( b ).length() * DegreesPerRadian + ( a.dotProduct( b ) < 0.0f ? 180.0f : 0.0f );
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestPackedFrame( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertices: the normal and tangent are one quaternion with the direction, tangent and handedness of the source, and texture coordinates have 16 bits" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildBumpyScene( scene, "work/mesh/bumps.png", 12, 0.0f, 1.0f );
        CCookProfile profile;
        ASSERT_TRUE( profile.packVertices && profile.optimiseIndices );
        profile.optimiseIndices = false;
        CConversionReport report;
        report.SelectAsset( "ball" );
        ASSERT_TRUE( CookMesh( environment, scene, GUCEF_NULL, "work/mesh/BallPlain.mesh", report ) );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_INFO, "packed" ) );
        ASSERT_TRUE( CookMesh( environment, scene, &profile, "work/mesh/BallPacked.mesh", report ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "packed" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh plain( environment, "work/mesh/BallPlain.mesh" );
        const CTestOgreNextReadMesh packed( environment, "work/mesh/BallPacked.mesh" );
        ASSERT_TRUE( plain.Get() && packed.Get() && plain.GetVertexCount( 0 ) == packed.GetVertexCount( 0 ) && plain.GetIndices( 0 ) == packed.GetIndices( 0 ) );
        if ( plain.Get() && packed.Get() && plain.GetVertexCount( 0 ) == packed.GetVertexCount( 0 ) )
        {
            ASSERT_TRUE( plain.GetFloats( 0, Ogre::VES_POSITION ) == packed.GetFloats( 0, Ogre::VES_POSITION ) );
            const GUCEF::vector< Float32 > normals = plain.GetFloats( 0, Ogre::VES_NORMAL );
            const GUCEF::vector< Float32 > tangents = plain.GetFloats( 0, Ogre::VES_TANGENT );
            const GUCEF::vector< Float32 > uvs = plain.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES );
            const size_t n = plain.GetVertexCount( 0 );
            GUCEF::vector< UInt8 > frames, packedUvs;
            Ogre::VertexElementType type = Ogre::VET_FLOAT1;
            ASSERT_TRUE( packed.GetElement( 0, Ogre::VES_NORMAL, 0, type, frames ) && Ogre::VET_SHORT4_SNORM == type && n * 8 == frames.size() );
            ASSERT_FALSE( packed.HasElement( 0, Ogre::VES_TANGENT ) );
            ASSERT_TRUE( packed.GetElement( 0, Ogre::VES_TEXTURE_COORDINATES, 0, type, packedUvs ) && Ogre::VET_USHORT2_NORM == type && n * 4 == packedUvs.size() );
            ASSERT_TRUE( n * 3 == normals.size() && n * 4 == tangents.size() && n * 2 == uvs.size() );
            if ( n * 8 == frames.size() && n * 4 == packedUvs.size() && n * 3 == normals.size() && n * 4 == tangents.size() && n * 2 == uvs.size() )
            {
                Float32 normalError = 0.0f, tangentError = 0.0f, uvError = 0.0f;
                UInt32 left = 0, right = 0, wrongHands = 0;
                for ( size_t v=0; v<n; ++v )
                {
                    Int16 q[ 4 ];
                    memcpy( q, &frames[ v * 8 ], sizeof( q ) );
                    const Ogre::Quaternion frame( q[ 3 ] / 32767.0f, q[ 0 ] / 32767.0f, q[ 1 ] / 32767.0f, q[ 2 ] / 32767.0f );
                    normalError = std::max( normalError, AngleBetween( frame.xAxis(), Ogre::Vector3( normals[ v*3 ], normals[ v*3+1 ], normals[ v*3+2 ] ) ) );
                    tangentError = std::max( tangentError, AngleBetween( frame.yAxis(), Ogre::Vector3( tangents[ v*4 ], tangents[ v*4+1 ], tangents[ v*4+2 ] ) ) );
                    if ( tangents[ v*4+3 ] < 0.0f )
                        ++left;
                    else
                        ++right;
                    if ( 0 == q[ 3 ] || ( q[ 3 ] < 0 ) != ( tangents[ v*4+3 ] < 0.0f ) )
                        ++wrongHands;
                    UInt16 uv[ 2 ];
                    memcpy( uv, &packedUvs[ v * 4 ], sizeof( uv ) );
                    for ( size_t c=0; c<2; ++c )
                        uvError = std::max( uvError, fabsf( uv[ c ] / 65535.0f - uvs[ v*2+c ] ) );
                }
                ASSERT_TRUE( normalError < 0.02f );
                ASSERT_TRUE( tangentError < 0.2f );
                ASSERT_TRUE( left > 0 && right > 0 && 0 == wrongHands );
                ASSERT_TRUE( uvError <= 0.51f / 65535.0f );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestVertexColours( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertices: colours that tint the base colour are in the mesh, colours that are data and nothing reads are left out with a report item, both for lit and for unlit materials" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        for ( UInt32 variant=0; variant<4; ++variant )
        {
            const bool tint = 0 != ( variant & 1 );
            CAssetScene scene;
            BuildBumpyScene( scene, "work/mesh/bumps.png", 4, 0.0f, 1.0f );
            scene.materials[ 0 ].unlit = variant > 1;
            CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
            subMesh.colours.assign( subMesh.GetVertexCount() * 4, 0.5f );
            subMesh.coloursAreBaseColour = tint;
            CConversionReport report;
            report.SelectAsset( "ball" );
            const CORE::CString path = "work/mesh/BallColour" + CORE::UInt32ToString( variant ) + ".mesh";
            ASSERT_TRUE( CookMesh( environment, scene, GUCEF_NULL, path, report ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "do not belong to the base colour" ) != tint );
            PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
            const CTestOgreNextReadMesh read( environment, path );
            ASSERT_TRUE( read.Get() && read.HasElement( 0, Ogre::VES_DIFFUSE ) == tint );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPackedTextureCoordinates( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertices: texture coordinates below 0 have signed 16 bits and those of a repeated texture stay floats" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        const Float32 ranges[ 2 ][ 2 ] = { { -1.0f, 0.75f }, { 0.0f, 6.0f } };
        const Ogre::VertexElementType types[ 2 ] = { Ogre::VET_SHORT2_SNORM, Ogre::VET_FLOAT2 };
        CCookProfile profile;
        profile.optimiseIndices = false;
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene;
            BuildBumpyScene( scene, "work/mesh/bumps.png", 4, ranges[ r ][ 0 ], ranges[ r ][ 1 ] );
            CConversionReport report;
            report.SelectAsset( "ball" );
            const CORE::CString path = "work/mesh/BallRange" + CORE::UInt32ToString( r ) + ".mesh";
            ASSERT_TRUE( CookMesh( environment, scene, &profile, path, report ) );
            PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
            const CTestOgreNextReadMesh read( environment, path );
            GUCEF::vector< UInt8 > data;
            Ogre::VertexElementType type = Ogre::VET_FLOAT1;
            ASSERT_TRUE( read.Get() && read.GetElement( 0, Ogre::VES_TEXTURE_COORDINATES, 0, type, data ) && types[ r ] == type );
            if ( 0 == r && data.size() >= 4 )
            {
                // the first vertex is at the far end of the mirrored coordinate and the start of the other one
                Int16 uv[ 2 ];
                memcpy( uv, &data[ 0 ], sizeof( uv ) );
                ASSERT_TRUE( IsNearValue( uv[ 0 ] / 32767.0f, 0.75f ) && -32767 == uv[ 1 ] );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPackedWeights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertices: the bone weights of a skinned mesh have 16 bits and a sum of one, and stay with their bones" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets.clear();
        scene.meshes[ 0 ].subMeshes[ 1 ].morphTargets.clear();
        CConversionReport report;
        report.SelectAsset( "hero" );
        const CMaterialPlanTable plans( scene, report );
        CSkeletonCooker skeleton( scene, report );
        ASSERT_TRUE( skeleton.Build( 0, "rig/Hero.skeleton" ) );
        CCookProfile profile;
        profile.optimiseIndices = false;
        CMeshCooker cooker( environment, scene, plans, report );
        cooker.SetProfile( profile );
        ASSERT_TRUE( cooker.Build( 0, "rig/Packed.mesh", NamesOfMaterials( scene ), "pack/default", skeleton.GetSkeleton(), TNodes( 1, 7 ) ) && cooker.Save( "work/mesh/HeroPacked.mesh" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, "work/mesh/HeroPacked.mesh" );
        ASSERT_TRUE( read.Get() && read.Get()->getNumSubMeshes() >= 1 );
        if ( read.Get() && read.Get()->getNumSubMeshes() >= 1 )
        {
            GUCEF::vector< UInt8 > weights, bones;
            Ogre::VertexElementType type = Ogre::VET_FLOAT1;
            ASSERT_TRUE( read.GetElement( 0, Ogre::VES_BLEND_WEIGHTS, 0, type, weights ) && Ogre::VET_USHORT4_NORM == type );
            ASSERT_TRUE( read.GetElement( 0, Ogre::VES_BLEND_INDICES, 0, type, bones ) && Ogre::VET_UBYTE4 == type );
            const Ogre::SubMesh::IndexMap& map = read.Get()->getSubMesh( 0 )->mBlendIndexToBoneIndexMap;
            const size_t n = read.GetVertexCount( 0 );
            ASSERT_TRUE( n > 4 && n * 8 == weights.size() && n * 4 == bones.size() && !map.empty() );
            if ( n > 4 && n * 8 == weights.size() && n * 4 == bones.size() )
            {
                bool complete = true;
                for ( size_t v=0; v<n; ++v )
                {
                    UInt16 values[ 4 ];
                    memcpy( values, &weights[ v * 8 ], sizeof( values ) );
                    complete = complete && 65535 == (UInt32) values[ 0 ] + values[ 1 ] + values[ 2 ] + values[ 3 ];
                    for ( size_t i=0; i<4; ++i )
                        complete = complete && bones[ v * 4 + i ] < map.size();
                }
                ASSERT_TRUE( complete );
                UInt16 strongest = 0;
                memcpy( &strongest, &weights[ 0 ], sizeof( strongest ) );
                ASSERT_TRUE( IsNearValue( strongest / 65535.0f, 0.3f ) && 0 == map[ bones[ 0 ] ] && 2 == map[ bones[ 16 ] ] );
            }
        }
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOrder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertices: equal vertices are one except at the mirror line of the texture, and the triangles of the mesh and of its levels are ordered for the vertex cache" )
    try
    {
        const UInt32 n = 24;
        CAssetScene scene;
        BuildBumpyScene( scene, "work/mesh/bumps.png", n, 0.0f, 1.0f );
        CCookProfile keepsOrder;
        keepsOrder.optimiseIndices = false;
        CConversionReport report;
        report.SelectAsset( "ball" );
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        const CCookProfile profile;
        ASSERT_TRUE( CookMesh( environment, scene, &keepsOrder, "work/mesh/BallLoose.mesh", report ) );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_INFO, "ordered for the vertex cache" ) );

        const CMaterialPlanTable plans( scene, report );
        CMeshCooker cooker( environment, scene, plans, report );
        cooker.SetProfile( profile );
        GUCEF::ASSETCOOKER::OGRECOMMON::CLodTable::TLevelVector levels;
        GUCEF::ASSETCOOKER::OGRECOMMON::CLodLevel level;
        level.SetScreenRelativeHeight( 0.5f );
        level.SetReduction( 0.5f );
        levels.push_back( level );
        cooker.SetReductionTable( levels, "proportional", 1.0f );
        ASSERT_TRUE( cooker.Build( 0, "ball/Ball.mesh", NamesOfMaterials( scene ), "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes() ) && cooker.Save( "work/mesh/BallOrdered.mesh" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "ordered for the vertex cache" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh loose( environment, "work/mesh/BallLoose.mesh" );
        const CTestOgreNextReadMesh ordered( environment, "work/mesh/BallOrdered.mesh" );
        ASSERT_TRUE( loose.Get() && ordered.Get() );
        if ( loose.Get() && ordered.Get() )
        {
            // the vertices of the mirror line are there twice
            ASSERT_TRUE( ( n + 2 ) * ( n + 1 ) == ordered.GetVertexCount( 0 ) );
            const GUCEF::vector< UInt32 > before = loose.GetIndices( 0 );
            const GUCEF::vector< UInt32 > after = ordered.GetIndices( 0 );
            ASSERT_TRUE( before.size() == after.size() );
            ASSERT_TRUE( GetMissRatio( after, ordered.GetVertexCount( 0 ) ) < 0.8f && GetMissRatio( before, loose.GetVertexCount( 0 ) ) >= GetMissRatio( after, ordered.GetVertexCount( 0 ) ) );
            ASSERT_TRUE( 2 == ordered.Get()->getNumLodLevels() );
            if ( 2 == ordered.Get()->getNumLodLevels() )
            {
                const GUCEF::vector< UInt32 > second = ordered.GetIndices( 0, 1 );
                ASSERT_TRUE( !second.empty() && second.size() < after.size() );
                ASSERT_TRUE( GetMissRatio( second, ordered.GetVertexCount( 0 ) ) < 1.0f );
                bool inRange = true;
                for ( size_t i=0; i<second.size(); ++i )
                    inRange = inRange && second[ i ] < ordered.GetVertexCount( 0 );
                ASSERT_TRUE( inRange );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextVertexTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Vertices" );

    TestPackedFrame();
    TestVertexColours();
    TestPackedTextureCoordinates();
    TestPackedWeights();
    TestOrder();
}

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL_TestApp: Tests of the groom reader, converter and the hair root binding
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

#include <string.h>
#include <math.h>

#include "gucef_test_framework.h"
#include "AssetConverterLib_CHairRootBinder.h"
#include "assetpluginUNREAL_CUnrealGroomConverter.h"
#include "TestUnrealGroom.h"

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Writes the little endian hair description layout */
class CHairDescriptionWriter
{
    public:
    GUCEF::vector< UInt8 > bytes;

    void Int( Int32 value ) { const UInt8* p = reinterpret_cast< const UInt8* >( &value ); bytes.insert( bytes.end(), p, p + 4 ); }
    void Float( Float32 value ) { const UInt8* p = reinterpret_cast< const UInt8* >( &value ); bytes.insert( bytes.end(), p, p + 4 ); }
    void Text( const char* text ) { const Int32 n = (Int32) strlen( text ) + 1; Int( n ); bytes.insert( bytes.end(), text, text + n ); }

    /** An attribute of floats or ints (type 1 vec3, 2 vec2, 3 float, 4 int32) */
    void Values( const char* name, UInt32 type, UInt32 components, const Float32* floats, const Int32* ints, UInt32 count )
    {
        Text( name ); Int( (Int32) type ); Int( 1 ); Int( (Int32) count ); Int( 1 );
        Int( 1 ); Int( (Int32) ( 4 * components ) ); Int( (Int32) count );
        for ( UInt32 i=0; i<count * components; ++i )
        {
            if ( GUCEF_NULL != floats )
                Float( floats[ i ] );
            else
                Int( ints[ i ] );
        }
        for ( UInt32 c=0; c<components; ++c )
            Int( 0 );       // default value
        Int( 0 );           // flags
    }

    /** An attribute of names (type 6) */
    void Names( const char* name, const char* const* values, UInt32 count )
    {
        Text( name ); Int( 6 ); Int( 1 ); Int( (Int32) count ); Int( 1 );
        Int( 1 ); Int( (Int32) count );
        for ( UInt32 i=0; i<count; ++i )
            Text( values[ i ] );
        Text( "None" );
        Int( 0 );
    }
};

/** 3 strands: 2 points (group 0), 3 points (group 0, guide), 2 points (group 1); basis and curve type as given */
void
WriteHairDescription( CHairDescriptionWriter& w, const char* basis, const char* curve )
{
    const Float32 positions[ 21 ] = { 0,0,0, 0,0,1,  1,0,0, 1,0,1, 1,0,2,  2,0,0, 2,0,1 };
    const Float32 widths[ 7 ] = { 0.01f, 0.02f, 0.03f, 0.04f, 0.05f, 0.06f, 0.07f };
    const Float32 colours[ 21 ] = { 0.1f,0.2f,0.3f, 0,0,0, 0,0,0, 0,0,0, 0,0,0, 0,0,0, 0.4f,0.5f,0.6f };
    const Int32 counts[ 3 ] = { 2, 3, 2 };
    const Int32 groupIds[ 3 ] = { 0, 0, 1 };
    const Int32 guides[ 3 ] = { 0, 1, 0 };
    const Int32 ids[ 3 ] = { 7, 8, 9 };
    const Float32 rootUVs[ 6 ] = { 0.25f, 0.5f, 0.75f, 1.0f, 0.0f, 0.125f };
    const char* const groupNames[ 3 ] = { "front", "front", "back" };
    const char* const bases[ 3 ] = { basis, basis, basis };
    const char* const curves[ 3 ] = { curve, curve, curve };
    w.Int( 7 ); w.Int( 3 );
    w.Int( 7 ); w.Int( 3 );
    w.Values( "position", 1, 3, positions, GUCEF_NULL, 7 );
    w.Values( "groom_width", 3, 1, widths, GUCEF_NULL, 7 );
    w.Values( "groom_color", 1, 3, colours, GUCEF_NULL, 7 );
    w.Int( 3 ); w.Int( 8 );
    w.Values( "vertexcount", 4, 1, GUCEF_NULL, counts, 3 );
    w.Names( "groom_basis_type", bases, 3 );
    w.Names( "groom_curve_type", curves, 3 );
    w.Values( "groom_group_id", 4, 1, GUCEF_NULL, groupIds, 3 );
    w.Names( "groom_group_name", groupNames, 3 );
    w.Values( "groom_guide", 4, 1, GUCEF_NULL, guides, 3 );
    w.Values( "groom_id", 4, 1, GUCEF_NULL, ids, 3 );
    w.Values( "groom_root_uv", 2, 2, rootUVs, GUCEF_NULL, 3 );
    w.Int( 1 ); w.Int( 0 );
}

/** Two triangles in the plane z = 0 over the unit square; vertex 0, 1 on joint 0, vertex 2, 3 on joint 1 */
void
MakeSquare( ASSETCONVERTER::CAssetSubMesh& mesh, Float32 dx )
{
    const Float32 positions[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    mesh.positions.assign( positions, positions + 12 );
    for ( UInt32 v=0; v<4; ++v )
        mesh.positions[ v * 3 ] += dx;
    mesh.indices.assign( indices, indices + 6 );
    mesh.influencesPerVertex = 1;
    const UInt32 joints[ 4 ] = { 0, 0, 1, 1 };
    mesh.joints.assign( joints, joints + 4 );
    mesh.weights.assign( 4, 1.0f );
}

bool
IsNear( Float32 a, Float32 b )
{
    return fabs( a - b ) < 1e-5f;
}

}

/*-------------------------------------------------------------------------*/

void
PerformUnrealGroomTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Groom: hair description of 3 strands in 2 groups with guides, root UVs and colours" )
        try
        {
            CHairDescriptionWriter w;
            WriteHairDescription( w, "NoBasis", "Linear" );
            CUnrealGroomReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size(), error ) );
            ASSERT_TRUE( 7 == reader.GetVertexCount() && 3 == reader.GetStrandCount() );
            ASSERT_TRUE( 21 == reader.GetPositions().size() && IsNear( reader.GetPositions()[ 14 ], 2.0f ) );
            ASSERT_TRUE( 7 == reader.GetWidths().size() && IsNear( reader.GetWidths()[ 6 ], 0.07f ) );
            ASSERT_TRUE( 21 == reader.GetColours().size() && IsNear( reader.GetColours()[ 20 ], 0.6f ) );
            ASSERT_TRUE( 3 == reader.GetStrandVertexCounts()[ 1 ] && 1 == reader.GetStrandGroupIds()[ 2 ] && 1 == reader.GetStrandGuides()[ 1 ] );
            ASSERT_TRUE( 6 == reader.GetRootUVs().size() && IsNear( reader.GetRootUVs()[ 5 ], 0.125f ) );
            ASSERT_TRUE( 3 == reader.GetStrandGroupNames().size() && "back" == reader.GetStrandGroupNames()[ 2 ] );
            ASSERT_TRUE( 1 == reader.GetBasisTypes().size() && 1 == reader.GetBasisTypes().count( "NoBasis" ) && 1 == reader.GetCurveTypes().count( "Linear" ) );
            ASSERT_TRUE( 1 == reader.GetIgnoredAttributes().size() && "strand/groom_id" == reader.GetIgnoredAttributes()[ 0 ] );

            // damaged forms: cut off, a trailing byte, a wrong vertex count per strand
            ASSERT_FALSE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size() - 3, error ) );
            CHairDescriptionWriter longer;
            WriteHairDescription( longer, "NoBasis", "Linear" );
            longer.bytes.push_back( 0 );
            ASSERT_FALSE( reader.ReadHairDescription( &longer.bytes[ 0 ], longer.bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "follow the attributes" ) >= 0 );
            CHairDescriptionWriter wrongCount;
            WriteHairDescription( wrongCount, "NoBasis", "Linear" );
            wrongCount.bytes[ 0 ] = 8;
            ASSERT_FALSE( reader.ReadHairDescription( &wrongCount.bytes[ 0 ], wrongCount.bytes.size(), error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Groom: Bezier curves of variable order are refused by name" )
        try
        {
            CHairDescriptionWriter w;
            WriteHairDescription( w, "BezierBasis", "VariableOrder" );
            CUnrealGroomReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size(), error ) );
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            Int32 groomIndex = 0;
            ASSERT_FALSE( CUnrealGroomConverter::AddGroom( reader, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, scene, report, groomIndex ) );
            ASSERT_TRUE( -1 == groomIndex && scene.grooms.empty() );
            ASSERT_TRUE( CUnrealGroomConverter::GeometryTypeOf( "EGroomGeometryType::Cards" ) == "cards" && CUnrealGroomConverter::GeometryTypeOf( "EGroomGeometryType::Other" ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Hair root binder: closest triangle, barycentrics, blended weights and template transfer" )
        try
        {
            ASSETCONVERTER::CAssetSubMesh target;
            MakeSquare( target, 0.0f );
            ASSETCONVERTER::CHairRootBinder binder;
            CORE::CString problem;
            ASSERT_TRUE( binder.SetTarget( target, GUCEF_NULL, problem ) );
            // (0.75, 0.25, 0.5) lies over triangle 0 at barycentrics (0.25, 0.5, 0.25), 0.5 above it
            const Float32 points[ 3 ] = { 0.75f, 0.25f, 0.5f };
            ASSETCONVERTER::CHairRootBinder::TFloatVector roots( points, points + 3 );
            ASSETCONVERTER::CHairRootBinder::TUInt32Vector triangles, joints;
            ASSETCONVERTER::CHairRootBinder::TFloatVector bary, weights, moved, distances;
            ASSERT_TRUE( binder.Bind( roots, 2, triangles, bary, joints, weights, moved, distances, problem ) );
            ASSERT_TRUE( 0 == triangles[ 0 ] && IsNear( bary[ 0 ], 0.25f ) && IsNear( bary[ 1 ], 0.5f ) && IsNear( bary[ 2 ], 0.25f ) );
            ASSERT_TRUE( 0 == joints[ 0 ] && IsNear( weights[ 0 ], 0.75f ) && 1 == joints[ 1 ] && IsNear( weights[ 1 ], 0.25f ) );
            ASSERT_TRUE( IsNear( distances[ 0 ], 0.5f ) && IsNear( moved[ 2 ], 0.5f ) );

            // a source of the same topology 2 units along x: the point is carried by the frame of its triangle
            ASSETCONVERTER::CAssetSubMesh source;
            MakeSquare( source, -2.0f );
            const Float32 onSource[ 3 ] = { -1.25f, 0.25f, 0.5f };
            roots.assign( onSource, onSource + 3 );
            ASSERT_TRUE( binder.SetTarget( target, &source, problem ) );
            ASSERT_TRUE( binder.Bind( roots, 2, triangles, bary, joints, weights, moved, distances, problem ) );
            ASSERT_TRUE( IsNear( moved[ 0 ], 0.75f ) && IsNear( moved[ 1 ], 0.25f ) && IsNear( moved[ 2 ], 0.5f ) );

            // refusals: another topology, a target without influences
            ASSETCONVERTER::CAssetSubMesh other;
            MakeSquare( other, 0.0f );
            other.indices.resize( 3 );
            ASSERT_FALSE( binder.SetTarget( target, &other, problem ) );
            other.influencesPerVertex = 0;
            ASSERT_FALSE( binder.SetTarget( other, GUCEF_NULL, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

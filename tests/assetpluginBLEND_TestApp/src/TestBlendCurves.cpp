/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginBLEND_CBlendMetaballMesher.h"
#include "gucefVECTORGFX_CGfxGlobal.h"
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#include "TestBlendHelpers.h"
#include "TestBlendCurves.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

const Int32 CurveObjectType = 2;

/** A file with objects: the curve structs are added to its SDNA, the file is written and imported */
class CCurveFile
{
    public:

    CCurveFile( const CORE::CString& folder )
        : m_folder( folder )
        , m_builder( CTestBlendOptions() )
        , m_objects()
    {
        MakeWorkFolder( folder );
        CTestSdna& sdna = m_builder.File().GetSdna();
        sdna.AddStruct( "BPoint", "float vec[4]; float tilt; float weight; char f1; char _pad1; short hide; float radius;" );
        sdna.AddStruct( "Nurb", "Nurb *next; Nurb *prev; short type; short mat_nr; short hide; short flag; int pntsu; int pntsv; short resolu; short resolv; short orderu; short orderv; short flagu; short flagv; float *knotsu; float *knotsv; BPoint *bp; BezTriple *bezt;" );
        sdna.AddStruct( "MetaElem", "MetaElem *next; MetaElem *prev; short type; short flag; float x; float y; float z; float quat[4]; float expx; float expy; float expz; float rad; float s;" );
        sdna.AddStruct( "MetaBall", "ID id; ListBase elems; Material **mat; short totcol; float wiresize; float rendersize; float thresh;" );
        sdna.AddStruct( "Curve", "ID id; ListBase nurb; Object *bevobj; Object *taperobj; Material **mat; short type; short bevresol; short totcol; int flag; float ext1; float ext2; short resolu; short resolu_ren; short twist_mode; char bevel_mode; char taper_radius_mode; float bevfac1; float bevfac2; char *str; int len; int len_wchar; CharInfo *strinfo; TextBox *tb; int totbox; VFont *vfont; VFont *vfontb; VFont *vfonti; VFont *vfontbi; float fsize; float spacing; float linedist; float shear; float wordspace; float xof; float yof; char spacemode; char align_y;" );
        sdna.AddStruct( "CharInfo", "short kern; short mat_nr; char flag; char _pad[3];" );
        sdna.AddStruct( "TextBox", "float x; float y; float w; float h;" );
        sdna.AddStruct( "VFont", "ID id; char name[1024]; PackedFile *packedfile;" );
    }

    CTestBlendBuilder& Builder( void ) { return m_builder; }

    UInt64 AddObject( const CORE::CString& name, Int32 type = 0, UInt64 data = 0 )
    {
        m_objects.push_back( m_builder.AddObject( name, type, data, 0 ) );
        return m_objects.back();
    }

    CTestStruct Struct( const char* name )
    {
        return CTestStruct( m_builder.File().GetSdna(), name, m_builder.GetOptions().isLittleEndian );
    }

    /** A spline of control points (x y z w radius per point), as a poly or NURBS spline of the type and flags */
    CTestStruct PointSpline( Int32 type, Int32 flagu, Int32 order, Int32 resolution, const GUCEF::vector< Float32 >& points )
    {
        GUCEF::vector< CTestStruct > entries;
        for ( size_t p=0; p+4<points.size(); p+=5 )
        {
            CTestStruct point = Struct( "BPoint" );
            point.Floats( "vec", &points[ p ], 4 ).Float( "radius", points[ p + 4 ] );
            entries.push_back( point );
        }
        CTestStruct spline = Struct( "Nurb" );
        spline.Int( "type", type ).Int( "flagu", flagu ).Int( "orderu", order ).Int( "pntsu", (Int64) entries.size() ).Int( "pntsv", 1 ).Int( "resolu", resolution );
        spline.Pointer( "bp", m_builder.File().AddStructs( "DATA", entries ) );
        return spline;
    }

    /** A Bezier spline of knots (x y z with the handles left and right of it at -1 and +1 along x) */
    CTestStruct BezierSpline( Int32 flagu, Int32 resolution, const GUCEF::vector< Float32 >& keys )
    {
        GUCEF::vector< CTestStruct > entries;
        for ( size_t p=0; p+2<keys.size(); p+=3 )
        {
            const Float32 vec[ 9 ] = { keys[ p ] - 1.0f, keys[ p + 1 ], keys[ p + 2 ], keys[ p ], keys[ p + 1 ], keys[ p + 2 ], keys[ p ] + 1.0f, keys[ p + 1 ], keys[ p + 2 ] };
            CTestStruct point = Struct( "BezTriple" );
            point.Floats( "vec", vec, 9 ).Float( "radius", 1.0 );
            entries.push_back( point );
        }
        CTestStruct spline = Struct( "Nurb" );
        spline.Int( "type", 1 ).Int( "flagu", flagu ).Int( "pntsu", (Int64) entries.size() ).Int( "pntsv", 1 ).Int( "resolu", resolution );
        spline.Pointer( "bezt", m_builder.File().AddStructs( "DATA", entries ) );
        return spline;
    }

    /** The Curve data with the splines as its list; 'flags' is Curve.flag */
    UInt64 AddCurve( const CORE::CString& name, GUCEF::vector< CTestStruct >& splines, Float32 extrude, Float32 depth, Int32 bevelResolution, Int32 flags = 1, UInt64 taperObject = 0 )
    {
        UInt64 last = 0;
        const UInt64 first = m_builder.AddList( "DATA", splines, last );
        CTestStruct curve = m_builder.IdStruct( "Curve", "CU", name );
        curve.Pointer( "nurb.first", first ).Pointer( "nurb.last", last );
        curve.Pointer( "taperobj", taperObject );
        curve.Float( "ext1", extrude ).Float( "ext2", depth ).Int( "bevresol", bevelResolution ).Int( "flag", flags ).Float( "bevfac2", 1.0 );
        return m_builder.File().AddStruct( "CU", curve );
    }

    /** A metaball with one element per entry of 'elements' (type, x, y, z, expx, rad, s) */
    UInt64 AddMetaball( const CORE::CString& name, const GUCEF::vector< Float32 >& elements, Float32 renderSize, Float32 threshold )
    {
        GUCEF::vector< CTestStruct > entries;
        for ( size_t e=0; e+6<elements.size(); e+=7 )
        {
            CTestStruct element = Struct( "MetaElem" );
            const Float32 quat[ 4 ] = { 1, 0, 0, 0 };
            element.Int( "type", (Int64) elements[ e ] ).Float( "x", elements[ e + 1 ] ).Float( "y", elements[ e + 2 ] ).Float( "z", elements[ e + 3 ] ).Floats( "quat", quat, 4 );
            element.Float( "expx", elements[ e + 4 ] ).Float( "expy", 1.0 ).Float( "expz", 1.0 ).Float( "rad", elements[ e + 5 ] ).Float( "s", elements[ e + 6 ] );
            entries.push_back( element );
        }
        UInt64 last = 0;
        const UInt64 first = m_builder.AddList( "DATA", entries, last );
        CTestStruct ball = m_builder.IdStruct( "MetaBall", "MB", name );
        ball.Pointer( "elems.first", first ).Pointer( "elems.last", last );
        ball.Float( "rendersize", renderSize ).Float( "wiresize", 0.4f ).Float( "thresh", threshold );
        return m_builder.File().AddStruct( "MB", ball );
    }

    /** A VFont with the bytes of a font file packed in it, or the name of an external file, or the built-in marker */
    UInt64 AddFont( const CORE::CString& name, const CORE::CString& fontName, const GUCEF::vector< UInt8 >* packed )
    {
        CTestStruct font = m_builder.IdStruct( "VFont", "VF", name );
        font.Text( "name", fontName );
        if ( GUCEF_NULL != packed )
        {
            CTestStruct file = Struct( "PackedFile" );
            file.Int( "size", (Int64) packed->size() );
            CTestBytes content( m_builder.GetOptions().isLittleEndian );
            content.Raw( &(*packed)[ 0 ], (UInt32) packed->size() );
            file.Pointer( "data", m_builder.File().AddBlock( "DATA", CORE::CString::Empty, packed->size(), content.GetBytes() ) );
            font.Pointer( "packedfile", m_builder.File().AddStruct( "DATA", file ) );
        }
        return m_builder.File().AddStruct( "VF", font );
    }

    /** The Curve data of a text object: the string (UTF-8), one flag byte and material slot per character, and the layout values */
    UInt64 AddText( const CORE::CString& name, const CORE::CString& text, UInt64 font, Float32 extrude, Float32 depth, Int32 bevelResolution, Int32 flags, const GUCEF::vector< Int32 >* slots = GUCEF_NULL, Int32 align = 0, Float32 shear = 0.0f, Float32 spacing = 1.0f, Float32 fontSize = 1.0f )
    {
        const UInt32 byteCount = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
        CTestBytes content( m_builder.GetOptions().isLittleEndian );
        content.Raw( reinterpret_cast< const UInt8* >( text.C_String() ), byteCount + 1 );
        const UInt64 str = m_builder.File().AddBlock( "DATA", CORE::CString::Empty, byteCount + 1, content.GetBytes() );
        const UInt32 length = text.Length();
        GUCEF::vector< CTestStruct > infos;
        for ( UInt32 c=0; c<=length; ++c )
        {
            CTestStruct info = Struct( "CharInfo" );
            info.Int( "mat_nr", NULL != slots && c < slots->size() ? (*slots)[ c ] : 0 );
            infos.push_back( info );
        }
        CTestStruct box = Struct( "TextBox" );
        CTestStruct curve = m_builder.IdStruct( "Curve", "CU", name );
        curve.Pointer( "str", str ).Int( "len", (Int64) byteCount ).Int( "len_wchar", (Int64) length );
        curve.Pointer( "strinfo", m_builder.File().AddStructs( "DATA", infos ) ).Pointer( "tb", m_builder.File().AddStruct( "DATA", box ) ).Int( "totbox", 1 );
        curve.Pointer( "vfont", font );
        curve.Float( "fsize", fontSize ).Float( "spacing", spacing ).Float( "linedist", 1.0 ).Float( "wordspace", 1.0 ).Float( "shear", shear );
        curve.Int( "spacemode", align );
        curve.Float( "ext1", extrude ).Float( "ext2", depth ).Int( "bevresol", bevelResolution ).Int( "flag", flags ).Float( "bevfac2", 1.0 );
        return m_builder.File().AddStruct( "CU", curve );
    }

    bool Import( CAssetScene& scene, CConversionReport& report )
    {
        CORE::CDynamicBuffer bytes;
        FinishScene( m_builder, m_objects, bytes );
        return WriteAndImport( m_folder, bytes, scene, report );
    }

    private:

    CORE::CString m_folder;
    CTestBlendBuilder m_builder;
    TAddressVector m_objects;
};

const CAssetSubMesh*
SubMeshOf( const CAssetScene& scene, Int32 node )
{
    if ( node < 0 || scene.nodes[ (size_t) node ].mesh < 0 )
        return GUCEF_NULL;
    const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ (size_t) node ].mesh ];
    return mesh.subMeshes.empty() ? GUCEF_NULL : &mesh.subMeshes[ 0 ];
}

/** The largest absolute value of component 'axis' of the vertices whose x lies within [ lowX, highX ] */
Float32
ExtentAt( const CAssetSubMesh& sub, UInt32 axis, Float32 lowX, Float32 highX )
{
    Float32 extent = 0.0f;
    for ( size_t v=0; v+2<sub.positions.size(); v+=3 )
        if ( sub.positions[ v ] >= lowX && sub.positions[ v ] <= highX && fabsf( sub.positions[ v + axis ] ) > extent )
            extent = fabsf( sub.positions[ v + axis ] );
    return extent;
}

Float32
MaximumOf( const CAssetSubMesh& sub, UInt32 axis )
{
    Float32 value = sub.positions[ axis ];
    for ( size_t v=0; v+2<sub.positions.size(); v+=3 )
        value = sub.positions[ v + axis ] > value ? sub.positions[ v + axis ] : value;
    return value;
}

Float32
MinimumOf( const CAssetSubMesh& sub, UInt32 axis )
{
    Float32 value = sub.positions[ axis ];
    for ( size_t v=0; v+2<sub.positions.size(); v+=3 )
        value = sub.positions[ v + axis ] < value ? sub.positions[ v + axis ] : value;
    return value;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestBlendCurveArray( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Array fitted to a curve: the number of copies is the length of the first spline of the curve, times the scale of the curve object, divided by the step" )
    try
    {
        CCurveFile file( "curvearray" );
        CTestBlendBuilder& builder = file.Builder();
        const Float32 noRotation[ 3 ] = { 0, 0, 0 }, one[ 3 ] = { 1, 1, 1 }, two[ 3 ] = { 2, 2, 2 }, origin[ 3 ] = { 0, 0, 0 };

        // a poly spline of length 5 along x, as an object of scale 1 and as an object of scale 2
        const Float32 points[ 10 ] = { 0, 0, 0, 1, 1,  5, 0, 0, 1, 1 };
        GUCEF::vector< CTestStruct > splines;
        splines.push_back( file.PointSpline( 0, 0, 4, 12, GUCEF::vector< Float32 >( points, points + 10 ) ) );
        const UInt64 curveData = file.AddCurve( "PathCurve", splines, 0.0f, 0.0f, 0, 0 );
        const UInt64 path = file.AddObject( "Path", CurveObjectType, curveData );
        const UInt64 bigPath = file.AddObject( "BigPath", CurveObjectType, curveData );
        builder.PlaceObject( path, origin, noRotation, 1, one );
        builder.PlaceObject( bigPath, origin, noRotation, 1, two );

        const UInt64 cube = builder.AddMesh( "Cube", CTestMeshData::Cube() );
        const char* const names[ 2 ] = { "Fence", "BigFence" };
        const UInt64 curves[ 2 ] = { path, bigPath };
        for ( UInt32 f=0; f<2; ++f )
        {
            const UInt64 fence = file.AddObject( names[ f ], 1, cube );
            CTestStruct array = file.Struct( "ArrayModifierData" );
            const Float32 step[ 3 ] = { 1.25f, 0.0f, 0.0f };
            array.Int( "modifier.type", 12 ).Int( "modifier.mode", 3 ).Int( "fit_type", 2 ).Int( "offset_type", 1 ).Floats( "offset", step, 3 ).Pointer( "curve_ob", curves[ f ] );
            builder.AddObjectModifier( fence, array );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        // 5 / 1.25 = 4 copies, 10 / 1.25 = 8 copies of the 12 triangles of the cube
        const Int32 fence = scene.FindNode( "Fence" ), bigFence = scene.FindNode( "BigFence" );
        REQUIRE( fence >= 0 && bigFence >= 0 && scene.nodes[ (size_t) fence ].mesh >= 0 && scene.nodes[ (size_t) bigFence ].mesh >= 0 );
        ASSERT_TRUE( 48 == scene.meshes[ (size_t) scene.nodes[ (size_t) fence ].mesh ].GetTriangleCount() );
        ASSERT_TRUE( 96 == scene.meshes[ (size_t) scene.nodes[ (size_t) bigFence ].mesh ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendCurveSweeps( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Curve objects: a round bevel of a poly spline, the extrude ribbon of a closed Bezier spline, the taper that replaces the radius, and a curve without geometry that keeps its splines in the extras" )
    try
    {
        CCurveFile file( "curvesweeps" );

        // a poly spline along x with a round bevel of depth 0.1 and resolution 2: a ring of 8 points at every spline point
        const Float32 polyPoints[ 15 ] = { 0, 0, 0, 1, 1,  1, 0, 0, 1, 1,  2, 0, 0, 1, 1 };
        GUCEF::vector< CTestStruct > polySplines;
        polySplines.push_back( file.PointSpline( 0, 0, 4, 12, GUCEF::vector< Float32 >( polyPoints, polyPoints + 15 ) ) );
        file.AddObject( "Tube", CurveObjectType, file.AddCurve( "TubeCurve", polySplines, 0.0f, 0.1f, 2 ) );

        // a closed Bezier spline of four knots extruded by 0.25: a ribbon of two points per path point
        const Float32 keys[ 12 ] = { 0, 0, 0,  4, 0, 0,  4, 4, 0,  0, 4, 0 };
        GUCEF::vector< CTestStruct > bezierSplines;
        bezierSplines.push_back( file.BezierSpline( 1, 4, GUCEF::vector< Float32 >( keys, keys + 12 ) ) );
        file.AddObject( "Ribbon", CurveObjectType, file.AddCurve( "RibbonCurve", bezierSplines, 0.25f, 0.0f, 0 ) );

        // a spline of two segments along x of length 4 with a taper that goes from 1 to 0.5 and replaces the radius
        const Float32 taperedPoints[ 15 ] = { 0, 0, 0, 1, 1,  2, 0, 0, 1, 1,  4, 0, 0, 1, 1 };
        GUCEF::vector< CTestStruct > taperedSplines;
        taperedSplines.push_back( file.PointSpline( 0, 0, 4, 12, GUCEF::vector< Float32 >( taperedPoints, taperedPoints + 15 ) ) );
        const Float32 taperShape[ 10 ] = { 0, 1, 0, 1, 1,  1, 0.5f, 0, 1, 1 };
        GUCEF::vector< CTestStruct > taperSplines;
        taperSplines.push_back( file.PointSpline( 0, 0, 4, 12, GUCEF::vector< Float32 >( taperShape, taperShape + 10 ) ) );
        const UInt64 taperData = file.AddCurve( "TaperCurve", taperSplines, 0.0f, 0.0f, 0 );
        const UInt64 taperObject = file.AddObject( "Taper", CurveObjectType, taperData );
        const UInt64 taperedData = file.AddCurve( "TaperedCurve", taperedSplines, 0.0f, 1.0f, 2, 1, taperObject );
        file.AddObject( "Tapered", CurveObjectType, taperedData );

        // a closed 2D spline without bevel or extrude: the fill is not made, the spline is in the extras
        GUCEF::vector< CTestStruct > squareSplines;
        const Float32 squarePoints[ 20 ] = { 0, 0, 0, 1, 1,  1, 0, 0, 1, 1,  1, 1, 0, 1, 1,  0, 1, 0, 1, 1 };
        squareSplines.push_back( file.PointSpline( 0, 1, 4, 12, GUCEF::vector< Float32 >( squarePoints, squarePoints + 20 ) ) );
        file.AddObject( "Flat", CurveObjectType, file.AddCurve( "FlatCurve", squareSplines, 0.0f, 0.0f, 0, 0 ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 tube = scene.FindNode( "Tube" );
        REQUIRE( tube >= 0 && NULL != SubMeshOf( scene, tube ) );
        const CAssetSubMesh& tubeMesh = *SubMeshOf( scene, tube );
        ASSERT_TRUE( 3 * 8 == tubeMesh.GetVertexCount() && 2 * 8 * 2 == tubeMesh.GetTriangleCount() );
        ASSERT_TRUE( Near( MinimumOf( tubeMesh, 0 ), 0.0f ) && Near( MaximumOf( tubeMesh, 0 ), 2.0f ) );
        ASSERT_TRUE( Near( MaximumOf( tubeMesh, 1 ), 0.1f ) && Near( MinimumOf( tubeMesh, 2 ), -0.1f ) );
        ASSERT_TRUE( tubeMesh.normals.size() == tubeMesh.positions.size() );
        ASSERT_TRUE( 0 != scene.nodes[ (size_t) tube ].extras.FindChild( "curve" ) );

        const Int32 ribbon = scene.FindNode( "Ribbon" );
        REQUIRE( ribbon >= 0 && NULL != SubMeshOf( scene, ribbon ) );
        const CAssetSubMesh& ribbonMesh = *SubMeshOf( scene, ribbon );
        ASSERT_TRUE( 16 * 2 == ribbonMesh.GetVertexCount() && 16 * 2 == ribbonMesh.GetTriangleCount() );
        ASSERT_TRUE( Near( MaximumOf( ribbonMesh, 2 ), 0.25f ) && Near( MinimumOf( ribbonMesh, 2 ), -0.25f ) );

        const Int32 tapered = scene.FindNode( "Tapered" );
        REQUIRE( tapered >= 0 && NULL != SubMeshOf( scene, tapered ) );
        const CAssetSubMesh& taperedMesh = *SubMeshOf( scene, tapered );
        ASSERT_TRUE( 3 * 8 == taperedMesh.GetVertexCount() );
        ASSERT_TRUE( Near( ExtentAt( taperedMesh, 1, -0.1f, 0.1f ), 1.0f, 1e-3f ) && Near( ExtentAt( taperedMesh, 1, 1.9f, 2.1f ), 0.75f, 1e-3f ) && Near( ExtentAt( taperedMesh, 1, 3.9f, 4.1f ), 0.5f, 1e-3f ) );

        const Int32 flat = scene.FindNode( "Flat" );
        REQUIRE( flat >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) flat ].mesh < 0 );
        const CORE::CDataNode* curve = scene.nodes[ (size_t) flat ].extras.FindChild( "curve" );
        REQUIRE( GUCEF_NULL != curve && GUCEF_NULL != curve->FindChild( "spline" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "filled in Blender" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNurbs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "NURBS splines: the end point clamped spline passes through its end points, and the weight of a control point pulls the curve towards it" )
    try
    {
        // quadratic, end point clamped, 9 samples (resolution 3 for 3 points): the sample at 0.5 is the middle of the curve
        const Float32 weights[ 2 ] = { 1.0f, 100.0f };
        Float32 height[ 2 ] = { 0.0f, 0.0f };
        for ( UInt32 w=0; w<2; ++w )
        {
            CCurveFile file( 0 == w ? "nurbsplain" : "nurbsweighted" );
            const Float32 points[ 15 ] = { 0, 0, 0, 1, 1,  1, 1, 0, weights[ w ], 1,  2, 0, 0, 1, 1 };
            GUCEF::vector< CTestStruct > splines;
            splines.push_back( file.PointSpline( 4, 2, 3, 3, GUCEF::vector< Float32 >( points, points + 15 ) ) );
            file.AddObject( "Arc", CurveObjectType, file.AddCurve( "ArcCurve", splines, 0.01f, 0.0f, 0 ) );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            const Int32 node = scene.FindNode( "Arc" );
            REQUIRE( node >= 0 && NULL != SubMeshOf( scene, node ) );
            const CAssetSubMesh& mesh = *SubMeshOf( scene, node );
            ASSERT_TRUE( 9 * 2 == mesh.GetVertexCount() );
            ASSERT_TRUE( Near( MinimumOf( mesh, 0 ), 0.0f, 1e-3f ) && Near( MaximumOf( mesh, 0 ), 2.0f, 1e-3f ) );
            height[ w ] = MaximumOf( mesh, 1 );
        }
        // B(0.5) = 0.5 w / ( 0.5 w + 0.5 ): 0.5 for weight 1, 0.99 for weight 100
        ASSERT_TRUE( Near( height[ 0 ], 0.5f, 1e-3f ) );
        ASSERT_TRUE( Near( height[ 1 ], 100.0f / 101.0f, 1e-3f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendModifierKinds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "A modifier is named by its struct: a mirror modifier with a type number that this version of Blender does not give a mirror is still a mirror" )
    try
    {
        CCurveFile file( "modifierkinds" );
        const UInt64 cube = file.Builder().AddMesh( "Cube", CTestMeshData::Cube() );
        const UInt64 mirrored = file.AddObject( "Mirrored", 1, cube );
        CTestStruct mirror = file.Struct( "MirrorModifierData" );
        mirror.Int( "modifier.type", 99 ).Int( "modifier.mode", 3 ).Int( "flag", 1 << 3 );
        file.Builder().AddObjectModifier( mirrored, mirror );
        const UInt64 plain = file.AddObject( "Plain", 1, cube );
        (void) plain;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        const Int32 mirroredNode = scene.FindNode( "Mirrored" ), plainNode = scene.FindNode( "Plain" );
        REQUIRE( mirroredNode >= 0 && plainNode >= 0 && NULL != SubMeshOf( scene, mirroredNode ) && NULL != SubMeshOf( scene, plainNode ) );
        ASSERT_TRUE( 2 * SubMeshOf( scene, plainNode )->GetTriangleCount() == SubMeshOf( scene, mirroredNode )->GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendMetaballs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Metaball objects: a ball is the surface where s * ( 1 - d^2 / r^2 )^3 equals the threshold with outward normals, a tube reaches its extent, and the family Meta, Meta.001 is one surface on the basis" )
    try
    {
        CCurveFile file( "metaballs" );
        const Int32 MetaballObjectType = 5;
        // a ball: s = 2, radius 2, threshold 0.6: ( 1 - d^2 / 4 )^3 = 0.3 at d = 1.1500
        const Float32 ballElement[ 7 ] = { 0, 0, 0, 0, 1, 2, 2 };
        GUCEF::vector< Float32 > ball( ballElement, ballElement + 7 );
        const UInt64 ballData = file.AddMetaball( "Ball", ball, 0.1f, 0.6f );
        file.AddObject( "Ball", MetaballObjectType, ballData );
        // a tube along x with an extent of 2: the ends are at 2 + 0.5750 for a radius of 1
        const Float32 tubeElement[ 7 ] = { 1, 0, 0, 0, 2, 1, 2 };
        GUCEF::vector< Float32 > tube( tubeElement, tubeElement + 7 );
        file.AddObject( "Tube", MetaballObjectType, file.AddMetaball( "Tube", tube, 0.1f, 0.6f ) );
        // a family: the basis and a member at x = 4, with a ball of their own
        file.AddObject( "Group", MetaballObjectType, file.AddMetaball( "Group", ball, 0.1f, 0.6f ) );
        const UInt64 member = file.AddObject( "Group.001", MetaballObjectType, file.AddMetaball( "Group.001", ball, 0.1f, 0.6f ) );
        const Float32 location[ 3 ] = { 4.0f, 0.0f, 0.0f };
        file.Builder().ObjectStruct( member ).Floats( "loc", location, 3 );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );

        const Int32 ballNode = scene.FindNode( "Ball" ), tubeNode = scene.FindNode( "Tube" ), groupNode = scene.FindNode( "Group" ), memberNode = scene.FindNode( "Group.001" );
        REQUIRE( ballNode >= 0 && tubeNode >= 0 && groupNode >= 0 && memberNode >= 0 && NULL != SubMeshOf( scene, ballNode ) );
        const CAssetSubMesh& sphere = *SubMeshOf( scene, ballNode );
        ASSERT_TRUE( sphere.GetVertexCount() > 200 && sphere.GetTriangleCount() > 400 && sphere.normals.size() == sphere.positions.size() );
        Float32 smallest = 100.0f, largest = 0.0f, worstNormal = 1.0f;
        for ( size_t v=0; v+2<sphere.positions.size(); v+=3 )
        {
            const Float32 d = sqrtf( sphere.positions[ v ] * sphere.positions[ v ] + sphere.positions[ v + 1 ] * sphere.positions[ v + 1 ] + sphere.positions[ v + 2 ] * sphere.positions[ v + 2 ] );
            smallest = d < smallest ? d : smallest;
            largest = d > largest ? d : largest;
            const Float32 along = ( sphere.positions[ v ] * sphere.normals[ v ] + sphere.positions[ v + 1 ] * sphere.normals[ v + 1 ] + sphere.positions[ v + 2 ] * sphere.normals[ v + 2 ] ) / d;
            worstNormal = along < worstNormal ? along : worstNormal;
        }
        ASSERT_TRUE( Near( smallest, 1.15f, 0.01f ) && Near( largest, 1.15f, 0.01f ) );
        ASSERT_TRUE( worstNormal > 0.99f );

        // every triangle faces out: the normal of the triangle points away from the centre
        UInt32 inward = 0;
        for ( size_t t=0; t+2<sphere.indices.size(); t+=3 )
        {
            const Float32* a = &sphere.positions[ (size_t) sphere.indices[ t ] * 3 ];
            const Float32* b = &sphere.positions[ (size_t) sphere.indices[ t + 1 ] * 3 ];
            const Float32* c = &sphere.positions[ (size_t) sphere.indices[ t + 2 ] * 3 ];
            const Float32 n[ 3 ] = { ( b[ 1 ] - a[ 1 ] ) * ( c[ 2 ] - a[ 2 ] ) - ( b[ 2 ] - a[ 2 ] ) * ( c[ 1 ] - a[ 1 ] ),
                                     ( b[ 2 ] - a[ 2 ] ) * ( c[ 0 ] - a[ 0 ] ) - ( b[ 0 ] - a[ 0 ] ) * ( c[ 2 ] - a[ 2 ] ),
                                     ( b[ 0 ] - a[ 0 ] ) * ( c[ 1 ] - a[ 1 ] ) - ( b[ 1 ] - a[ 1 ] ) * ( c[ 0 ] - a[ 0 ] ) };
            if ( n[ 0 ] * a[ 0 ] + n[ 1 ] * a[ 1 ] + n[ 2 ] * a[ 2 ] < 0.0f )
                ++inward;
        }
        ASSERT_TRUE( 0 == inward );

        REQUIRE( NULL != SubMeshOf( scene, tubeNode ) );
        const CAssetSubMesh& pill = *SubMeshOf( scene, tubeNode );
        ASSERT_TRUE( Near( MaximumOf( pill, 0 ), 2.575f, 0.012f ) && Near( MinimumOf( pill, 0 ), -2.575f, 0.012f ) && Near( MaximumOf( pill, 1 ), 0.575f, 0.012f ) );

        // the basis has both balls; the member has no mesh of its own
        REQUIRE( NULL != SubMeshOf( scene, groupNode ) );
        ASSERT_TRUE( NULL == SubMeshOf( scene, memberNode ) );
        const CAssetSubMesh& pair = *SubMeshOf( scene, groupNode );
        ASSERT_TRUE( Near( MinimumOf( pair, 0 ), -1.15f, 0.01f ) && Near( MaximumOf( pair, 0 ), 5.15f, 0.01f ) && pair.GetVertexCount() > 2 * sphere.GetVertexCount() - 20 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/


namespace {

/**
 *  A font for the tests: 'A' is a box of 0.5 by 0.7 ems with an advance of 0.6, 'H' is the same box with a hole of 0.2 by 0.3 ems,
 *  the space has an advance of 0.3 and no shape; the outlines run with Y down.
 */
class CBoxGlyphFont : public GUCEF::VECTORGFX::CGlyphOutlineFont
{
    public:

    virtual GUCEF::VECTORGFX::CGlyphFontMetrics GetMetrics( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF::VECTORGFX::CGlyphFontMetrics(); }
    virtual bool HasGlyph( UInt32 codePoint ) const GUCEF_VIRTUAL_OVERRIDE { return 'A' == codePoint || 'H' == codePoint || 32 == codePoint; }
    virtual Float64 GetKerning( UInt32, UInt32 ) const GUCEF_VIRTUAL_OVERRIDE { return 0.0; }

    virtual bool GetGlyph( UInt32 codePoint, GUCEF::VECTORGFX::CShapePath& outline, Float64& advance ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 32 == codePoint )
        {
            advance = 0.3;
            return true;
        }
        advance = 0.6;
        outline.MoveTo( 0.05, 0.0 ); outline.LineTo( 0.55, 0.0 ); outline.LineTo( 0.55, -0.7 ); outline.LineTo( 0.05, -0.7 ); outline.Close();
        if ( 'H' == codePoint )
        {
            outline.MoveTo( 0.2, -0.2 ); outline.LineTo( 0.2, -0.5 ); outline.LineTo( 0.4, -0.5 ); outline.LineTo( 0.4, -0.2 ); outline.Close();
        }
        return true;
    }
};

class CBoxGlyphExtractor : public GUCEF::VECTORGFX::CGlyphOutlineExtractor
{
    public:

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "blendtestboxes"; }
    virtual bool CanOpen( const CORE::CDynamicBuffer& data ) const GUCEF_VIRTUAL_OVERRIDE { return data.GetDataSize() >= 4 && 0 == memcmp( data.GetConstBufferPtr(), "BOXF", 4 ); }
    virtual GUCEF::VECTORGFX::TGlyphOutlineFontPtr Open( const CORE::CDynamicBuffer& ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF::VECTORGFX::TGlyphOutlineFontPtr( GUCEF_NEW CBoxGlyphFont() ); }
};

Float32
SurfaceArea( const CAssetSubMesh& sub, Float32 lowZ, Float32 highZ )
{
    Float32 area = 0.0f;
    for ( size_t t=0; t+2<sub.indices.size(); t+=3 )
    {
        const Float32* a = &sub.positions[ (size_t) sub.indices[ t ] * 3 ], *b = &sub.positions[ (size_t) sub.indices[ t + 1 ] * 3 ], *c = &sub.positions[ (size_t) sub.indices[ t + 2 ] * 3 ];
        if ( a[ 2 ] < lowZ || a[ 2 ] > highZ || b[ 2 ] < lowZ || b[ 2 ] > highZ || c[ 2 ] < lowZ || c[ 2 ] > highZ )
            continue;
        area += 0.5f * ( ( b[ 0 ] - a[ 0 ] ) * ( c[ 1 ] - a[ 1 ] ) - ( c[ 0 ] - a[ 0 ] ) * ( b[ 1 ] - a[ 1 ] ) );
    }
    return area;
}

}

static void
TestBlendText( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Text objects: Blender layout of lines, spacing and alignment, the holes of a glyph, extrusion and round bevel, the built-in font and missing fonts are reported" )
    try
    {
        CBoxGlyphExtractor extractor;
        GUCEF::VECTORGFX::CGlyphOutlineRegistry& registry = GUCEF::VECTORGFX::CGfxGlobal::Instance()->GetGlyphOutlineRegistry();
        REQUIRE( registry.RegisterExtractor( &extractor ) );
        try
        {
            CCurveFile file( "textobjects" );
            GUCEF::vector< UInt8 > fontBytes;
            fontBytes.push_back( 'B' ); fontBytes.push_back( 'O' ); fontBytes.push_back( 'X' ); fontBytes.push_back( 'F' );
            const UInt64 font = file.AddFont( "BoxFont", "//box.ttf", &fontBytes );

            // two lines at size 2: "AA" and "A"; flat, the front only
            file.AddObject( "Flat", 4, file.AddText( "FlatText", "AA\nA", font, 0.0f, 0.0f, 0, 2, GUCEF_NULL, 0, 0.0f, 1.0f, 2.0f ) );
            // a glyph with a hole
            file.AddObject( "Hole", 4, file.AddText( "HoleText", "H", font, 0.0f, 0.0f, 0, 2 ) );
            // extruded by 0.25 with a front and a back
            file.AddObject( "Extruded", 4, file.AddText( "ExtrudedText", "A", font, 0.25f, 0.0f, 0, 6 ) );
            // extruded by 0.2 with a round bevel of depth 0.1 at resolution 1
            file.AddObject( "Beveled", 4, file.AddText( "BeveledText", "A", font, 0.2f, 0.1f, 1, 6 ) );
            // centred, with a space between two letters and a shear of 0.5
            file.AddObject( "Centered", 4, file.AddText( "CenteredText", "A A", font, 0.0f, 0.0f, 0, 2, GUCEF_NULL, 1, 0.5f ) );
            // the two letters have different material slots: two submeshes
            GUCEF::vector< Int32 > slots;
            slots.push_back( 0 ); slots.push_back( 1 );
            file.AddObject( "Slots", 4, file.AddText( "SlotsText", "AA", font, 0.0f, 0.0f, 0, 2, &slots ) );
            // the built-in font has no data in the file; an external font that is not in the pack
            file.AddObject( "Builtin", 4, file.AddText( "BuiltinText", "A", file.AddFont( "Bfont", "<builtin>", GUCEF_NULL ), 0.0f, 0.0f, 0, 2 ) );
            file.AddObject( "Missing", 4, file.AddText( "MissingText", "A", file.AddFont( "Gone", "//gone.ttf", GUCEF_NULL ), 0.0f, 0.0f, 0, 2 ) );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

            const Int32 flat = scene.FindNode( "Flat" );
            REQUIRE( flat >= 0 && NULL != SubMeshOf( scene, flat ) );
            const CAssetSubMesh& flatMesh = *SubMeshOf( scene, flat );
            ASSERT_TRUE( 12 == flatMesh.GetVertexCount() && 6 == flatMesh.GetTriangleCount() );
            ASSERT_TRUE( Near( MinimumOf( flatMesh, 0 ), 0.1f ) && Near( MaximumOf( flatMesh, 0 ), 2.3f ) );
            ASSERT_TRUE( Near( MinimumOf( flatMesh, 1 ), -2.0f ) && Near( MaximumOf( flatMesh, 1 ), 1.4f ) && Near( MaximumOf( flatMesh, 2 ), 0.0f ) && Near( MinimumOf( flatMesh, 2 ), 0.0f ) );
            ASSERT_TRUE( Near( SurfaceArea( flatMesh, -1.0f, 1.0f ), 3.0f * 1.0f * 1.4f, 1e-3f ) );

            const Int32 hole = scene.FindNode( "Hole" );
            REQUIRE( hole >= 0 && NULL != SubMeshOf( scene, hole ) );
            const CAssetSubMesh& holeMesh = *SubMeshOf( scene, hole );
            ASSERT_TRUE( 8 == holeMesh.GetVertexCount() && 8 == holeMesh.GetTriangleCount() );
            ASSERT_TRUE( Near( SurfaceArea( holeMesh, -1.0f, 1.0f ), 0.5f * 0.7f - 0.2f * 0.3f, 1e-4f ) );

            const Int32 extruded = scene.FindNode( "Extruded" );
            REQUIRE( extruded >= 0 && NULL != SubMeshOf( scene, extruded ) );
            const CAssetSubMesh& extrudedMesh = *SubMeshOf( scene, extruded );
            ASSERT_TRUE( 2 * 4 + 4 * 2 == extrudedMesh.GetVertexCount() && 2 * 2 + 4 * 2 == extrudedMesh.GetTriangleCount() );
            ASSERT_TRUE( Near( MaximumOf( extrudedMesh, 2 ), 0.25f ) && Near( MinimumOf( extrudedMesh, 2 ), -0.25f ) && Near( MaximumOf( extrudedMesh, 0 ), 0.55f ) );

            const Int32 beveled = scene.FindNode( "Beveled" );
            REQUIRE( beveled >= 0 && NULL != SubMeshOf( scene, beveled ) );
            const CAssetSubMesh& beveledMesh = *SubMeshOf( scene, beveled );
            ASSERT_TRUE( 2 * 4 + 4 * 4 == beveledMesh.GetVertexCount() && 2 * 2 + 4 * 3 * 2 == beveledMesh.GetTriangleCount() );
            ASSERT_TRUE( Near( MaximumOf( beveledMesh, 2 ), 0.3f ) && Near( MinimumOf( beveledMesh, 2 ), -0.3f ) );
            ASSERT_TRUE( Near( MaximumOf( beveledMesh, 0 ), 0.55f + 0.1f * 0.8660254f, 1e-4f ) );

            const Int32 centered = scene.FindNode( "Centered" );
            REQUIRE( centered >= 0 && NULL != SubMeshOf( scene, centered ) );
            const CAssetSubMesh& centeredMesh = *SubMeshOf( scene, centered );
            // the line is 0.6 + 0.3 + 0.6 = 1.5 ems wide: centred it starts at -0.75; the shear moves the top by 0.5 * 0.7
            ASSERT_TRUE( Near( MinimumOf( centeredMesh, 0 ), -0.75f + 0.05f ) && Near( MaximumOf( centeredMesh, 0 ), -0.75f + 0.9f + 0.55f + 0.35f ) );

            const Int32 slotted = scene.FindNode( "Slots" );
            REQUIRE( slotted >= 0 && scene.nodes[ (size_t) slotted ].mesh >= 0 );
            ASSERT_TRUE( 2 == scene.meshes[ (size_t) scene.nodes[ (size_t) slotted ].mesh ].subMeshes.size() );

            const Int32 builtin = scene.FindNode( "Builtin" );
            REQUIRE( builtin >= 0 );
            ASSERT_TRUE( scene.nodes[ (size_t) builtin ].mesh < 0 && ReportHasItem( report, REPORTITEM_SKIPPED, "built-in font" ) );
            const Int32 missing = scene.FindNode( "Missing" );
            REQUIRE( missing >= 0 );
            ASSERT_TRUE( scene.nodes[ (size_t) missing ].mesh < 0 && ReportHasItem( report, REPORTITEM_WARNING, "is not in the pack" ) );
        }
        catch ( ... )
        {
            registry.UnregisterExtractor( "blendtestboxes" );
            throw;
        }
        registry.UnregisterExtractor( "blendtestboxes" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

static void
TestBlendMetaballNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Metaball families of one name: IsBasis and GetFamilyName follow the numbers that Blender adds to names" )
    try
    {
        ASSERT_TRUE( ASSETPLUGIN::BLEND::CBlendMetaballMesher::GetFamilyName( "Ball.001" ) == "Ball" && ASSETPLUGIN::BLEND::CBlendMetaballMesher::GetFamilyName( "Ball" ) == "Ball" && ASSETPLUGIN::BLEND::CBlendMetaballMesher::GetFamilyName( "A.b.12" ) == "A.b" && ASSETPLUGIN::BLEND::CBlendMetaballMesher::GetFamilyName( "Ball." ) == "Ball." && ASSETPLUGIN::BLEND::CBlendMetaballMesher::IsBasis( "Ball" ) && ASSETPLUGIN::BLEND::CBlendMetaballMesher::IsBasis( "Ball.000" ) && !ASSETPLUGIN::BLEND::CBlendMetaballMesher::IsBasis( "Ball.001" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformBlendCurveTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Curves" );

    TestBlendCurveSweeps();
    TestBlendCurveArray();
    TestBlendNurbs();
    TestBlendModifierKinds();
    TestBlendMetaballs();
    TestBlendMetaballNames();
    TestBlendText();
}

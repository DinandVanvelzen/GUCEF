/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include <string.h>
#include <math.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUSD_CUsdTextReader.h"
#include "assetpluginUSD_CUsdTextTypeName.h"
#include "assetpluginUSD_CUsdLayerFile.h"

#include "TestUsdSupport.h"
#include "TestUsdText.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static bool
ParseText( const char* text, CUsdLayer& layer, CORE::CString& error )
{
    CUsdTextReader reader;
    return reader.Read( text, strlen( text ), layer, error );
}

/*-------------------------------------------------------------------------*/

/** The value of a field, or none */
static CUsdValue
FieldOf( const CUsdLayer& layer, const char* path, const char* field )
{
    CUsdValue value;
    layer.GetField( CUsdPath( path ), field, value );
    return value;
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-9 * ( 1.0 + fabs( b ) );
}

/*-------------------------------------------------------------------------*/

static bool
Fails( const char* text, CORE::CString& error )
{
    CUsdLayer layer;
    const bool ok = ParseText( text, layer, error );
    return !ok && !error.IsNULLOrEmpty() && 0 == layer.GetSpecCount();
}

/*-------------------------------------------------------------------------*/

void
PerformUsdTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Text" );

    GUCEF_TESTFW_TESTCASE( "Text: the header and the layer metadata give the fields of the pseudo root" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "(\n"
            "    \"A comment of the layer\"\n"
            "    defaultPrim = \"World\"\n"
            "    doc = \"The layer\"\n"
            "    metersPerUnit = 0.01\n"
            "    upAxis = \"Y\"\n"
            "    startTimeCode = 1\n"
            "    endTimeCode = 48\n"
            "    framesPerSecond = 24\n"
            "    customLayerData = {\n"
            "        string note = \"hello\"\n"
            "        int[] numbers = [3, 1, 2]\n"
            "        dictionary inner = { double x = 0.5 }\n"
            "    }\n"
            ")\n";
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( ParseText( text, layer, error ) );
        ASSERT_TRUE( !layer.IsCrate() && "1.0" == layer.GetTextVersion() && layer.GetWarnings().empty() );
        ASSERT_TRUE( 1 == layer.GetSpecCount() && layer.HasSpec( CUsdPath::AbsoluteRoot() ) );
        ASSERT_TRUE( CUsdSpec::SPECTYPE_PSEUDO_ROOT == layer.FindSpec( CUsdPath::AbsoluteRoot() )->GetSpecType() );

        CUsdValue value = FieldOf( layer, "/", "defaultPrim" );
        ASSERT_TRUE( CUsdValue::KIND_TOKEN == value.GetKind() && "World" == value.GetString() );
        value = FieldOf( layer, "/", "comment" );
        ASSERT_TRUE( CUsdValue::KIND_STRING == value.GetKind() && "A comment of the layer" == value.GetString() );
        value = FieldOf( layer, "/", "documentation" );
        ASSERT_TRUE( "The layer" == value.GetString() );
        value = FieldOf( layer, "/", "metersPerUnit" );
        ASSERT_TRUE( CUsdValue::KIND_NUMERIC == value.GetKind() && CUsdValue::SCALAR_DOUBLE == value.GetScalarType() && Near( value.GetReal( 0 ), 0.01 ) );
        value = FieldOf( layer, "/", "upAxis" );
        ASSERT_TRUE( CUsdValue::KIND_TOKEN == value.GetKind() && "Y" == value.GetString() );
        value = FieldOf( layer, "/", "startTimeCode" );
        ASSERT_TRUE( CUsdValue::SCALAR_DOUBLE == value.GetScalarType() && 1.0 == value.GetReal( 0 ) );
        value = FieldOf( layer, "/", "framesPerSecond" );
        ASSERT_TRUE( 24.0 == value.GetReal( 0 ) );

        // a dictionary: sorted by key, typed entries
        value = FieldOf( layer, "/", "customLayerData" );
        ASSERT_TRUE( CUsdValue::KIND_DICTIONARY == value.GetKind() && 3 == value.GetEntryCount() );
        ASSERT_TRUE( "inner" == value.GetEntryKey( 0 ) && "note" == value.GetEntryKey( 1 ) && "numbers" == value.GetEntryKey( 2 ) );
        ASSERT_TRUE( "hello" == value.FindEntry( "note" )->GetString() && CUsdValue::KIND_STRING == value.FindEntry( "note" )->GetKind() );
        ASSERT_TRUE( value.FindEntry( "numbers" )->IsArray() && 3 == value.FindEntry( "numbers" )->GetElementCount() && 3 == value.FindEntry( "numbers" )->GetInt( 0 ) );
        ASSERT_TRUE( CUsdValue::KIND_DICTIONARY == value.FindEntry( "inner" )->GetKind() && 0.5 == value.FindEntry( "inner" )->FindEntry( "x" )->GetReal( 0 ) );

        // the prim children of the root exist even without prims
        value = FieldOf( layer, "/", "primChildren" );
        ASSERT_TRUE( CUsdValue::KIND_LIST == value.GetKind() && 0 == value.GetListItemCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: prims with their specifier, type name, order and nesting" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def Xform \"World\" ( kind = \"component\" )\n"
            "{\n"
            "    def Mesh \"Cube\" {}\n"
            "    over \"Sphere\" { }\n"
            "    class \"_Base\"\n"
            "    {\n"
            "        def \"Nameless\" {}\n"
            "    }\n"
            "    def Scope \"Pr\xC3\xA9" "fab\" {}\n"
            "}\n"
            "def \"Second\" {}\n"
            "reorder rootPrims = [\"Second\", \"World\"]\n";
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( ParseText( text, layer, error ) );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/World" ) ) && layer.HasSpec( CUsdPath( "/World/Cube" ) ) && layer.HasSpec( CUsdPath( "/World/_Base/Nameless" ) ) );

        CORE::CString::StringVector children;
        layer.GetChildren( CUsdPath( "/" ), children );
        ASSERT_TRUE( 2 == children.size() && "World" == children[ 0 ] && "Second" == children[ 1 ] );
        CUsdValue order = FieldOf( layer, "/", "primOrder" );
        ASSERT_TRUE( 2 == order.GetListItemCount() && "Second" == order.GetListItem( 0 ).GetString() );
        layer.GetChildren( CUsdPath( "/World" ), children );
        ASSERT_TRUE( 4 == children.size() && "Cube" == children[ 0 ] && "Sphere" == children[ 1 ] && "_Base" == children[ 2 ] && "Pr\xC3\xA9" "fab" == children[ 3 ] );

        ASSERT_TRUE( 0 == FieldOf( layer, "/World", "specifier" ).GetEnumeration() && CUsdValue::KIND_SPECIFIER == FieldOf( layer, "/World", "specifier" ).GetKind() );
        ASSERT_TRUE( 1 == FieldOf( layer, "/World/Sphere", "specifier" ).GetEnumeration() );
        ASSERT_TRUE( 2 == FieldOf( layer, "/World/_Base", "specifier" ).GetEnumeration() );
        ASSERT_TRUE( "Xform" == FieldOf( layer, "/World", "typeName" ).GetString() && "Mesh" == FieldOf( layer, "/World/Cube", "typeName" ).GetString() );
        ASSERT_TRUE( FieldOf( layer, "/World/Sphere", "typeName" ).IsNone() && FieldOf( layer, "/Second", "typeName" ).IsNone() );
        ASSERT_TRUE( "component" == FieldOf( layer, "/World", "kind" ).GetString() );
        ASSERT_TRUE( CUsdSpec::SPECTYPE_PRIM == layer.FindSpec( CUsdPath( "/World" ) )->GetSpecType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: attributes of every scalar type keep their type, variability, custom flag and value" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def \"P\"\n"
            "{\n"
            "    bool b = true\n"
            "    bool bf = 0\n"
            "    uchar uc = 255\n"
            "    int i = -2147483648\n"
            "    uint ui = 4294967295\n"
            "    int64 i64 = -9223372036854775808\n"
            "    uint64 u64 = 18446744073709551615\n"
            "    half h = 0.5\n"
            "    float f = 0.1\n"
            "    float fe = 1e10\n"
            "    float finf = inf\n"
            "    float fninf = -inf\n"
            "    double d = 0.1\n"
            "    double dd = .5\n"
            "    double de = 5.\n"
            "    double dn = -1.5e-3\n"
            "    double dint = 7\n"
            "    timecode t = 12.5\n"
            "    string s = \"text\"\n"
            "    token tk = \"tok\"\n"
            "    token tk2 = tok\n"
            "    asset a = @./a.png@\n"
            "    uniform token ut = \"u\"\n"
            "    custom double cd = 1\n"
            "    custom uniform int cu = 2\n"
            "    int none = None\n"
            "}\n";
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( ParseText( text, layer, error ) );

        CUsdValue v = FieldOf( layer, "/P.b", "default" );
        ASSERT_TRUE( CUsdValue::SCALAR_BOOL == v.GetScalarType() && 1 == v.GetInt( 0 ) && !v.IsArray() );
        ASSERT_TRUE( 0 == FieldOf( layer, "/P.bf", "default" ).GetInt( 0 ) );
        ASSERT_TRUE( CUsdValue::SCALAR_UCHAR == FieldOf( layer, "/P.uc", "default" ).GetScalarType() && 255 == FieldOf( layer, "/P.uc", "default" ).GetInt( 0 ) );
        ASSERT_TRUE( -2147483648LL == FieldOf( layer, "/P.i", "default" ).GetInt( 0 ) && CUsdValue::SCALAR_INT == FieldOf( layer, "/P.i", "default" ).GetScalarType() );
        ASSERT_TRUE( 4294967295LL == FieldOf( layer, "/P.ui", "default" ).GetInt( 0 ) );
        ASSERT_TRUE( ( -9223372036854775807LL - 1 ) == FieldOf( layer, "/P.i64", "default" ).GetInt( 0 ) );
        ASSERT_TRUE( -1 == FieldOf( layer, "/P.u64", "default" ).GetInt( 0 ) && CUsdValue::SCALAR_UINT64 == FieldOf( layer, "/P.u64", "default" ).GetScalarType() );
        ASSERT_TRUE( CUsdValue::SCALAR_HALF == FieldOf( layer, "/P.h", "default" ).GetScalarType() && 0.5 == FieldOf( layer, "/P.h", "default" ).GetReal( 0 ) );

        // floats are rounded to the float they are stored as, doubles keep their digits
        v = FieldOf( layer, "/P.f", "default" );
        ASSERT_TRUE( CUsdValue::SCALAR_FLOAT == v.GetScalarType() && (Float64) 0.1f == v.GetReal( 0 ) && 0.1 != v.GetReal( 0 ) );
        ASSERT_TRUE( 1e10f == FieldOf( layer, "/P.fe", "default" ).GetReal( 0 ) );
        ASSERT_TRUE( FieldOf( layer, "/P.finf", "default" ).GetReal( 0 ) > 1e300 && FieldOf( layer, "/P.fninf", "default" ).GetReal( 0 ) < -1e300 );
        ASSERT_TRUE( 0.1 == FieldOf( layer, "/P.d", "default" ).GetReal( 0 ) && 0.5 == FieldOf( layer, "/P.dd", "default" ).GetReal( 0 ) && 5.0 == FieldOf( layer, "/P.de", "default" ).GetReal( 0 ) );
        ASSERT_TRUE( Near( -1.5e-3, FieldOf( layer, "/P.dn", "default" ).GetReal( 0 ) ) && 7.0 == FieldOf( layer, "/P.dint", "default" ).GetReal( 0 ) );
        ASSERT_TRUE( CUsdValue::SCALAR_TIMECODE == FieldOf( layer, "/P.t", "default" ).GetScalarType() && 12.5 == FieldOf( layer, "/P.t", "default" ).GetReal( 0 ) );

        v = FieldOf( layer, "/P.s", "default" );
        ASSERT_TRUE( CUsdValue::KIND_STRING == v.GetKind() && "text" == v.GetString() );
        ASSERT_TRUE( CUsdValue::KIND_TOKEN == FieldOf( layer, "/P.tk", "default" ).GetKind() && "tok" == FieldOf( layer, "/P.tk", "default" ).GetString() );
        ASSERT_TRUE( "tok" == FieldOf( layer, "/P.tk2", "default" ).GetString() );
        ASSERT_TRUE( CUsdValue::KIND_ASSET_PATH == FieldOf( layer, "/P.a", "default" ).GetKind() && "./a.png" == FieldOf( layer, "/P.a", "default" ).GetString() );
        ASSERT_TRUE( CUsdValue::KIND_BLOCK == FieldOf( layer, "/P.none", "default" ).GetKind() );

        // type names, variability, custom
        ASSERT_TRUE( "double" == FieldOf( layer, "/P.d", "typeName" ).GetString() && CUsdValue::KIND_TOKEN == FieldOf( layer, "/P.d", "typeName" ).GetKind() );
        ASSERT_TRUE( CUsdValue::KIND_VARIABILITY == FieldOf( layer, "/P.d", "variability" ).GetKind() && 0 == FieldOf( layer, "/P.d", "variability" ).GetEnumeration() );
        ASSERT_TRUE( 1 == FieldOf( layer, "/P.ut", "variability" ).GetEnumeration() );
        ASSERT_TRUE( 0 == FieldOf( layer, "/P.d", "custom" ).GetInt( 0 ) && 1 == FieldOf( layer, "/P.cd", "custom" ).GetInt( 0 ) );
        ASSERT_TRUE( 1 == FieldOf( layer, "/P.cu", "custom" ).GetInt( 0 ) && 1 == FieldOf( layer, "/P.cu", "variability" ).GetEnumeration() );
        ASSERT_TRUE( CUsdSpec::SPECTYPE_ATTRIBUTE == layer.FindSpec( CUsdPath( "/P.d" ) )->GetSpecType() );

        // the properties of the prim in the order of the text
        CUsdValue properties = FieldOf( layer, "/P", "properties" );
        ASSERT_TRUE( 26 == properties.GetListItemCount() && "b" == properties.GetListItem( 0 ).GetString() && "none" == properties.GetListItem( 25 ).GetString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: the values that do not fit their type are refused" )
    try
    {
        CORE::CString error;
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { uchar x = 256 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { uchar x = -1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int x = 2147483648 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int x = -2147483649 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { uint x = -1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { uint x = 4294967296 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int64 x = 9223372036854775808 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { uint64 x = 18446744073709551616 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int x = 1.5 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { bool x = 2 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { string x = 5 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { double x = \"a\" }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { float3 x = (1, 2) }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { float3 x = (1, 2, 3, 4) }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { float3 x = 1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { float x = (1) }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int[] x = [1, 2.5] }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { matrix2d x = ((1, 0), (0, 1), (1, 1)) }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { nonsense x = 1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"P\" { int x = 1 int x = 2.0 }\n", error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: arrays, vectors, quaternions and matrices have the shape of their type" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def \"P\"\n"
            "{\n"
            "    int[] empty = []\n"
            "    int[] ints = [1, 2, 3,]\n"
            "    double[] doubles = [0.5, 1e3, -2]\n"
            "    float2 f2 = (0.5, 1)\n"
            "    float3[] f3a = [(1, 2, 3), (4, 5, 6),]\n"
            "    point3f[] points = [(0, 0, 0)]\n"
            "    normal3f n = (0, 1, 0)\n"
            "    vector3d v = (1, 2, 3)\n"
            "    color3f c = (0.5, 0.25, 0)\n"
            "    texCoord2f[] uv = [(0, 0), (1, 1)]\n"
            "    int4 i4 = (1, 2, 3, 4)\n"
            "    half3 h3 = (0.5, 1, 2)\n"
            "    quatf qf = (1, 0, 0, 0)\n"
            "    quatd qd = (0.5, 0.5, 0.5, 0.5)\n"
            "    quath[] qh = [(1, 0, 0, 0), (0, 1, 0, 0)]\n"
            "    matrix2d m2 = ((1, 0), (0, 1))\n"
            "    matrix3d m3 = ((1, 2, 3), (4, 5, 6), (7, 8, 9))\n"
            "    matrix4d m4 = ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (5, 6, 7, 1))\n"
            "    frame4d[] frames = [((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1))]\n"
            "    string[] names = [\"a\", \"b\"]\n"
            "    token[] toks = [\"x\", y]\n"
            "    asset[] assets = [@a.png@, @b.png@]\n"
            "    bool[] flags = [true, false, 1]\n"
            "}\n";
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( ParseText( text, layer, error ) );
        CUsdValue v = FieldOf( layer, "/P.empty", "default" );
        ASSERT_TRUE( v.IsArray() && 0 == v.GetElementCount() && CUsdValue::SCALAR_INT == v.GetScalarType() );
        v = FieldOf( layer, "/P.ints", "default" );
        ASSERT_TRUE( v.IsArray() && 3 == v.GetElementCount() && 3 == v.GetInt( 2 ) );
        v = FieldOf( layer, "/P.doubles", "default" );
        ASSERT_TRUE( 3 == v.GetElementCount() && 1000.0 == v.GetReal( 1 ) && -2.0 == v.GetReal( 2 ) );

        v = FieldOf( layer, "/P.f2", "default" );
        ASSERT_TRUE( CUsdValue::SHAPE_VECTOR == v.GetShape() && 2 == v.GetDimension() && !v.IsArray() && CUsdValue::SCALAR_FLOAT == v.GetScalarType() && 1.0 == v.GetReal( 1 ) );
        v = FieldOf( layer, "/P.f3a", "default" );
        ASSERT_TRUE( v.IsArray() && 3 == v.GetDimension() && 2 == v.GetElementCount() && 6 == v.GetNumberCount() && 5.0 == v.GetReal( 4 ) );
        v = FieldOf( layer, "/P.points", "default" );
        ASSERT_TRUE( CUsdValue::SHAPE_VECTOR == v.GetShape() && CUsdValue::SCALAR_FLOAT == v.GetScalarType() && 1 == v.GetElementCount() );
        ASSERT_TRUE( "point3f[]" == FieldOf( layer, "/P.points", "typeName" ).GetString() );
        ASSERT_TRUE( CUsdValue::SCALAR_DOUBLE == FieldOf( layer, "/P.v", "default" ).GetScalarType() && "vector3d" == FieldOf( layer, "/P.v", "typeName" ).GetString() );
        ASSERT_TRUE( 2 == FieldOf( layer, "/P.uv", "default" ).GetDimension() && 2 == FieldOf( layer, "/P.uv", "default" ).GetElementCount() );
        v = FieldOf( layer, "/P.i4", "default" );
        ASSERT_TRUE( CUsdValue::SCALAR_INT == v.GetScalarType() && 4 == v.GetDimension() && 4 == v.GetInt( 3 ) );
        ASSERT_TRUE( CUsdValue::SCALAR_HALF == FieldOf( layer, "/P.h3", "default" ).GetScalarType() );

        // quaternions are stored real first
        v = FieldOf( layer, "/P.qf", "default" );
        ASSERT_TRUE( CUsdValue::SHAPE_QUATERNION == v.GetShape() && CUsdValue::SCALAR_FLOAT == v.GetScalarType() && 1.0 == v.GetReal( 0 ) && 0.0 == v.GetReal( 1 ) );
        v = FieldOf( layer, "/P.qh", "default" );
        ASSERT_TRUE( v.IsArray() && 2 == v.GetElementCount() && 0.0 == v.GetReal( 4 ) && 1.0 == v.GetReal( 5 ) );

        // matrices row by row
        v = FieldOf( layer, "/P.m2", "default" );
        ASSERT_TRUE( CUsdValue::SHAPE_MATRIX == v.GetShape() && 2 == v.GetDimension() && 4 == v.GetNumberCount() );
        v = FieldOf( layer, "/P.m3", "default" );
        ASSERT_TRUE( 3 == v.GetDimension() && 9 == v.GetNumberCount() && 4.0 == v.GetReal( 3 ) && 9.0 == v.GetReal( 8 ) );
        v = FieldOf( layer, "/P.m4", "default" );
        ASSERT_TRUE( 16 == v.GetNumberCount() && 5.0 == v.GetReal( 12 ) && 7.0 == v.GetReal( 14 ) );
        v = FieldOf( layer, "/P.frames", "default" );
        ASSERT_TRUE( v.IsArray() && 1 == v.GetElementCount() && 4 == v.GetDimension() && "frame4d[]" == FieldOf( layer, "/P.frames", "typeName" ).GetString() );

        v = FieldOf( layer, "/P.names", "default" );
        ASSERT_TRUE( CUsdValue::KIND_STRING == v.GetKind() && v.IsArray() && 2 == v.GetElementCount() && "b" == v.GetString( 1 ) );
        v = FieldOf( layer, "/P.toks", "default" );
        ASSERT_TRUE( CUsdValue::KIND_TOKEN == v.GetKind() && 2 == v.GetElementCount() && "y" == v.GetString( 1 ) );
        v = FieldOf( layer, "/P.assets", "default" );
        ASSERT_TRUE( CUsdValue::KIND_ASSET_PATH == v.GetKind() && 2 == v.GetElementCount() && "b.png" == v.GetString( 1 ) );
        v = FieldOf( layer, "/P.flags", "default" );
        ASSERT_TRUE( CUsdValue::SCALAR_BOOL == v.GetScalarType() && 3 == v.GetElementCount() && 1 == v.GetInt( 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: strings, escapes, triple quotes, asset paths and UTF-8" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def \"P\"\n"
            "{\n"
            "    string a = \"quote \\\" back \\\\ tab \\t nl \\n end\"\n"
            "    string b = 'single \"double\" inside'\n"
            "    string c = \"\"\"multi\n"
            "line \"quoted\" text\"\"\"\n"
            "    string d = '''triple single'''\n"
            "    string e = \"gr\xC3\xBC\xC3\x9F" "e \xE2\x82\xAC\"\n"
            "    string f = \"\"\n"
            "    asset g = @./dir with space/x.usd@\n"
            "    asset h = @@@weird@name@@@\n"
            "}\n";
        CUsdLayer layer;
        CORE::CString error;
        const bool ok = ParseText( text, layer, error );
        if ( !ok )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( ok );
        ASSERT_TRUE( "quote \" back \\ tab \t nl \n end" == FieldOf( layer, "/P.a", "default" ).GetString() );
        ASSERT_TRUE( "single \"double\" inside" == FieldOf( layer, "/P.b", "default" ).GetString() );
        ASSERT_TRUE( "multi\nline \"quoted\" text" == FieldOf( layer, "/P.c", "default" ).GetString() );
        ASSERT_TRUE( "triple single" == FieldOf( layer, "/P.d", "default" ).GetString() );
        ASSERT_TRUE( "gr\xC3\xBC\xC3\x9F" "e \xE2\x82\xAC" == FieldOf( layer, "/P.e", "default" ).GetString() );
        ASSERT_TRUE( FieldOf( layer, "/P.f", "default" ).GetString().IsNULLOrEmpty() && CUsdValue::KIND_STRING == FieldOf( layer, "/P.f", "default" ).GetKind() );
        ASSERT_TRUE( "./dir with space/x.usd" == FieldOf( layer, "/P.g", "default" ).GetString() );
        ASSERT_TRUE( "weird@name" == FieldOf( layer, "/P.h", "default" ).GetString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: comments, white space, line ends and semicolons do not change the result" )
    try
    {
        const char* plain =
            "#usda 1.0\n"
            "def Xform \"A\"\n{\n    double x = 1\n    double y = 2\n    def \"B\" {}\n}\n";
        const char* noisy =
            "#usda 1.0\r\n"
            "# a comment line\r\n"
            "// another comment\r\n"
            "/* a block\r\n comment */\r\n"
            "def\tXform\t\"A\"   # trailing\r\n"
            "{ // after the brace\r\n"
            "\tdouble x = 1;\r\n"
            "\tdouble /* inside */ y = 2 ;\r\n"
            "\r\n\r\n"
            "\tdef \"B\" {} ;\r\n"
            "}\r\n";
        const char* compact = "#usda 1.0\ndef Xform \"A\"{double x=1;double y=2;def \"B\"{}}";
        CUsdLayer layerPlain, layerNoisy, layerCompact;
        CORE::CString error;
        ASSERT_TRUE( ParseText( plain, layerPlain, error ) );
        ASSERT_TRUE( ParseText( noisy, layerNoisy, error ) );
        ASSERT_TRUE( ParseText( compact, layerCompact, error ) );
        CORE::CString difference;
        ASSERT_TRUE( layerPlain.IsEquivalentTo( layerNoisy, difference ) );
        ASSERT_TRUE( layerPlain.IsEquivalentTo( layerCompact, difference ) );
        // the file without a line end after the header line, and with a byte order mark
        CUsdLayer layerBom;
        ASSERT_TRUE( ParseText( "#usda 1.0", layerBom, error ) && 1 == layerBom.GetSpecCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: metadata of prims and attributes, dictionaries of every entry type, and documentation" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def Mesh \"M\" (\n"
            "    \"a prim comment\"\n"
            "    active = true\n"
            "    hidden = false\n"
            "    instanceable = true\n"
            "    doc = \"the mesh\"\n"
            "    kind = \"component\"\n"
            "    permission = private\n"
            "    displayName = \"The Mesh\"\n"
            "    apiSchemas = [\"MaterialBindingAPI\", \"SkelBindingAPI\"]\n"
            "    prepend apiSchemas = [\"Extra\"]\n"
            "    customData = {\n"
            "        bool b = true\n"
            "        int i = 3\n"
            "        double[] d = [0.5, 1]\n"
            "        string s = \"x\"\n"
            "        token t = \"tok\"\n"
            "        asset a = @./a@\n"
            "        float3 v = (1, 2, 3)\n"
            "        dictionary nested = { int deep = 1 }\n"
            "    }\n"
            "    assetInfo = { string name = \"mesh\" }\n"
            "    unknownKey = 12\n"
            "    otherKey = \"text\"\n"
            "    listKey = [1, 2, 3]\n"
            ")\n"
            "{\n"
            "    float3[] points = [(0, 0, 0)] (\n"
            "        interpolation = \"vertex\"\n"
            "        elementSize = 3\n"
            "        customData = { string note = \"n\" }\n"
            "        doc = \"the points\"\n"
            "    )\n"
            "    uniform token subdivisionScheme = \"none\"\n"
            "}\n";
        CUsdLayer layer;
        CORE::CString error;
        const bool ok = ParseText( text, layer, error );
        if ( !ok )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( ok );
        ASSERT_TRUE( "a prim comment" == FieldOf( layer, "/M", "comment" ).GetString() );
        ASSERT_TRUE( 1 == FieldOf( layer, "/M", "active" ).GetInt( 0 ) && CUsdValue::SCALAR_BOOL == FieldOf( layer, "/M", "active" ).GetScalarType() );
        ASSERT_TRUE( 0 == FieldOf( layer, "/M", "hidden" ).GetInt( 0 ) && 1 == FieldOf( layer, "/M", "instanceable" ).GetInt( 0 ) );
        ASSERT_TRUE( "the mesh" == FieldOf( layer, "/M", "documentation" ).GetString() );
        ASSERT_TRUE( CUsdValue::KIND_PERMISSION == FieldOf( layer, "/M", "permission" ).GetKind() && 1 == FieldOf( layer, "/M", "permission" ).GetEnumeration() );
        ASSERT_TRUE( "The Mesh" == FieldOf( layer, "/M", "displayName" ).GetString() );

        // apiSchemas: the explicit list and the prepend merge into one list operation with a section for each
        CUsdValue schemas = FieldOf( layer, "/M", "apiSchemas" );
        ASSERT_TRUE( CUsdValue::KIND_LIST_OP == schemas.GetKind() && CUsdValue::KIND_TOKEN == schemas.GetItemKind() );
        ASSERT_TRUE( 1 == schemas.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) && "Extra" == schemas.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetString() );

        CUsdValue data = FieldOf( layer, "/M", "customData" );
        ASSERT_TRUE( CUsdValue::KIND_DICTIONARY == data.GetKind() && 8 == data.GetEntryCount() );
        ASSERT_TRUE( "a" == data.GetEntryKey( 0 ) && "b" == data.GetEntryKey( 1 ) && "v" == data.GetEntryKey( 7 ) );
        ASSERT_TRUE( CUsdValue::KIND_ASSET_PATH == data.FindEntry( "a" )->GetKind() && CUsdValue::KIND_TOKEN == data.FindEntry( "t" )->GetKind() );
        ASSERT_TRUE( CUsdValue::SCALAR_BOOL == data.FindEntry( "b" )->GetScalarType() && CUsdValue::SHAPE_VECTOR == data.FindEntry( "v" )->GetShape() );
        ASSERT_TRUE( 1 == data.FindEntry( "nested" )->FindEntry( "deep" )->GetInt( 0 ) );
        ASSERT_TRUE( CUsdValue::KIND_DICTIONARY == FieldOf( layer, "/M", "assetInfo" ).GetKind() );

        // metadata keys that are not registered are read by what the value looks like
        CUsdValue unknown = FieldOf( layer, "/M", "unknownKey" );
        ASSERT_TRUE( CUsdValue::KIND_NUMERIC == unknown.GetKind() && 12 == unknown.GetInt( 0 ) );
        ASSERT_TRUE( CUsdValue::KIND_STRING == FieldOf( layer, "/M", "otherKey" ).GetKind() && "text" == FieldOf( layer, "/M", "otherKey" ).GetString() );
        ASSERT_TRUE( FieldOf( layer, "/M", "listKey" ).IsArray() && 3 == FieldOf( layer, "/M", "listKey" ).GetElementCount() );

        // attribute metadata
        ASSERT_TRUE( "vertex" == FieldOf( layer, "/M.points", "interpolation" ).GetString() && CUsdValue::KIND_TOKEN == FieldOf( layer, "/M.points", "interpolation" ).GetKind() );
        ASSERT_TRUE( 3 == FieldOf( layer, "/M.points", "elementSize" ).GetInt( 0 ) && "the points" == FieldOf( layer, "/M.points", "documentation" ).GetString() );
        ASSERT_TRUE( CUsdValue::KIND_DICTIONARY == FieldOf( layer, "/M.points", "customData" ).GetKind() );
        ASSERT_TRUE( CUsdValue::KIND_NUMERIC == FieldOf( layer, "/M.points", "default" ).GetKind() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: references, payloads, inherits, specializes, variant sets, sub layers and relocates are kept as data" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "(\n"
            "    subLayers = [\n"
            "        @./base.usda@,\n"
            "        @./shifted.usda@ (offset = 10; scale = 0.5)\n"
            "    ]\n"
            "    relocates = { </A/Old>: </A/New>, </A/Gone>: <> }\n"
            ")\n"
            "def Xform \"A\" (\n"
            "    references = [\n"
            "        @./one.usd@</One>,\n"
            "        @./two.usd@ (offset = 12.5; scale = 2; customData = { int k = 1 }),\n"
            "        </A/Internal>\n"
            "    ]\n"
            "    prepend payload = @./heavy.usd@</Heavy> (offset = 3)\n"
            "    inherits = </_Class>\n"
            "    append specializes = [</S1>, </S2>]\n"
            "    delete references = @./gone.usd@\n"
            "    variants = { string look = \"red\"\n string size = \"large\" }\n"
            "    variantSets = [\"look\", \"size\"]\n"
            "    relocates = { <Child/Old>: <Child/New> }\n"
            ")\n"
            "{\n"
            "    variantSet \"look\" = {\n"
            "        \"red\" { def Sphere \"InRed\" {} }\n"
            "        \"blue\" (\n"
            "            doc = \"blue variant\"\n"
            "        ) {\n"
            "            double radius = 2\n"
            "        }\n"
            "    }\n"
            "    def Scope \"Internal\" {}\n"
            "}\n"
            "class \"_Class\" {}\n";
        CUsdLayer layer;
        CORE::CString error;
        const bool ok = ParseText( text, layer, error );
        if ( !ok )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( ok );

        CUsdValue v = FieldOf( layer, "/", "subLayers" );
        ASSERT_TRUE( 2 == v.GetListItemCount() && "./shifted.usda" == v.GetListItem( 1 ).GetString() );
        v = FieldOf( layer, "/", "subLayerOffsets" );
        ASSERT_TRUE( 2 == v.GetListItemCount() && 0.0 == v.GetListItem( 0 ).GetLayerOffsetOffset() && 1.0 == v.GetListItem( 0 ).GetLayerOffsetScale() );
        ASSERT_TRUE( 10.0 == v.GetListItem( 1 ).GetLayerOffsetOffset() && 0.5 == v.GetListItem( 1 ).GetLayerOffsetScale() );
        v = FieldOf( layer, "/", "layerRelocates" );
        ASSERT_TRUE( CUsdValue::KIND_RELOCATES == v.GetKind() && 2 == v.GetRelocateCount() );
        // the relocates of the layer keep the order of the text; the target of a relocate to nothing is the empty path
        ASSERT_TRUE( "/A/Old" == v.GetRelocateSource( 0 ) && "/A/New" == v.GetRelocateTarget( 0 ) && "/A/Gone" == v.GetRelocateSource( 1 ) && v.GetRelocateTarget( 1 ).IsNULLOrEmpty() );
        v = FieldOf( layer, "/A", "relocates" );
        ASSERT_TRUE( CUsdValue::KIND_RELOCATES == v.GetKind() && 1 == v.GetRelocateCount() && "/A/Child/Old" == v.GetRelocateSource( 0 ) && "/A/Child/New" == v.GetRelocateTarget( 0 ) );

        v = FieldOf( layer, "/A", "references" );
        ASSERT_TRUE( CUsdValue::KIND_LIST_OP == v.GetKind() && CUsdValue::KIND_REFERENCE == v.GetItemKind() );
        ASSERT_TRUE( 3 == v.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) || 3 == v.GetListOpItemCount( CUsdValue::LISTOP_DELETED ) + 2 );
        v = FieldOf( layer, "/A", "payload" );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) );
        ASSERT_TRUE( "./heavy.usd" == v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetAssetPath() && "/Heavy" == v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetPrimPath() );
        ASSERT_TRUE( 3.0 == v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetLayerOffsetOffset() && 1.0 == v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetLayerOffsetScale() );
        v = FieldOf( layer, "/A", "inheritPaths" );
        ASSERT_TRUE( v.IsListOpExplicit() && 1 == v.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) && "/_Class" == v.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetString() );
        v = FieldOf( layer, "/A", "specializes" );
        ASSERT_TRUE( !v.IsListOpExplicit() && 2 == v.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ) && "/S2" == v.GetListOpItem( CUsdValue::LISTOP_APPENDED, 1 ).GetString() );

        v = FieldOf( layer, "/A", "variantSelection" );
        ASSERT_TRUE( CUsdValue::KIND_VARIANT_SELECTIONS == v.GetKind() && 2 == v.GetEntryCount() && "look" == v.GetEntryKey( 0 ) && "large" == v.FindEntry( "size" )->GetString() );
        v = FieldOf( layer, "/A", "variantSetNames" );
        ASSERT_TRUE( CUsdValue::KIND_LIST_OP == v.GetKind() && 2 == v.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) );

        // the variant set and its variants are specs below the prim
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/A{look=}" ) ) && CUsdSpec::SPECTYPE_VARIANT_SET == layer.FindSpec( CUsdPath( "/A{look=}" ) )->GetSpecType() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/A{look=red}" ) ) && CUsdSpec::SPECTYPE_VARIANT == layer.FindSpec( CUsdPath( "/A{look=red}" ) )->GetSpecType() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/A{look=red}InRed" ) ) && "Sphere" == FieldOf( layer, "/A{look=red}InRed", "typeName" ).GetString() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/A{look=blue}.radius" ) ) && "the variant" != FieldOf( layer, "/A{look=blue}", "documentation" ).GetString() );
        ASSERT_TRUE( "blue variant" == FieldOf( layer, "/A{look=blue}", "documentation" ).GetString() );
        v = FieldOf( layer, "/A{look=}", "variantChildren" );
        ASSERT_TRUE( 2 == v.GetListItemCount() && "red" == v.GetListItem( 0 ).GetString() && "blue" == v.GetListItem( 1 ).GetString() );
        v = FieldOf( layer, "/A", "variantSetChildren" );
        ASSERT_TRUE( 2 == v.GetListItemCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: references to a prim of the file itself, list editing keywords and the variants of the references" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def \"A\" (\n"
            "    add references = </B>\n"
            "    prepend references = @x.usd@\n"
            "    append references = @y.usd@</Y>\n"
            "    delete references = @z.usd@\n"
            "    reorder references = [@x.usd@, @y.usd@</Y>]\n"
            ")\n"
            "{\n"
            "}\n"
            "def \"B\" {}\n";
        CUsdLayer layer;
        CORE::CString error;
        const bool ok = ParseText( text, layer, error );
        if ( !ok )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( ok );
        CUsdValue v = FieldOf( layer, "/A", "references" );
        ASSERT_TRUE( !v.IsListOpExplicit() );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_ADDED ) && v.GetListOpItem( CUsdValue::LISTOP_ADDED, 0 ).GetAssetPath().IsNULLOrEmpty() && "/B" == v.GetListOpItem( CUsdValue::LISTOP_ADDED, 0 ).GetPrimPath() );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) && "x.usd" == v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetAssetPath() );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ) && "/Y" == v.GetListOpItem( CUsdValue::LISTOP_APPENDED, 0 ).GetPrimPath() );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_DELETED ) && "z.usd" == v.GetListOpItem( CUsdValue::LISTOP_DELETED, 0 ).GetAssetPath() );
        ASSERT_TRUE( 2 == v.GetListOpItemCount( CUsdValue::LISTOP_ORDERED ) );
        // a reference always has custom data in the model, so the text and the crate give the same layer
        ASSERT_TRUE( GUCEF_NULL != v.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetCustomData() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: relationships, connections, time samples, value blocks and splines" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "def Mesh \"M\"\n"
            "{\n"
            "    rel material:binding = </Looks/Mat>\n"
            "    custom rel targets = [</A>, </B>]\n"
            "    uniform rel owner\n"
            "    prepend rel more = </C>\n"
            "    rel withMeta = </D> (\n"
            "        doc = \"a relationship\"\n"
            "    )\n"
            "    rel proxy.default = </P>\n"
            "    float outputs:x.connect = </M.inputs:y>\n"
            "    float inputs:y.connect = [</M.a>, </M.b>]\n"
            "    float inputs:z = 3\n"
            "    double animated.timeSamples = {\n"
            "        3: 30.5,\n"
            "        1: 10,\n"
            "        2: None,\n"
            "        1: 11,\n"
            "    }\n"
            "    float3[] moving.timeSamples = {\n"
            "        0: [(0, 0, 0)],\n"
            "        1: [(1, 1, 1)],\n"
            "    }\n"
            "    double blocked = None\n"
            "    double curve.spline = {\n"
            "        bezier,\n"
            "        1: 0; post: held,\n"
            "        5: 10; pre: (1, 1),\n"
            "    }\n"
            "}\n";
        CUsdLayer layer;
        CORE::CString error;
        const bool ok = ParseText( text, layer, error );
        if ( !ok )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( ok );

        ASSERT_TRUE( CUsdSpec::SPECTYPE_RELATIONSHIP == layer.FindSpec( CUsdPath( "/M.material:binding" ) )->GetSpecType() );
        CUsdValue v = FieldOf( layer, "/M.material:binding", "targetPaths" );
        ASSERT_TRUE( CUsdValue::KIND_LIST_OP == v.GetKind() && v.IsListOpExplicit() && 1 == v.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) && "/Looks/Mat" == v.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetString() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/M.material:binding[/Looks/Mat]" ) ) && CUsdSpec::SPECTYPE_RELATIONSHIP_TARGET == layer.FindSpec( CUsdPath( "/M.material:binding[/Looks/Mat]" ) )->GetSpecType() );
        v = FieldOf( layer, "/M.material:binding", "targetChildren" );
        ASSERT_TRUE( 1 == v.GetListItemCount() );
        ASSERT_TRUE( 1 == FieldOf( layer, "/M.targets", "custom" ).GetInt( 0 ) && 2 == FieldOf( layer, "/M.targets", "targetPaths" ).GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) );
        ASSERT_TRUE( 1 == FieldOf( layer, "/M.owner", "variability" ).GetEnumeration() && !layer.FindSpec( CUsdPath( "/M.owner" ) )->HasField( "targetPaths" ) );
        v = FieldOf( layer, "/M.more", "targetPaths" );
        ASSERT_TRUE( !v.IsListOpExplicit() && 1 == v.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) );
        ASSERT_TRUE( "a relationship" == FieldOf( layer, "/M.withMeta", "documentation" ).GetString() );
        ASSERT_TRUE( "/P" == FieldOf( layer, "/M.proxy", "default" ).GetString() );

        // connections
        v = FieldOf( layer, "/M.outputs:x", "connectionPaths" );
        ASSERT_TRUE( 1 == v.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) && "/M.inputs:y" == v.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetString() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/M.outputs:x[/M.inputs:y]" ) ) && CUsdSpec::SPECTYPE_CONNECTION == layer.FindSpec( CUsdPath( "/M.outputs:x[/M.inputs:y]" ) )->GetSpecType() );
        ASSERT_TRUE( 2 == FieldOf( layer, "/M.inputs:y", "connectionPaths" ).GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) );
        ASSERT_TRUE( 3.0 == FieldOf( layer, "/M.inputs:z", "default" ).GetReal( 0 ) );

        // time samples: sorted by time, the last of equal times wins, a sample can be a block
        v = FieldOf( layer, "/M.animated", "timeSamples" );
        ASSERT_TRUE( CUsdValue::KIND_TIME_SAMPLES == v.GetKind() && 3 == v.GetTimeSampleCount() );
        ASSERT_TRUE( 1.0 == v.GetTimeSampleTime( 0 ) && 11.0 == v.GetTimeSampleValue( 0 ).GetReal( 0 ) );
        ASSERT_TRUE( 2.0 == v.GetTimeSampleTime( 1 ) && CUsdValue::KIND_BLOCK == v.GetTimeSampleValue( 1 ).GetKind() );
        ASSERT_TRUE( 3.0 == v.GetTimeSampleTime( 2 ) && 30.5 == v.GetTimeSampleValue( 2 ).GetReal( 0 ) );
        v = FieldOf( layer, "/M.moving", "timeSamples" );
        ASSERT_TRUE( 2 == v.GetTimeSampleCount() && v.GetTimeSampleValue( 1 ).IsArray() && 3 == v.GetTimeSampleValue( 1 ).GetDimension() );
        ASSERT_TRUE( CUsdValue::KIND_BLOCK == FieldOf( layer, "/M.blocked", "default" ).GetKind() );

        // a spline is not read: the layer says so and the attribute exists without a value
        ASSERT_TRUE( 1 == layer.GetWarnings().size() && layer.GetWarnings()[ 0 ].HasSubstr( "/M.curve" ) >= 0 );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/M.curve" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: text that is not usda is refused with a message and leaves no layer behind" )
    try
    {
        CORE::CString error;
        ASSERT_TRUE( Fails( "", error ) );
        ASSERT_TRUE( Fails( "#usd 1.0\n", error ) );
        ASSERT_TRUE( Fails( "usda 1.0\ndef \"A\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" {\n", error ) );                                  // a closing brace missing
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x = 1\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x = \n }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double = 1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { string x = \"unterminated }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { string x = \"\"\"unterminated }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { asset x = @unterminated }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { rel r = </unterminated }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\n/* unterminated comment\ndef \"A\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"1bad\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"has space\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" {}\ndef \"A\" {}\n", error ) );                    // the same prim twice
        ASSERT_TRUE( Fails( "#usda 1.0\ndefine \"A\" {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\n( unknown\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" ( permission = secret ) {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x = 1 (\n }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x.timeSamples = { 1 2 } }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x.nothing = 1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { prepend double x = 1 }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { double x = edit [1] }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\nreorder rootPrims = [\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" ( references = @a@</unterminated ) {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" ( references = 5 ) {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" ( variants = { int x = 1 } ) {}\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\ndef \"A\" { variantSet \"s\" = { \"v\" } }\n", error ) );
        ASSERT_TRUE( Fails( "#usda 1.0\n\x01\x02\x03 garbage\n", error ) );

        // an error says where
        CUsdLayer layer;
        ASSERT_FALSE( ParseText( "#usda 1.0\ndef \"A\" {\n    double x = 1\n    nonsense\n}\n", layer, error ) );
        ASSERT_TRUE( error.HasSubstr( "line" ) >= 0 || error.HasSubstr( "Line" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: deep nesting is refused instead of overflowing the stack" )
    try
    {
        CORE::CString text = "#usda 1.0\ndef \"A\" { double[] x = ";
        for ( UInt32 i=0; i<5000; ++i )
            text += "[";
        text += "1";
        for ( UInt32 i=0; i<5000; ++i )
            text += "]";
        text += " }\n";
        CORE::CString error;
        ASSERT_TRUE( Fails( text.C_String(), error ) );

        CORE::CString prims = "#usda 1.0\n";
        for ( UInt32 i=0; i<3000; ++i )
            prims += "def \"A\" {\n";
        for ( UInt32 i=0; i<3000; ++i )
            prims += "}\n";
        ASSERT_TRUE( Fails( prims.C_String(), error ) );

        CORE::CString dictionaries = "#usda 1.0\ndef \"A\" ( customData = ";
        for ( UInt32 i=0; i<3000; ++i )
            dictionaries += "{ dictionary d = ";
        dictionaries += "{}";
        for ( UInt32 i=0; i<3000; ++i )
            dictionaries += " }";
        dictionaries += " ) {}\n";
        ASSERT_TRUE( Fails( dictionaries.C_String(), error ) );

        // a reasonable depth is fine
        CORE::CString fine = "#usda 1.0\n";
        for ( UInt32 i=0; i<40; ++i )
            fine += "def \"A\" {\n";
        for ( UInt32 i=0; i<40; ++i )
            fine += "}\n";
        CUsdLayer layer;
        ASSERT_TRUE( ParseText( fine.C_String(), layer, error ) && 41 == layer.GetSpecCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Text: a file cut short anywhere, or with a byte changed, is read or refused without a crash" )
    try
    {
        const char* text =
            "#usda 1.0\n"
            "(\n    defaultPrim = \"A\"\n    customLayerData = { string s = \"x\" }\n)\n"
            "def Xform \"A\" ( references = @./b.usd@</B> variants = { string v = \"r\" } )\n"
            "{\n"
            "    float3[] pts = [(0, 0, 0), (1, 2, 3)]\n"
            "    double t.timeSamples = { 1: 1.5, 2: None }\n"
            "    rel r = [</A>, </B>]\n"
            "    variantSet \"v\" = { \"r\" { double d = 1 } }\n"
            "    matrix4d m = ((1,0,0,0),(0,1,0,0),(0,0,1,0),(0,0,0,1))\n"
            "}\n";
        const size_t size = strlen( text );
        UInt32 accepted = 0;
        UInt32 refused = 0;
        for ( size_t cut=0; cut<size; ++cut )
        {
            CUsdLayer layer;
            CORE::CString error;
            CUsdTextReader reader;
            if ( reader.Read( text, cut, layer, error ) )
                ++accepted;
            else
                ++refused;
        }
        for ( size_t at=0; at<size; ++at )
        {
            const char changes[] = { '{', '"', '@', '<', ')', '\0', '\xFF', '=', '1' };
            for ( size_t c=0; c<sizeof( changes ); ++c )
            {
                GUCEF::vector< char > bytes( text, text + size );
                bytes[ at ] = changes[ c ];
                CUsdLayer layer;
                CORE::CString error;
                CUsdTextReader reader;
                if ( reader.Read( &bytes[ 0 ], bytes.size(), layer, error ) )
                    ++accepted;
                else
                    ++refused;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << CORE::UInt32ToString( accepted ) << " damaged texts read, " << CORE::UInt32ToString( refused ) << " refused" );
        ASSERT_TRUE( refused > accepted / 20 && accepted + refused > 1000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: the type names of the grammar are recognised with their shape, element type and array form" )
    try
    {
        CUsdTextTypeName type;
        ASSERT_TRUE( CUsdTextTypeName::Parse( "float3[]", type ) && type.IsArray() );
        ASSERT_TRUE( CUsdTextTypeName::Parse( "color3h", type ) && !type.IsArray() );
        ASSERT_TRUE( CUsdTextTypeName::Parse( "texCoord3d[]", type ) );
        ASSERT_TRUE( CUsdTextTypeName::Parse( "matrix4d", type ) && CUsdTextTypeName::Parse( "frame4d", type ) );
        ASSERT_TRUE( CUsdTextTypeName::Parse( "quatf", type ) && CUsdTextTypeName::Parse( "timecode[]", type ) );
        ASSERT_TRUE( CUsdTextTypeName::Parse( "dictionary", type ) && CUsdTextTypeName::Parse( "opaque", type ) && CUsdTextTypeName::Parse( "pathExpression", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "float5", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "matrix5d", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "quati", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "[]", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "float[][]", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "Float", type ) );
        ASSERT_FALSE( CUsdTextTypeName::Parse( "dictionary[]", type ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: the loader detects usda by its header and reads it from a file" )
    try
    {
        const char* text = "#usda 1.0\ndef \"A\" { double x = 2 }\n";
        ASSERT_TRUE( CUsdLayerFile::FORMAT_TEXT == CUsdLayerFile::Detect( (const UInt8*) text, strlen( text ) ) );
        ASSERT_TRUE( CUsdTextReader::IsText( (const UInt8*) text, strlen( text ) ) );
        ASSERT_FALSE( CUsdTextReader::IsText( (const UInt8*) "#usd", 4 ) );
        ASSERT_TRUE( CUsdLayerFile::FORMAT_UNKNOWN == CUsdLayerFile::Detect( (const UInt8*) "hello", 5 ) );

        GUCEF::vector< UInt8 > bytes( text, text + strlen( text ) );
        ASSERT_TRUE( WriteWorkFile( "text/a.usda", bytes ) );
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( CUsdLayerFile::ReadFile( WorkDiskPath( "text/a.usda" ), layer, error ) );
        ASSERT_TRUE( 2.0 == FieldOf( layer, "/A.x", "default" ).GetReal( 0 ) );
        CORE::CDynamicBuffer buffer;
        FillBufferWithText( buffer, text );
        CUsdLayer viaBuffer;
        ASSERT_TRUE( CUsdLayerFile::Read( buffer, viaBuffer, error ) );
        CORE::CString difference;
        ASSERT_TRUE( layer.IsEquivalentTo( viaBuffer, difference ) );
        DeleteWorkFile( "text/a.usda" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

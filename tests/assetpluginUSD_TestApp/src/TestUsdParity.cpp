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
#include "assetpluginUSD_CUsdCrateReader.h"
#include "assetpluginUSD_CUsdLayerFile.h"

#include "TestUsdSupport.h"
#include "TestUsdCrateWriter.h"
#include "TestUsdParity.h"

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

/** A scene of the features that every crate version from 0.2.0 has */
static const char* const g_sceneText =
    "#usda 1.0\n"
    "(\n"
    "    defaultPrim = \"World\"\n"
    "    metersPerUnit = 0.01\n"
    "    upAxis = \"Y\"\n"
    "    startTimeCode = 1\n"
    "    endTimeCode = 24\n"
    "    customLayerData = { string note = \"parity\"; int[] numbers = [3, 1, 2]; dictionary inner = { double x = 0.5 } }\n"
    "    subLayers = [ @./base.usda@, @./shifted.usda@ (offset = 10; scale = 0.5) ]\n"
    ")\n"
    "def Xform \"World\" (\n"
    "    kind = \"group\"\n"
    "    apiSchemas = [\"MaterialBindingAPI\"]\n"
    "    prepend references = [ @./other.usd@</Other>, @./second.usd@ (offset = 12.5; scale = 2) ]\n"
    "    inherits = </_Class>\n"
    "    variants = { string look = \"red\" }\n"
    "    variantSets = [\"look\"]\n"
    "    customData = { bool b = true; float3 v = (1, 2, 3); token t = \"tok\"; asset a = @./a@ }\n"
    ")\n"
    "{\n"
    "    def Mesh \"Cube\" (\n"
    "        instanceable = true\n"
    "    )\n"
    "    {\n"
    "        int[] faceVertexCounts = [4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4]\n"
    "        int[] faceVertexIndices = [0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 5, 4, 2, 3, 7, 6, 0, 3, 7, 4, 1, 2, 6, 5]\n"
    "        point3f[] points = [(-1, -1, -1), (1, -1, -1), (1, 1, -1), (-1, 1, -1), (-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)] (\n"
    "            interpolation = \"vertex\"\n"
    "        )\n"
    "        float3[] extent = [(-1, -1, -1), (1, 1, 1)]\n"
    "        normal3f[] normals = [(0, 0, 1), (0, 0, -1)] ( interpolation = \"faceVarying\" )\n"
    "        texCoord2f[] primvars:st = [(0, 0), (1, 0), (1, 1), (0, 1)] ( interpolation = \"vertex\" )\n"
    "        float[] weights = [0.5, 0.5, 0.25, 0.25, 0.5, 0.5, 0.25, 0.25, 0.5, 0.5, 0.25, 0.25, 0.5, 0.5, 0.25, 0.25, 0.5, 0.5]\n"
    "        double[] doubles = [0.1, 0.2, 0.3]\n"
    "        half3 h = (0.5, 1, 2)\n"
    "        uniform token subdivisionScheme = \"none\"\n"
    "        custom double size = 2.5\n"
    "        quatf orient = (1, 0, 0, 0)\n"
    "        quatd orientD = (0.5, 0.5, -0.5, 0.5)\n"
    "        matrix4d xform = ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (5, 6, 7, 1))\n"
    "        matrix2d m2 = ((1, 0), (0, 1))\n"
    "        uint64 big = 18446744073709551615\n"
    "        int64 neg = -5000000000\n"
    "        uchar u = 200\n"
    "        float f = 0.1\n"
    "        string text = \"gr\xC3\xBC\xC3\x9F" "e\"\n"
    "        string[] names = [\"a\", \"b\", \"c\"]\n"
    "        asset tex = @./tex/a.png@\n"
    "        rel material:binding = </World/Looks/Mat>\n"
    "        double xformOp:translate.timeSamples = { 1: 0, 12: 5.5, 24: 11 }\n"
    "        float3[] pos.timeSamples = { 1: [(0, 0, 0)], 2: [(1, 1, 1)] }\n"
    "        double hidden = None\n"
    "        float outputs:out.connect = </World/Looks/Mat.inputs:in>\n"
    "        variantSet \"look\" = {\n"
    "            \"red\" { double d = 1 }\n"
    "            \"blue\" ( doc = \"blue variant\" ) { def Sphere \"InBlue\" {} }\n"
    "        }\n"
    "    }\n"
    "    def Scope \"Looks\"\n"
    "    {\n"
    "        def Material \"Mat\"\n"
    "        {\n"
    "            float inputs:in = 1\n"
    "        }\n"
    "    }\n"
    "    over \"Overridden\" { }\n"
    "}\n"
    "class \"_Class\" { }\n";

/** The features that need a newer crate version: payloads and timecodes (0.9.0 and 0.8.0), relocates (0.11.0) */
static const char* const g_newSceneText =
    "#usda 1.0\n"
    "(\n"
    "    relocates = { </World/Old>: </World/New>, </World/Gone>: <> }\n"
    ")\n"
    "def Xform \"World\" (\n"
    "    prepend payload = @./heavy.usd@</Heavy> (offset = 3; scale = 0.5)\n"
    "    append payload = @./lazy.usd@\n"
    "    relocates = { <Child/Old>: <Child/New> }\n"
    ")\n"
    "{\n"
    "    timecode t = 12.5\n"
    "    timecode[] ts = [1, 2, 3]\n"
    "    def Scope \"Child\" {}\n"
    "}\n";

/*-------------------------------------------------------------------------*/

static bool
ParseText( const char* text, CUsdLayer& layer, CORE::CString& error )
{
    CUsdTextReader reader;
    return reader.Read( text, strlen( text ), layer, error );
}

/*-------------------------------------------------------------------------*/

/** The text layer written as a crate of the version and read back: tells how it differs, if it does */
static bool
SurvivesCrate( const CUsdLayer& original, UInt8 minor, UInt8 patch, UInt32 chunkSize, bool literalOnly, CORE::CString& difference )
{
    CTestCrateWriter writer;
    writer.SetVersion( minor, patch );
    writer.SetChunkSize( chunkSize );
    writer.SetLiteralOnlyBlocks( literalOnly );
    TByteVector bytes;
    CORE::CString error;
    if ( !writer.Write( original, bytes, error ) )
    {
        difference = "not written: " + error;
        return false;
    }
    CORE::CDynamicBuffer buffer;
    FillBuffer( buffer, bytes );
    CUsdCrateReader reader;
    CUsdLayer result;
    if ( !reader.Read( buffer, result, error ) )
    {
        difference = "not read: " + error;
        return false;
    }
    return original.IsEquivalentTo( result, difference ) && result.IsEquivalentTo( original, difference );
}

/*-------------------------------------------------------------------------*/

void
PerformUsdParityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Parity" );

    GUCEF_TESTFW_TESTCASE( "Parity: the layer of a text scene is the layer of the same scene as a crate, in every crate version from 0.2.0" )
    try
    {
        CUsdLayer text;
        CORE::CString error;
        const bool parsed = ParseText( g_sceneText, text, error );
        if ( !parsed )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( parsed );
        ASSERT_TRUE( text.GetSpecCount() > 40 );

        const UInt8 versions[] = { 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15 };
        for ( size_t v=0; v<sizeof( versions ); ++v )
        {
            CORE::CString difference;
            const bool same = SurvivesCrate( text, versions[ v ], 0, 0, false, difference );
            if ( !same )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: parity with crate 0." << CORE::UInt32ToString( versions[ v ] ) << ": " << difference );
            }
            ASSERT_TRUE( same );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parity: the features of the newer crate versions (payloads, timecodes, relocates) are the same as text and as crate" )
    try
    {
        CUsdLayer text;
        CORE::CString error;
        const bool parsed = ParseText( g_newSceneText, text, error );
        if ( !parsed )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( parsed );
        const UInt8 versions[] = { 11, 12, 14, 15 };
        for ( size_t v=0; v<sizeof( versions ); ++v )
        {
            CORE::CString difference;
            const bool same = SurvivesCrate( text, versions[ v ], 0, 0, false, difference );
            if ( !same )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: parity with crate 0." << CORE::UInt32ToString( versions[ v ] ) << ": " << difference );
            }
            ASSERT_TRUE( same );
        }
        // the crate versions below refuse what they cannot hold
        CORE::CString difference;
        ASSERT_FALSE( SurvivesCrate( text, 7, 0, 0, false, difference ) );
        ASSERT_FALSE( SurvivesCrate( text, 10, 0, 0, false, difference ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parity: the crate of a text scene read through chunked and literal-only compression is the same layer" )
    try
    {
        CUsdLayer text;
        CORE::CString error;
        ASSERT_TRUE( ParseText( g_sceneText, text, error ) );
        CORE::CString difference;
        ASSERT_TRUE( SurvivesCrate( text, 8, 0, 128, false, difference ) );
        ASSERT_TRUE( SurvivesCrate( text, 15, 0, 0, true, difference ) );
        ASSERT_TRUE( SurvivesCrate( text, 15, 0, 33, true, difference ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parity: a .usd file holds either format and the loader gives the same layer for both" )
    try
    {
        CUsdLayer text;
        CORE::CString error;
        ASSERT_TRUE( ParseText( g_sceneText, text, error ) );
        CTestCrateWriter writer;
        writer.SetVersion( 8, 0 );
        TByteVector crateBytes;
        ASSERT_TRUE( writer.Write( text, crateBytes, error ) );
        GUCEF::vector< UInt8 > textBytes( g_sceneText, g_sceneText + strlen( g_sceneText ) );
        ASSERT_TRUE( WriteWorkFile( "parity/scene_crate.usd", crateBytes ) );
        ASSERT_TRUE( WriteWorkFile( "parity/scene_text.usd", textBytes ) );

        CUsdLayer fromCrate, fromText;
        ASSERT_TRUE( CUsdLayerFile::ReadFile( WorkDiskPath( "parity/scene_crate.usd" ), fromCrate, error ) );
        ASSERT_TRUE( CUsdLayerFile::ReadFile( WorkDiskPath( "parity/scene_text.usd" ), fromText, error ) );
        ASSERT_TRUE( fromCrate.IsCrate() && !fromText.IsCrate() );
        CORE::CString difference;
        ASSERT_TRUE( fromCrate.IsEquivalentTo( fromText, difference ) && fromText.IsEquivalentTo( fromCrate, difference ) );
        DeleteWorkFile( "parity/scene_crate.usd" );
        DeleteWorkFile( "parity/scene_text.usd" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parity: the values of a text scene are the values the crate reader gives for the crate of that scene" )
    try
    {
        CUsdLayer text;
        CORE::CString error;
        ASSERT_TRUE( ParseText( g_sceneText, text, error ) );
        CTestCrateWriter writer;
        writer.SetVersion( 15, 0 );
        TByteVector bytes;
        ASSERT_TRUE( writer.Write( text, bytes, error ) );
        CORE::CDynamicBuffer buffer;
        FillBuffer( buffer, bytes );
        CUsdCrateReader reader;
        CUsdLayer crate;
        ASSERT_TRUE( reader.Read( buffer, crate, error ) );

        CUsdValue a, b;
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.orient" ), "default", a ) && crate.GetField( CUsdPath( "/World/Cube.orient" ), "default", b ) && a == b );
        ASSERT_TRUE( 1.0 == b.GetReal( 0 ) && 0.0 == b.GetReal( 1 ) );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.orientD" ), "default", a ) && crate.GetField( CUsdPath( "/World/Cube.orientD" ), "default", b ) && a == b );
        ASSERT_TRUE( 0.5 == b.GetReal( 0 ) && 0.5 == b.GetReal( 1 ) && -0.5 == b.GetReal( 2 ) && 0.5 == b.GetReal( 3 ) );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.f" ), "default", a ) && crate.GetField( CUsdPath( "/World/Cube.f" ), "default", b ) && a == b && (Float64) 0.1f == b.GetReal( 0 ) );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.xform" ), "default", a ) && crate.GetField( CUsdPath( "/World/Cube.xform" ), "default", b ) && a == b && 5.0 == b.GetReal( 12 ) );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.big" ), "default", a ) && crate.GetField( CUsdPath( "/World/Cube.big" ), "default", b ) && a == b && -1 == b.GetInt( 0 ) );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.xformOp:translate" ), "timeSamples", a ) && crate.GetField( CUsdPath( "/World/Cube.xformOp:translate" ), "timeSamples", b ) && a == b && 3 == b.GetTimeSampleCount() );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World" ), "references", a ) && crate.GetField( CUsdPath( "/World" ), "references", b ) && a == b );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World" ), "customData", a ) && crate.GetField( CUsdPath( "/World" ), "customData", b ) && a == b );
        ASSERT_TRUE( text.GetField( CUsdPath( "/" ), "subLayerOffsets", a ) && crate.GetField( CUsdPath( "/" ), "subLayerOffsets", b ) && a == b );
        ASSERT_TRUE( text.GetField( CUsdPath( "/World/Cube.outputs:out" ), "connectionPaths", a ) && crate.GetField( CUsdPath( "/World/Cube.outputs:out" ), "connectionPaths", b ) && a == b );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

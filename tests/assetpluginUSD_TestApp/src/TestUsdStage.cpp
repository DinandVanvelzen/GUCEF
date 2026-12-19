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

#include "assetpluginUSD_CUsdStage.h"
#include "assetpluginUSD_CUsdPrim.h"
#include "assetpluginUSD_CUsdTextReader.h"

#include "TestUsdSupport.h"
#include "TestUsdCrateWriter.h"
#include "TestUsdZipWriter.h"
#include "TestUsdStage.h"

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

/** Opens the stage of a file of the work folder */
static bool
OpenStage( CUsdStage& stage, const char* relativePath )
{GUCEF_TRACE;

    CORE::CString error;
    if ( stage.Open( WorkDiskPath( relativePath ), error ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
GetNumber( const CUsdStage& stage, const char* primPath, const char* attribute, Float64& value )
{GUCEF_TRACE;

    CUsdPrim prim;
    CUsdValue found;
    if ( !stage.GetPrim( CUsdPath( primPath ), prim ) || !prim.GetAttribute( attribute, found ) || found.GetNumberCount() < 1 )
        return false;
    value = found.GetReal( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** True when the attribute has the value */
static bool
HasNumber( const CUsdStage& stage, const char* primPath, const char* attribute, Float64 expected )
{GUCEF_TRACE;

    Float64 value = 0;
    return GetNumber( stage, primPath, attribute, value ) && value == expected;
}

/*-------------------------------------------------------------------------*/

static bool
HasName( const CORE::CString::StringVector& names, const char* name )
{GUCEF_TRACE;

    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
HasWarning( const CUsdStage& stage, const char* part )
{GUCEF_TRACE;

    for ( size_t i=0; i<stage.GetWarnings().size(); ++i )
        if ( stage.GetWarnings()[ i ].HasSubstr( part ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The layer with the opinions of the kinds of arcs named in 'flags', for the strength order test: every arc brings x with its own number */
static CORE::CString
StrengthLayerText( bool local, bool inherit, bool variant, bool reference, bool specialize )
{GUCEF_TRACE;

    CORE::CString text = "#usda 1.0\n";
    text += "class \"C1\" { double x = 2 }\n";
    text += "class \"C2\" { double x = 5 }\n";
    text += "def \"Ref\" { double x = 4 }\n";
    text += "def \"P\" (\n";
    if ( inherit )
        text += "    inherits = </C1>\n";
    if ( reference )
        text += "    references = </Ref>\n";
    if ( specialize )
        text += "    specializes = </C2>\n";
    text += "    variants = { string v = \"on\" }\n";
    text += "    variantSets = [\"v\"]\n";
    text += ")\n{\n";
    if ( local )
        text += "    double x = 1\n";
    text += "    variantSet \"v\" = {\n";
    text += variant ? "        \"on\" { double x = 3 }\n" : "        \"on\" { double other = 3 }\n";
    text += "    }\n}\n";
    return text;
}

/*-------------------------------------------------------------------------*/

void
PerformUsdStageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Stage" );

    GUCEF_TESTFW_TESTCASE( "Stage: sublayers compose in strength order, with their time offsets and scales" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/sub/root.usda",
            "#usda 1.0\n( subLayers = [ @./strong.usda@, @./weak.usda@ (offset = 10; scale = 2) ] metersPerUnit = 1 upAxis = \"Z\" )\n"
            "over \"A\" { double z = 7 }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/sub/strong.usda", "#usda 1.0\nover \"A\" { double x = 1 }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/sub/weak.usda",
            "#usda 1.0\ndef Xform \"A\" { double x = 2\n double y = 5\n double w.timeSamples = { 1: 5, 2: 6 }\n def Cube \"Child\" {} }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/sub/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/A", "x", 1 ) );
        ASSERT_TRUE( HasNumber( stage, "/A", "y", 5 ) );
        ASSERT_TRUE( HasNumber( stage, "/A", "z", 7 ) );
        CUsdPrim prim;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/A" ), prim ) );
        ASSERT_TRUE( prim.GetTypeName() == "Xform" );
        ASSERT_TRUE( prim.IsDefined() );
        CUsdValue samples;
        ASSERT_TRUE( prim.GetTimeSamples( "w", samples ) && 2 == samples.GetTimeSampleCount() );
        ASSERT_TRUE( 12 == samples.GetTimeSampleTime( 0 ) && 14 == samples.GetTimeSampleTime( 1 ) );
        CORE::CString::StringVector children;
        prim.GetChildNames( children );
        ASSERT_TRUE( 1 == children.size() && children[ 0 ] == "Child" );
        ASSERT_TRUE( 1.0 == stage.GetMetersPerUnit() && 'Z' == stage.GetUpAxis() );
        stage.GetChildNames( CUsdPath::AbsoluteRoot(), children );
        ASSERT_TRUE( 1 == children.size() && children[ 0 ] == "A" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: references, internal and external, bring children and values; paths follow the prim; the layer offset moves the samples" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/ref/model.usda",
            "#usda 1.0\n( defaultPrim = \"Model\" )\n"
            "def Xform \"Model\" {\n    double a = 1\n    double b = 2\n    double t.timeSamples = { 1: 10, 2: 20 }\n"
            "    def Mesh \"Body\" { double size = 3 }\n    rel target = </Model/Body>\n"
            "    double c.connect = </Model/Body.size>\n}\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/ref/root.usda",
            "#usda 1.0\n"
            "def \"Inst1\" ( references = @./model.usda@ ) { double a = 100 }\n"
            "def \"Inst2\" ( references = @./model.usda@</Model> (offset = 5; scale = 2) ) { }\n"
            "def \"Inst3\" ( references = </Inst1> ) { double b = 55 }\n"
            "def \"Missing\" ( references = @./nothere.usda@</X> ) { double m = 4 }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/ref/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/Inst1", "a", 100 ) && HasNumber( stage, "/Inst1", "b", 2 ) );
        ASSERT_TRUE( HasNumber( stage, "/Inst1/Body", "size", 3 ) );
        CUsdPrim inst1;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Inst1" ), inst1 ) );
        ASSERT_TRUE( inst1.GetTypeName() == "Xform" );
        CORE::CString::StringVector targets;
        inst1.GetRelationshipTargets( "target", targets );
        ASSERT_TRUE( 1 == targets.size() && targets[ 0 ] == "/Inst1/Body" );
        inst1.GetConnections( "c", targets );
        ASSERT_TRUE( 1 == targets.size() && targets[ 0 ] == "/Inst1/Body.size" );

        CUsdPrim inst2;
        CUsdValue samples;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Inst2" ), inst2 ) && inst2.GetTimeSamples( "t", samples ) );
        ASSERT_TRUE( 7 == samples.GetTimeSampleTime( 0 ) && 9 == samples.GetTimeSampleTime( 1 ) );

        CUsdPrim inst3;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Inst3" ), inst3 ) );
        ASSERT_TRUE( HasNumber( stage, "/Inst3", "b", 55 ) && HasNumber( stage, "/Inst3", "a", 100 ) );
        ASSERT_TRUE( HasNumber( stage, "/Inst3/Body", "size", 3 ) );
        inst3.GetRelationshipTargets( "target", targets );
        ASSERT_TRUE( 1 == targets.size() && targets[ 0 ] == "/Inst3/Body" );

        ASSERT_TRUE( HasNumber( stage, "/Missing", "m", 4 ) );
        ASSERT_TRUE( HasWarning( stage, "nothere.usda" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: payloads compose like references" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/payload/heavy.usda", "#usda 1.0\n( defaultPrim = \"Heavy\" )\ndef Mesh \"Heavy\" { double points = 8 }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/payload/root.usda", "#usda 1.0\ndef \"P\" ( payload = @./heavy.usda@ ) { }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/payload/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/P", "points", 8 ) );
        CUsdPrim prim;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/P" ), prim ) && prim.GetTypeName() == "Mesh" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: inherits bring the values of a class, the prim wins over it; classes are abstract; classes inside a reference are found" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/inherit/m.usda",
            "#usda 1.0\n( defaultPrim = \"M\" )\n"
            "def Xform \"M\" ( inherits = </M/_cls> ) {\n    class \"_cls\" { double v = 4\n double speed = 1 }\n    double speed = 8\n}\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/inherit/root.usda",
            "#usda 1.0\n"
            "class \"_class_Base\" { double speed = 5\n double weight = 3 }\n"
            "def \"A\" ( inherits = </_class_Base> ) { double weight = 9 }\n"
            "def \"Inst\" ( references = @./m.usda@ ) { }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/inherit/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/A", "speed", 5 ) && HasNumber( stage, "/A", "weight", 9 ) );
        CUsdPrim base;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/_class_Base" ), base ) && base.IsAbstract() );
        CUsdPrim a;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/A" ), a ) && !a.IsAbstract() );
        ASSERT_TRUE( HasNumber( stage, "/Inst", "v", 4 ) && HasNumber( stage, "/Inst", "speed", 8 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: a variant selection picks the variant; a weaker opinion can make the selection; no selection means no variant" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/variant/car.usda",
            "#usda 1.0\n( defaultPrim = \"Car\" )\n"
            "def Xform \"Car\" ( variants = { string color = \"red\" } variantSets = [\"color\", \"wheels\"] )\n{\n"
            "    double base = 0\n"
            "    variantSet \"color\" = {\n"
            "        \"red\" { double r = 1\n def Cube \"Body\" {} }\n"
            "        \"blue\" { double r = 2 }\n"
            "    }\n"
            "    variantSet \"wheels\" = {\n"
            "        \"four\" { double w = 4 }\n"
            "    }\n}\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/variant/root.usda",
            "#usda 1.0\n"
            "def \"Red\" ( references = @./car.usda@ ) { }\n"
            "def \"Blue\" ( references = @./car.usda@ variants = { string color = \"blue\" } ) { }\n"
            "def \"Both\" ( references = @./car.usda@ variants = { string wheels = \"four\" } ) { }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/variant/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/Red", "r", 1 ) && HasNumber( stage, "/Red", "base", 0 ) );
        CUsdPrim red;
        CORE::CString::StringVector children;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Red" ), red ) );
        red.GetChildNames( children );
        ASSERT_TRUE( 1 == children.size() && children[ 0 ] == "Body" );
        ASSERT_TRUE( HasNumber( stage, "/Blue", "r", 2 ) );
        CUsdPrim blue;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Blue" ), blue ) );
        blue.GetChildNames( children );
        ASSERT_TRUE( children.empty() );
        Float64 value = 0;
        ASSERT_FALSE( GetNumber( stage, "/Red", "w", value ) );
        ASSERT_TRUE( HasNumber( stage, "/Both", "w", 4 ) && HasNumber( stage, "/Both", "r", 1 ) );

        // no selection: no variant
        ASSERT_TRUE( WriteWorkText( "stage/variant/none.usda",
            "#usda 1.0\ndef \"X\" ( variantSets = [\"color\"] ) {\n variantSet \"color\" = { \"red\" { double r = 1 } }\n}\n" ) );
        CUsdStage none;
        ASSERT_TRUE( OpenStage( none, "stage/variant/none.usda" ) );
        ASSERT_FALSE( GetNumber( none, "/X", "r", value ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: the strength order is local, inherits, variants, references, specializes" )
    try
    {
        // every combination of two or more opinions: the strongest present one gives the value
        const char* names[ 5 ] = { "local", "inherit", "variant", "reference", "specialize" };
        const Float64 values[ 5 ] = { 1, 2, 3, 4, 5 };
        for ( UInt32 mask=1; mask<32; ++mask )
        {
            const CORE::CString text = StrengthLayerText( 0 != ( mask & 1 ), 0 != ( mask & 2 ), 0 != ( mask & 4 ), 0 != ( mask & 8 ), 0 != ( mask & 16 ) );
            ASSERT_TRUE( WriteWorkText( "stage/strength/s.usda", text.C_String() ) );
            CUsdStage stage;
            ASSERT_TRUE( OpenStage( stage, "stage/strength/s.usda" ) );
            Float64 expected = 0;
            for ( UInt32 bit=0; bit<5 && 0 == expected; ++bit )
                if ( 0 != ( mask & ( 1 << bit ) ) )
                    expected = values[ bit ];
            if ( !HasNumber( stage, "/P", "x", expected ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: strength order: opinions " << mask << " should give " << expected << " (strongest " << names[ 0 ] << ".." << names[ 4 ] << ")" );
                ASSERT_TRUE( false );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: relocates move a prim of a reference to another name" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/relocate/model.usda",
            "#usda 1.0\n( defaultPrim = \"Model\" )\ndef \"Model\" {\n    def \"Old\" { double h = 1 }\n    def \"Keep\" { }\n}\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/relocate/root.usda",
            "#usda 1.0\n( relocates = { </Model/Old>: </Model/New> } )\n"
            "def \"Model\" ( references = @./model.usda@ ) {\n    over \"New\" { double extra = 2 }\n}\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/relocate/root.usda" ) );
        CUsdPrim model;
        CORE::CString::StringVector children;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/Model" ), model ) );
        model.GetChildNames( children );
        ASSERT_TRUE( HasName( children, "New" ) && HasName( children, "Keep" ) && !HasName( children, "Old" ) );
        ASSERT_TRUE( HasNumber( stage, "/Model/New", "h", 1 ) && HasNumber( stage, "/Model/New", "extra", 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: instances with the same arcs share a prototype; the opinions below an instance are not part of it" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/instance/a.usda",
            "#usda 1.0\n( defaultPrim = \"A\" )\ndef Xform \"A\" { def Mesh \"Body\" { double size = 3 } }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/instance/b.usda",
            "#usda 1.0\n( defaultPrim = \"B\" )\ndef Xform \"B\" { def Mesh \"Body\" { double size = 4 } }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/instance/root.usda",
            "#usda 1.0\n"
            "def \"I1\" ( instanceable = true references = @./a.usda@ ) { double own = 1\n over \"Body\" { double size = 99 } }\n"
            "def \"I2\" ( instanceable = true references = @./a.usda@ ) { double own = 2 }\n"
            "def \"I3\" ( instanceable = true references = @./b.usda@ ) { }\n"
            "def \"N\" ( references = @./a.usda@ ) { }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/instance/root.usda" ) );
        CUsdPrim i1, i2, i3, n, b1, b2;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/I1" ), i1 ) && stage.GetPrim( CUsdPath( "/I2" ), i2 ) && stage.GetPrim( CUsdPath( "/I3" ), i3 ) && stage.GetPrim( CUsdPath( "/N" ), n ) );
        ASSERT_TRUE( i1.IsInstance() && i2.IsInstance() && i3.IsInstance() && !n.IsInstance() );
        ASSERT_TRUE( i1.GetSourcePath() == i2.GetSourcePath() && i1.GetSourcePath() != i3.GetSourcePath() && n.GetSourcePath() == n.GetPath() );
        ASSERT_TRUE( HasNumber( stage, "/I1", "own", 1 ) && HasNumber( stage, "/I2", "own", 2 ) );
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/I1/Body" ), b1 ) && stage.GetPrim( CUsdPath( "/I2/Body" ), b2 ) );
        ASSERT_TRUE( b1.IsInstanceProxy() && b1.GetSourcePath() == b2.GetSourcePath() );
        ASSERT_TRUE( HasNumber( stage, "/I1/Body", "size", 3 ) && HasNumber( stage, "/I3/Body", "size", 4 ) );
        CORE::CString::StringVector children;
        i1.GetChildNames( children );
        ASSERT_TRUE( 1 == children.size() && children[ 0 ] == "Body" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: cycles in references and sublayers are reported and do not hang" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/cycle/root.usda",
            "#usda 1.0\n( subLayers = [ @./other.usda@ ] )\n"
            "def \"A\" ( references = </B> ) { double a = 1 }\n"
            "def \"B\" ( references = </A> ) { double b = 2 }\n"
            "def \"S\" ( references = </S> ) { double s = 3 }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/cycle/other.usda", "#usda 1.0\n( subLayers = [ @./root.usda@ ] )\nover \"A\" { double o = 4 }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/cycle/root.usda" ) );
        ASSERT_TRUE( HasNumber( stage, "/A", "a", 1 ) && HasNumber( stage, "/A", "b", 2 ) && HasNumber( stage, "/A", "o", 4 ) );
        ASSERT_TRUE( HasNumber( stage, "/S", "s", 3 ) );
        ASSERT_TRUE( HasWarning( stage, "cycle" ) );
        ASSERT_TRUE( HasWarning( stage, "sublayer" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: deactivated prims, over prims, API schema operations, metadata defaults" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "stage/misc/base.usda",
            "#usda 1.0\n( defaultPrim = \"M\" )\ndef \"M\" ( apiSchemas = [\"Bar\", \"Baz\"] ) { }\n" ) );
        ASSERT_TRUE( WriteWorkText( "stage/misc/root.usda",
            "#usda 1.0\n"
            "def \"P\" ( active = false ) { def \"C\" { } }\n"
            "over \"OnlyOver\" { }\n"
            "def \"A\" ( prepend apiSchemas = [\"Foo\"] references = @./base.usda@ ) { }\n"
            "def \"B\" ( delete apiSchemas = [\"Bar\"] references = @./base.usda@ ) { }\n" ) );
        CUsdStage stage;
        ASSERT_TRUE( OpenStage( stage, "stage/misc/root.usda" ) );
        CUsdPrim p, over, a, b;
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/P" ), p ) && !p.IsActive() );
        CORE::CString::StringVector names;
        p.GetChildNames( names );
        ASSERT_TRUE( names.empty() );
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/OnlyOver" ), over ) && !over.IsDefined() );
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/A" ), a ) );
        a.GetApiSchemas( names );
        ASSERT_TRUE( 3 == names.size() && names[ 0 ] == "Foo" && names[ 1 ] == "Bar" && names[ 2 ] == "Baz" );
        ASSERT_TRUE( a.HasApiSchema( "Baz" ) && !a.HasApiSchema( "Qux" ) );
        ASSERT_TRUE( stage.GetPrim( CUsdPath( "/B" ), b ) );
        b.GetApiSchemas( names );
        ASSERT_TRUE( 1 == names.size() && names[ 0 ] == "Baz" );
        ASSERT_TRUE( 0.01 == stage.GetMetersPerUnit() && 'Y' == stage.GetUpAxis() && 24 == stage.GetTimeCodesPerSecond() );
        ASSERT_FALSE( stage.GetPrim( CUsdPath( "/Nothing" ), a ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage: a crate root layer, and files in a usdz package that name each other with relative paths" )
    try
    {
        // a crate root layer that references a text layer
        CUsdLayer crateLayer;
        CORE::CString error;
        const char* crateText = "#usda 1.0\ndef \"C\" ( references = @./model.usda@</Model> ) { double mine = 3 }\n";
        CUsdTextReader reader;
        ASSERT_TRUE( reader.Read( crateText, strlen( crateText ), crateLayer, error ) );
        CTestCrateWriter writer;
        TByteVector crateBytes;
        ASSERT_TRUE( writer.Write( crateLayer, crateBytes, error ) );
        ASSERT_TRUE( WriteWorkFile( "stage/crate/root.usdc", crateBytes ) );
        ASSERT_TRUE( WriteWorkText( "stage/crate/model.usda", "#usda 1.0\ndef \"Model\" { double a = 6 }\n" ) );
        CUsdStage crateStage;
        ASSERT_TRUE( OpenStage( crateStage, "stage/crate/root.usdc" ) );
        ASSERT_TRUE( HasNumber( crateStage, "/C", "mine", 3 ) && HasNumber( crateStage, "/C", "a", 6 ) );

        // the package: root layer first, files next to and below it
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        const char* rootText = "#usda 1.0\ndef \"R\" ( references = @./sub/a.usda@</A> ) { }\n";
        const char* subText = "#usda 1.0\ndef \"A\" { asset tex = @../tex.png@\n double k = 11 }\n";
        names.push_back( "root.usda" );
        contents.push_back( TByteVector( rootText, rootText + strlen( rootText ) ) );
        names.push_back( "sub/a.usda" );
        contents.push_back( TByteVector( subText, subText + strlen( subText ) ) );
        names.push_back( "tex.png" );
        contents.push_back( TByteVector( 8, 0x55 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );
        ASSERT_TRUE( WriteWorkFile( "stage/pack/model.usdz", zip ) );
        CUsdStage packStage;
        ASSERT_TRUE( OpenStage( packStage, "stage/pack/model.usdz" ) );
        ASSERT_TRUE( HasNumber( packStage, "/R", "k", 11 ) );
        CUsdPrim r;
        CUsdValue texture;
        CORE::CString layerIdentifier;
        ASSERT_TRUE( packStage.GetPrim( CUsdPath( "/R" ), r ) && r.GetAttributeWithLayer( "tex", texture, layerIdentifier ) );
        const CORE::CString textureFile = packStage.GetResolver().Resolve( layerIdentifier, texture.GetString() );
        ASSERT_FALSE( textureFile.IsNULLOrEmpty() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( packStage.GetResolver().ReadFile( textureFile, content ) && 8 == content.GetDataSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

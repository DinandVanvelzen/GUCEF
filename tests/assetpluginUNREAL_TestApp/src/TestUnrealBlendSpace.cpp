/*
 *  assetpluginUNREAL_TestApp: Tests of the BlendSpace reader and converter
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealBlendSpaceReader.h"
#include "assetpluginUNREAL_CUnrealBlendSpaceConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealBlendSpace.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-4;
}

/*-------------------------------------------------------------------------*/

/** One sample of a test blend space */
struct SSampleSpec
{
    const char* animation;      /**< object name of the AnimSequence, in the package /Game/A/<animation> */
    double x;
    double y;
    double rate;                /**< 1: not written */
};

/** What a test blend space holds; the members that are not set are left out of the package, as the engine leaves out default values */
struct SSpaceSpec
{
    const char* className;
    bool twoDimensions;
    const char* axisName;       /**< DisplayName of the first axis, NULL: not written */
    double minimum;
    double maximum;
    int gridNum;                /**< 0: not written */
    double smoothingTime;       /**< 0: no InterpolationParam */
    const char* smoothingType;  /**< NULL: the type is not written */
    double weightSpeed;
    bool loopOff;
    int segments;               /**< 1D: write BlendSpaceData segments between the neighbouring samples */
    int triangles;              /**< 2D: 1 writes BlendSpaceData triangles (0,1,2), (1,3,2) */
    int grid;                   /**< 0: none, 1: the UE order, 2: an order that fits nothing */
    bool noInnerTags;           /**< the arrays of structs have no tag in front of the elements, as in old UE 4 packages */
    GUCEF::vector< SSampleSpec > samples;

    SSpaceSpec( void )
        : className( "BlendSpace1D" ), twoDimensions( false ), axisName( GUCEF_NULL ), minimum( 0 ), maximum( 100 ), gridNum( 0 )
        , smoothingTime( 0 ), smoothingType( GUCEF_NULL ), weightSpeed( 0 ), loopOff( false ), segments( 0 ), triangles( 0 ), grid( 0 ), noInnerTags( false ), samples() {}
};

static void
WriteVec( CTestByteWriter& b, bool wide, double x, double y, double z )
{
    if ( wide ) { b.F64( x ); b.F64( y ); b.F64( z ); }
    else { b.F32( (Float32) x ); b.F32( (Float32) y ); b.F32( (Float32) z ); }
}

static void
WriteFloat( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) ); b.F32( (Float32) value ); p.End( o );
}

static void
WriteInt( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value, Int32 arrayIndex = 0 )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ), false, arrayIndex ); b.I32( value ); p.End( o );
}

static void
WriteAxis( CTestPropertyWriter& p, CTestByteWriter& b, const SSpaceSpec& spec, UInt32 axis )
{
    CTestPropertyWriter::SOpen o = p.Begin( "BlendParameters", StructType( "BlendParameter" ), false, (Int32) axis );
    if ( 0 == axis && GUCEF_NULL != spec.axisName )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "DisplayName", T( "StrProperty" ) ); b.Str( spec.axisName ); p.End( a );
    }
    if ( spec.minimum != 0.0 )
        WriteFloat( p, b, "Min", spec.minimum );
    if ( spec.maximum != 100.0 )
        WriteFloat( p, b, "Max", spec.maximum );
    if ( spec.gridNum > 0 )
        WriteInt( p, b, "GridNum", spec.gridNum );
    p.None();
    p.End( o );
}

static void
WriteSampleIndexList( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* elementStruct, const GUCEF::vector< GUCEF::vector< Int32 > >& entries )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", StructType( elementStruct ) ) );
    b.I32( (Int32) entries.size() );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( name, elementStruct );
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t k=0; k<entries[ e ].size(); ++k )
            WriteInt( p, b, "SampleIndices", entries[ e ][ k ], (Int32) k );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/** The grid elements of the 2x2 test grid: the four samples sit at ( 0, 1 ), ( 2, 1 ), ( 1, 0 ), ( 1, 2 ) */
static void
WriteGridSamples( CTestPropertyWriter& p, CTestByteWriter& b, int mode, bool noInnerTag )
{
    CTestPropertyWriter::SOpen o = p.Begin( "GridSamples", T( "ArrayProperty", StructType( "EditorElement" ) ) );
    b.I32( 9 );
    CTestPropertyWriter::SOpen inner;
    const bool innerTag = !p.IsNewLayout() && !noInnerTag;
    if ( innerTag )
        inner = p.BeginInnerStructTag( "GridSamples", "EditorElement" );
    // the point ( x, y ) of the file order is the element x * 3 + y
    static const int pointOfSample[ 4 ][ 2 ] = { { 0, 1 }, { 2, 1 }, { 1, 0 }, { 1, 2 } };
    for ( int element=0; element<9; ++element )
    {
        int sample = -1;
        for ( int s=0; s<4; ++s )
        {
            const int index = 1 == mode ? pointOfSample[ s ][ 0 ] * 3 + pointOfSample[ s ][ 1 ] : ( 0 == s ? 0 : pointOfSample[ s ][ 0 ] * 3 + pointOfSample[ s ][ 1 ] );
            if ( index == element )
                sample = s;
        }
        if ( sample >= 0 )
        {
            WriteInt( p, b, "Indices", sample, 0 );
            CTestPropertyWriter::SOpen w = p.Begin( "Weights", T( "FloatProperty" ), false, 0 ); b.F32( 1.0f ); p.End( w );
        }
        p.None();
    }
    if ( innerTag )
        p.End( inner );
    p.End( o );
}

/** The package of a blend space as the spec says, in the layout of the versions; the export of the blend space is 1 */
static void
BuildBlendSpacePackage( Int32 legacy, Int32 ue4, Int32 ue5, const SSpaceSpec& spec, GUCEF::vector< UInt8 >& bytes, const char* objectName = "BS_Test" )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = CORE::CString( "/Game/A/" ) + objectName;
    const bool wide = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 spaceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, spec.className );
    const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/A/SK_Test" );
    const Int32 skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Test" );
    GUCEF::vector< Int32 > animations;
    for ( size_t s=0; s<spec.samples.size(); ++s )
    {
        const Int32 animationPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, CORE::CString( "/Game/A/" ) + spec.samples[ s ].animation );
        animations.push_back( writer.AddImport( "/Script/Engine", "AnimSequence", animationPackage, spec.samples[ s ].animation ) );
    }

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Skeleton", T( "ObjectProperty" ) ); body.I32( skeletonObject ); p.End( o );
    WriteAxis( p, body, spec, 0 );
    if ( spec.twoDimensions )
        WriteAxis( p, body, spec, 1 );
    if ( spec.smoothingTime > 0.0 )
    {
        o = p.Begin( "InterpolationParam", StructType( "InterpolationParameter" ), false, 0 );
        WriteFloat( p, body, "InterpolationTime", spec.smoothingTime );
        if ( GUCEF_NULL != spec.smoothingType )
        {
            CTestPropertyWriter::SOpen a = p.Begin( "InterpolationType", T( "ByteProperty", T( "EFilterInterpolationType" ) ) );
            writer.names.WriteName( body, spec.smoothingType );
            p.End( a );
        }
        p.None();
        p.End( o );
    }
    if ( spec.weightSpeed > 0.0 )
        WriteFloat( p, body, "TargetWeightInterpolationSpeedPerSec", spec.weightSpeed );
    if ( spec.loopOff )
    {
        o = p.Begin( "bLoop", T( "BoolProperty" ), false );
        p.End( o );
    }

    o = p.Begin( "SampleData", T( "ArrayProperty", StructType( "BlendSample" ) ) );
    body.I32( (Int32) spec.samples.size() );
    CTestPropertyWriter::SOpen inner;
    const bool sampleInnerTag = !p.IsNewLayout() && !spec.noInnerTags;
    if ( sampleInnerTag )
        inner = p.BeginInnerStructTag( "SampleData", "BlendSample" );
    for ( size_t s=0; s<spec.samples.size(); ++s )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "Animation", T( "ObjectProperty" ) ); body.I32( animations[ s ] ); p.End( a );
        a = p.Begin( "SampleValue", StructType( "Vector" ), false, 0, p.IsNewLayout() );
        WriteVec( body, wide, spec.samples[ s ].x, spec.samples[ s ].y, 0.0 );
        p.End( a );
        if ( spec.samples[ s ].rate != 1.0 )
            WriteFloat( p, body, "RateScale", spec.samples[ s ].rate );
        p.None();
    }
    if ( sampleInnerTag )
        p.End( inner );
    p.End( o );

    if ( spec.grid > 0 )
        WriteGridSamples( p, body, spec.grid, spec.noInnerTags );

    if ( spec.segments > 0 || spec.triangles > 0 )
    {
        o = p.Begin( "BlendSpaceData", StructType( "BlendSpaceData" ) );
        GUCEF::vector< GUCEF::vector< Int32 > > entries;
        if ( spec.triangles > 0 )
        {
            GUCEF::vector< Int32 > first; first.push_back( 0 ); first.push_back( 1 ); first.push_back( 2 );
            GUCEF::vector< Int32 > second; second.push_back( 1 ); second.push_back( 3 ); second.push_back( 2 );
            entries.push_back( first ); entries.push_back( second );
            WriteSampleIndexList( p, body, "Triangles", "BlendSpaceTriangle", entries );
        }
        else
        {
            for ( size_t s=0; s+1<spec.samples.size(); ++s )
            {
                GUCEF::vector< Int32 > segment; segment.push_back( (Int32) s ); segment.push_back( (Int32) s + 1 );
                entries.push_back( segment );
            }
            WriteSampleIndexList( p, body, "Segments", "BlendSpaceSegment", entries );
        }
        p.None();
        p.End( o );
    }
    p.None();
    writer.AddExport( spaceClass, 0, objectName, body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static SSampleSpec Sample( const char* animation, double x, double y, double rate )
{
    SSampleSpec sample;
    sample.animation = animation; sample.x = x; sample.y = y; sample.rate = rate;
    return sample;
}

/** The 1D test blend space: Idle at 0, Walk at 150 (rate 1.2), Run at 300 */
static SSpaceSpec
WalkSpec( void )
{
    SSpaceSpec spec;
    spec.axisName = "Speed";
    spec.maximum = 300;
    spec.smoothingTime = 0.2;
    spec.smoothingType = "EFilterInterpolationType::BSIT_Cubic";
    spec.weightSpeed = 4.0;
    spec.segments = 1;
    spec.samples.push_back( Sample( "Idle", 0, 0, 1.0 ) );
    spec.samples.push_back( Sample( "Walk", 150, 0, 1.2 ) );
    spec.samples.push_back( Sample( "Run", 300, 0, 1.0 ) );
    return spec;
}

bool
WriteTestBlendSpaceWorkFile( const char* objectName, const GUCEF::CORE::CString& relativePath )
{
    GUCEF::vector< UInt8 > bytes;
    BuildBlendSpacePackage( -8, 522, 1012, WalkSpec(), bytes, objectName );
    return WriteWorkFile( relativePath, bytes );
}

/** The 2D test blend space on [-100, 100]^2 with four samples at the middles of the edges */
static SSpaceSpec
MoveSpec( void )
{
    SSpaceSpec spec;
    spec.className = "BlendSpace";
    spec.twoDimensions = true;
    spec.minimum = -100;
    spec.maximum = 100;
    spec.gridNum = 2;
    spec.samples.push_back( Sample( "Left", -100, 0, 1.0 ) );
    spec.samples.push_back( Sample( "Right", 100, 0, 1.0 ) );
    spec.samples.push_back( Sample( "Back", 0, -100, 1.0 ) );
    spec.samples.push_back( Sample( "Forward", 0, 100, 1.0 ) );
    return spec;
}

/** Converts the package; the animation packages are known to the resolver unless 'unknown' names one of them */
static bool
ConvertSpace( const GUCEF::vector< UInt8 >& bytes, const SSpaceSpec& spec, const char* unknown, CAssetScene& scene, CConversionReport& report )
{
    CUnrealObjectPathResolver resolver;
    for ( size_t s=0; s<spec.samples.size(); ++s )
    {
        if ( GUCEF_NULL != unknown && CORE::CString( unknown ) == spec.samples[ s ].animation )
            continue;
        resolver.AddPackage( CORE::CString( "/Game/A/" ) + spec.samples[ s ].animation, WorkVfsPath( CORE::CString( "bs/" ) + spec.samples[ s ].animation + ".uasset" ) );
    }
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bs" ) )
        return false;
    return CUnrealBlendSpaceConverter::AddToScene( package, 0, resolver, scene, report );
}

static const CORE::CDataNode*
Child( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
}

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** The document of the graph with the clip tokens replaced by their asset paths, validated by the runtime reader */
static bool
ValidateGraph( const CAssetAnimationGraph& graph, CORE::CString& problem )
{
    CORE::CString::StringVector clipPaths;
    for ( size_t c=0; c<graph.clips.size(); ++c )
        clipPaths.push_back( graph.clips[ c ].assetPath + "/" + graph.clips[ c ].animationName + ".gucanim" );
    CORE::CDataNode document;
    if ( !graph.BuildDocument( clipPaths, document, problem ) )
        return false;
    ANIMATION::CAnimationGraphDefinition definition;
    if ( definition.Read( document, problem ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The graph " << graph.name << " is not valid: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealBlendSpaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.BlendSpace" );

    GUCEF_TESTFW_TESTCASE( "BlendSpace: the reader takes the axis, samples, segments, smoothing and weight speed of a UE 5 BlendSpace1D" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -8, 522, 1012, WalkSpec(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bs" ) );
        CUnrealBlendSpaceReader reader;
        CUnrealBlendSpace space;
        ASSERT_TRUE( reader.Read( package, 0, space ) );
        ASSERT_TRUE( "BS_Test" == space.name && !space.twoDimensions && !space.additive && space.loop && "/Game/A/SK_Test.SK_Test" == space.skeletonPath );
        ASSERT_TRUE( "Speed" == space.axes[ 0 ].name && Near( 0, space.axes[ 0 ].minimum ) && Near( 300, space.axes[ 0 ].maximum ) && 4 == space.axes[ 0 ].gridDivisions );
        ASSERT_TRUE( "cubic" == space.axes[ 0 ].smoothingType && Near( 0.2, space.axes[ 0 ].smoothingTime ) );
        ASSERT_TRUE( 3 == space.samples.size() && "/Game/A/Walk.Walk" == space.samples[ 1 ].animationPath );
        ASSERT_TRUE( Near( 150, space.samples[ 1 ].position[ 0 ] ) && Near( 1.2, space.samples[ 1 ].rateScale ) && Near( 1.0, space.samples[ 0 ].rateScale ) );
        ASSERT_TRUE( 4 == space.segments.size() && 0 == space.segments[ 0 ] && 1 == space.segments[ 1 ] && 1 == space.segments[ 2 ] && 2 == space.segments[ 3 ] );
        ASSERT_TRUE( Near( 4.0, space.weightSpeed ) && space.weightEaseInOut && !space.useGrid && space.grid.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: a UE 5 BlendSpace1D becomes a graph with one blendSpace1D node that the runtime accepts" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -8, 522, 1012, WalkSpec(), bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSpace( bytes, WalkSpec(), GUCEF_NULL, scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( "BS_Test" == graph.name && "source:unreal" == graph.units && "blendSpace" == graph.root );
        ASSERT_TRUE( 1 == graph.parameters.size() && "Speed" == graph.parameters[ 0 ].name && "float" == graph.parameters[ 0 ].type );
        ASSERT_TRUE( graph.parameters[ 0 ].hasRange && Near( 0, graph.parameters[ 0 ].minimum ) && Near( 300, graph.parameters[ 0 ].maximum ) && Near( 0, graph.parameters[ 0 ].defaultValue[ 0 ] ) );
        ASSERT_TRUE( 1 == graph.nodes.size() );
        const CORE::CDataNode& node = graph.nodes[ 0 ];
        ASSERT_TRUE( "blendSpace1D" == node.GetAttributeValue( "kind" ).AsString() && "Speed" == node.GetAttributeValue( "parameter" ).AsString() );
        const CORE::CDataNode* samples = Child( &node, "samples" );
        ASSERT_TRUE( GUCEF_NULL != samples && 3 == samples->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* second = samples->GetFirstChild()->GetNext();
        ASSERT_TRUE( Near( 1.2, second->GetAttributeValue( "speed" ).AsFloat32( 1.0f ) ) && Near( 150, second->GetAttributeValue( "at" ).AsFloat32( -1.0f ) ) );
        ASSERT_TRUE( GUCEF_NULL == samples->GetFirstChild()->GetAttribute( CORE::CString( "speed" ) ) );
        const CORE::CDataNode* smoothing = Child( &node, "smoothing" );
        ASSERT_TRUE( GUCEF_NULL != smoothing && 1 == smoothing->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "cubic" == smoothing->GetFirstChild()->GetAttributeValue( "type" ).AsString() && Near( 0.2, smoothing->GetFirstChild()->GetAttributeValue( "time" ).AsFloat32() ) );
        ASSERT_TRUE( Near( 4.0, node.GetAttributeValue( "weightSpeed" ).AsFloat32() ) && GUCEF_NULL != Child( &node, "range" ) );
        ASSERT_TRUE( 3 == graph.clips.size() && "Walk" == graph.clips[ 1 ].animationName && WorkVfsPath( "bs/Walk.uasset" ) == graph.clips[ 1 ].assetPath );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "blend space smoothing cubic approximated" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "3 samples, 1D, segments" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: a UE 4 grid in the order x * ( divisions of y + 1 ) + y is read x first and the node holds 9 grid elements" )
    try
    {
        SSpaceSpec spec = MoveSpec();
        spec.grid = 1;
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -7, 517, 0, spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bs" ) );
        CUnrealBlendSpaceReader reader;
        CUnrealBlendSpace space;
        ASSERT_TRUE( reader.Read( package, 0, space ) );
        ASSERT_TRUE( space.twoDimensions && space.useGrid && 9 == space.grid.size() && 4 == space.samples.size() && space.axes[ 0 ].smoothingType.IsNULLOrEmpty() );
        // the point ( x = 0, y = 1 ) is element 1 * 3 + 0 and holds the sample at ( -100, 0 )
        ASSERT_TRUE( 0 == space.grid[ 3 ].samples[ 0 ] && Near( 1.0, space.grid[ 3 ].weights[ 0 ] ) && -1 == space.grid[ 3 ].samples[ 1 ] );
        ASSERT_TRUE( 1 == space.grid[ 5 ].samples[ 0 ] && 2 == space.grid[ 1 ].samples[ 0 ] && 3 == space.grid[ 7 ].samples[ 0 ] );
        ASSERT_TRUE( -1 == space.grid[ 0 ].samples[ 0 ] && -1 == space.grid[ 4 ].samples[ 0 ] );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSpace( bytes, spec, GUCEF_NULL, scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() && 2 == scene.animationGraphs[ 0 ].parameters.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( "x" == graph.parameters[ 0 ].name && "y" == graph.parameters[ 1 ].name && Near( -100, graph.parameters[ 0 ].defaultValue[ 0 ] ) );
        const CORE::CDataNode& node = graph.nodes[ 0 ];
        ASSERT_TRUE( "blendSpace2D" == node.GetAttributeValue( "kind" ).AsString() );
        const CORE::CDataNode* grid = Child( &node, "grid" );
        const CORE::CDataNode* elements = Child( grid, "elements" );
        ASSERT_TRUE( GUCEF_NULL != elements && 9 == elements->GetNrOfDirectChildNodes() && GUCEF_NULL == Child( &node, "triangles" ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "4 samples, 2D, grid" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: arrays of structs without the tag in front of their elements, as old UE 4 packages store them, are read" )
    try
    {
        SSpaceSpec spec = MoveSpec();
        spec.grid = 1;
        spec.noInnerTags = true;
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -7, 517, 0, spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bs" ) );
        CUnrealBlendSpaceReader reader;
        CUnrealBlendSpace space;
        ASSERT_TRUE( reader.Read( package, 0, space ) );
        ASSERT_TRUE( 4 == space.samples.size() && 9 == space.grid.size() && "/Game/A/Forward.Forward" == space.samples[ 3 ].animationPath );
        ASSERT_TRUE( Near( -100, space.samples[ 0 ].position[ 0 ] ) && 0 == space.grid[ 3 ].samples[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: a grid that fits neither order fails the read with an error that names GridSamples" )
    try
    {
        SSpaceSpec spec = MoveSpec();
        spec.grid = 2;
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -7, 517, 0, spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bs" ) );
        CUnrealBlendSpaceReader reader;
        CUnrealBlendSpace space;
        ASSERT_FALSE( reader.Read( package, 0, space ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "GridSamples" ) >= 0 );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_FALSE( ConvertSpace( bytes, spec, GUCEF_NULL, scene, report ) );
        ASSERT_TRUE( scene.animationGraphs.empty() && 1 == CountReportItems( report, REPORTITEM_SKIPPED, "GridSamples" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: a UE 5 BlendSpace with triangles writes them, an aim offset and a missing animation package are reported" )
    try
    {
        SSpaceSpec spec = MoveSpec();
        spec.className = "AimOffsetBlendSpace";
        spec.triangles = 1;
        spec.loopOff = true;
        GUCEF::vector< UInt8 > bytes;
        BuildBlendSpacePackage( -8, 522, 1012, spec, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSpace( bytes, spec, "Back", scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        const CORE::CDataNode& node = graph.nodes[ 0 ];
        const CORE::CDataNode* triangles = Child( &node, "triangles" );
        ASSERT_TRUE( GUCEF_NULL != triangles && 2 == triangles->GetNrOfDirectChildNodes() && GUCEF_NULL == Child( &node, "grid" ) );
        ASSERT_TRUE( "once" == node.GetAttributeValue( "loop" ).AsString() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "aim offset" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "Back" ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 1 == CountReportItems( report, REPORTITEM_INFO, "triangles" ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

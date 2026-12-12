/*
 *  assetpluginUNREAL_TestApp: Tests of the movie scene channels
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include <math.h>

#include "TestUnrealMovieScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

struct SKeySpec
{
    Int32 frame;
    double value;
    float arrive;
    float leave;
    UInt8 interp;
};

/*-------------------------------------------------------------------------*/

/** The binary form of a channel, with the elements of the layout that serialises the channel completely */
static void
WriteChannel( CTestByteWriter& b, bool isDouble, const SKeySpec* keys, UInt32 count, double defaultValue, bool hasDefault, UInt8 pre, UInt8 post, Int32 elementSize = 0 )
{
    b.U8( pre );
    b.U8( post );
    b.I32( 4 );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        b.I32( keys[ i ].frame );
    b.I32( 0 != elementSize ? elementSize : ( isDouble ? 32 : 28 ) );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( isDouble ) b.F64( keys[ i ].value ); else b.F32( (float) keys[ i ].value );
        b.F32( keys[ i ].arrive );
        b.F32( keys[ i ].leave );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.U8( 0 );
        b.Zero( 3 );
        b.U8( keys[ i ].interp );
        b.U8( 0 );
        b.Zero( 2 );
    }
    if ( isDouble ) b.F64( defaultValue ); else b.F32( (float) defaultValue );
    b.Bool32( hasDefault );
    b.I32( 24000 );
    b.I32( 1 );
}

/*-------------------------------------------------------------------------*/

/** Reads the channel from bytes through the archive reader; the error is kept */
static bool
ReadChannelBytes( const CTestByteWriter& b, bool isDouble, Int32 sequencerVersion, CUnrealMovieSceneChannel& channel, CORE::CString& error )
{
    CUnrealPackageSource source;
    if ( !source.OpenMemory( &b.bytes[ 0 ], (UInt32) b.bytes.size(), "channel" ) )
        return false;
    CUnrealArchiveReader reader;
    if ( !source.OpenRange( 0, b.bytes.size(), reader, 4096 ) )
        return false;
    CUnrealVersionContext versions;
    versions.SetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), sequencerVersion );
    CORE::CDataNode node( "channel" );
    if ( !CUnrealMovieSceneChannel::Read( reader, versions, isDouble, (Int64) b.bytes.size(), node ) )
    {
        error = reader.GetError();
        return false;
    }
    return CUnrealMovieSceneChannel::FromNode( node, channel );
}

/*-------------------------------------------------------------------------*/

static bool
Near( double a, double b )
{
    return fabs( a - b ) < 1.0e-6;
}

/*-------------------------------------------------------------------------*/

static const SKeySpec g_linearKeys[] = { { 0, 1.0, 0.0f, 0.0f, 0 }, { 24000, 3.0, 0.0f, 0.0f, 0 } };

/*-------------------------------------------------------------------------*/

/** A package with one export holding a channel property as tagged struct of the engine layout that serialises channels completely */
static bool
ReadChannelProperty( const CORE::CString& structName, bool isDouble, const SKeySpec* keys, UInt32 count, CUnrealMovieSceneChannel& channel )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 14 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMesh" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen open = props.Begin( "Channel", StructType( structName ), false, 0, true );
    WriteChannel( body, isDouble, keys, count, 7.0, true, 4, 4 );
    props.End( open );
    open = props.Begin( "After", CTestType( "IntProperty" ), false );
    body.I32( 42 );
    props.End( open );
    props.None();
    writer.AddExport( -2, 0, "Obj", body );
    GUCEF::vector< UInt8 > bytes;
    writer.Build( bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "channel", CUnrealReaderLimits() ) )
        return false;
    CUnrealArchiveReader reader;
    if ( !package.OpenPropertyRange( 0, reader ) )
        return false;
    CUnrealPropertyReader propertyReader( package );
    CORE::CDataNode root( "root" );
    if ( !propertyReader.ReadExport( reader, root, "StaticMesh" ) )
        return false;
    const CORE::CDataNode* node = root.FindChild( "Channel" );
    const CORE::CDataNode* after = root.FindChild( "After" );
    return GUCEF_NULL != node && GUCEF_NULL != after && 42 == after->GetValue().AsInt32() && CUnrealMovieSceneChannel::FromNode( *node, channel );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealMovieSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.MovieScene" );

    GUCEF_TESTFW_TESTCASE( "MovieScene: a double channel in a UE5 1012 package: read through the property reader and evaluated" )
    try
    {
        CUnrealMovieSceneChannel channel;
        ASSERT_TRUE( ReadChannelProperty( "MovieSceneDoubleChannel", true, g_linearKeys, 2, channel ) );
        ASSERT_TRUE( 2 == channel.times.size() && 2 == channel.values.size() );
        ASSERT_TRUE( 0 == channel.times[ 0 ] && 24000 == channel.times[ 1 ] );
        ASSERT_TRUE( Near( 1.0, channel.values[ 0 ].value ) && Near( 3.0, channel.values[ 1 ].value ) );
        ASSERT_TRUE( channel.hasDefaultValue && Near( 7.0, channel.defaultValue ) );
        ASSERT_TRUE( 24000 == channel.tickNumerator && 1 == channel.tickDenominator );
        ASSERT_TRUE( 4 == channel.preExtrapolation && 4 == channel.postExtrapolation );
        ASSERT_TRUE( Near( 2.0, channel.Evaluate( 12000 ) ) );
        ASSERT_TRUE( Near( 1.0, channel.Evaluate( -5 ) ) );
        ASSERT_TRUE( Near( 3.0, channel.Evaluate( 30000 ) ) );
        ASSERT_TRUE( Near( 1.0, channel.Evaluate( 0 ) ) && Near( 3.0, channel.Evaluate( 24000 ) ) );
        ASSERT_TRUE( Near( 0.5, channel.TickToSeconds( 12000 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: a float channel (28 byte elements) gives the same values" )
    try
    {
        CUnrealMovieSceneChannel channel;
        ASSERT_TRUE( ReadChannelProperty( "MovieSceneFloatChannel", false, g_linearKeys, 2, channel ) );
        ASSERT_TRUE( Near( 2.0, channel.Evaluate( 12000 ) ) && Near( 1.0, channel.Evaluate( -5 ) ) && Near( 3.0, channel.Evaluate( 30000 ) ) );

        CTestByteWriter b;
        WriteChannel( b, false, g_linearKeys, 2, 7.0, true, 4, 4 );
        CUnrealMovieSceneChannel direct;
        CORE::CString error;
        ASSERT_TRUE( ReadChannelBytes( b, false, 12, direct, error ) );
        ASSERT_TRUE( Near( 2.0, direct.Evaluate( 12000 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: cubic segment with zero tangents passes the smoothstep midpoint; tangents shape the segment" )
    try
    {
        const SKeySpec flat[] = { { 0, 0.0, 0.0f, 0.0f, 2 }, { 100, 1.0, 0.0f, 0.0f, 2 } };
        CTestByteWriter b;
        WriteChannel( b, true, flat, 2, 0.0, false, 4, 4 );
        CUnrealMovieSceneChannel channel;
        CORE::CString error;
        ASSERT_TRUE( ReadChannelBytes( b, true, 12, channel, error ) );
        ASSERT_TRUE( Near( 0.5, channel.Evaluate( 50 ) ) );
        ASSERT_TRUE( Near( 0.0, channel.Evaluate( 0 ) ) && Near( 1.0, channel.Evaluate( 100 ) ) );
        ASSERT_TRUE( Near( 0.15625, channel.Evaluate( 25 ) ) );   // 3u^2 - 2u^3 at 0.25 = 0.15625

        // slope 0.01 per tick on both ends makes the segment a straight line
        const SKeySpec line[] = { { 0, 0.0, 0.01f, 0.01f, 2 }, { 100, 1.0, 0.01f, 0.01f, 2 } };
        CTestByteWriter c;
        WriteChannel( c, true, line, 2, 0.0, false, 4, 4 );
        CUnrealMovieSceneChannel straight;
        ASSERT_TRUE( ReadChannelBytes( c, true, 12, straight, error ) );
        ASSERT_TRUE( fabs( straight.Evaluate( 30 ) - 0.3 ) < 1.0e-5 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: constant interpolation holds the key value; a channel without keys gives the default" )
    try
    {
        const SKeySpec held[] = { { 0, 2.0, 0.0f, 0.0f, 1 }, { 100, 9.0, 0.0f, 0.0f, 1 } };
        CTestByteWriter b;
        WriteChannel( b, true, held, 2, 0.0, false, 4, 4 );
        CUnrealMovieSceneChannel channel;
        CORE::CString error;
        ASSERT_TRUE( ReadChannelBytes( b, true, 12, channel, error ) );
        ASSERT_TRUE( Near( 2.0, channel.Evaluate( 99 ) ) && Near( 9.0, channel.Evaluate( 100 ) ) && Near( 9.0, channel.Evaluate( 500 ) ) );

        CTestByteWriter e;
        WriteChannel( e, true, GUCEF_NULL, 0, 4.5, true, 4, 4 );
        CUnrealMovieSceneChannel empty;
        ASSERT_TRUE( ReadChannelBytes( e, true, 12, empty, error ) );
        ASSERT_TRUE( empty.times.empty() && empty.hasDefaultValue && Near( 4.5, empty.Evaluate( 77 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: extrapolation linear, cycle, cycle with offset and oscillate" )
    try
    {
        const SKeySpec keys[] = { { 0, 0.0, 0.0f, 0.0f, 0 }, { 10, 10.0, 0.0f, 0.0f, 0 }, { 20, 15.0, 0.0f, 0.0f, 0 } };
        CORE::CString error;
        // linear: the slope of the first and the last segment
        {
            CTestByteWriter b;
            WriteChannel( b, true, keys, 3, 0.0, false, 3, 3 );
            CUnrealMovieSceneChannel c;
            ASSERT_TRUE( ReadChannelBytes( b, true, 12, c, error ) );
            ASSERT_TRUE( Near( -10.0, c.Evaluate( -10 ) ) && Near( 20.0, c.Evaluate( 30 ) ) );
        }
        // cycle
        {
            CTestByteWriter b;
            WriteChannel( b, true, keys, 3, 0.0, false, 0, 0 );
            CUnrealMovieSceneChannel c;
            ASSERT_TRUE( ReadChannelBytes( b, true, 12, c, error ) );
            ASSERT_TRUE( Near( 10.0, c.Evaluate( 30 ) ) && Near( 10.0, c.Evaluate( -10 ) ) && Near( 5.0, c.Evaluate( 45 ) ) );
        }
        // cycle with offset: every cycle adds the rise of one cycle (15)
        {
            CTestByteWriter b;
            WriteChannel( b, true, keys, 3, 0.0, false, 1, 1 );
            CUnrealMovieSceneChannel c;
            ASSERT_TRUE( ReadChannelBytes( b, true, 12, c, error ) );
            ASSERT_TRUE( Near( 25.0, c.Evaluate( 30 ) ) && Near( -5.0, c.Evaluate( -10 ) ) && Near( 40.0, c.Evaluate( 50 ) ) );
        }
        // oscillate: forward and backward
        {
            CTestByteWriter b;
            WriteChannel( b, true, keys, 3, 0.0, false, 2, 2 );
            CUnrealMovieSceneChannel c;
            ASSERT_TRUE( ReadChannelBytes( b, true, 12, c, error ) );
            ASSERT_TRUE( Near( 10.0, c.Evaluate( 30 ) ) && Near( 15.0, c.Evaluate( 20 ) ) && Near( 5.0, c.Evaluate( 35 ) ) && Near( 10.0, c.Evaluate( -10 ) ) );
        }
        // none: the default
        {
            CTestByteWriter b;
            WriteChannel( b, true, keys, 3, 3.0, true, 5, 5 );
            CUnrealMovieSceneChannel c;
            ASSERT_TRUE( ReadChannelBytes( b, true, 12, c, error ) );
            ASSERT_TRUE( Near( 3.0, c.Evaluate( 30 ) ) && Near( 3.0, c.Evaluate( -1 ) ) && Near( 10.0, c.Evaluate( 10 ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: a wrong element size is refused with an error naming the size" )
    try
    {
        CORE::CString error;
        CUnrealMovieSceneChannel channel;
        CTestByteWriter floatBytes;
        WriteChannel( floatBytes, false, g_linearKeys, 2, 0.0, false, 4, 4, 32 );
        ASSERT_FALSE( ReadChannelBytes( floatBytes, false, 12, channel, error ) );
        ASSERT_TRUE( error.HasSubstr( "32" ) >= 0 && error.HasSubstr( "28" ) >= 0 );

        CTestByteWriter doubleBytes;
        WriteChannel( doubleBytes, true, g_linearKeys, 2, 0.0, false, 4, 4, 28 );
        error = CORE::CString();
        ASSERT_FALSE( ReadChannelBytes( doubleBytes, true, 12, channel, error ) );
        ASSERT_TRUE( error.HasSubstr( "28" ) >= 0 && error.HasSubstr( "32" ) >= 0 );

        // a truncated channel
        CTestByteWriter cut;
        WriteChannel( cut, true, g_linearKeys, 2, 0.0, false, 4, 4 );
        cut.bytes.resize( cut.bytes.size() - 20 );
        ASSERT_FALSE( ReadChannelBytes( cut, true, 12, channel, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieScene: the version rules of the binary form and the tagged form of a channel" )
    try
    {
        CUnrealVersionContext versions;
        ASSERT_FALSE( CUnrealMovieSceneChannel::IsNativeSerialized( versions ) );
        versions.SetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 11 );
        ASSERT_FALSE( CUnrealMovieSceneChannel::IsNativeSerialized( versions ) );
        versions.SetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 12 );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsNativeSerialized( versions ) );
        CUnrealVersionContext fortnite;
        fortnite.SetCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), 53 );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsNativeSerialized( fortnite ) );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsChannelStruct( "MovieSceneDoubleChannel" ) && !CUnrealMovieSceneChannel::IsChannelStruct( "Vector" ) );

        // the node of the tagged form: Times, Values, DefaultValue, bHasDefaultValue, TickResolution, extrapolation
        CORE::CDataNode node( "Channel" );
        CORE::CDataNode* times = node.AddChild( "Times" );
        times->AddChild( "0" )->SetValue( CORE::CVariant( (Int32) 0 ) );
        times->AddChild( "1" )->SetValue( CORE::CVariant( (Int32) 60 ) );
        CORE::CDataNode* values = node.AddChild( "Values" );
        for ( UInt32 i=0; i<2; ++i )
        {
            CORE::CDataNode* element = values->AddChild( CORE::UInt32ToString( i ) );
            element->AddChild( "Value" )->SetValue( CORE::CVariant( i == 0 ? 0.0f : 6.0f ) );
            element->AddChild( "InterpMode" )->SetValue( CORE::CVariant( CORE::CString( "RCIM_Linear" ) ) );
        }
        node.AddChild( "DefaultValue" )->SetValue( CORE::CVariant( 1.5f ) );
        node.AddChild( "bHasDefaultValue" )->SetValue( CORE::CVariant( true ) );
        node.AddChild( "PostInfinityExtrap" )->SetValue( CORE::CVariant( CORE::CString( "RCCE_Linear" ) ) );
        CORE::CDataNode* resolution = node.AddChild( "TickResolution" );
        resolution->AddChild( "Numerator" )->SetValue( CORE::CVariant( (Int32) 30 ) );
        resolution->AddChild( "Denominator" )->SetValue( CORE::CVariant( (Int32) 1 ) );
        CUnrealMovieSceneChannel channel;
        ASSERT_TRUE( CUnrealMovieSceneChannel::FromNode( node, channel ) );
        ASSERT_TRUE( 2 == channel.times.size() && 30 == channel.tickNumerator );
        ASSERT_TRUE( 3 == channel.postExtrapolation && 4 == channel.preExtrapolation && channel.hasDefaultValue );
        ASSERT_TRUE( Near( 3.0, channel.Evaluate( 30 ) ) && Near( 9.0, channel.Evaluate( 90 ) ) && Near( 0.0, channel.Evaluate( -4 ) ) );
        ASSERT_TRUE( Near( 2.0, channel.TickToSeconds( 60 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

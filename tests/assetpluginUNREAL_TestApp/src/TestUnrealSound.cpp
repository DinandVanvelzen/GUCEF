/*
 *  assetpluginUNREAL_TestApp: Tests of the sounds: attenuation settings, lossless audio files and the node graph of a sound cue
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#include "TestUnrealSound.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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

static bool
Near( Float32 a, Float32 b )
{
    return a - b < 0.0001f && b - a < 0.0001f;
}

/*-------------------------------------------------------------------------*/

static void
AddFloat( CORE::CDataNode& node, const char* name, Float32 value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddBool( CORE::CDataNode& node, const char* name, bool value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddText( CORE::CDataNode& node, const char* name, const char* value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( CORE::CString( value ) ) );
}

/*-------------------------------------------------------------------------*/

/** An object reference as the property reader makes it: the package index as the value, the path as an attribute */
static void
AddObject( CORE::CDataNode& node, const char* name, Int32 index, const char* path )
{
    CORE::CDataNode* reference = node.AddChild( name );
    reference->SetValue( CORE::CVariant( index ) );
    if ( GUCEF_NULL != path )
        reference->SetAttribute( CORE::CString( "path" ), CORE::CVariant( CORE::CString( path ) ) );
}

/*-------------------------------------------------------------------------*/

static void
AddChildren( CORE::CDataNode& node, Int32 first, Int32 second = 0 )
{
    CORE::CDataNode* children = node.AddChild( "ChildNodes", GUCEF_DATATYPE_ARRAY );
    children->AddChild( "0" )->SetValue( CORE::CVariant( first ) );
    if ( 0 != second )
        children->AddChild( "1" )->SetValue( CORE::CVariant( second ) );
}

/*-------------------------------------------------------------------------*/

static void
AddFloats( CORE::CDataNode& node, const char* name, Float32 first, Float32 second )
{
    CORE::CDataNode* values = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    values->AddChild( "0" )->SetValue( CORE::CVariant( first ) );
    values->AddChild( "1" )->SetValue( CORE::CVariant( second ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode&
MakeNode( CUnrealSoundCueGraph::TNodeMap& nodes, Int32 id, const char* className )
{
    CORE::CDataNode& node = nodes[ id ];
    node = CORE::CDataNode( "root" );
    node.SetAttribute( CORE::CString( "class" ), CORE::CVariant( CORE::CString( className ) ) );
    return node;
}

/*-------------------------------------------------------------------------*/

static void
MakeWavePlayer( CUnrealSoundCueGraph::TNodeMap& nodes, Int32 id, const char* path, bool looping = false )
{
    CORE::CDataNode& node = MakeNode( nodes, id, "SoundNodeWavePlayer" );
    AddObject( node, "SoundWave", 1000 + id, path );
    if ( looping )
        AddBool( node, "bLooping", true );
}

/*-------------------------------------------------------------------------*/

static void
MakeCue( CORE::CDataNode& cue, Int32 firstNode )
{
    cue = CORE::CDataNode( "root" );
    AddObject( cue, "FirstNode", firstNode, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

/** The sounds of the synthetic cues: "/Game/A.A" (volume 0.5) and "/Game/B.B", others fail */
class CTestCueServices : public CIUnrealSoundCueServices
{
    public:

    virtual bool GetWave( const CORE::CString& objectPath, SWave& wave ) GUCEF_VIRTUAL_OVERRIDE
    {
        wave = SWave();
        wave.clip = objectPath + ".flac";
        if ( "/Game/A.A" == objectPath )
            wave.volume = 0.5f;
        else
        if ( "/Game/B.B" != objectPath )
            return false;
        return true;
    }

    virtual bool GetAttenuation( const CORE::CString& objectPath, AUDIO::CAudioAttenuation& out, bool& attenuates ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( "/Game/Far.Far" != objectPath )
            return false;
        out.SetModel( MATH::DISTANCEMODEL_INVERSE_CLAMPED );
        out.SetMinDistance( 50.0f );
        out.SetMaxDistance( 5000.0f );
        attenuates = true;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static bool
HasNote( const CORE::CString::StringVector& notes, const char* text )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A mono 16 bit PCM WAV file of 'samples' samples of a triangle wave */
static void
MakeWav( UInt32 samples, CORE::CDynamicBuffer& out )
{
    GUCEF::vector< UInt8 > bytes;
    const UInt32 dataSize = samples * 2;
    const UInt32 rate = 8000;
    #define PUT32( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 16 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 24 ) & 0xFF ) )
    #define PUT16( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) )
    bytes.push_back( 'R' ); bytes.push_back( 'I' ); bytes.push_back( 'F' ); bytes.push_back( 'F' );
    PUT32( 36 + dataSize );
    bytes.push_back( 'W' ); bytes.push_back( 'A' ); bytes.push_back( 'V' ); bytes.push_back( 'E' );
    bytes.push_back( 'f' ); bytes.push_back( 'm' ); bytes.push_back( 't' ); bytes.push_back( ' ' );
    PUT32( 16 ); PUT16( 1 ); PUT16( 1 ); PUT32( rate ); PUT32( rate * 2 ); PUT16( 2 ); PUT16( 16 );
    bytes.push_back( 'd' ); bytes.push_back( 'a' ); bytes.push_back( 't' ); bytes.push_back( 'a' );
    PUT32( dataSize );
    for ( UInt32 i=0; i<samples; ++i )
    {
        const Int32 value = (Int32) ( i % 32 ) * 400 - 6000;
        PUT16( (UInt16) (Int16) value );
    }
    #undef PUT32
    #undef PUT16
    out.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSoundTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Sound" );

    GUCEF_TESTFW_TESTCASE( "Sound attenuation: the linear and the inverse model, the inner radius and the falloff become the minimum and maximum distance" )
    try
    {
        AUDIO::CAudioAttenuation out;
        bool attenuates = false;
        {
            CORE::CDataNode settings( "Attenuation" );
            AddText( settings, "DistanceAlgorithm", "ATTENUATION_Linear" );
            settings.AddChild( "AttenuationShapeExtents" )->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float32) 500.0f ) );
            AddFloat( settings, "FalloffDistance", 2000.0f );
            ASSERT_TRUE( CUnrealSoundConverter::ReadAttenuation( settings, out, attenuates ) && attenuates );
            ASSERT_TRUE( MATH::DISTANCEMODEL_LINEAR_CLAMPED == out.GetModel() );
            ASSERT_TRUE( Near( 500.0f, out.GetMinDistance() ) && Near( 2500.0f, out.GetMaxDistance() ) );
        }
        {
            CORE::CDataNode settings( "Attenuation" );
            AddText( settings, "DistanceAlgorithm", "ATTENUATION_Inverse" );
            AddFloat( settings, "FalloffDistance", 800.0f );
            ASSERT_TRUE( CUnrealSoundConverter::ReadAttenuation( settings, out, attenuates ) && attenuates );
            ASSERT_TRUE( MATH::DISTANCEMODEL_INVERSE_CLAMPED == out.GetModel() );
            // the extents of the engine default (400) are the inner radius when the struct does not say
            ASSERT_TRUE( Near( 400.0f, out.GetMinDistance() ) && Near( 1200.0f, out.GetMaxDistance() ) );
        }
        {
            CORE::CDataNode settings( "Attenuation" );
            AddBool( settings, "bAttenuate", false );
            AUDIO::CAudioAttenuation untouched;
            AUDIO::CAudioAttenuation copy = untouched;
            attenuates = true;
            ASSERT_FALSE( CUnrealSoundConverter::ReadAttenuation( settings, copy, attenuates ) );
            ASSERT_FALSE( attenuates );
            ASSERT_TRUE( copy == untouched );
        }
        {
            // a struct that stores nothing keeps every default of the engine: attenuating, linear, 400 + 3600
            CORE::CDataNode settings( "Attenuation" );
            ASSERT_TRUE( CUnrealSoundConverter::ReadAttenuation( settings, out, attenuates ) && attenuates );
            ASSERT_TRUE( MATH::DISTANCEMODEL_LINEAR_CLAMPED == out.GetModel() );
            ASSERT_TRUE( Near( 400.0f, out.GetMinDistance() ) && Near( 4000.0f, out.GetMaxDistance() ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound file: a WAV file is written losslessly into the intermediate folder (FLAC with the codec, else the WAV file as it is); other data is refused" )
    try
    {
        CORE::CDynamicBuffer wav;
        MakeWav( 256, wav );
        CORE::CString vfsPath, note, error;
        ASSERT_TRUE( CUnrealSoundConverter::WriteLosslessAudio( wav, WorkVfsPath( "sound" ), "tiny", vfsPath, note, error ) );
        ASSERT_TRUE( vfsPath == WorkVfsPath( "sound" ) + "/tiny.flac" || vfsPath == WorkVfsPath( "sound" ) + "/tiny.wav" );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) );
        // the WAV file stays as it is when there is no encoder, and then says why
        if ( vfsPath.EndsWith( ".wav" ) )
            ASSERT_TRUE( !note.IsNULLOrEmpty() );

        CORE::CDynamicBuffer text;
        text.CopyFrom( 16, "this is not a wav" );
        ASSERT_FALSE( CUnrealSoundConverter::WriteLosslessAudio( text, WorkVfsPath( "sound" ), "bad", vfsPath, note, error ) );
        ASSERT_TRUE( !error.IsNULLOrEmpty() && vfsPath.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: a random node with weights over a wave and a modulated looping wave" )
    try
    {
        CUnrealSoundCueGraph::TNodeMap nodes;
        CORE::CDataNode cue( "root" );
        MakeCue( cue, 1 );
        AddFloat( cue, "VolumeMultiplier", 0.5f );
        CORE::CDataNode& random = MakeNode( nodes, 1, "SoundNodeRandom" );
        AddChildren( random, 2, 3 );
        AddFloats( random, "Weights", 1.0f, 3.0f );
        MakeWavePlayer( nodes, 2, "/Game/A.A" );
        CORE::CDataNode& modulator = MakeNode( nodes, 3, "SoundNodeModulator" );
        AddChildren( modulator, 4 );
        AddFloat( modulator, "PitchMin", 0.8f );
        AddFloat( modulator, "PitchMax", 1.2f );
        AddFloat( modulator, "VolumeMin", 0.9f );
        AddFloat( modulator, "VolumeMax", 1.0f );
        MakeWavePlayer( nodes, 4, "/Game/B.B", true );

        CTestCueServices services;
        AUDIO::CAudioFxDefinition definition;
        CORE::CString::StringVector notes, problems;
        ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
        ASSERT_TRUE( problems.empty() );
        ASSERT_TRUE( AUDIO::AUDIOFXPLAYMODE_RANDOM == definition.playMode );
        ASSERT_TRUE( 2 == definition.variations.size() );
        ASSERT_TRUE( "/Game/A.A.flac" == definition.variations[ 0 ].clip && Near( 1.0f, definition.variations[ 0 ].weight ) && Near( 0.5f, definition.variations[ 0 ].volume ) );
        ASSERT_TRUE( "/Game/B.B.flac" == definition.variations[ 1 ].clip && Near( 3.0f, definition.variations[ 1 ].weight ) && Near( 1.0f, definition.variations[ 1 ].volume ) );
        ASSERT_TRUE( 0 == definition.loopCount );
        // the widest range of the branches, times the multiplier of the cue (0.75 when the cue does not store one: the default of the engine)
        ASSERT_TRUE( Near( 0.45f, definition.volumeMin ) && Near( 0.5f, definition.volumeMax ) );
        ASSERT_TRUE( Near( 0.8f, definition.pitchMin ) && Near( 1.2f, definition.pitchMax ) );
        ASSERT_TRUE( HasNote( notes, "ranges of the branches" ) );
        ASSERT_FALSE( definition.spatial );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: a mixer plays all its children at their input volumes, a concatenator in sequence with the delay and the loop count" )
    try
    {
        CTestCueServices services;
        {
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode& mixer = MakeNode( nodes, 1, "SoundNodeMixer" );
            AddChildren( mixer, 2, 3 );
            AddFloats( mixer, "InputVolume", 1.0f, 0.5f );
            MakeWavePlayer( nodes, 2, "/Game/A.A" );
            MakeWavePlayer( nodes, 3, "/Game/B.B" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( AUDIO::AUDIOFXPLAYMODE_ALL == definition.playMode && 2 == definition.variations.size() );
            ASSERT_TRUE( Near( 0.5f, definition.variations[ 0 ].volume ) && Near( 0.5f, definition.variations[ 1 ].volume ) );
            ASSERT_TRUE( 1 == definition.loopCount && Near( 0.75f, definition.volumeMin ) && Near( 1.0f, definition.pitchMax ) );
        }
        {
            // looping (3 times) over a concatenator of a delayed wave and a wave
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode& looping = MakeNode( nodes, 1, "SoundNodeLooping" );
            AddChildren( looping, 2 );
            AddBool( looping, "bLoopIndefinitely", false );
            looping.AddChild( "LoopCount" )->SetValue( CORE::CVariant( (Int32) 3 ) );
            CORE::CDataNode& concatenator = MakeNode( nodes, 2, "SoundNodeConcatenator" );
            AddChildren( concatenator, 3, 5 );
            CORE::CDataNode& delay = MakeNode( nodes, 3, "SoundNodeDelay" );
            AddChildren( delay, 4 );
            AddFloat( delay, "DelayMin", 1.0f );
            AddFloat( delay, "DelayMax", 3.0f );
            MakeWavePlayer( nodes, 4, "/Game/A.A" );
            MakeWavePlayer( nodes, 5, "/Game/B.B" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( AUDIO::AUDIOFXPLAYMODE_SEQUENCE == definition.playMode && 2 == definition.variations.size() );
            ASSERT_TRUE( 3 == definition.loopCount );
            ASSERT_TRUE( Near( 2.0f, definition.delay ) && HasNote( notes, "delays of the branches" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: attenuation of a node (override and asset), the attenuation of the cue, nodes without a counterpart and waves that cannot be converted" )
    try
    {
        CTestCueServices services;
        {
            // the override of the attenuation node: spatial, the inner radius and the falloff
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode& attenuation = MakeNode( nodes, 1, "SoundNodeAttenuation" );
            AddChildren( attenuation, 2 );
            AddBool( attenuation, "bOverrideAttenuation", true );
            CORE::CDataNode* overrides = attenuation.AddChild( "AttenuationOverrides" );
            overrides->AddChild( "AttenuationShapeExtents" )->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float32) 100.0f ) );
            AddFloat( *overrides, "FalloffDistance", 900.0f );
            MakeWavePlayer( nodes, 2, "/Game/A.A" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( definition.spatial && Near( 100.0f, definition.attenuation.GetMinDistance() ) && Near( 1000.0f, definition.attenuation.GetMaxDistance() ) );
        }
        {
            // the asset of the attenuation node, and an unknown node passed through to its first child
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode& branch = MakeNode( nodes, 1, "SoundNodeBranch" );
            AddChildren( branch, 2, 4 );
            CORE::CDataNode& attenuation = MakeNode( nodes, 2, "SoundNodeAttenuation" );
            AddChildren( attenuation, 3 );
            AddObject( attenuation, "AttenuationSettings", 77, "/Game/Far.Far" );
            MakeWavePlayer( nodes, 3, "/Game/B.B" );
            MakeWavePlayer( nodes, 4, "/Game/A.A" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( 1 == definition.variations.size() && "/Game/B.B.flac" == definition.variations[ 0 ].clip );
            ASSERT_TRUE( definition.spatial && Near( 50.0f, definition.attenuation.GetMinDistance() ) && Near( 5000.0f, definition.attenuation.GetMaxDistance() ) );
            ASSERT_TRUE( HasNote( notes, "SoundNodeBranch" ) );
        }
        {
            // the attenuation the cue itself overrides reaches the waves below it; a wave that fails is a problem, the others play
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            AddBool( cue, "bOverrideAttenuation", true );
            AddFloat( *cue.AddChild( "AttenuationOverrides" ), "FalloffDistance", 600.0f );
            CORE::CDataNode& random = MakeNode( nodes, 1, "SoundNodeRandom" );
            AddChildren( random, 2, 3 );
            MakeWavePlayer( nodes, 2, "/Game/Missing.Missing" );
            MakeWavePlayer( nodes, 3, "/Game/B.B" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( 1 == definition.variations.size() && 1 == problems.size() );
            ASSERT_TRUE( definition.spatial && Near( 400.0f, definition.attenuation.GetMinDistance() ) && Near( 1000.0f, definition.attenuation.GetMaxDistance() ) );
        }
        {
            // no wave converts, no first node, a node that is not in the package: nothing to play
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            MakeWavePlayer( nodes, 1, "/Game/Missing.Missing" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
            MakeCue( cue, 9 );
            problems.clear();
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
            CORE::CDataNode noFirst( "root" );
            problems.clear();
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( noFirst, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

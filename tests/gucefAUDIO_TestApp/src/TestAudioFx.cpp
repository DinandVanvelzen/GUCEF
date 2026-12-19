/*
 *  gucefAUDIO_TestApp: GUCEF test application for the AUDIO module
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
#include <limits>
#include <string.h>

#ifndef GUCEFAUDIO_H
#include "gucefAUDIO.h"
#define GUCEFAUDIO_H
#endif /* GUCEFAUDIO_H ? */

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXPLAYER_H
#include "gucefAUDIO_CAudioFxPlayer.h"
#define GUCEF_AUDIO_CAUDIOFXPLAYER_H
#endif /* GUCEF_AUDIO_CAUDIOFXPLAYER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAudioFx.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Float32 > TSamples;

const Float64 Pi = 3.14159265358979323846;
const UInt32 Rate = 48000;
const UInt32 Block = 256;
const AUDIO::CAudioFormat StereoFormat( Rate, 2, AUDIO::SAMPLETYPE_FLOAT32 );

/*-------------------------------------------------------------------------*/

AUDIO::CAudioEngineParams
NullParams( void )
{
    AUDIO::CAudioEngineParams params;
    params.SetDriverName( "null" );
    params.SetThreadingMode( AUDIO::AUDIOTHREADING_COOPERATIVE );
    params.SetUpdateIntervalInMs( 1 );
    params.SetLimiterEnabled( false );
    params.GetDeviceParams().SetBufferSizeInFrames( Block );
    params.GetDeviceParams().SetPreferredFormat( StereoFormat );
    params.GetDeviceParams().GetOptions().Set( "keepOutput", "true" );
    return params;
}

/*-------------------------------------------------------------------------*/

AUDIO::TAudioClipPtr
MakeSine( UInt32 frames, Float64 frequency, Float32 amplitude )
{
    AUDIO::CAudioBuffer audio( AUDIO::CAudioFormat( Rate, 1, AUDIO::SAMPLETYPE_FLOAT32 ), frames );
    for ( UInt32 f=0; f<frames; ++f )
        audio.SetSampleFromFloat( f, 0, amplitude * (Float32) sin( 2.0 * Pi * frequency * (Float64) f / (Float64) Rate ) );
    return AUDIO::TAudioClipPtr( GUCEF_NEW AUDIO::CAudioClip( audio ) );
}

/*-------------------------------------------------------------------------*/

AUDIO::TAudioClipPtr
MakeDc( UInt32 frames, Float32 value )
{
    AUDIO::CAudioBuffer audio( AUDIO::CAudioFormat( Rate, 1, AUDIO::SAMPLETYPE_FLOAT32 ), frames );
    for ( UInt32 f=0; f<frames; ++f )
        audio.SetSampleFromFloat( f, 0, value );
    return AUDIO::TAudioClipPtr( GUCEF_NEW AUDIO::CAudioClip( audio ) );
}

/*-------------------------------------------------------------------------*/

AUDIO::TAudioClipPtr
MakeStereoSine( UInt32 frames, Float64 frequency, Float32 amplitude )
{
    AUDIO::CAudioBuffer audio( AUDIO::CAudioFormat( Rate, 2, AUDIO::SAMPLETYPE_FLOAT32 ), frames );
    for ( UInt32 f=0; f<frames; ++f )
    {
        const Float32 value = amplitude * (Float32) sin( 2.0 * Pi * frequency * (Float64) f / (Float64) Rate );
        audio.SetSampleFromFloat( f, 0, value );
        audio.SetSampleFromFloat( f, 1, -value );
    }
    return AUDIO::TAudioClipPtr( GUCEF_NEW AUDIO::CAudioClip( audio ) );
}

/*-------------------------------------------------------------------------*/

void
RenderBlocks( AUDIO::CAudioEngine& engine, UInt32 blocks )
{
    for ( UInt32 i=0; i<blocks; ++i )
    {
        engine.GetDevice()->AsNullDevice()->Render( Block );
        engine.Update();
    }
}

/*-------------------------------------------------------------------------*/

/** Renders until the voice has ended, at most 'maxBlocks' blocks */
bool
RenderUntilEnded( AUDIO::CAudioEngine& engine, const AUDIO::TAudioVoicePtr& voice, UInt32 maxBlocks )
{
    for ( UInt32 i=0; i<maxBlocks; ++i )
    {
        if ( AUDIO::AUDIOVOICESTATE_ENDED == voice->GetState() )
            return true;
        RenderBlocks( engine, 1 );
    }
    return AUDIO::AUDIOVOICESTATE_ENDED == voice->GetState();
}

/*-------------------------------------------------------------------------*/

AUDIO::TAudioFxDefinitionPtr
Shared( const AUDIO::CAudioFxDefinition& definition )
{
    CORE::CTSharedPtr< AUDIO::CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW AUDIO::CAudioFxDefinition( definition ) );
    return AUDIO::TAudioFxDefinitionPtr( copy );
}

/*-------------------------------------------------------------------------*/

AUDIO::SAudioFxVariation
Variation( const char* clip, Float32 weight = 1.0f, Float32 volume = 1.0f, Float32 pitch = 1.0f )
{
    AUDIO::SAudioFxVariation variation;
    variation.clip = clip;
    variation.weight = weight;
    variation.volume = volume;
    variation.pitch = pitch;
    return variation;
}

/*-------------------------------------------------------------------------*/

AUDIO::CAudioFxDefinition
MakeDefinition( const char* id, AUDIO::TAudioFxPlayMode mode, UInt32 variationCount )
{
    AUDIO::CAudioFxDefinition definition;
    definition.id = id;
    definition.playMode = mode;
    const char* const clips[ 3 ] = { "clipA.wav", "clipB.wav", "clipC.wav" };
    for ( UInt32 i=0; i<variationCount && i<3; ++i )
        definition.variations.push_back( Variation( clips[ i ] ) );
    return definition;
}

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b )
{
    return fabs( (Float64) a - (Float64) b ) <= 1.0e-5;
}

/*-------------------------------------------------------------------------*/

bool
SameDefinition( const AUDIO::CAudioFxDefinition& a, const AUDIO::CAudioFxDefinition& b )
{
    if ( a.id != b.id || a.playMode != b.playMode || a.variations.size() != b.variations.size() )
        return false;
    for ( size_t i=0; i<a.variations.size(); ++i )
    {
        const AUDIO::SAudioFxVariation& x = a.variations[ i ];
        const AUDIO::SAudioFxVariation& y = b.variations[ i ];
        if ( x.clip != y.clip || !Near( x.weight, y.weight ) || !Near( x.volume, y.volume ) || !Near( x.pitch, y.pitch ) )
            return false;
    }
    return Near( a.volumeMin, b.volumeMin ) && Near( a.volumeMax, b.volumeMax ) && Near( a.pitchMin, b.pitchMin ) && Near( a.pitchMax, b.pitchMax ) &&
           Near( a.delay, b.delay ) && a.loopCount == b.loopCount && a.maxInstances == b.maxInstances && a.resolution == b.resolution &&
           a.spatial == b.spatial && a.priority == b.priority && a.category == b.category                                                    &&
           a.attenuation == b.attenuation && a.nodes.size() == b.nodes.size() && a.parameters.size() == b.parameters.size() &&
           Near( a.volume, b.volume ) && Near( a.pitch, b.pitch ) && a.concurrencyGroup == b.concurrencyGroup &&
           Near( a.concurrencyVolumeScale, b.concurrencyVolumeScale ) && Near( a.retriggerTime, b.retriggerTime ) && Near( a.dopplerFactor, b.dopplerFactor );
}

/*-------------------------------------------------------------------------*/

AUDIO::CAudioFxDefinition
MakeRichDefinition( void )
{
    AUDIO::CAudioFxDefinition definition;
    definition.id = "footstep";
    definition.playMode = AUDIO::AUDIOFXPLAYMODE_SEQUENCE;
    definition.variations.push_back( Variation( "step1.ogg", 1.0f, 0.5f, 1.0f ) );
    definition.variations.push_back( Variation( "sub/step2.ogg", 2.0f, 1.0f, 1.5f ) );
    definition.variations.push_back( Variation( "step3.wav", 0.25f, 0.75f, 0.5f ) );
    definition.volumeMin = 0.5f;
    definition.volumeMax = 0.75f;
    definition.pitchMin = 0.75f;
    definition.pitchMax = 1.25f;
    definition.delay = 0.25f;
    definition.loopCount = 2;
    definition.maxInstances = 4;
    definition.resolution = AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW;
    definition.spatial = false;
    definition.priority = -3;
    definition.category = "ambient";
    definition.attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_LINEAR, 2.0f, 50.0f, 0.5f );
    return definition;
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodecForTests( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::GetEnv( "GUCEF_TEST_AUDIO_JSON_PLUGIN" );
    if ( !path.IsNULLOrEmpty() )
        pluginControl.AddPluginFromDir( path, "AudioFxJson", true );
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "AudioFxJson", true ) )
            pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "AudioFxJson", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

/** Gives generated clips by path */
class CTestClipLoader : public AUDIO::CIAudioFxClipLoader
{
    public:

    CTestClipLoader( void ) : m_clips(), m_loads( 0 ) {}

    void Add( const char* path, const AUDIO::TAudioClipPtr& clip ) { m_clips[ CORE::CString( path ) ] = clip; }

    UInt32 GetLoads( void ) const { return m_loads; }

    virtual bool LoadClip( const CORE::CString& path, AUDIO::TAudioClipPtr& clip ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_loads;
        GUCEF::map< CORE::CString, AUDIO::TAudioClipPtr >::const_iterator i = m_clips.find( path );
        if ( i == m_clips.end() )
            return false;
        clip = (*i).second;
        return true;
    }

    private:

    GUCEF::map< CORE::CString, AUDIO::TAudioClipPtr > m_clips;
    UInt32 m_loads;
};

/*-------------------------------------------------------------------------*/

void
AddGeneratedClips( CTestClipLoader& loader )
{
    loader.Add( "clipA.wav", MakeSine( 2 * Rate, 440.0, 0.5f ) );      // 2 s
    loader.Add( "clipB.wav", MakeSine( 4800, 880.0, 0.5f ) );          // 0.1 s
    loader.Add( "clipC.wav", MakeSine( 4800, 660.0, 0.5f ) );          // 0.1 s
    loader.Add( "dc.wav", MakeDc( Rate, 1.0f ) );                      // 1 s at full scale
    loader.Add( "stereo.wav", MakeStereoSine( Rate, 330.0, 0.5f ) );   // 1 s, two channels
}

/*-------------------------------------------------------------------------*/

AUDIO::SAudioFxNode
Node( AUDIO::TAudioFxNodeKind kind, const char* clip = "", Float32 volume = 1.0f )
{
    AUDIO::SAudioFxNode node;
    node.kind = kind;
    node.clip = clip;
    node.volume = volume;
    return node;
}

/*-------------------------------------------------------------------------*/

/** Adds 'node' to the graph of 'definition' as a child of 'parent' (none for the root); returns its index */
UInt32
AddNode( AUDIO::CAudioFxDefinition& definition, const AUDIO::SAudioFxNode& node, Int32 parent = -1, Float32 weight = 1.0f )
{
    const UInt32 index = (UInt32) definition.nodes.size();
    definition.nodes.push_back( node );
    if ( parent >= 0 )
    {
        definition.nodes[ parent ].children.push_back( index );
        definition.nodes[ parent ].childWeights.push_back( weight );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

AUDIO::SAudioFxParameter
Parameter( const char* name, AUDIO::TAudioFxParameterType type, bool hasDefault = false, Float32 defaultValue = 0.0f )
{
    AUDIO::SAudioFxParameter parameter;
    parameter.name = name;
    parameter.type = type;
    parameter.hasDefault = hasDefault;
    parameter.defaultValue = defaultValue;
    return parameter;
}

/*-------------------------------------------------------------------------*/

AUDIO::CAudioFxDefinition
Graph( const char* id )
{
    AUDIO::CAudioFxDefinition definition;
    definition.id = id;
    return definition;
}

/*-------------------------------------------------------------------------*/

/** The volume of the first voice of a play, -1 without voices */
Float32
FirstVolume( AUDIO::CAudioFxPlayer& player, AUDIO::CAudioFxPlayer::THandle handle )
{
    GUCEF::vector< AUDIO::TAudioVoicePtr > voices;
    if ( 0 == player.GetVoices( handle, voices ) )
        return -1.0f;
    return voices[ 0 ]->GetVolume();
}

/*-------------------------------------------------------------------------*/

bool
Close( Float32 a, Float32 b, Float32 tolerance )
{
    return fabs( (Float64) a - (Float64) b ) <= (Float64) tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAudioFxTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefAUDIO.Fx" );

    GUCEF_TESTFW_TESTCASE( "AudioFx: A definition goes through its DataNode form and JSON and back with all members, and Validate rejects what is not valid" )
        try
        {
            const AUDIO::CAudioFxDefinition original = MakeRichDefinition();
            CORE::CString problem;
            ASSERT_TRUE( original.Validate( problem ) );

            CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( original.Serialize( document, settings ) );
            AUDIO::CAudioFxDefinition fromNode;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( document, fromNode ) );
            ASSERT_TRUE( SameDefinition( original, fromNode ) );

            if ( LoadJsonCodecForTests() )
            {
                CORE::CString json;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( original, json ) );
                ASSERT_TRUE( json.Length() > 0 );
                AUDIO::CAudioFxDefinition fromJson;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinitionFromJson( json, fromJson ) );
                ASSERT_TRUE( SameDefinition( original, fromJson ) );
                ASSERT_TRUE( fromJson.variations.size() == 3 );
                ASSERT_TRUE( fromJson.loopCount == 2 && AUDIO::AUDIOFXPLAYMODE_SEQUENCE == fromJson.playMode && !fromJson.spatial );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AudioFx: the json codec is not there, the JSON part of the test is skipped" );
            }

            // a curve attenuation keeps its points
            AUDIO::CAudioFxDefinition curved = MakeRichDefinition();
            curved.attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_CURVE, 1.0f, 20.0f, 1.0f );
            ASSERT_TRUE( curved.attenuation.distance.AddCurvePoint( 0.0f, 0.0f ) );
            ASSERT_TRUE( curved.attenuation.distance.AddCurvePoint( 1.0f, -24.0f ) );
            CORE::CDataNode curvedDocument( "audiofx", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( curved.Serialize( curvedDocument, settings ) );
            AUDIO::CAudioFxDefinition curvedBack;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( curvedDocument, curvedBack ) );
            ASSERT_TRUE( SameDefinition( curved, curvedBack ) );
            ASSERT_TRUE( Near( curvedBack.attenuation.distance.GetCurvePointGainInDecibels( 1 ), -24.0f ) );

            // a document that is not of the format is refused
            CORE::CDataNode other( "other", GUCEF_DATATYPE_OBJECT );
            other.SetAttribute( "format", CORE::CString( "gupvfx" ) );
            AUDIO::CAudioFxDefinition refused;
            ASSERT_FALSE( refused.Deserialize( other, settings ) );

            AUDIO::CAudioFxDefinition noId = MakeRichDefinition();
            noId.id = "";
            ASSERT_FALSE( noId.Validate( problem ) );
            AUDIO::CAudioFxDefinition noVariations = MakeRichDefinition();
            noVariations.variations.clear();
            ASSERT_FALSE( noVariations.Validate( problem ) );
            AUDIO::CAudioFxDefinition zeroWeight = MakeRichDefinition();
            zeroWeight.variations[ 1 ].weight = 0.0f;
            ASSERT_FALSE( zeroWeight.Validate( problem ) );
            AUDIO::CAudioFxDefinition badVolume = MakeRichDefinition();
            badVolume.volumeMin = 2.0f;
            badVolume.volumeMax = 1.0f;
            ASSERT_FALSE( badVolume.Validate( problem ) );
            AUDIO::CAudioFxDefinition badPitch = MakeRichDefinition();
            badPitch.pitchMin = 2.0f;
            badPitch.pitchMax = 1.0f;
            ASSERT_FALSE( badPitch.Validate( problem ) );
            AUDIO::CAudioFxDefinition noClip = MakeRichDefinition();
            noClip.variations[ 0 ].clip = "";
            ASSERT_FALSE( noClip.Validate( problem ) );
            ASSERT_FALSE( noId.Serialize( document, settings ) );

            // distances scale
            AUDIO::CAudioFxDefinition scaled = MakeRichDefinition();
            scaled.ScaleDistances( 0.01f );
            ASSERT_TRUE( Near( scaled.attenuation.distance.GetMinDistance(), 0.02f ) && Near( scaled.attenuation.distance.GetMaxDistance(), 0.5f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: PickVariation and PickVolumeAndPitch are deterministic per seed and spread by weight and range" )
        try
        {
            AUDIO::CAudioFxDefinition definition = MakeDefinition( "pick", AUDIO::AUDIOFXPLAYMODE_RANDOM, 3 );
            definition.variations[ 2 ].weight = 2.0f;
            definition.volumeMin = 0.5f;
            definition.volumeMax = 0.9f;
            definition.pitchMin = 0.8f;
            definition.pitchMax = 1.2f;

            UInt32 counts[ 3 ] = { 0, 0, 0 };
            for ( UInt32 seed=0; seed<1000; ++seed )
            {
                const Int32 pick = definition.PickVariation( seed );
                ASSERT_TRUE( pick >= 0 && pick < 3 );
                ASSERT_TRUE( pick == definition.PickVariation( seed ) );
                ++counts[ pick ];
            }
            ASSERT_TRUE( counts[ 2 ] > 350 && counts[ 2 ] < 650 );
            ASSERT_TRUE( counts[ 0 ] > 150 && counts[ 1 ] > 150 );

            bool volumeVaries = false;
            bool pitchVaries = false;
            Float32 firstVolume = 0.0f, firstPitch = 0.0f;
            for ( UInt32 seed=0; seed<200; ++seed )
            {
                Float32 volume = 0.0f, pitch = 0.0f, again = 0.0f, againPitch = 0.0f;
                definition.PickVolumeAndPitch( seed, volume, pitch );
                definition.PickVolumeAndPitch( seed, again, againPitch );
                ASSERT_TRUE( volume == again && pitch == againPitch );
                ASSERT_TRUE( volume >= definition.volumeMin && volume <= definition.volumeMax );
                ASSERT_TRUE( pitch >= definition.pitchMin && pitch <= definition.pitchMax );
                if ( 0 == seed )
                {
                    firstVolume = volume;
                    firstPitch = pitch;
                }
                else
                {
                    volumeVaries = volumeVaries || volume != firstVolume;
                    pitchVaries = pitchVaries || pitch != firstPitch;
                }
            }
            ASSERT_TRUE( volumeVaries && pitchVaries );

            AUDIO::CAudioFxDefinition empty;
            ASSERT_TRUE( -1 == empty.PickVariation( 5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The player on the null driver plays RANDOM, ALL and spatial effects, keeps to maxInstances by stealing or refusing, and remembers failed clips" )
        try
        {
            AUDIO::CAudioEngine engine;
            ASSERT_TRUE( engine.Initialize( NullParams() ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );
            AUDIO::CAudioFxPlayer player;
            ASSERT_TRUE( player.Initialize( &engine, &loader ) );
            ASSERT_TRUE( player.IsInitialized() );

            GUCEF::vector< AUDIO::TAudioVoicePtr > voices;

            const AUDIO::CAudioFxDefinition random = MakeDefinition( "random", AUDIO::AUDIOFXPLAYMODE_RANDOM, 2 );
            AUDIO::CAudioFxPlayer::SPlayParams params;
            params.seed = 7;
            const AUDIO::CAudioFxPlayer::THandle handle = player.Play( Shared( random ), params );
            ASSERT_TRUE( 0 != handle );
            ASSERT_TRUE( 1 == player.GetVoices( handle, voices ) );
            ASSERT_TRUE( player.IsPlaying( handle ) );
            ASSERT_TRUE( player.GetVariation( handle ) == random.PickVariation( 7 ) );
            ASSERT_FALSE( voices[ 0 ]->IsSpatial() );

            const AUDIO::CAudioFxDefinition all = MakeDefinition( "all", AUDIO::AUDIOFXPLAYMODE_ALL, 2 );
            const AUDIO::CAudioFxPlayer::THandle allHandle = player.Play( Shared( all ) );
            ASSERT_TRUE( 0 != allHandle );
            ASSERT_TRUE( 2 == player.GetVoices( allHandle, voices ) );
            ASSERT_TRUE( -1 == player.GetVariation( allHandle ) );

            AUDIO::CAudioFxDefinition spatial = MakeDefinition( "spatial", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            spatial.spatial = true;
            AUDIO::CAudioFxPlayer::SPlayParams placed;
            placed.hasPosition = true;
            placed.position = AUDIO::CAudioFxPlayer::TPoint3( 3.0f, 0.0f, 4.0f );
            const AUDIO::CAudioFxPlayer::THandle spatialHandle = player.Play( Shared( spatial ), placed );
            ASSERT_TRUE( 0 != spatialHandle );
            ASSERT_TRUE( 1 == player.GetVoices( spatialHandle, voices ) );
            ASSERT_TRUE( voices[ 0 ]->IsSpatial() );
            ASSERT_TRUE( player.SetPosition( spatialHandle, AUDIO::CAudioFxPlayer::TPoint3( 1.0f, 2.0f, 3.0f ) ) );
            ASSERT_FALSE( player.SetPosition( handle, AUDIO::CAudioFxPlayer::TPoint3( 1.0f, 2.0f, 3.0f ) ) );

            // a spatial definition without a position plays as an ordinary voice
            const AUDIO::CAudioFxPlayer::THandle atListener = player.Play( Shared( spatial ) );
            ASSERT_TRUE( 1 == player.GetVoices( atListener, voices ) );
            ASSERT_FALSE( voices[ 0 ]->IsSpatial() );

            AUDIO::CAudioFxPlayer::SStats stats = player.GetStats();
            ASSERT_TRUE( 4 == stats.plays && 5 == stats.voices );

            ASSERT_TRUE( player.Stop( handle ) );
            ASSERT_FALSE( player.Stop( handle ) );
            ASSERT_FALSE( player.IsPlaying( handle ) );
            player.StopAll();
            ASSERT_TRUE( 0 == player.GetStats().plays );
            RenderBlocks( engine, 4 );

            // at the limit the oldest play is stopped
            AUDIO::CAudioFxDefinition limited = MakeDefinition( "limited", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            limited.maxInstances = 1;
            limited.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_OLDEST;
            const AUDIO::TAudioFxDefinitionPtr limitedPtr = Shared( limited );
            const AUDIO::CAudioFxPlayer::THandle first = player.Play( limitedPtr );
            ASSERT_TRUE( 0 != first );
            ASSERT_TRUE( 1 == player.GetVoices( first, voices ) );
            const AUDIO::TAudioVoicePtr firstVoice = voices[ 0 ];
            RenderBlocks( engine, 2 );
            const AUDIO::CAudioFxPlayer::THandle second = player.Play( limitedPtr );
            ASSERT_TRUE( 0 != second && second != first );
            ASSERT_TRUE( 1 == player.GetStats().stolen );
            ASSERT_FALSE( player.IsPlaying( first ) );
            ASSERT_TRUE( player.IsPlaying( second ) );
            ASSERT_TRUE( RenderUntilEnded( engine, firstVoice, 20 ) );

            // or the new play is refused
            limited.id = "limitedRefuse";
            limited.resolution = AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW;
            const AUDIO::TAudioFxDefinitionPtr refusingPtr = Shared( limited );
            const AUDIO::CAudioFxPlayer::THandle kept = player.Play( refusingPtr );
            ASSERT_TRUE( 0 != kept );
            ASSERT_TRUE( 0 == player.Play( refusingPtr ) );
            ASSERT_TRUE( 1 == player.GetStats().refused );
            ASSERT_TRUE( player.IsPlaying( kept ) );
            ASSERT_TRUE( 1 == player.GetStats().stolen );

            // a clip that cannot be loaded makes no play, and is not asked for again
            const AUDIO::CAudioFxDefinition missing = MakeDefinition( "missing", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            AUDIO::CAudioFxDefinition missingDefinition = missing;
            missingDefinition.variations[ 0 ].clip = "nothere.wav";
            const AUDIO::TAudioFxDefinitionPtr missingPtr = Shared( missingDefinition );
            ASSERT_TRUE( 0 == player.Play( missingPtr ) );
            const UInt32 loadsBefore = loader.GetLoads();
            ASSERT_TRUE( 0 == player.Play( missingPtr ) );
            ASSERT_TRUE( loadsBefore == loader.GetLoads() );
            ASSERT_TRUE( 1 == player.GetStats().failedClips );
            player.ClearClipCache();
            ASSERT_TRUE( 0 == player.GetStats().failedClips );
            ASSERT_TRUE( 0 == player.Play( missingPtr ) );
            ASSERT_TRUE( loadsBefore < loader.GetLoads() );

            // an invalid definition makes no play
            AUDIO::CAudioFxDefinition invalid = MakeDefinition( "invalid", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            invalid.variations[ 0 ].weight = 0.0f;
            ASSERT_TRUE( 0 == player.Play( Shared( invalid ) ) );

            player.SetMuted( true );
            ASSERT_TRUE( player.IsMuted() );
            player.SetMuted( false );
            ASSERT_FALSE( player.IsMuted() );

            player.Shutdown();
            ASSERT_FALSE( player.IsInitialized() );
            engine.Shutdown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The delay holds the sound back, a start age counts it off and seeks into the clip, and sequences go on with the next clip when one ended" )
        try
        {
            AUDIO::CAudioEngine engine;
            ASSERT_TRUE( engine.Initialize( NullParams() ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );
            AUDIO::CAudioFxPlayer player;
            ASSERT_TRUE( player.Initialize( &engine, &loader ) );
            GUCEF::vector< AUDIO::TAudioVoicePtr > voices;

            AUDIO::CAudioFxDefinition delayed = MakeDefinition( "delayed", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            delayed.delay = 0.5f;
            const AUDIO::TAudioFxDefinitionPtr delayedPtr = Shared( delayed );

            const AUDIO::CAudioFxPlayer::THandle handle = player.Play( delayedPtr );
            ASSERT_TRUE( 0 != handle );
            ASSERT_TRUE( 0 == player.GetVoices( handle, voices ) );
            player.Update( 0.4f );
            ASSERT_TRUE( 0 == player.GetVoices( handle, voices ) );
            ASSERT_TRUE( player.IsPlaying( handle ) );
            player.Update( 0.2f );
            ASSERT_TRUE( 1 == player.GetVoices( handle, voices ) );
            ASSERT_TRUE( fabs( player.GetAge( handle ) - 0.6f ) < 1.0e-4 );
            ASSERT_TRUE( player.GetAge( 9999 ) < 0.0f );

            // a start age past the delay starts the sound at once, part way into the clip
            AUDIO::CAudioFxPlayer::SPlayParams seeking;
            seeking.startAge = 1.0f;
            const AUDIO::CAudioFxPlayer::THandle seeked = player.Play( delayedPtr, seeking );
            ASSERT_TRUE( 0 != seeked );
            ASSERT_TRUE( 1 == player.GetVoices( seeked, voices ) );
            ASSERT_TRUE( fabs( player.GetAge( seeked ) - 1.0f ) < 1.0e-4 );
            // 1.5 s of the 2 s clip are left: still sounding after 250 blocks (1.33 s), over well before the 375 blocks of an unseeked clip
            const AUDIO::TAudioVoicePtr seekedVoice = voices[ 0 ];
            RenderBlocks( engine, 250 );
            ASSERT_TRUE( AUDIO::AUDIOVOICESTATE_ENDED != seekedVoice->GetState() );
            ASSERT_TRUE( RenderUntilEnded( engine, seekedVoice, 80 ) );

            // a start age that is within the delay leaves the rest of it
            AUDIO::CAudioFxPlayer::SPlayParams early;
            early.startAge = 0.25f;
            const AUDIO::CAudioFxPlayer::THandle waiting = player.Play( delayedPtr, early );
            ASSERT_TRUE( 0 == player.GetVoices( waiting, voices ) );
            player.Update( 0.3f );
            ASSERT_TRUE( 1 == player.GetVoices( waiting, voices ) );

            // past the end of a clip that does not loop nothing sounds, and the play is gone at the next update
            AUDIO::CAudioFxPlayer::SPlayParams late;
            late.startAge = 5.0f;
            const AUDIO::CAudioFxPlayer::THandle over = player.Play( delayedPtr, late );
            ASSERT_TRUE( 0 != over );
            ASSERT_TRUE( 0 == player.GetVoices( over, voices ) );
            player.Update( 0.01f );
            ASSERT_FALSE( player.IsPlaying( over ) );

            // a looping clip seeks modulo its length
            AUDIO::CAudioFxDefinition looping = MakeDefinition( "looping", AUDIO::AUDIOFXPLAYMODE_RANDOM, 1 );
            looping.loopCount = 0;
            const AUDIO::CAudioFxPlayer::THandle looped = player.Play( Shared( looping ), late );
            ASSERT_TRUE( 1 == player.GetVoices( looped, voices ) );
            ASSERT_TRUE( 0 == voices[ 0 ]->GetLoopCount() );
            player.StopAll();

            // a sequence plays its clips one after the other, its passes counted
            AUDIO::CAudioFxDefinition sequence = MakeDefinition( "sequence", AUDIO::AUDIOFXPLAYMODE_SEQUENCE, 3 );
            sequence.variations.erase( sequence.variations.begin() );   // clipB, clipC: 0.1 s each
            const AUDIO::CAudioFxPlayer::THandle played = player.Play( Shared( sequence ) );
            ASSERT_TRUE( 0 != played );
            ASSERT_TRUE( 1 == player.GetVoices( played, voices ) );
            const AUDIO::TAudioVoicePtr firstClip = voices[ 0 ];
            ASSERT_TRUE( RenderUntilEnded( engine, firstClip, 60 ) );
            player.Update( 0.01f );
            ASSERT_TRUE( 1 == player.GetVoices( played, voices ) );
            ASSERT_TRUE( voices[ 0 ].GetPointerAlways() != firstClip.GetPointerAlways() );
            const AUDIO::TAudioVoicePtr secondClip = voices[ 0 ];
            ASSERT_TRUE( RenderUntilEnded( engine, secondClip, 60 ) );
            player.Update( 0.01f );
            ASSERT_FALSE( player.IsPlaying( played ) );

            // a start age into the second clip of a sequence starts that clip
            AUDIO::CAudioFxPlayer::SPlayParams into;
            into.startAge = 0.15f;
            const AUDIO::CAudioFxPlayer::THandle intoSecond = player.Play( Shared( sequence ), into );
            ASSERT_TRUE( 1 == player.GetVoices( intoSecond, voices ) );
            // 0.05 s of the second clip are left (10 blocks): an unseeked clip needs 19
            ASSERT_TRUE( RenderUntilEnded( engine, voices[ 0 ], 15 ) );
            player.StopAll();

            player.Shutdown();
            engine.Shutdown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: A graph definition with parameters and a full attenuation goes through its DataNode form and JSON and back, and Validate rejects cycles and unknown parameters" )
        try
        {
            AUDIO::CAudioFxDefinition graph = Graph( "engine" );
            graph.parameters.push_back( Parameter( "rpm", AUDIO::AUDIOFXPARAMETER_FLOAT, true, 800.0f ) );
            graph.parameters.push_back( Parameter( "indoors", AUDIO::AUDIOFXPARAMETER_BOOL ) );
            graph.parameters.push_back( Parameter( "surface", AUDIO::AUDIOFXPARAMETER_INT ) );
            const UInt32 mixer = AddNode( graph, Node( AUDIO::AUDIOFXNODE_MIXER ) );
            AUDIO::SAudioFxNode crossFadeNode = Node( AUDIO::AUDIOFXNODE_PARAM_CROSSFADE );
            crossFadeNode.parameter = "rpm";
            const UInt32 crossFade = AddNode( graph, crossFadeNode, mixer );
            AUDIO::SAudioFxNode idle = Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav", 0.8f );
            idle.loopCount = 0;
            AddNode( graph, idle, crossFade );
            AUDIO::SAudioFxNode envelopeNode = Node( AUDIO::AUDIOFXNODE_ENVELOPER );
            envelopeNode.envelope.volume.AddKey( 0.0f, 1.0f );
            envelopeNode.envelope.volume.AddKey( 1.0f, 0.5f, -0.25f, 0.0f );
            envelopeNode.envelope.loop = true;
            envelopeNode.envelope.loopForever = true;
            envelopeNode.envelope.loopStart = 0.25f;
            envelopeNode.envelope.loopEnd = 0.75f;
            const UInt32 enveloper = AddNode( graph, envelopeNode, crossFade );
            AUDIO::SAudioFxNode shiftNode = Node( AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR );
            shiftNode.pitchParam.parameter = "rpm";
            shiftNode.pitchParam.inputMax = 1000.0f;
            shiftNode.pitchParam.outputMin = -12.0f;
            shiftNode.pitchParam.outputMax = 0.0f;
            shiftNode.pitchParam.semitones = true;
            const UInt32 shift = AddNode( graph, shiftNode, enveloper );
            AUDIO::SAudioFxNode rightChannel = Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" );
            rightChannel.channel = 1;
            const UInt32 shifted = AddNode( graph, rightChannel, shift );
            graph.nodes[ crossFade ].crossFades.resize( 2 );
            graph.nodes[ crossFade ].crossFades[ 0 ].fadeOutStart = 1000.0f;
            graph.nodes[ crossFade ].crossFades[ 0 ].fadeOutEnd = 2000.0f;
            graph.nodes[ crossFade ].crossFades[ 1 ].fadeInStart = 1000.0f;
            graph.nodes[ crossFade ].crossFades[ 1 ].fadeInEnd = 2000.0f;
            graph.nodes[ crossFade ].crossFades[ 1 ].fadeOutStart = 9000.0f;
            graph.nodes[ crossFade ].crossFades[ 1 ].fadeOutEnd = 9000.0f;
            AUDIO::SAudioFxNode switchNode = Node( AUDIO::AUDIOFXNODE_SWITCH );
            switchNode.parameter = "surface";
            const UInt32 surface = AddNode( graph, switchNode, mixer, 0.5f );
            AddNode( graph, Node( AUDIO::AUDIOFXNODE_CLIP, "clipC.wav" ), surface );
            AddNode( graph, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" ), surface );
            graph.spatial = true;
            graph.attenuation.shape = AUDIO::AUDIOFXSHAPE_BOX;
            graph.attenuation.extents = AUDIO::SAudioFxAttenuation::TVector3( 1.0f, 2.0f, 3.0f );
            graph.attenuation.lowPass = true;
            graph.attenuation.lowPassRadiusMin = 2.0f;
            graph.attenuation.lowPassRadiusMax = 30.0f;
            graph.attenuation.lowPassLogScale = true;
            graph.attenuation.focus = true;
            graph.attenuation.focusAzimuth = 20.0f;
            graph.attenuation.nonFocusAzimuth = 60.0f;
            graph.attenuation.nonFocusVolume = 0.5f;
            graph.attenuation.occlusion = true;
            graph.attenuation.occlusionVolume = 0.25f;
            graph.attenuation.priorityAttenuation = true;
            graph.attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_CURVE, 1.0f, 40.0f, 1.0f );
            ASSERT_TRUE( graph.attenuation.distance.AddCurvePoint( 0.0f, 0.0f ) );
            ASSERT_TRUE( graph.attenuation.distance.AddCurvePoint( 0.5f, -12.0f ) );
            ASSERT_TRUE( graph.attenuation.distance.AddCurvePoint( 1.0f, -60.0f ) );
            graph.concurrencyGroup = "engines";
            graph.concurrencyVolumeScale = 0.75f;
            graph.retriggerTime = 0.05f;
            graph.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_OLDEST;
            graph.dopplerFactor = 0.5f;
            graph.volume = 0.9f;

            CORE::CString problem;
            ASSERT_TRUE( graph.Validate( problem ) );
            ASSERT_TRUE( graph.HasGraph() );

            CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( graph.Serialize( document, settings ) );
            AUDIO::CAudioFxDefinition back;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( document, back ) );
            ASSERT_TRUE( SameDefinition( graph, back ) );
            for ( size_t n=0; n<graph.nodes.size(); ++n )
            {
                ASSERT_TRUE( graph.nodes[ n ].kind == back.nodes[ n ].kind );
                ASSERT_TRUE( graph.nodes[ n ].children == back.nodes[ n ].children );
                ASSERT_TRUE( graph.nodes[ n ].clip == back.nodes[ n ].clip );
                ASSERT_TRUE( Near( graph.nodes[ n ].volume, back.nodes[ n ].volume ) );
                ASSERT_TRUE( graph.nodes[ n ].loopCount == back.nodes[ n ].loopCount );
                ASSERT_TRUE( graph.nodes[ n ].parameter == back.nodes[ n ].parameter );
                ASSERT_TRUE( graph.nodes[ n ].crossFades.size() == back.nodes[ n ].crossFades.size() );
            }
            ASSERT_TRUE( Near( back.nodes[ mixer ].ChildWeight( 1 ), 0.5f ) );
            ASSERT_TRUE( Near( back.nodes[ crossFade ].crossFades[ 1 ].fadeInEnd, 2000.0f ) );
            ASSERT_TRUE( 2 == back.nodes[ enveloper ].envelope.volume.GetKeyCount() );
            ASSERT_TRUE( Near( back.nodes[ enveloper ].envelope.volume.Evaluate( 0.5f ), graph.nodes[ enveloper ].envelope.volume.Evaluate( 0.5f ) ) );
            ASSERT_TRUE( back.nodes[ enveloper ].envelope.loopForever && Near( back.nodes[ enveloper ].envelope.loopEnd, 0.75f ) );
            ASSERT_TRUE( back.parameters[ 0 ].name == "rpm" && back.parameters[ 0 ].hasDefault && Near( back.parameters[ 0 ].defaultValue, 800.0f ) );
            ASSERT_TRUE( AUDIO::AUDIOFXPARAMETER_BOOL == back.parameters[ 1 ].type && !back.parameters[ 1 ].hasDefault );
            ASSERT_TRUE( 3 == back.attenuation.distance.GetCurvePointCount() );
            ASSERT_TRUE( back.nodes[ shift ].pitchParam.semitones && !back.nodes[ shift ].volumeParam.semitones );
            ASSERT_TRUE( 1 == back.nodes[ shifted ].channel && -1 == back.nodes[ 0 ].channel );
            ASSERT_TRUE( Near( back.nodes[ shift ].pitchParam.Map( 0.0f ), 0.5f ) );
            ASSERT_TRUE( Near( back.nodes[ shift ].pitchParam.Map( 1000.0f ), 1.0f ) );
            ASSERT_TRUE( Near( back.nodes[ shift ].pitchParam.MapValue( 500.0f ), -6.0f ) );
            ASSERT_TRUE( Near( back.nodes[ shift ].pitchParam.Map( 500.0f ), 0.70710678f ) );

            if ( LoadJsonCodecForTests() )
            {
                CORE::CString json;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( graph, json ) );
                AUDIO::CAudioFxDefinition fromJson;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinitionFromJson( json, fromJson ) );
                ASSERT_TRUE( SameDefinition( graph, fromJson ) );
                ASSERT_TRUE( 2 == fromJson.nodes[ enveloper ].envelope.volume.GetKeyCount() );
            }

            // the clips of the graph
            GUCEF::vector< CORE::CString > clips;
            graph.GetClips( clips );
            ASSERT_TRUE( 3 == clips.size() );
            AUDIO::CAudioFxDefinition renamed = graph;
            ASSERT_TRUE( 2 == renamed.ReplaceClip( "clipB.wav", "clipB.ogg" ) );

            // a cycle, a parameter that is not declared, a child that is not there
            AUDIO::CAudioFxDefinition cycle = graph;
            cycle.nodes[ surface ].children.push_back( mixer );
            ASSERT_FALSE( cycle.Validate( problem ) );
            AUDIO::CAudioFxDefinition undeclared = graph;
            undeclared.nodes[ surface ].parameter = "speed";
            ASSERT_FALSE( undeclared.Validate( problem ) );
            AUDIO::CAudioFxDefinition missingChild = graph;
            missingChild.nodes[ mixer ].children.push_back( 999 );
            ASSERT_FALSE( missingChild.Validate( problem ) );
            AUDIO::CAudioFxDefinition fewFades = graph;
            fewFades.nodes[ crossFade ].crossFades.pop_back();
            ASSERT_FALSE( fewFades.Validate( problem ) );

            // distances of the whole graph scale
            AUDIO::CAudioFxDefinition scaled = graph;
            scaled.ScaleDistances( 0.01f );
            ASSERT_TRUE( Near( scaled.attenuation.extents.z, 0.03f ) && Near( scaled.attenuation.lowPassRadiusMax, 0.3f ) );
            ASSERT_TRUE( Near( scaled.attenuation.distance.GetMaxDistance(), 0.4f ) );

            // the flat form as a graph
            {
                const AUDIO::CAudioFxDefinition flat = MakeRichDefinition();
                AUDIO::CAudioFxDefinition::TNodeVector nodes;
                flat.ToGraph( nodes );
                UInt32 clipNodes = 0, sequences = 0, delays = 0, modulators = 0, loops = 0;
                for ( size_t n=0; n<nodes.size(); ++n )
                {
                    clipNodes += AUDIO::AUDIOFXNODE_CLIP == nodes[ n ].kind ? 1 : 0;
                    sequences += AUDIO::AUDIOFXNODE_SEQUENCE == nodes[ n ].kind ? 1 : 0;
                    delays += AUDIO::AUDIOFXNODE_DELAY == nodes[ n ].kind ? 1 : 0;
                    modulators += AUDIO::AUDIOFXNODE_MODULATOR == nodes[ n ].kind ? 1 : 0;
                    loops += AUDIO::AUDIOFXNODE_LOOPING == nodes[ n ].kind ? 1 : 0;
                }
                ASSERT_TRUE( 3 == clipNodes && 1 == sequences && 1 == delays && 1 == modulators && 1 == loops );
                ASSERT_TRUE( AUDIO::AUDIOFXNODE_DELAY == nodes[ 0 ].kind );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The player plays each node kind of a graph, follows parameter changes and gives the length of a play" )
        try
        {
            AUDIO::CAudioEngine engine;
            ASSERT_TRUE( engine.Initialize( NullParams() ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );
            AUDIO::CAudioFxPlayer player;
            ASSERT_TRUE( player.Initialize( &engine, &loader ) );
            GUCEF::vector< AUDIO::TAudioVoicePtr > voices;

            // MIXER: all children at once, at their input volumes
            AUDIO::CAudioFxDefinition mixed = Graph( "mixed" );
            const UInt32 mixer = AddNode( mixed, Node( AUDIO::AUDIOFXNODE_MIXER ) );
            AddNode( mixed, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" ), mixer, 0.5f );
            AddNode( mixed, Node( AUDIO::AUDIOFXNODE_CLIP, "clipC.wav" ), mixer, 0.5f );
            const AUDIO::CAudioFxPlayer::THandle mixedHandle = player.Play( Shared( mixed ) );
            ASSERT_TRUE( 2 == player.GetVoices( mixedHandle, voices ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 0.5f, 1.0e-4f ) && Close( voices[ 1 ]->GetVolume(), 0.5f, 1.0e-4f ) );
            player.StopAll();

            // lengths: looping, delay, sequence, mixer, and endless
            AUDIO::CAudioFxDefinition looped = Graph( "looped" );
            AUDIO::SAudioFxNode loopNode = Node( AUDIO::AUDIOFXNODE_LOOPING );
            loopNode.loopCount = 3;
            const UInt32 loop = AddNode( looped, loopNode );
            AddNode( looped, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" ), loop );
            ASSERT_TRUE( Close( player.GetLength( Shared( looped ) ), 0.3f, 1.0e-3f ) );
            AUDIO::CAudioFxDefinition delayed = Graph( "delayed" );
            AUDIO::SAudioFxNode delayNode = Node( AUDIO::AUDIOFXNODE_DELAY );
            delayNode.delayMin = 0.5f;
            delayNode.delayMax = 0.5f;
            const UInt32 delay = AddNode( delayed, delayNode );
            AddNode( delayed, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" ), delay );
            ASSERT_TRUE( Close( player.GetLength( Shared( delayed ) ), 0.6f, 1.0e-3f ) );
            AUDIO::CAudioFxDefinition sequence = Graph( "sequence" );
            const UInt32 sequenceNode = AddNode( sequence, Node( AUDIO::AUDIOFXNODE_SEQUENCE ) );
            AddNode( sequence, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav" ), sequenceNode, 0.5f );
            AddNode( sequence, Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" ), sequenceNode );
            ASSERT_TRUE( Close( player.GetLength( Shared( sequence ) ), 2.1f, 1.0e-3f ) );
            ASSERT_TRUE( Close( player.GetLength( Shared( mixed ) ), 0.1f, 1.0e-3f ) );
            AUDIO::CAudioFxDefinition pitched = looped;
            pitched.id = "pitched";
            pitched.nodes[ 1 ].pitch = 2.0f;
            ASSERT_TRUE( Close( player.GetLength( Shared( pitched ) ), 0.15f, 1.0e-3f ) );
            AUDIO::CAudioFxDefinition endless = looped;
            endless.id = "endless";
            endless.nodes[ 0 ].loopCount = 0;
            ASSERT_TRUE( player.GetLength( Shared( endless ) ) < 0.0f );
            ASSERT_TRUE( Close( player.GetLength( Shared( MakeDefinition( "flat", AUDIO::AUDIOFXPLAYMODE_SEQUENCE, 3 ) ) ), 2.2f, 1.0e-3f ) );

            // SEQUENCE: the input volume of the child that plays
            const AUDIO::CAudioFxPlayer::THandle sequenceHandle = player.Play( Shared( sequence ) );
            ASSERT_TRUE( Close( FirstVolume( player, sequenceHandle ), 0.5f, 1.0e-4f ) );
            player.StopAll();

            // SWITCH: child 0 while the parameter is not set, child 1 + value, following changes
            AUDIO::CAudioFxDefinition switched = Graph( "switched" );
            switched.parameters.push_back( Parameter( "surface", AUDIO::AUDIOFXPARAMETER_INT ) );
            AUDIO::SAudioFxNode switchNode = Node( AUDIO::AUDIOFXNODE_SWITCH );
            switchNode.parameter = "surface";
            const UInt32 switcher = AddNode( switched, switchNode );
            AUDIO::SAudioFxNode loud = Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav", 0.25f );
            loud.loopCount = 0;
            AddNode( switched, loud, switcher );
            loud.volume = 0.5f;
            AddNode( switched, loud, switcher );
            loud.volume = 0.75f;
            AddNode( switched, loud, switcher );
            const AUDIO::CAudioFxPlayer::THandle switchHandle = player.Play( Shared( switched ) );
            ASSERT_TRUE( Close( FirstVolume( player, switchHandle ), 0.25f, 1.0e-4f ) );
            ASSERT_TRUE( player.SetParameter( switchHandle, "surface", 1.0f ) );
            player.Update( 0.01f );
            ASSERT_TRUE( 1 == player.GetVoices( switchHandle, voices ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 0.75f, 1.0e-4f ) );
            ASSERT_TRUE( player.SetParameter( switchHandle, "surface", 7.0f ) );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, switchHandle ), 0.25f, 1.0e-4f ) );
            player.SetGlobalParameter( "surface", 0.0f );
            ASSERT_TRUE( player.ClearParameter( switchHandle, "surface" ) );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, switchHandle ), 0.5f, 1.0e-4f ) );
            player.ClearGlobalParameter( "surface" );
            player.StopAll();

            // BRANCH: true, false, not set
            AUDIO::CAudioFxDefinition branched = switched;
            branched.id = "branched";
            branched.parameters[ 0 ] = Parameter( "indoors", AUDIO::AUDIOFXPARAMETER_BOOL );
            branched.nodes[ 0 ].kind = AUDIO::AUDIOFXNODE_BRANCH;
            branched.nodes[ 0 ].parameter = "indoors";
            const AUDIO::CAudioFxPlayer::THandle branchHandle = player.Play( Shared( branched ) );
            ASSERT_TRUE( Close( FirstVolume( player, branchHandle ), 0.75f, 1.0e-4f ) );
            player.SetParameter( branchHandle, "indoors", 1.0f );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, branchHandle ), 0.25f, 1.0e-4f ) );
            player.SetParameter( branchHandle, "indoors", 0.0f );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, branchHandle ), 0.5f, 1.0e-4f ) );
            player.StopAll();

            // QUALITY_LEVEL: the child of the level, the last one past the end
            AUDIO::CAudioFxDefinition quality = switched;
            quality.id = "quality";
            quality.parameters.clear();
            quality.nodes[ 0 ].kind = AUDIO::AUDIOFXNODE_QUALITY_LEVEL;
            quality.nodes[ 0 ].parameter = "";
            const AUDIO::CAudioFxPlayer::THandle qualityHandle = player.Play( Shared( quality ) );
            ASSERT_TRUE( Close( FirstVolume( player, qualityHandle ), 0.25f, 1.0e-4f ) );
            player.SetQualityLevel( 9 );
            ASSERT_TRUE( 9 == player.GetQualityLevel() );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, qualityHandle ), 0.75f, 1.0e-4f ) );
            player.SetQualityLevel( 0 );
            player.StopAll();

            // PARAM_CROSSFADE and CONTINUOUS_MODULATOR follow a float parameter, its declared default while it is not set
            AUDIO::CAudioFxDefinition faded = Graph( "faded" );
            faded.parameters.push_back( Parameter( "rpm", AUDIO::AUDIOFXPARAMETER_FLOAT, true, 0.5f ) );
            AUDIO::SAudioFxNode fadeNode = Node( AUDIO::AUDIOFXNODE_PARAM_CROSSFADE );
            fadeNode.parameter = "rpm";
            fadeNode.crossFades.resize( 1 );
            fadeNode.crossFades[ 0 ].fadeInStart = 0.0f;
            fadeNode.crossFades[ 0 ].fadeInEnd = 1.0f;
            fadeNode.crossFades[ 0 ].fadeOutStart = 2.0f;
            fadeNode.crossFades[ 0 ].fadeOutEnd = 3.0f;
            const UInt32 fader = AddNode( faded, fadeNode );
            AUDIO::SAudioFxNode level = Node( AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR );
            level.pitchParam.parameter = "rpm";
            level.pitchParam.inputMin = 0.0f;
            level.pitchParam.inputMax = 3.0f;
            level.pitchParam.outputMin = 1.0f;
            level.pitchParam.outputMax = 2.5f;
            const UInt32 modulator = AddNode( faded, level, fader );
            AUDIO::SAudioFxNode hum = Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" );
            hum.loopCount = 0;
            AddNode( faded, hum, modulator );
            const AUDIO::CAudioFxPlayer::THandle fadeHandle = player.Play( Shared( faded ) );
            ASSERT_TRUE( 1 == player.GetVoices( fadeHandle, voices ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), fadeNode.crossFades[ 0 ].Gain( 0.5f ), 1.0e-4f ) );
            ASSERT_TRUE( voices[ 0 ]->GetVolume() > 0.0f && voices[ 0 ]->GetVolume() < 1.0f );
            ASSERT_TRUE( Close( voices[ 0 ]->GetPlaybackRate(), 1.25f, 1.0e-3f ) );
            player.SetParameter( fadeHandle, "rpm", 1.5f );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 1.0f, 1.0e-4f ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetPlaybackRate(), 1.75f, 1.0e-3f ) );
            player.SetParameter( fadeHandle, "rpm", 3.5f );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 0.0f, 1.0e-4f ) );
            player.StopAll();

            // ENVELOPER: the volume follows its curve over time
            AUDIO::CAudioFxDefinition enveloped = Graph( "enveloped" );
            AUDIO::SAudioFxNode envelopeNode = Node( AUDIO::AUDIOFXNODE_ENVELOPER );
            envelopeNode.envelope.volume.AddKey( 0.0f, 1.0f );
            envelopeNode.envelope.volume.AddKey( 1.0f, 0.0f );
            const UInt32 enveloper = AddNode( enveloped, envelopeNode );
            AddNode( enveloped, hum, enveloper );
            const AUDIO::CAudioFxPlayer::THandle envelopeHandle = player.Play( Shared( enveloped ) );
            ASSERT_TRUE( Close( FirstVolume( player, envelopeHandle ), 1.0f, 1.0e-3f ) );
            player.Update( 0.5f );
            ASSERT_TRUE( Close( FirstVolume( player, envelopeHandle ), envelopeNode.envelope.volume.Evaluate( 0.5f ), 1.0e-3f ) );
            ASSERT_TRUE( FirstVolume( player, envelopeHandle ) > 0.1f && FirstVolume( player, envelopeHandle ) < 0.9f );
            player.StopAll();

            // OSCILLATOR: a sine on the volume
            AUDIO::CAudioFxDefinition oscillated = Graph( "oscillated" );
            AUDIO::SAudioFxNode oscillatorNode = Node( AUDIO::AUDIOFXNODE_OSCILLATOR );
            oscillatorNode.oscillator.modulateVolume = true;
            oscillatorNode.oscillator.modulatePitch = false;
            oscillatorNode.oscillator.amplitudeMin = oscillatorNode.oscillator.amplitudeMax = 0.25f;
            oscillatorNode.oscillator.centerMin = oscillatorNode.oscillator.centerMax = 0.5f;
            oscillatorNode.oscillator.frequencyMin = oscillatorNode.oscillator.frequencyMax = 1.0f;
            oscillatorNode.oscillator.offsetMin = oscillatorNode.oscillator.offsetMax = 0.0f;
            const UInt32 oscillator = AddNode( oscillated, oscillatorNode );
            AddNode( oscillated, hum, oscillator );
            const AUDIO::CAudioFxPlayer::THandle oscillatorHandle = player.Play( Shared( oscillated ) );
            ASSERT_TRUE( Close( FirstVolume( player, oscillatorHandle ), 0.5f, 1.0e-3f ) );
            player.Update( 0.25f );
            ASSERT_TRUE( Close( FirstVolume( player, oscillatorHandle ), 0.75f, 1.0e-3f ) );
            player.StopAll();

            // MODULATOR: picked per play, the same for the same seed
            AUDIO::CAudioFxDefinition modulated = Graph( "modulated" );
            AUDIO::SAudioFxNode modulatorNode = Node( AUDIO::AUDIOFXNODE_MODULATOR );
            modulatorNode.volumeMin = 0.2f;
            modulatorNode.volumeMax = 0.9f;
            const UInt32 picker = AddNode( modulated, modulatorNode );
            AddNode( modulated, hum, picker );
            const AUDIO::TAudioFxDefinitionPtr modulatedPtr = Shared( modulated );
            AUDIO::CAudioFxPlayer::SPlayParams seeded;
            bool varies = false;
            Float32 firstPick = -1.0f;
            for ( UInt32 seed=0; seed<8; ++seed )
            {
                seeded.seed = seed;
                const Float32 a = FirstVolume( player, player.Play( modulatedPtr, seeded ) );
                const Float32 b = FirstVolume( player, player.Play( modulatedPtr, seeded ) );
                ASSERT_TRUE( a == b && a >= 0.2f && a <= 0.9f );
                if ( 0 == seed )
                    firstPick = a;
                varies = varies || a != firstPick;
                player.StopAll();
            }
            ASSERT_TRUE( varies );

            // RANDOM without replacement under a LOOPING: the second pass picks the other child
            AUDIO::CAudioFxDefinition shuffled = Graph( "shuffled" );
            AUDIO::SAudioFxNode twice = Node( AUDIO::AUDIOFXNODE_LOOPING );
            twice.loopCount = 2;
            const UInt32 twiceIndex = AddNode( shuffled, twice );
            AUDIO::SAudioFxNode randomNode = Node( AUDIO::AUDIOFXNODE_RANDOM );
            randomNode.withoutReplacement = true;
            const UInt32 randomIndex = AddNode( shuffled, randomNode, twiceIndex );
            AddNode( shuffled, Node( AUDIO::AUDIOFXNODE_CLIP, "clipB.wav", 0.3f ), randomIndex );
            AddNode( shuffled, Node( AUDIO::AUDIOFXNODE_CLIP, "clipC.wav", 0.6f ), randomIndex );
            const AUDIO::CAudioFxPlayer::THandle shuffledHandle = player.Play( Shared( shuffled ) );
            ASSERT_TRUE( 1 == player.GetVoices( shuffledHandle, voices ) );
            const Float32 firstPass = voices[ 0 ]->GetVolume();
            ASSERT_TRUE( RenderUntilEnded( engine, voices[ 0 ], 60 ) );
            player.Update( 0.11f );
            ASSERT_TRUE( 1 == player.GetVoices( shuffledHandle, voices ) );
            const Float32 secondPass = voices[ 0 ]->GetVolume();
            ASSERT_TRUE( Close( firstPass + secondPass, 0.9f, 1.0e-4f ) );
            ASSERT_TRUE( RenderUntilEnded( engine, voices[ 0 ], 60 ) );
            player.Update( 0.11f );
            ASSERT_FALSE( player.IsPlaying( shuffledHandle ) );

            // a start age within a graph: the second pass of the loop
            AUDIO::CAudioFxPlayer::SPlayParams into;
            into.startAge = 0.15f;
            const AUDIO::CAudioFxPlayer::THandle intoHandle = player.Play( Shared( looped ), into );
            ASSERT_TRUE( 1 == player.GetVoices( intoHandle, voices ) );
            // 0.05 s of the second pass are left: its voice ends within 10 blocks, an unseeked one needs 19
            ASSERT_TRUE( RenderUntilEnded( engine, voices[ 0 ], 12 ) );
            player.StopAll();

            player.Shutdown();
            engine.Shutdown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The player places spatial graphs through their attenuation (shape, spatialize, low pass, spread, distance crossfade) and resolves concurrency by its rules" )
        try
        {
            AUDIO::CAudioEngine engine;
            ASSERT_TRUE( engine.Initialize( NullParams() ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );
            AUDIO::CAudioFxPlayer player;
            ASSERT_TRUE( player.Initialize( &engine, &loader ) );
            GUCEF::vector< AUDIO::TAudioVoicePtr > voices;
            ASSERT_TRUE( engine.GetListener().SetPosition( AUDIO::CAudioFxPlayer::TPoint3( 0.0f, 0.0f, 0.0f ) ) );

            AUDIO::SAudioFxNode hum = Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" );
            hum.loopCount = 0;
            AUDIO::CAudioFxPlayer::SPlayParams placed;
            placed.hasPosition = true;
            placed.position = AUDIO::CAudioFxPlayer::TPoint3( 5.0f, 0.0f, 0.0f );

            // not spatialized: heard at the listener, the loss of the distance (to the box) in the volume
            AUDIO::CAudioFxDefinition flat = Graph( "flat" );
            AddNode( flat, hum );
            flat.spatial = true;
            flat.attenuation.spatialize = false;
            flat.attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_LINEAR, 0.0f, 10.0f, 1.0f );
            const AUDIO::CAudioFxPlayer::THandle flatHandle = player.Play( Shared( flat ), placed );
            ASSERT_TRUE( 1 == player.GetVoices( flatHandle, voices ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), flat.attenuation.distance.Evaluate( 5.0f ), 1.0e-3f ) );
            ASSERT_TRUE( voices[ 0 ]->GetVolume() < 0.9f );
            AUDIO::CAudioFxDefinition boxed = flat;
            boxed.id = "boxed";
            boxed.attenuation.shape = AUDIO::AUDIOFXSHAPE_BOX;
            boxed.attenuation.extents = AUDIO::SAudioFxAttenuation::TVector3( 4.0f, 1.0f, 1.0f );
            const AUDIO::CAudioFxPlayer::THandle boxHandle = player.Play( Shared( boxed ), placed );
            ASSERT_TRUE( Close( FirstVolume( player, boxHandle ), boxed.attenuation.distance.Evaluate( 1.0f ), 1.0e-3f ) );
            ASSERT_TRUE( player.SetPosition( boxHandle, AUDIO::CAudioFxPlayer::TPoint3( 2.0f, 0.0f, 0.0f ) ) );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, boxHandle ), boxed.attenuation.distance.Evaluate( 0.0f ), 1.0e-3f ) );
            player.StopAll();

            // spatialized, with a distance low pass: the voice has a spatial emitter and a filter
            AUDIO::CAudioFxDefinition filtered = flat;
            filtered.id = "filtered";
            filtered.attenuation.spatialize = true;
            filtered.attenuation.lowPass = true;
            filtered.attenuation.lowPassRadiusMin = 1.0f;
            filtered.attenuation.lowPassRadiusMax = 9.0f;
            filtered.attenuation.lowPassCutoffAtMin = 20000.0f;
            filtered.attenuation.lowPassCutoffAtMax = 500.0f;
            const AUDIO::CAudioFxPlayer::THandle filteredHandle = player.Play( Shared( filtered ), placed );
            ASSERT_TRUE( 1 == player.GetVoices( filteredHandle, voices ) );
            ASSERT_TRUE( voices[ 0 ]->IsSpatial() );
            ASSERT_TRUE( 1 == voices[ 0 ]->GetEffectCount() );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 1.0f, 1.0e-4f ) );
            player.StopAll();

            // a stereo clip with a spread plays as two sources
            AUDIO::CAudioFxDefinition wide = Graph( "wide" );
            AddNode( wide, Node( AUDIO::AUDIOFXNODE_CLIP, "stereo.wav" ) );
            wide.spatial = true;
            wide.attenuation.stereoSpread = 2.0f;
            const AUDIO::CAudioFxPlayer::THandle wideHandle = player.Play( Shared( wide ), placed );
            ASSERT_TRUE( 2 == player.GetVoices( wideHandle, voices ) );
            ASSERT_TRUE( voices[ 0 ]->IsSpatial() && voices[ 1 ]->IsSpatial() );
            ASSERT_TRUE( voices[ 0 ]->GetEmitter().GetPointerAlways() != voices[ 1 ]->GetEmitter().GetPointerAlways() );
            player.Update( 0.01f );
            player.StopAll();

            // a clip node with a channel plays that channel of a stereo clip as one channel; on a mono clip, its channel
            AUDIO::CAudioFxDefinition picked = Graph( "picked" );
            AUDIO::SAudioFxNode right = Node( AUDIO::AUDIOFXNODE_CLIP, "stereo.wav" );
            right.channel = 1;
            AddNode( picked, right );
            const AUDIO::CAudioFxPlayer::THandle pickedHandle = player.Play( Shared( picked ) );
            ASSERT_TRUE( 1 == player.GetVoices( pickedHandle, voices ) );
            ASSERT_TRUE( 1 == voices[ 0 ]->GetSource()->GetFormat().GetChannelCount() );
            player.StopAll();
            AUDIO::CAudioFxDefinition pickedMono = Graph( "pickedMono" );
            AUDIO::SAudioFxNode monoRight = right;
            monoRight.clip = "clipA.wav";
            AddNode( pickedMono, monoRight );
            const AUDIO::CAudioFxPlayer::THandle monoHandle = player.Play( Shared( pickedMono ) );
            ASSERT_TRUE( 1 == player.GetVoices( monoHandle, voices ) );
            ASSERT_TRUE( 1 == voices[ 0 ]->GetSource()->GetFormat().GetChannelCount() );
            player.StopAll();
            AUDIO::CAudioFxDefinition missing = Graph( "missing" );
            right.channel = 5;
            AddNode( missing, right );
            ASSERT_TRUE( 0 == player.GetVoices( player.Play( Shared( missing ) ), voices ) );
            player.StopAll();

            // DISTANCE_CROSSFADE: near and far layers over the distance
            AUDIO::CAudioFxDefinition layered = Graph( "layered" );
            AUDIO::SAudioFxNode layers = Node( AUDIO::AUDIOFXNODE_DISTANCE_CROSSFADE );
            layers.crossFades.resize( 2 );
            layers.crossFades[ 0 ].fadeOutStart = 2.0f;
            layers.crossFades[ 0 ].fadeOutEnd = 4.0f;
            layers.crossFades[ 1 ].fadeInStart = 2.0f;
            layers.crossFades[ 1 ].fadeInEnd = 4.0f;
            layers.crossFades[ 1 ].fadeOutStart = 100.0f;
            layers.crossFades[ 1 ].fadeOutEnd = 200.0f;
            const UInt32 layerNode = AddNode( layered, layers );
            AddNode( layered, hum, layerNode );
            AddNode( layered, hum, layerNode );
            layered.spatial = true;
            const AUDIO::CAudioFxPlayer::THandle layeredHandle = player.Play( Shared( layered ), placed );
            ASSERT_TRUE( 2 == player.GetVoices( layeredHandle, voices ) );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 0.0f, 1.0e-4f ) && Close( voices[ 1 ]->GetVolume(), 1.0f, 1.0e-4f ) );
            player.SetPosition( layeredHandle, AUDIO::CAudioFxPlayer::TPoint3( 1.0f, 0.0f, 0.0f ) );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 1.0f, 1.0e-4f ) && Close( voices[ 1 ]->GetVolume(), 0.0f, 1.0e-4f ) );
            player.StopAll();

            // an ATTENUATION node gives its subtree an attenuation of its own
            AUDIO::CAudioFxDefinition nested = Graph( "nested" );
            const UInt32 nestedMixer = AddNode( nested, Node( AUDIO::AUDIOFXNODE_MIXER ) );
            AddNode( nested, hum, nestedMixer );
            AUDIO::SAudioFxNode own = Node( AUDIO::AUDIOFXNODE_ATTENUATION );
            own.spatial = true;
            own.attenuation = flat.attenuation;
            const UInt32 ownIndex = AddNode( nested, own, nestedMixer );
            AddNode( nested, hum, ownIndex );
            nested.spatial = true;
            const AUDIO::CAudioFxPlayer::THandle nestedHandle = player.Play( Shared( nested ), placed );
            ASSERT_TRUE( 2 == player.GetVoices( nestedHandle, voices ) );
            ASSERT_TRUE( voices[ 0 ]->GetEmitter().GetPointerAlways() != voices[ 1 ]->GetEmitter().GetPointerAlways() );
            ASSERT_TRUE( Close( voices[ 0 ]->GetVolume(), 1.0f, 1.0e-4f ) );
            ASSERT_TRUE( Close( voices[ 1 ]->GetVolume(), flat.attenuation.distance.Evaluate( 5.0f ), 1.0e-3f ) );
            player.StopAll();

            // retrigger time: a new play of the group waits
            AUDIO::CAudioFxDefinition retriggered = Graph( "retriggered" );
            AddNode( retriggered, hum );
            retriggered.retriggerTime = 0.5f;
            const AUDIO::TAudioFxDefinitionPtr retriggeredPtr = Shared( retriggered );
            const UInt32 refusedBefore = player.GetStats().refused;
            ASSERT_TRUE( 0 != player.Play( retriggeredPtr ) );
            ASSERT_TRUE( 0 == player.Play( retriggeredPtr ) );
            ASSERT_TRUE( refusedBefore + 1 == player.GetStats().refused );
            player.Update( 0.6f );
            ASSERT_TRUE( 0 != player.Play( retriggeredPtr ) );
            player.StopAll();

            // the volume of older plays of a group is scaled per newer play
            AUDIO::CAudioFxDefinition ducked = Graph( "ducked" );
            AddNode( ducked, hum );
            ducked.concurrencyVolumeScale = 0.5f;
            const AUDIO::TAudioFxDefinitionPtr duckedPtr = Shared( ducked );
            const AUDIO::CAudioFxPlayer::THandle older = player.Play( duckedPtr );
            const AUDIO::CAudioFxPlayer::THandle newer = player.Play( duckedPtr );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, older ), 0.5f, 1.0e-4f ) && Close( FirstVolume( player, newer ), 1.0f, 1.0e-4f ) );
            player.StopAll();

            // a group over two effects: the one with the lowest priority is stopped ...
            AUDIO::CAudioFxDefinition low = Graph( "low" );
            AddNode( low, hum );
            low.concurrencyGroup = "voices";
            low.maxInstances = 1;
            low.priority = 1;
            low.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY;
            AUDIO::CAudioFxDefinition high = low;
            high.id = "high";
            high.priority = 5;
            const AUDIO::CAudioFxPlayer::THandle lowHandle = player.Play( Shared( low ) );
            const AUDIO::CAudioFxPlayer::THandle highHandle = player.Play( Shared( high ) );
            ASSERT_TRUE( 0 != highHandle && !player.IsPlaying( lowHandle ) && player.IsPlaying( highHandle ) );
            ASSERT_TRUE( Close( player.GetPriority( highHandle ), 5.0f, 1.0e-4f ) );
            // ... unless the new one is lower still
            low.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY_THEN_PREVENT_NEW;
            ASSERT_TRUE( 0 == player.Play( Shared( low ) ) );
            ASSERT_TRUE( player.IsPlaying( highHandle ) );
            player.StopAll();

            // the farthest play is stopped, or the new one refused when it is the farthest
            AUDIO::CAudioFxDefinition far = flat;
            far.id = "far";
            far.maxInstances = 1;
            far.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_PREVENT_NEW;
            const AUDIO::TAudioFxDefinitionPtr farPtr = Shared( far );
            const AUDIO::CAudioFxPlayer::THandle farHandle = player.Play( farPtr, placed );
            AUDIO::CAudioFxPlayer::SPlayParams farther = placed;
            farther.position = AUDIO::CAudioFxPlayer::TPoint3( 8.0f, 0.0f, 0.0f );
            ASSERT_TRUE( 0 == player.Play( farPtr, farther ) );
            AUDIO::CAudioFxPlayer::SPlayParams nearer = placed;
            nearer.position = AUDIO::CAudioFxPlayer::TPoint3( 1.0f, 0.0f, 0.0f );
            const AUDIO::CAudioFxPlayer::THandle nearHandle = player.Play( farPtr, nearer );
            ASSERT_TRUE( 0 != nearHandle && !player.IsPlaying( farHandle ) );
            player.StopAll();

            player.Shutdown();
            engine.Shutdown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The library loads a .gupafx file, resolves its clips against the folder of the file and finds it by id" )
        try
        {
            AUDIO::CAudioFxLibrary library;
            AUDIO::CAudioFxDefinition definition = MakeDefinition( "door", AUDIO::AUDIOFXPLAYMODE_RANDOM, 2 );
            definition.variations[ 1 ].clip = "sub/clipB.wav";

            ASSERT_TRUE( library.Add( definition ) );
            ASSERT_TRUE( library.Contains( "door" ) );
            ASSERT_FALSE( library.Find( "door" ).IsNULL() );
            AUDIO::CAudioFxLibrary::TStringVector ids;
            library.GetIds( ids );
            ASSERT_TRUE( 1 == ids.size() );
            ASSERT_TRUE( library.Remove( "door" ) );
            ASSERT_FALSE( library.Remove( "door" ) );
            AUDIO::CAudioFxDefinition invalid = definition;
            invalid.variations.clear();
            ASSERT_FALSE( library.Add( invalid ) );

            AUDIO::CAudioFxDefinition resolved = definition;
            const CORE::CString folder = CORE::CombinePath( CORE::TempDir(), "gucefAUDIO_FxTestFolder" );
            AUDIO::CAudioFxLibrary::ResolveClips( resolved, folder );
            ASSERT_TRUE( resolved.variations[ 0 ].clip == CORE::CombinePath( folder, "clipA.wav" ) );
            ASSERT_TRUE( resolved.variations[ 1 ].clip == CORE::CombinePath( folder, "sub/clipB.wav" ) );
            AUDIO::CAudioFxDefinition twice = resolved;
            AUDIO::CAudioFxLibrary::ResolveClips( twice, "/elsewhere" );
            ASSERT_TRUE( twice.variations[ 0 ].clip == resolved.variations[ 0 ].clip );

            if ( LoadJsonCodecForTests() )
            {
                CORE::CString json;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( definition, json ) );
                ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( folder, "x" ) ) );
                const CORE::CString file = CORE::CombinePath( folder, "door.gupafx" );
                {
                    CORE::CFileAccess output( file, "wb" );
                    ASSERT_TRUE( output.IsValid() );
                    ASSERT_TRUE( output.Write( json ) > 0 );
                }

                AUDIO::CAudioFxLibrary loaded;
                bool replaced = true;
                ASSERT_TRUE( loaded.LoadFile( file, &replaced ) );
                ASSERT_FALSE( replaced );
                const AUDIO::TAudioFxDefinitionPtr found = loaded.Find( "door" );
                ASSERT_FALSE( found.IsNULL() );
                ASSERT_TRUE( 2 == found->variations.size() );
                ASSERT_TRUE( found->variations[ 0 ].clip == CORE::CombinePath( folder, "clipA.wav" ) );
                ASSERT_TRUE( found->variations[ 1 ].clip == CORE::CombinePath( folder, "sub/clipB.wav" ) );
                ASSERT_TRUE( loaded.LoadFile( file, &replaced ) );
                ASSERT_TRUE( replaced );
                ASSERT_FALSE( loaded.LoadFile( CORE::CombinePath( folder, "nothere.gupafx" ) ) );

                CORE::DeleteDir( folder, true );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AudioFx: the json codec is not there, the file part of the test is skipped" );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: A limiter node limits its subtree per voice, gains below it before it and gains above it after it" )
        try
        {
            const Float32 halfDb = (Float32) ( 20.0 * log10( 0.5 ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );

            // the rendered level of a definition after the first block, both channels, and the first frame that is not silent
            struct SRender
            {
                static bool Level( const AUDIO::CAudioFxDefinition& definition, CTestClipLoader& clips, Float32& left, Float32& right, UInt32& firstSound )
                {
                    AUDIO::CAudioEngine engine;
                    if ( !engine.Initialize( NullParams() ) )
                        return false;
                    AUDIO::CAudioFxPlayer player;
                    if ( !player.Initialize( &engine, &clips ) )
                        return false;
                    player.Play( Shared( definition ) );
                    RenderBlocks( engine, 20 );
                    const AUDIO::CAudioBuffer& rendered = engine.GetDevice()->AsNullDevice()->GetRenderedAudio();
                    if ( rendered.GetFrameCount() < 20 * Block )
                        return false;
                    left = rendered.GetSampleAsFloat( 10 * Block, 0 );
                    right = rendered.GetSampleAsFloat( 10 * Block, 1 );
                    firstSound = rendered.GetFrameCount();
                    for ( UInt32 f=0; f<rendered.GetFrameCount(); ++f )
                        if ( 0.0f != rendered.GetSampleAsFloat( f, 0 ) )
                        {
                            firstSound = f;
                            break;
                        }
                    return true;
                }
            };

            Float32 left = 0.0f, right = 0.0f;
            UInt32 firstSound = 0;
            AUDIO::SAudioFxNode limiter = Node( AUDIO::AUDIOFXNODE_LIMITER );
            limiter.limiter.thresholdDb = halfDb;

            // limiter over the clip
            AUDIO::CAudioFxDefinition limited = Graph( "limited" );
            const UInt32 root = AddNode( limited, limiter );
            AddNode( limited, Node( AUDIO::AUDIOFXNODE_CLIP, "dc.wav" ), root );
            ASSERT_TRUE( SRender::Level( limited, loader, left, right, firstSound ) );
            ASSERT_TRUE( Close( left, 0.5f, 1.0e-4f ) && Close( right, 0.5f, 1.0e-4f ) );
            const UInt32 firstWithoutLookahead = firstSound;

            // the definition volume is above the limiter
            AUDIO::CAudioFxDefinition quieter = limited;
            quieter.id = "quieter";
            quieter.volume = 0.5f;
            ASSERT_TRUE( SRender::Level( quieter, loader, left, right, firstSound ) );
            ASSERT_TRUE( Close( left, 0.25f, 1.0e-4f ) );

            // a modulator below the limiter: its gain comes before the limiting, so a quarter is not limited
            AUDIO::CAudioFxDefinition below = Graph( "below" );
            const UInt32 belowLimiter = AddNode( below, limiter );
            AUDIO::SAudioFxNode modulator = Node( AUDIO::AUDIOFXNODE_MODULATOR );
            modulator.volumeMin = 0.25f;
            modulator.volumeMax = 0.25f;
            const UInt32 belowModulator = AddNode( below, modulator, belowLimiter );
            AddNode( below, Node( AUDIO::AUDIOFXNODE_CLIP, "dc.wav" ), belowModulator );
            ASSERT_TRUE( SRender::Level( below, loader, left, right, firstSound ) );
            ASSERT_TRUE( Close( left, 0.25f, 1.0e-4f ) );

            // a modulator above the limiter: the limited level is scaled
            AUDIO::CAudioFxDefinition above = Graph( "above" );
            const UInt32 aboveModulator = AddNode( above, modulator );
            const UInt32 aboveLimiter = AddNode( above, limiter, aboveModulator );
            AddNode( above, Node( AUDIO::AUDIOFXNODE_CLIP, "dc.wav" ), aboveLimiter );
            ASSERT_TRUE( SRender::Level( above, loader, left, right, firstSound ) );
            ASSERT_TRUE( Close( left, 0.125f, 1.0e-4f ) );

            // the lookahead delays the audio by its length
            AUDIO::CAudioFxDefinition ahead = Graph( "ahead" );
            AUDIO::SAudioFxNode lookingAhead = limiter;
            lookingAhead.limiter.lookAheadTime = 0.01f;
            const UInt32 aheadRoot = AddNode( ahead, lookingAhead );
            AddNode( ahead, Node( AUDIO::AUDIOFXNODE_CLIP, "dc.wav" ), aheadRoot );
            ASSERT_TRUE( SRender::Level( ahead, loader, left, right, firstSound ) );
            ASSERT_TRUE( firstSound == firstWithoutLookahead + 480 );

            // format: a limiter makes version 3, any other graph stays at version 2, a newer version is refused
            AUDIO::SAudioFxLimiter& settings = limited.nodes[ 0 ].limiter;
            settings.inputGainDb = -9.0f;
            settings.thresholdDb = -3.0f;
            settings.attackTime = 0.002f;
            settings.releaseTime = 0.25f;
            settings.lookAheadTime = 0.01f;
            settings.kneeWidthDb = 10.0f;
            settings.outputGainDb = 1.5f;
            CORE::CString problem;
            ASSERT_TRUE( limited.Validate( problem ) );
            CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings serializeSettings;
            ASSERT_TRUE( limited.Serialize( document, serializeSettings ) );
            ASSERT_TRUE( 3 == document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
            AUDIO::CAudioFxDefinition back;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( document, back ) );
            ASSERT_TRUE( AUDIO::AUDIOFXNODE_LIMITER == back.nodes[ 0 ].kind );
            ASSERT_TRUE( limited.nodes[ 0 ].limiter == back.nodes[ 0 ].limiter );
            ASSERT_FALSE( limited.nodes[ 0 ].limiter != back.nodes[ 0 ].limiter );

            if ( LoadJsonCodecForTests() )
            {
                CORE::CString json;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( limited, json ) );
                AUDIO::CAudioFxDefinition fromJson;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinitionFromJson( json, fromJson ) );
                ASSERT_TRUE( limited.nodes[ 0 ].limiter == fromJson.nodes[ 0 ].limiter );
            }

            AUDIO::CAudioFxDefinition plain = Graph( "plain" );
            const UInt32 plainMixer = AddNode( plain, Node( AUDIO::AUDIOFXNODE_MIXER ) );
            AddNode( plain, Node( AUDIO::AUDIOFXNODE_CLIP, "dc.wav" ), plainMixer );
            CORE::CDataNode plainDocument( "audiofx", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( plain.Serialize( plainDocument, serializeSettings ) );
            ASSERT_TRUE( 2 == plainDocument.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
            AUDIO::CAudioFxDefinition plainBack;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( plainDocument, plainBack ) );

            document.SetAttribute( "version", (UInt32) 5 );
            AUDIO::CAudioFxDefinition refused;
            ASSERT_FALSE( AUDIO::CAudioFxLibrary::ReadDefinition( document, refused ) );

            AUDIO::CAudioFxDefinition negative = limited;
            negative.nodes[ 0 ].limiter.releaseTime = -1.0f;
            ASSERT_FALSE( negative.Validate( problem ) );
            AUDIO::CAudioFxDefinition notANumber = limited;
            notANumber.nodes[ 0 ].limiter.kneeWidthDb = std::numeric_limits< Float32 >::quiet_NaN();
            ASSERT_FALSE( notANumber.Validate( problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: An effect with several concurrency groups is written as version 4, reads back, and older versions keep their single group" )
        try
        {
            AUDIO::CAudioFxDefinition grouped = Graph( "grouped" );
            AddNode( grouped, Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" ) );
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector groups( 2 );
            groups[ 0 ].id = "footsteps";
            groups[ 0 ].maxInstances = 3;
            groups[ 0 ].resolution = AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW;
            groups[ 0 ].volumeScale = 0.5f;
            groups[ 1 ].id = "actor";
            groups[ 1 ].maxInstances = 1;
            groups[ 1 ].retriggerTime = 0.25f;
            groups[ 1 ].perOwner = true;
            grouped.SetConcurrencyGroups( groups );
            // the single members hold the first group
            ASSERT_TRUE( "footsteps" == grouped.concurrencyGroup && 3 == grouped.maxInstances && AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW == grouped.resolution );
            ASSERT_TRUE( Close( grouped.concurrencyVolumeScale, 0.5f, 1.0e-6f ) );
            CORE::CString problem;
            ASSERT_TRUE( grouped.Validate( problem ) );

            CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings serializeSettings;
            ASSERT_TRUE( grouped.Serialize( document, serializeSettings ) );
            ASSERT_TRUE( 4 == document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
            AUDIO::CAudioFxDefinition back;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( document, back ) );
            ASSERT_TRUE( 2 == back.concurrencyGroups.size() );
            ASSERT_TRUE( grouped.concurrencyGroups[ 0 ] == back.concurrencyGroups[ 0 ] && grouped.concurrencyGroups[ 1 ] == back.concurrencyGroups[ 1 ] );
            ASSERT_FALSE( back.concurrencyGroups[ 0 ] != grouped.concurrencyGroups[ 0 ] );
            ASSERT_TRUE( back.concurrencyGroups[ 1 ].perOwner && !back.concurrencyGroups[ 0 ].perOwner );
            ASSERT_TRUE( "footsteps" == back.concurrencyGroup && 3 == back.maxInstances );

            if ( LoadJsonCodecForTests() )
            {
                CORE::CString json;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( grouped, json ) );
                AUDIO::CAudioFxDefinition fromJson;
                ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinitionFromJson( json, fromJson ) );
                ASSERT_TRUE( 2 == fromJson.concurrencyGroups.size() && fromJson.concurrencyGroups[ 1 ] == grouped.concurrencyGroups[ 1 ] );
            }

            // a single group stays in the members, version 2, and reads back as one effective group
            AUDIO::CAudioFxDefinition single = Graph( "single" );
            AddNode( single, Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" ) );
            single.concurrencyGroup = "voices";
            single.maxInstances = 2;
            single.retriggerTime = 0.1f;
            CORE::CDataNode singleDocument( "audiofx", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( single.Serialize( singleDocument, serializeSettings ) );
            ASSERT_TRUE( 2 == singleDocument.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( GUCEF_NULL == singleDocument.FindChild( "concurrencyGroups" ) );
            AUDIO::CAudioFxDefinition singleBack;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( singleDocument, singleBack ) );
            ASSERT_TRUE( singleBack.concurrencyGroups.empty() );
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector effective;
            singleBack.GetConcurrencyGroups( effective );
            ASSERT_TRUE( 1 == effective.size() && "voices" == effective[ 0 ].id && 2 == effective[ 0 ].maxInstances && Close( effective[ 0 ].retriggerTime, 0.1f, 1.0e-6f ) );

            // an empty list resets the members; a group that is not valid is refused
            AUDIO::CAudioFxDefinition cleared = grouped;
            cleared.SetConcurrencyGroups( AUDIO::CAudioFxDefinition::TConcurrencyGroupVector() );
            ASSERT_TRUE( cleared.concurrencyGroups.empty() && 0 == cleared.maxInstances && cleared.concurrencyGroup.IsNULLOrEmpty() );
            AUDIO::CAudioFxDefinition invalid = grouped;
            invalid.concurrencyGroups[ 1 ].retriggerTime = -1.0f;
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = grouped;
            invalid.concurrencyGroups[ 0 ].volumeScale = std::numeric_limits< Float32 >::quiet_NaN();
            ASSERT_FALSE( invalid.Validate( problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioFx: The player admits a play by every concurrency group of the effect, per owner for the groups that are, and stops nothing when one group refuses" )
        try
        {
            AUDIO::CAudioEngine engine;
            ASSERT_TRUE( engine.Initialize( NullParams() ) );
            CTestClipLoader loader;
            AddGeneratedClips( loader );
            AUDIO::CAudioFxPlayer player;
            ASSERT_TRUE( player.Initialize( &engine, &loader ) );

            AUDIO::SAudioFxNode hum = Node( AUDIO::AUDIOFXNODE_CLIP, "clipA.wav" );
            hum.loopCount = 0;

            AUDIO::SAudioFxConcurrencyGroup all;
            all.id = "all";
            all.maxInstances = 3;
            all.resolution = AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW;
            AUDIO::SAudioFxConcurrencyGroup perActor;
            perActor.id = "perActor";
            perActor.maxInstances = 1;
            perActor.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_OLDEST;
            perActor.perOwner = true;

            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector allFirst;
            allFirst.push_back( all );
            allFirst.push_back( perActor );
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector actorFirst;
            actorFirst.push_back( perActor );
            actorFirst.push_back( all );
            AUDIO::CAudioFxDefinition x = Graph( "x" );
            AddNode( x, hum );
            x.SetConcurrencyGroups( allFirst );
            AUDIO::CAudioFxDefinition y = Graph( "y" );
            AddNode( y, hum );
            y.SetConcurrencyGroups( actorFirst );
            const AUDIO::TAudioFxDefinitionPtr xPtr = Shared( x );
            const AUDIO::TAudioFxDefinitionPtr yPtr = Shared( y );

            AUDIO::CAudioFxPlayer::SPlayParams owner1;
            owner1.owner = 1;
            AUDIO::CAudioFxPlayer::SPlayParams owner2;
            owner2.owner = 2;
            AUDIO::CAudioFxPlayer::SPlayParams owner3;
            owner3.owner = 3;

            const AUDIO::CAudioFxPlayer::THandle a = player.Play( xPtr, owner1 );
            ASSERT_TRUE( 0 != a );
            // the same owner: the group of the owner is full, its oldest play is stopped
            const AUDIO::CAudioFxPlayer::THandle b = player.Play( xPtr, owner1 );
            ASSERT_TRUE( 0 != b && !player.IsPlaying( a ) && player.IsPlaying( b ) );
            // other owners do not touch it
            const AUDIO::CAudioFxPlayer::THandle c = player.Play( xPtr, owner2 );
            const AUDIO::CAudioFxPlayer::THandle d = player.Play( xPtr, owner3 );
            ASSERT_TRUE( 0 != c && 0 != d && player.IsPlaying( b ) && player.IsPlaying( c ) && player.IsPlaying( d ) );

            // the shared group is full and refuses: the per owner group does not stop b for it
            const UInt32 refusedBefore = player.GetStats().refused;
            ASSERT_TRUE( 0 == player.Play( xPtr, owner1 ) );
            ASSERT_TRUE( player.IsPlaying( b ) && refusedBefore + 1 == player.GetStats().refused );

            // the per owner group is asked first: it stops b, which makes room in the shared group
            const AUDIO::CAudioFxPlayer::THandle e = player.Play( yPtr, owner1 );
            ASSERT_TRUE( 0 != e && !player.IsPlaying( b ) && player.IsPlaying( e ) && player.IsPlaying( c ) && player.IsPlaying( d ) );
            player.StopAll();

            // volume scaling per owner
            AUDIO::SAudioFxConcurrencyGroup ducking;
            ducking.id = "ducking";
            ducking.volumeScale = 0.5f;
            ducking.perOwner = true;
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector duckingGroups;
            duckingGroups.push_back( ducking );
            AUDIO::CAudioFxDefinition ducked = Graph( "ducked" );
            AddNode( ducked, hum );
            ducked.SetConcurrencyGroups( duckingGroups );
            const AUDIO::TAudioFxDefinitionPtr duckedPtr = Shared( ducked );
            const AUDIO::CAudioFxPlayer::THandle p1 = player.Play( duckedPtr, owner1 );
            const AUDIO::CAudioFxPlayer::THandle p2 = player.Play( duckedPtr, owner2 );
            const AUDIO::CAudioFxPlayer::THandle p3 = player.Play( duckedPtr, owner1 );
            player.Update( 0.01f );
            ASSERT_TRUE( Close( FirstVolume( player, p1 ), 0.5f, 1.0e-4f ) );
            ASSERT_TRUE( Close( FirstVolume( player, p2 ), 1.0f, 1.0e-4f ) && Close( FirstVolume( player, p3 ), 1.0f, 1.0e-4f ) );
            player.StopAll();

            // retrigger per owner, and a group over all owners
            AUDIO::SAudioFxConcurrencyGroup retrigger;
            retrigger.id = "retrigger";
            retrigger.retriggerTime = 0.5f;
            retrigger.perOwner = true;
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector retriggerGroups;
            retriggerGroups.push_back( retrigger );
            AUDIO::CAudioFxDefinition retriggered = Graph( "retriggered" );
            AddNode( retriggered, hum );
            retriggered.SetConcurrencyGroups( retriggerGroups );
            const AUDIO::TAudioFxDefinitionPtr retriggeredPtr = Shared( retriggered );
            ASSERT_TRUE( 0 != player.Play( retriggeredPtr, owner1 ) );
            ASSERT_TRUE( 0 == player.Play( retriggeredPtr, owner1 ) );
            ASSERT_TRUE( 0 != player.Play( retriggeredPtr, owner2 ) );
            player.Update( 0.6f );
            ASSERT_TRUE( 0 != player.Play( retriggeredPtr, owner1 ) );
            player.StopAll();

            retrigger.perOwner = false;
            retriggerGroups[ 0 ] = retrigger;
            retriggered.SetConcurrencyGroups( retriggerGroups );
            const AUDIO::TAudioFxDefinitionPtr globalPtr = Shared( retriggered );
            ASSERT_TRUE( 0 != player.Play( globalPtr, owner1 ) );
            ASSERT_TRUE( 0 == player.Play( globalPtr, owner2 ) );

            player.Shutdown();
            engine.Shutdown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

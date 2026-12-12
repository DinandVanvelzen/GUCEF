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
           Near( a.delay, b.delay ) && a.loopCount == b.loopCount && a.maxInstances == b.maxInstances && a.stealOldest == b.stealOldest &&
           a.spatial == b.spatial && a.priority == b.priority && a.category == b.category                                                    &&
           a.attenuation.GetModel() == b.attenuation.GetModel() && Near( a.attenuation.GetMinDistance(), b.attenuation.GetMinDistance() ) &&
           Near( a.attenuation.GetMaxDistance(), b.attenuation.GetMaxDistance() ) && Near( a.attenuation.GetRolloff(), b.attenuation.GetRolloff() ) &&
           a.attenuation.GetCurvePointCount() == b.attenuation.GetCurvePointCount();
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
    definition.stealOldest = false;
    definition.spatial = false;
    definition.priority = -3;
    definition.category = "ambient";
    definition.attenuation = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_LINEAR, 2.0f, 50.0f, 0.5f );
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
            curved.attenuation = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_CURVE, 1.0f, 20.0f, 1.0f );
            ASSERT_TRUE( curved.attenuation.AddCurvePoint( 0.0f, 0.0f ) );
            ASSERT_TRUE( curved.attenuation.AddCurvePoint( 1.0f, -24.0f ) );
            CORE::CDataNode curvedDocument( "audiofx", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( curved.Serialize( curvedDocument, settings ) );
            AUDIO::CAudioFxDefinition curvedBack;
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::ReadDefinition( curvedDocument, curvedBack ) );
            ASSERT_TRUE( SameDefinition( curved, curvedBack ) );
            ASSERT_TRUE( Near( curvedBack.attenuation.GetCurvePointGainInDecibels( 1 ), -24.0f ) );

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
            ASSERT_TRUE( Near( scaled.attenuation.GetMinDistance(), 0.02f ) && Near( scaled.attenuation.GetMaxDistance(), 0.5f ) );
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
            limited.stealOldest = true;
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
            limited.stealOldest = false;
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
}

/*-------------------------------------------------------------------------*/

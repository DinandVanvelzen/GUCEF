/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterAudio.h"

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

namespace {

CAssetAudioEffect
MakeEffect( const CORE::CString& name, const CORE::CString& clip, Float32 minDistance, Float32 maxDistance )
{
    CAssetAudioEffect effect;
    effect.name = name;
    effect.definition.id = name;
    AUDIO::SAudioFxVariation variation;
    variation.clip = clip;
    effect.definition.variations.push_back( variation );
    effect.definition.attenuation.distance.SetMinDistance( minDistance );
    effect.definition.attenuation.distance.SetMaxDistance( maxDistance );
    return effect;
}

CAssetSoundEmitter
MakeEmitter( const CORE::CString& name, Int32 node, UInt32 effect, Float32 startTime )
{
    CAssetSoundEmitter emitter;
    emitter.name = name;
    emitter.node = node;
    emitter.audioEffect = effect;
    emitter.startTime = startTime;
    emitter.volume = 0.5f;
    emitter.pitch = 1.25f;
    emitter.follow = false;
    return emitter;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterAudioTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.Audio" );

    GUCEF_TESTFW_TESTCASE( "Audio effects and sound emitters: the sidecar lists them with the node of an emitter and the reader gives them back; the summary counts the audio effects" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 hand = scene.AddNode( "Hand", (Int32) root );
        scene.m_audioEffects.push_back( MakeEffect( "Boom", "embedded/fx/boom.flac", 1.0f, 50.0f ) );
        scene.m_audioEffects.push_back( MakeEffect( "Hum", "embedded/fx/hum.flac", 2.0f, 20.0f ) );
        scene.m_soundEmitters.push_back( MakeEmitter( "BoomAtHand", (Int32) hand, 0, 0.25f ) );
        scene.m_soundEmitters.push_back( MakeEmitter( "HumAtRoot", -1, 1, 0.0f ) );
        scene.m_audioEffects[ 1 ].source = "/Game/Fx/Hum.Hum";
        CAssetSoundEmitter& hum = scene.m_soundEmitters.back();
        hum.particleSystem = 0;
        hum.trigger = SOUNDEMITTERTRIGGER_PERSISTENT;
        hum.clipStart = 0.5f;
        hum.maxPlaysPerUpdate = 3;
        hum.pitchOverAge.AddKey( 0.0f, 1.0f );
        hum.pitchOverAge.AddKey( 1.0f, 2.0f );
        hum.volumeOverTime.AddKey( 0.0f, 0.5f );
        hum.volumeOverTime.AddKey( 2.1f, 0.5f );
        hum.volumeOverTime.AddKey( 3.1f, 0.0f );
        hum.pitchOverTime.AddKey( 0.0f, 1.0f );
        hum.pitchOverTime.AddKey( 1.0f, 2.0f );
        hum.volumeAfterStop.AddKey( 0.0f, 1.0f );
        hum.volumeAfterStop.AddKey( 0.3f, 0.0f );
        hum.overrideAttenuation = true;
        hum.attenuation.distance.SetMaxDistance( 77.0f );
        hum.overrideConcurrency = true;
        hum.maxInstances = 2;
        hum.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_QUIETEST;

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        const CORE::CDataNode* emitterList = parsed.FindChild( "soundEmitters" );
        ASSERT_TRUE( GUCEF_NULL != emitterList && 2 == emitterList->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != emitterList && GUCEF_NULL != emitterList->GetFirstChild() )
            ASSERT_TRUE( "Hand" == emitterList->GetFirstChild()->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() );
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 2 == summary->GetAttributeValueOrChildValueByName( "audioEffects" ).AsUInt32() );

        CAssetAudioEffect::TAudioEffectVector effects;
        CAssetSoundEmitter::TSoundEmitterVector emitters;
        ASSERT_TRUE( CConversionSidecar::ReadAudioEffects( parsed, effects ) && CConversionSidecar::ReadSoundEmitters( parsed, emitters ) );
        ASSERT_TRUE( 2 == effects.size() && 2 == emitters.size() );
        if ( 2 == effects.size() && 2 == emitters.size() )
        {
            ASSERT_TRUE( "Boom" == effects[ 0 ].name && 1 == effects[ 0 ].definition.variations.size() );
            ASSERT_TRUE( "embedded/fx/boom.flac" == effects[ 0 ].definition.variations[ 0 ].clip );
            ASSERT_TRUE( Near( 50.0f, effects[ 0 ].definition.attenuation.distance.GetMaxDistance() ) && Near( 20.0f, effects[ 1 ].definition.attenuation.distance.GetMaxDistance() ) );
            ASSERT_TRUE( "BoomAtHand" == emitters[ 0 ].name && (Int32) hand == emitters[ 0 ].node && 0 == emitters[ 0 ].audioEffect );
            ASSERT_TRUE( Near( 0.25f, emitters[ 0 ].startTime ) && Near( 0.5f, emitters[ 0 ].volume ) && Near( 1.25f, emitters[ 0 ].pitch ) && !emitters[ 0 ].follow );
            ASSERT_TRUE( -1 == emitters[ 1 ].node && 1 == emitters[ 1 ].audioEffect );
            ASSERT_TRUE( SOUNDEMITTERTRIGGER_START == emitters[ 0 ].trigger && -1 == emitters[ 0 ].particleSystem && !emitters[ 0 ].overrideAttenuation );
            ASSERT_TRUE( SOUNDEMITTERTRIGGER_PERSISTENT == emitters[ 1 ].trigger && 0 == emitters[ 1 ].particleSystem );
            ASSERT_TRUE( Near( 0.5f, emitters[ 1 ].clipStart ) && 3 == emitters[ 1 ].maxPlaysPerUpdate && 2 == emitters[ 1 ].pitchOverAge.GetKeyCount() );
            ASSERT_TRUE( 3 == emitters[ 1 ].volumeOverTime.GetKeyCount() && 2 == emitters[ 1 ].pitchOverTime.GetKeyCount() && 2 == emitters[ 1 ].volumeAfterStop.GetKeyCount() );
            ASSERT_TRUE( Near( hum.volumeOverTime.Evaluate( 2.6f ), emitters[ 1 ].volumeOverTime.Evaluate( 2.6f ) ) && Near( hum.volumeAfterStop.Evaluate( 0.15f ), emitters[ 1 ].volumeAfterStop.Evaluate( 0.15f ) ) );
            ASSERT_TRUE( 0 == emitters[ 0 ].volumeOverTime.GetKeyCount() && 0 == emitters[ 0 ].volumeAfterStop.GetKeyCount() );
            ASSERT_TRUE( emitters[ 1 ].overrideAttenuation && Near( 77.0f, emitters[ 1 ].attenuation.distance.GetMaxDistance() ) );
            ASSERT_TRUE( emitters[ 1 ].overrideConcurrency && 2 == emitters[ 1 ].maxInstances && AUDIO::AUDIOFXRESOLUTION_STOP_QUIETEST == emitters[ 1 ].resolution );
            ASSERT_TRUE( effects[ 0 ].source.IsNULLOrEmpty() && "/Game/Fx/Hum.Hum" == effects[ 1 ].source );

            // an emitter with "perParticle" and no "trigger" plays per particle
            CORE::CDataNode legacy( "emitter" );
            legacy.SetAttribute( "name", "Old" );
            legacy.SetAttribute( "perParticle", true );
            CAssetSoundEmitter old;
            ASSERT_TRUE( old.Deserialize( legacy ) && SOUNDEMITTERTRIGGER_PER_PARTICLE == old.trigger );
        }

        // the clips are relative to the intermediate, so that the files of a conversion can be put in another place; a path that was recorded with the first place is found by its end
        const CORE::CString place = "work/audiosidecar/second";
        ASSERT_TRUE( WriteWorkFile( "audiosidecar/second/embedded/fx/boom.flac", "sound" ) );
        CORE::CDataNode moved;
        scene.m_audioEffects.resize( 1 );
        scene.m_soundEmitters.clear();
        scene.m_audioEffects[ 0 ].definition.variations[ 0 ].clip = "work/audiosidecar/first/embedded/fx/boom.flac";
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "work/audiosidecar/first", moved );
        ASSERT_TRUE( CConversionSidecar::ReadAudioEffects( moved, effects ) && 1 == effects.size() && "embedded/fx/boom.flac" == effects[ 0 ].definition.variations[ 0 ].clip );
        ASSERT_TRUE( CConversionSidecar::ReadAudioEffects( moved, effects, place ) && 1 == effects.size() && place + "/embedded/fx/boom.flac" == effects[ 0 ].definition.variations[ 0 ].clip );
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "elsewhere", moved );
        ASSERT_TRUE( CConversionSidecar::ReadAudioEffects( moved, effects, place ) && 1 == effects.size() && place + "/embedded/fx/boom.flac" == effects[ 0 ].definition.variations[ 0 ].clip );
        ASSERT_TRUE( place == CConversionSidecar::GetIntermediateDir( CConversionSidecar::GetPath( place, "fx/boom.uasset" ), "fx/boom.uasset" ) );
        ASSERT_TRUE( CConversionSidecar::GetIntermediateDir( place + "/other.conversion.json", "fx/boom.uasset" ).IsNULLOrEmpty() );

        // an asset without sounds has no lists
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "audioEffects" ) && GUCEF_NULL == plainSidecar.FindChild( "soundEmitters" ) );
        CAssetAudioEffect::TAudioEffectVector none;
        ASSERT_TRUE( CConversionSidecar::ReadAudioEffects( plainSidecar, none ) && none.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Removing nodes: the sound emitters of a removed node go, the others follow the node indices" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 gone = scene.AddNode( "Gone", (Int32) root );
        const UInt32 kept = scene.AddNode( "Kept", (Int32) root );
        scene.m_audioEffects.push_back( MakeEffect( "Boom", "boom.flac", 1.0f, 50.0f ) );
        scene.m_soundEmitters.push_back( MakeEmitter( "A", (Int32) gone, 0, 0.0f ) );
        scene.m_soundEmitters.push_back( MakeEmitter( "B", (Int32) kept, 0, 0.0f ) );
        scene.m_soundEmitters.push_back( MakeEmitter( "C", -1, 0, 0.0f ) );

        CAssetScene::TUInt32Set removal;
        removal.insert( gone );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removal ) );
        ASSERT_TRUE( 2 == scene.m_soundEmitters.size() );
        if ( 2 == scene.m_soundEmitters.size() )
        {
            ASSERT_TRUE( "B" == scene.m_soundEmitters[ 0 ].name && 1 == scene.m_soundEmitters[ 0 ].node );
            ASSERT_TRUE( "C" == scene.m_soundEmitters[ 1 ].name && -1 == scene.m_soundEmitters[ 1 ].node );
        }
        ASSERT_TRUE( 1 == scene.m_audioEffects.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Normalisation from centimetres scales the attenuation distances of the audio effects that play in the world, the distances of their graph and the attenuation overrides of the sound emitters by 0.01; a 2D effect keeps the default attenuation" )
    try
    {
        CAssetScene centimetres;
        const MATH::CCoordinateSystem metric = MATH::CCoordinateSystem::GucefDefault();
        centimetres.m_coordinateSystem = MATH::CCoordinateSystem( metric.GetRightAxis(), metric.GetUpAxis(), metric.GetForwardAxis(), 100.0 );
        centimetres.AddNode( "Root" );
        centimetres.m_audioEffects.push_back( MakeEffect( "Boom", "boom.flac", 100.0f, 5000.0f ) );
        centimetres.m_audioEffects.back().definition.spatial = true;
        centimetres.m_audioEffects.push_back( MakeEffect( "Click", "click.flac", 1.0f, 100.0f ) );
        const AUDIO::SAudioFxAttenuation flat = centimetres.m_audioEffects.back().definition.attenuation;
        // a 2D effect with a graph: its distance crossfade is in centimetres all the same
        AUDIO::SAudioFxNode fade;
        fade.kind = AUDIO::AUDIOFXNODE_DISTANCE_CROSSFADE;
        AUDIO::SAudioFxCrossFade range;
        range.fadeOutEnd = 2000.0f;
        fade.crossFades.push_back( range );
        centimetres.m_audioEffects.back().definition.nodes.push_back( fade );
        CAssetSoundEmitter emitter;
        emitter.overrideAttenuation = true;
        emitter.attenuation.distance.SetMaxDistance( 300.0f );
        centimetres.m_soundEmitters.push_back( emitter );
        CConversionReport report;
        report.SelectAsset( "audio.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( centimetres, report ) );
        ASSERT_TRUE( 2 == centimetres.m_audioEffects.size() );
        if ( 2 == centimetres.m_audioEffects.size() )
        {
            ASSERT_TRUE( Near( 1.0f, centimetres.m_audioEffects[ 0 ].definition.attenuation.distance.GetMinDistance(), 1e-3f ) );
            ASSERT_TRUE( Near( 50.0f, centimetres.m_audioEffects[ 0 ].definition.attenuation.distance.GetMaxDistance(), 1e-3f ) );
            ASSERT_TRUE( flat == centimetres.m_audioEffects[ 1 ].definition.attenuation );
            ASSERT_TRUE( Near( 20.0f, centimetres.m_audioEffects[ 1 ].definition.nodes[ 0 ].crossFades[ 0 ].fadeOutEnd, 1e-3f ) );
            ASSERT_TRUE( Near( 3.0f, centimetres.m_soundEmitters[ 0 ].attenuation.distance.GetMaxDistance(), 1e-3f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Asset kinds: .gupafx is an audio effect and .gupsfx a special effect, with the pack groups of audio and of visual effects" )
    try
    {
        CAssetKindRegistry kinds;
        ASSERT_TRUE( ASSETKIND_AUDIO_EFFECT == kinds.GetKindOfPath( "fx/boom.gupafx" ) );
        ASSERT_TRUE( ASSETKIND_SPECIAL_EFFECT == kinds.GetKindOfPath( "fx/Spell.GUPSFX" ) );
        ASSERT_TRUE( ASSETKIND_EFFECT == kinds.GetKindOfPath( "fx/spell.gupvfx" ) );
        ASSERT_TRUE( ASSETKIND_AUDIO == kinds.GetKindOfPath( "fx/boom.flac" ) );
        ASSERT_TRUE( CAssetKindRegistry::GetKindId( ASSETKIND_AUDIO_EFFECT ) != CAssetKindRegistry::GetKindId( ASSETKIND_SPECIAL_EFFECT ) );
        ASSERT_TRUE( CPackGroupVocabulary::GetGroupOfKind( ASSETKIND_SPECIAL_EFFECT ) == CPackGroupVocabulary::GetGroupOfKind( ASSETKIND_EFFECT ) );
        ASSERT_TRUE( CPackGroupVocabulary::GetGroupOfKind( ASSETKIND_AUDIO_EFFECT ) == CPackGroupVocabulary::GetGroupOfKind( ASSETKIND_AUDIO ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

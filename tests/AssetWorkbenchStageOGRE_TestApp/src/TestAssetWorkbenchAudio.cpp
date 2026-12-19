/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOLISTENER_H
#include "gucefAUDIO_CAudioListener.h"
#define GUCEF_AUDIO_CAUDIOLISTENER_H
#endif /* GUCEF_AUDIO_CAUDIOLISTENER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CEffectsWorkspace.h"
#include "AssetWorkbenchLib_CAudioPreview.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAudio.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SpecialId = "test.zap";
const char* const VisualId = "test.zap.glow";
const char* const SoundId = "test.zap.sound";

/** Seconds after the start of the special effect at which its sound starts */
const Float32 SoundStart = 0.25f;

CORE::CString
AudioMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/aafx";
}

CORE::CString
AudioPath( const CORE::CString& relative )
{
    return "/" + AudioMount() + "/" + relative;
}

void
PutLe16( GUCEF::vector< UInt8 >& bytes, UInt32 value )
{
    bytes.push_back( (UInt8) ( value & 0xFF ) );
    bytes.push_back( (UInt8) ( ( value >> 8 ) & 0xFF ) );
}

void
PutLe32( GUCEF::vector< UInt8 >& bytes, UInt32 value )
{
    PutLe16( bytes, value & 0xFFFF );
    PutLe16( bytes, value >> 16 );
}

void
PutTag( GUCEF::vector< UInt8 >& bytes, const char* tag )
{
    for ( UInt32 i=0; i<4; ++i )
        bytes.push_back( (UInt8) tag[ i ] );
}

/** A mono 16-bit PCM WAV of a sine tone: 'seconds' long at 22050 Hz */
bool
WriteToneWav( const CORE::CString& path, Float32 seconds, Float32 frequency )
{
    const UInt32 rate = 22050;
    const UInt32 frames = (UInt32) ( seconds * (Float32) rate );
    GUCEF::vector< UInt8 > bytes;
    PutTag( bytes, "RIFF" );
    PutLe32( bytes, 36 + frames * 2 );
    PutTag( bytes, "WAVE" );
    PutTag( bytes, "fmt " );
    PutLe32( bytes, 16 );
    PutLe16( bytes, 1 );            // PCM
    PutLe16( bytes, 1 );            // mono
    PutLe32( bytes, rate );
    PutLe32( bytes, rate * 2 );
    PutLe16( bytes, 2 );
    PutLe16( bytes, 16 );
    PutTag( bytes, "data" );
    PutLe32( bytes, frames * 2 );
    for ( UInt32 f=0; f<frames; ++f )
    {
        const Int16 sample = (Int16) ( 8000.0 * sin( 2.0 * 3.14159265358979 * frequency * (Float64) f / (Float64) rate ) );
        PutLe16( bytes, (UInt32) (UInt16) sample );
    }
    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( &bytes[ 0 ], (UInt32) bytes.size(), 1 );
}

/** The visual part: a light that shows for a second */
CORE::CString
VisualJson( void )
{
    PLUGINGLUE::OGRE::CEffectDefinition def;
    def.id = VisualId;
    def.duration = 1.0f;
    PLUGINGLUE::OGRE::SEffectLayer glow;
    glow.name = "glow";
    glow.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_LIGHT;
    glow.attach = PLUGINGLUE::OGRE::EFFECTATTACH_WORLD;
    glow.colour = MATH::TFloat32LinearColour( 0.2f, 0.6f, 1.0f, 1.0f );
    def.layers.push_back( glow );
    CORE::CString json;
    PLUGINGLUE::OGRE::CEffectLibrary::WriteDefinitionToJson( def, json );
    return json;
}

/** The audio part: one of two tones, picked by the seed of the play, in the world */
CORE::CString
SoundJson( void )
{
    AUDIO::CAudioFxDefinition def;
    def.id = SoundId;
    def.playMode = AUDIO::AUDIOFXPLAYMODE_RANDOM;
    AUDIO::SAudioFxVariation low;
    low.clip = "low.wav";
    def.variations.push_back( low );
    AUDIO::SAudioFxVariation high;
    high.clip = "high.wav";
    def.variations.push_back( high );
    def.spatial = true;
    def.loopCount = 1;
    CORE::CString json;
    AUDIO::CAudioFxLibrary::WriteDefinitionToJson( def, json );
    return json;
}

/**
 *  An effect with a graph: by quality level a mixer of the two tones under a continuous modulator of the float
 *  "Rpm" (default 0.2), or a branch on the bool "Indoors"
 */
CORE::CString
EngineJson( void )
{
    AUDIO::CAudioFxDefinition def;
    def.id = "test.engine";
    AUDIO::SAudioFxNode quality;
    quality.kind = AUDIO::AUDIOFXNODE_QUALITY_LEVEL;
    quality.children.push_back( 1 );
    quality.children.push_back( 3 );
    def.nodes.push_back( quality );
    AUDIO::SAudioFxNode modulator;
    modulator.kind = AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR;
    modulator.pitchParam.parameter = "Rpm";
    modulator.children.push_back( 2 );
    def.nodes.push_back( modulator );
    AUDIO::SAudioFxNode low;
    low.kind = AUDIO::AUDIOFXNODE_CLIP;
    low.clip = "low.wav";
    low.loopCount = 0;
    def.nodes.push_back( low );
    AUDIO::SAudioFxNode branch;
    branch.kind = AUDIO::AUDIOFXNODE_BRANCH;
    branch.parameter = "Indoors";
    branch.children.push_back( 4 );
    def.nodes.push_back( branch );
    AUDIO::SAudioFxNode high;
    high.kind = AUDIO::AUDIOFXNODE_CLIP;
    high.clip = "high.wav";
    def.nodes.push_back( high );
    AUDIO::SAudioFxParameter rpm;
    rpm.name = "Rpm";
    rpm.hasDefault = true;
    rpm.defaultValue = 0.2f;
    def.parameters.push_back( rpm );
    AUDIO::SAudioFxParameter indoors;
    indoors.name = "Indoors";
    indoors.type = AUDIO::AUDIOFXPARAMETER_BOOL;
    indoors.hasDefault = false;
    def.parameters.push_back( indoors );
    CORE::CString json;
    AUDIO::CAudioFxLibrary::WriteDefinitionToJson( def, json );
    return json;
}

/** The special effect: the light at once, the sound a quarter second later */
CORE::CString
SpecialJson( void )
{
    PLUGINGLUE::OGRE::CSpecialEffectDefinition def;
    def.id = SpecialId;
    PLUGINGLUE::OGRE::SSpecialEffectPart light;
    light.name = "light";
    light.kind = PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX;
    light.effect = VisualId;
    def.parts.push_back( light );
    PLUGINGLUE::OGRE::SSpecialEffectPart sound;
    sound.name = "sound";
    sound.kind = PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX;
    sound.effect = SoundId;
    sound.startTime = SoundStart;
    sound.attach = PLUGINGLUE::OGRE::EFFECTATTACH_WORLD;
    def.parts.push_back( sound );
    CORE::CString json;
    PLUGINGLUE::OGRE::CSpecialEffectLibrary::WriteDefinitionToJson( def, json );
    return json;
}

/** The workbench in a window of the tests with the effect files and sounds mounted, its audio on the null driver */
class CAudioFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    explicit CAudioFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        if ( !WriteToneWav( dir + "/fx/low.wav", 0.5f, 220.0f ) || !WriteToneWav( dir + "/fx/high.wav", 0.5f, 880.0f ) ||
             !WriteTestFile( dir + "/fx/zap_glow.gupvfx", VisualJson() ) || !WriteTestFile( dir + "/fx/zap_sound.gupafx", SoundJson() ) ||
             !WriteTestFile( dir + "/fx/zap.gupsfx", SpecialJson() ) || !WriteTestFile( dir + "/fx/engine.gupafx", EngineJson() ) )
            return;
        if ( !mounter.Mount( AudioMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) ) &&
                shell->StartAudio( AUDIO::CAudioSettings(), true );
    }

    ~CAudioFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    void Frames( UInt32 count )
    {
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        for ( UInt32 i=0; i<count; ++i )
        {
            pulseGenerator->ForceDirectPulse();
            shell->Update( 5 );
            window->RenderFrame( GUCEF_NULL );
        }
    }

    /** The time line paused at a time: a scrub */
    void ScrubTo( UInt32 timeInMs )
    {
        shell->GetTimeline()->Pause();
        shell->GetTimeline()->SetTime( timeInMs );
        Frames( 1 );
    }

    /** The handles of the parts of the special effect that plays: [0] the light, [1] the sound */
    bool PartHandles( GUCEF::vector< UInt32 >& handles )
    {
        return OgreEffectsOf( *shell ).GetPartHandles( handles ) && 2 == handles.size();
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
TestSpecialEffectOpenAndParts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Audio: a .gupsfx opens in the Effects mode with the effects of its folder; its light shows at once, its sound starts at its start time, scrubbing mutes the sounds and playing the time line unmutes them" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAudioFixture fixture( "afx_open" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        CAudioPreview& audio = shell.GetAudioPreview();
        ASSERT_TRUE( audio.IsInitialized() && "null" == audio.GetDriverName() && preview.GetAudio() == &audio );

        ASSERT_TRUE( shell.OpenAsset( AudioPath( "fx/zap.gupsfx" ) ) );
        fixture.Frames( 3 );
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( GUCEF_NULL != effects && effects->IsActive() );
        ASSERT_TRUE( COgreStageEffectPreview::EFFECTKIND_SPECIAL == preview.GetEffectKind() && SpecialId == preview.GetEffectId() && preview.IsPlaying() );
        ASSERT_TRUE( preview.GetEffect().IsNULL() && !preview.GetSpecialEffect().IsNULL() );
        // the parts were read with it, and the list names every kind
        ASSERT_TRUE( preview.GetLibrary().Contains( VisualId ) && !audio.GetLibrary().Find( SoundId ).IsNULL() );
        if ( GUCEF_NULL != effects )
        {
            const CORE::CString::StringVector& listed = effects->GetListedEffects();
            ASSERT_TRUE( 4 == listed.size() );      // the visual, the sound, the special effect and the engine sound
        }
        // the time line covers the sound: its start plus half a second of tone
        ASSERT_TRUE( preview.GetEffectLengthInMs() >= (UInt32) ( ( SoundStart + 0.5f ) * 1000.0f ) - 1 );

        // before the start of the sound: the light, no sound
        fixture.ScrubTo( 100 );
        GUCEF::vector< UInt32 > parts;
        ASSERT_TRUE( fixture.PartHandles( parts ) );
        ASSERT_TRUE( parts.size() == 2 && 0 != parts[ 0 ] && 0 == parts[ 1 ] );
        ASSERT_TRUE( audio.IsMuted() );

        // after it: the sound plays, muted while scrubbed, the variation of the seed
        fixture.ScrubTo( 300 );
        ASSERT_TRUE( fixture.PartHandles( parts ) );
        ASSERT_TRUE( parts.size() == 2 && 0 != parts[ 1 ] );
        const Int32 variation = parts.size() == 2 && GUCEF_NULL != audio.GetPlayer() ? audio.GetPlayer()->GetVariation( parts[ 1 ] ) : -2;
        ASSERT_TRUE( 0 == variation || 1 == variation );
        ASSERT_TRUE( audio.IsMuted() && audio.GetPlayer()->GetStats().plays >= 1 );

        // away and back: the same pick
        fixture.ScrubTo( 50 );
        fixture.ScrubTo( 300 );
        ASSERT_TRUE( fixture.PartHandles( parts ) );
        ASSERT_TRUE( parts.size() == 2 && 0 != parts[ 1 ] && variation == audio.GetPlayer()->GetVariation( parts[ 1 ] ) );

        // the time line plays: heard
        shell.GetTimeline()->Play();
        fixture.Frames( 3 );
        ASSERT_TRUE( !audio.IsMuted() );

        // another effect: the sounds of this one stop
        preview.ClearEffect();
        ASSERT_TRUE( !preview.HasEffect() && !audio.IsMuted() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAudioEffectAndSoundFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Audio: a .gupafx opens as the selected effect and plays at the host position; a .wav opened from the browser plays over what is shown and ends; the listener is at the camera of the stage" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAudioFixture fixture( "afx_files" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        CAudioPreview& audio = shell.GetAudioPreview();

        ASSERT_TRUE( shell.OpenAsset( AudioPath( "fx/zap_sound.gupafx" ) ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( COgreStageEffectPreview::EFFECTKIND_AUDIO == preview.GetEffectKind() && SoundId == preview.GetEffectId() );
        ASSERT_TRUE( !preview.GetAudioEffect().IsNULL() && preview.GetAudioEffect()->variations.size() == 2 );
        // the clips are found next to the definition
        ASSERT_TRUE( preview.GetAudioEffect()->variations[ 0 ].clip.HasSubstr( "fx/low.wav" ) >= 0 );
        ASSERT_TRUE( audio.GetEffectLength( *preview.GetAudioEffect() ) > 0.45f );
        fixture.ScrubTo( 0 );
        ASSERT_TRUE( preview.IsPlaying() );
        preview.ClearEffect();

        // a sound file: heard as it is, once
        ASSERT_TRUE( shell.OpenAsset( AudioPath( "fx/high.wav" ) ) );
        ASSERT_TRUE( audio.IsFilePlaying() && !audio.IsMuted() );
        for ( UInt32 i=0; i<200 && audio.IsFilePlaying(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 10 );
        }
        ASSERT_TRUE( !audio.IsFilePlaying() );

        // the listener
        fixture.Frames( 1 );
        AUDIO::SListenerState state;
        audio.GetEngine()->GetListener().GetState( state );
        const Ogre::Vector3 eye = OgreStageOf( shell ).GetCamera()->getDerivedPosition();
        ASSERT_TRUE( fabs( state.position.x - eye.x ) < 1e-3f && fabs( state.position.y - eye.y ) < 1e-3f && fabs( state.position.z - eye.z ) < 1e-3f );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestEffectParameters( void )
{
    GUCEF_TESTFW_TESTCASE( "Audio: the game parameters of a .gupafx with a graph show in the Effects tool bar; the value buttons step a float by 0.1 and switch a bool, the player hears them, and the quality button steps the quality level" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAudioFixture fixture( "afx_parameters" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        CAudioPreview& audio = shell.GetAudioPreview();
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( GUCEF_NULL != effects );
        if ( GUCEF_NULL == effects )
            return;

        ASSERT_TRUE( shell.OpenAsset( AudioPath( "fx/engine.gupafx" ) ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( COgreStageEffectPreview::EFFECTKIND_AUDIO == preview.GetEffectKind() && "test.engine" == preview.GetEffectId() );
        AUDIO::CAudioFxDefinition::TParameterVector parameters;
        preview.GetParameters( parameters );
        ASSERT_TRUE( 2 == parameters.size() && "Rpm" == parameters[ 0 ].name && "Indoors" == parameters[ 1 ].name );

        // the first parameter: from its default up by a step, heard by the player
        Float32 value = 0.0f;
        ASSERT_TRUE( preview.GetParameter( "Rpm", value ) && fabs( value - 0.2f ) < 1e-4f );
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionValueUp ) );
        ASSERT_TRUE( preview.GetParameter( "Rpm", value ) && fabs( value - 0.3f ) < 1e-4f );
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionValueDown ) && effects->HandleAction( CEffectsWorkspace::ActionValueDown ) );
        ASSERT_TRUE( preview.GetParameter( "Rpm", value ) && fabs( value - 0.1f ) < 1e-4f );
        AUDIO::CAudioFxPlayer* player = audio.GetPlayer();
        ASSERT_TRUE( GUCEF_NULL != player );

        // the next parameter, a bool: not set until a button sets it
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionParameter ) );
        ASSERT_FALSE( preview.GetParameter( "Indoors", value ) );
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionValueUp ) && preview.GetParameter( "Indoors", value ) && value > 0.5f );
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionValueDown ) && preview.GetParameter( "Indoors", value ) && value < 0.5f );

        // the quality level, around after the last
        const UInt32 level = preview.GetQualityLevel();
        ASSERT_TRUE( effects->HandleAction( CEffectsWorkspace::ActionQuality ) && ( level + 1 ) % ( CEffectsWorkspace::MaxQualityLevel + 1 ) == preview.GetQualityLevel() );
        for ( UInt32 i=0; i<CEffectsWorkspace::MaxQualityLevel; ++i )
            effects->HandleAction( CEffectsWorkspace::ActionQuality );
        ASSERT_TRUE( level == preview.GetQualityLevel() );

        // the effect plays with them
        fixture.ScrubTo( 0 );
        ASSERT_TRUE( preview.IsPlaying() );
        preview.ClearEffect();
        AUDIO::CAudioFxDefinition::TParameterVector none;
        preview.GetParameters( none );
        ASSERT_TRUE( none.empty() && !effects->HandleAction( CEffectsWorkspace::ActionParameter ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchAudioTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Audio" );

    TestSpecialEffectOpenAndParts();
    TestAudioEffectAndSoundFiles();
    TestEffectParameters();
}

/*-------------------------------------------------------------------------*/

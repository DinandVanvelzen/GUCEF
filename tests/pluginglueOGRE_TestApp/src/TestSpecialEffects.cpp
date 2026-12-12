/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#include <stdlib.h>
#include <math.h>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreException.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleSystem.h"
#include "OgreParticleEmitter.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOBUFFER_H
#include "gucefAUDIO_CAudioBuffer.h"
#define GUCEF_AUDIO_CAUDIOBUFFER_H
#endif /* GUCEF_AUDIO_CAUDIOBUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H
#include "pluginglueOGRE_CIEffectSocketSource.h"
#define GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#include "pluginglueOGRE_CSpecialEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H ? */

#include "TestSupport.h"
#include "TestSpecialEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

typedef PLUGINGLUE::OGRE::CSpecialEffectDefinition      TDefinition;
typedef PLUGINGLUE::OGRE::SSpecialEffectPart            TPart;
typedef PLUGINGLUE::OGRE::CSpecialEffectLibrary         TLibrary;
typedef PLUGINGLUE::OGRE::CSpecialEffectPlayer          TPlayer;
typedef PLUGINGLUE::OGRE::CEffectDefinition             TVisualDefinition;
typedef PLUGINGLUE::OGRE::CEffectLibrary                TVisualLibrary;
typedef PLUGINGLUE::OGRE::CEffectPlayer                 TVisualPlayer;
typedef PLUGINGLUE::OGRE::CEffectTarget                 TTarget;

const char* const OgrePluginGroup = "ogrespecialeffecttests";
const Float32 Step = 1.0f / 60.0f;

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the special effect player tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests run without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", "OgreRenderSystem_GL3Plus" );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", "OgreRenderSystem_GL3Plus" );
    entry->SetAttribute( "AltFilename", "OgreRenderSystem_GL3Plus_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
    entry = group->AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", "OgrePlugin_ParticleFX" );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", "OgrePlugin_ParticleFX" );
    entry->SetAttribute( "AltFilename", "OgrePlugin_ParticleFX_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    return GUCEF_NULL != setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_SpecialEffects", 64, 64, false, &params );
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Loads the JSON data store codec plugin when no codec for "json" is registered yet; true when there is one */
bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
Near( const Ogre::Vector3& a, const Ogre::Vector3& b )
{GUCEF_TRACE;

    return a.distance( b ) < 1.0e-3f;
}

/*-------------------------------------------------------------------------*/

bool
NearFloat( Float32 a, Float32 b )
{GUCEF_TRACE;

    return fabsf( a - b ) < 1.0e-3f;
}

/*-------------------------------------------------------------------------*/

TPart
MakePart( const char* name, PLUGINGLUE::OGRE::TSpecialEffectPartKind kind, const char* effect, Float32 startTime )
{GUCEF_TRACE;

    TPart part;
    part.name = name;
    part.kind = kind;
    part.effect = effect;
    part.startTime = startTime;
    return part;
}

/*-------------------------------------------------------------------------*/

/** A flash of light on the target, 3 seconds */
TVisualDefinition
MakeFlash( const char* id )
{GUCEF_TRACE;

    TVisualDefinition def;
    def.id = id;
    def.duration = 3.0f;
    def.fadeOutTime = 0.0f;
    PLUGINGLUE::OGRE::SEffectLayer layer;
    layer.name = "light";
    layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_LIGHT;
    layer.attach = PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET;
    def.layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** A spatial audio effect of one clip */
AUDIO::CAudioFxDefinition
MakeHum( const char* id, const char* clip )
{GUCEF_TRACE;

    AUDIO::CAudioFxDefinition def;
    def.id = id;
    def.spatial = true;
    AUDIO::SAudioFxVariation variation;
    variation.clip = clip;
    def.variations.push_back( variation );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The same sine for every path */
class CSineClipLoader : public AUDIO::CIAudioFxClipLoader
{
    public:

    virtual bool LoadClip( const CORE::CString& /*path*/, AUDIO::TAudioClipPtr& clip ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 frames = 4 * 48000;
        AUDIO::CAudioBuffer audio( AUDIO::CAudioFormat( 48000, 1, AUDIO::SAMPLETYPE_FLOAT32 ), frames );
        for ( UInt32 f=0; f<frames; ++f )
            audio.SetSampleFromFloat( f, 0, 0.5f * (Float32) sin( 2.0 * 3.14159265358979323846 * 440.0 * (Float64) f / 48000.0 ) );
        clip = AUDIO::TAudioClipPtr( GUCEF_NEW AUDIO::CAudioClip( audio ) );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** One socket, "hand", with a fixed world transform */
class CFixedSocket : public PLUGINGLUE::OGRE::CIEffectSocketSource
{
    public:

    Ogre::Vector3 position;
    Ogre::Quaternion orientation;

    CFixedSocket( const Ogre::Vector3& p, const Ogre::Quaternion& q ) : position( p ), orientation( q ) {}

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE { return "hand" == name ? 0 : (UInt32) InvalidSocket; }
    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, Ogre::Vector3& p, Ogre::Quaternion& q ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 != socketIndex )
            return false;
        p = position;
        q = orientation;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** A scene, the visual effect player, an audio engine on the null driver with its player, and the special effect player */
struct SRig
{
    AUDIO::CAudioEngine engine;
    CSineClipLoader loader;
    AUDIO::CAudioFxLibrary audioLibrary;
    AUDIO::CAudioFxPlayer audioPlayer;
    Ogre::SceneManager* sm;
    TVisualLibrary visualLibrary;
    TVisualPlayer visualPlayer;
    TLibrary library;
    TPlayer player;
    bool ok;

    explicit SRig( bool withAudio = true )
        : sm( Ogre::Root::getSingleton().createSceneManager() ), ok( false )
    {
        AUDIO::CAudioGlobal::Instance();
        AUDIO::CAudioEngineParams params;
        params.SetDriverName( "null" );
        params.SetThreadingMode( AUDIO::AUDIOTHREADING_COOPERATIVE );
        params.GetDeviceParams().SetBufferSizeInFrames( 256 );

        TVisualDefinition flash = MakeFlash( "fx/flash" );
        audioLibrary.Add( MakeHum( "sfx/hum", "hum.wav" ) );
        audioLibrary.Add( MakeHum( "sfx/bang", "bang.wav" ) );
        ok = visualLibrary.Add( flash ) &&
             visualPlayer.Initialize( sm, &visualLibrary ) &&
             ( !withAudio || ( engine.Initialize( params ) && audioPlayer.Initialize( &engine, &loader ) ) );
    }

    ~SRig()
    {
        player.Shutdown();
        audioPlayer.Shutdown();
        visualPlayer.Shutdown();
        Ogre::Root::getSingleton().destroySceneManager( sm );
    }

    bool Start( bool withAudio = true )
    {
        return ok && player.Initialize( &library, &visualPlayer, &audioLibrary, withAudio ? &audioPlayer : GUCEF_NULL );
    }

    void Update( Float32 delta )
    {
        player.Update( delta );
        visualPlayer.Update( delta );
        audioPlayer.Update( delta );
    }

    /** The position of the first voice of an audio play */
    bool VoicePosition( AUDIO::CAudioFxPlayer::THandle handle, Ogre::Vector3& position )
    {
        GUCEF::vector< AUDIO::TAudioVoicePtr > voices;
        if ( 1 != audioPlayer.GetVoices( handle, voices ) || voices[ 0 ].IsNULL() || voices[ 0 ]->GetEmitter().IsNULL() )
            return false;
        AUDIO::SEmitterState state;
        voices[ 0 ]->GetEmitter()->GetState( state );
        position = Ogre::Vector3( state.position.x, state.position.y, state.position.z );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** vfx "flash" at 0 and afx "hum" at 0.5 on the socket (the base) of the target, 2 above it */
TDefinition
MakeSpell( const char* id )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    TPart flash = MakePart( "flash", PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX, "fx/flash", 0.0f );
    TPart hum = MakePart( "hum", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/hum", 0.5f );
    hum.attach = PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET;
    hum.offset = MATH::TFloat32Vector3D( 0.0f, 2.0f, 0.0f );
    def.parts.push_back( flash );
    def.parts.push_back( hum );
    return def;
}

/*-------------------------------------------------------------------------*/

void
TestDefinition( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect definition: Validate, copy, kinds and the DataNode and JSON forms" )
        try
        {
            TDefinition def = MakeSpell( "spell/cast" );
            def.duration = 4.0f;
            def.looping = true;
            def.parts[ 1 ].volume = 0.5f;
            def.parts[ 1 ].pitch = 1.25f;
            def.parts[ 1 ].follow = false;
            def.parts[ 1 ].socket = "hand";
            def.parts[ 1 ].offset = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
            def.parts[ 0 ].attach = PLUGINGLUE::OGRE::EFFECTATTACH_GROUND;

            CORE::CString problem;
            ASSERT_TRUE( def.Validate( problem ) );
            ASSERT_TRUE( GUCEF_NULL != def.FindPart( "hum" ) && GUCEF_NULL == def.FindPart( "nothing" ) );

            // the invalid ones
            TDefinition bad = def;
            bad.id = "";
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts.clear();
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].name = bad.parts[ 0 ].name;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].startTime = -0.5f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.looping = true;
            bad.duration = 0.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 0 ].effect = "";
            ASSERT_FALSE( bad.Validate( problem ) );

            // the kinds
            PLUGINGLUE::OGRE::TSpecialEffectPartKind kind = PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX;
            ASSERT_TRUE( TDefinition::StringToPartKind( "AFX", kind ) && PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX == kind );
            ASSERT_FALSE( TDefinition::StringToPartKind( "sfx", kind ) );
            ASSERT_TRUE( CORE::CString( "vfx" ) == TDefinition::PartKindToString( PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX ) );

            // the DataNode form
            CORE::CDataNode node( "specialeffect", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( def.Serialize( node, settings ) );
            ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) == "gupsfx" );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, settings ) );
            ASSERT_TRUE( back.id == def.id && 4.0f == back.duration && back.looping && 2 == back.parts.size() );
            ASSERT_TRUE( back.parts[ 0 ].attach == PLUGINGLUE::OGRE::EFFECTATTACH_GROUND && PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX == back.parts[ 0 ].kind );
            ASSERT_TRUE( PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX == back.parts[ 1 ].kind && 0.5f == back.parts[ 1 ].startTime );
            ASSERT_TRUE( 0.5f == back.parts[ 1 ].volume && 1.25f == back.parts[ 1 ].pitch && !back.parts[ 1 ].follow && back.parts[ 1 ].socket == "hand" );
            ASSERT_TRUE( 1.0f == back.parts[ 1 ].offset.x && 2.0f == back.parts[ 1 ].offset.y && 3.0f == back.parts[ 1 ].offset.z );
            ASSERT_TRUE( back.parts[ 0 ].follow && 1.0f == back.parts[ 0 ].volume );

            // a clone is a copy, an invalid one is not written, a document of another format is not read
            CORE::CICloneable* clone = def.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone && static_cast< TDefinition* >( clone )->parts.size() == 2 );
            GUCEF_DELETE clone;
            CORE::CDataNode refused( "specialeffect", GUCEF_DATATYPE_OBJECT );
            ASSERT_FALSE( bad.Serialize( refused, settings ) );
            CORE::CDataNode other( "effect", GUCEF_DATATYPE_OBJECT );
            other.SetAttribute( "format", CORE::CString( "gupvfx" ) );
            other.SetAttribute( "version", (UInt32) 1 );
            ASSERT_FALSE( back.Deserialize( other, settings ) );

            // JSON
            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( def, json ) );
            ASSERT_TRUE( json.HasSubstr( "\"parts\"" ) > -1 && json.HasSubstr( "\"hum\"" ) > -1 );
            TDefinition fromJson;
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( json, fromJson ) );
            ASSERT_TRUE( fromJson.id == def.id && 2 == fromJson.parts.size() && 3.0f == fromJson.parts[ 1 ].offset.z );
            ASSERT_FALSE( TLibrary::ReadDefinitionFromJson( "{\"format\":\"gupsfx\",\"version\":1,\"id\":\"x\",\"parts\":[]}", fromJson ) );
            ASSERT_FALSE( TLibrary::ReadDefinitionFromJson( "not json", fromJson ) );

            // the library holds copies by id
            TLibrary library;
            bool replaced = true;
            ASSERT_TRUE( library.Add( def, &replaced ) && !replaced );
            ASSERT_TRUE( library.Add( def, &replaced ) && replaced );
            ASSERT_FALSE( library.Add( bad ) );
            ASSERT_TRUE( library.Contains( "spell/cast" ) && 2 == library.Find( "spell/cast" )->parts.size() );
            TLibrary::TStringVector ids;
            library.GetIds( ids );
            ASSERT_TRUE( 1 == ids.size() );
            ASSERT_TRUE( library.Remove( "spell/cast" ) && !library.Remove( "spell/cast" ) && library.Find( "spell/cast" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLibraryFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect library: LoadDirectory reads the .gupsfx, .gupvfx and .gupafx of a VFS folder" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "specialeffects_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_specialeffects", true, false, "/sfx" ) );

            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( MakeSpell( "spell/file" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/spell.gupsfx", json ) );
            ASSERT_TRUE( TVisualLibrary::WriteDefinitionToJson( MakeFlash( "fx/file" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/sub/flash.gupvfx", json ) );
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( MakeHum( "sfx/file", "hum.wav" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/sub/hum.gupafx", json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupsfx", "this is not json" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/other.txt", "{}" ) );

            // one file
            TLibrary single;
            bool replaced = true;
            ASSERT_TRUE( single.LoadFile( "/sfx/spell.gupsfx", &replaced ) && !replaced );
            ASSERT_TRUE( single.LoadFile( "/sfx/spell.gupsfx", &replaced ) && replaced );
            ASSERT_FALSE( single.LoadFile( "/sfx/broken.gupsfx" ) );
            ASSERT_FALSE( single.LoadFile( "/sfx/missing.gupsfx" ) );
            AUDIO::CAudioFxLibrary singleAudio;
            ASSERT_TRUE( TLibrary::LoadAudioFile( "/sfx/sub/hum.gupafx", singleAudio ) );
            ASSERT_FALSE( TLibrary::LoadAudioFile( "/sfx/sub/missing.gupafx", singleAudio ) );

            // the folder, not recursive: only the special effect, the broken one failed
            TLibrary library;
            TVisualLibrary visual;
            AUDIO::CAudioFxLibrary audio;
            TLibrary::TStringVector failed;
            ASSERT_TRUE( 1 == library.LoadDirectory( "/sfx", false, &visual, &audio, &failed ) );
            ASSERT_TRUE( 1 == failed.size() && library.Contains( "spell/file" ) && 0 == visual.GetCount() && !audio.Contains( "sfx/file" ) );

            // recursive: all three kinds, the clips of the audio effect resolved next to its file
            library.Clear();
            failed.clear();
            ASSERT_TRUE( 3 == library.LoadDirectory( "/sfx", true, &visual, &audio, &failed ) );
            ASSERT_TRUE( 1 == failed.size() );
            ASSERT_TRUE( library.Contains( "spell/file" ) && visual.Contains( "fx/file" ) && audio.Contains( "sfx/file" ) );
            const AUDIO::TAudioFxDefinitionPtr hum = audio.Find( "sfx/file" );
            ASSERT_TRUE( !hum.IsNULL() && 1 == hum->variations.size() && hum->variations[ 0 ].clip.HasSubstr( "sfx/sub" ) > -1 && hum->variations[ 0 ].clip.HasSubstr( "hum.wav" ) > -1 );

            // a kind can be skipped
            library.Clear();
            ASSERT_TRUE( 1 == library.LoadDirectory( "/sfx", true, GUCEF_NULL, GUCEF_NULL ) );

            // a clip the VFS does not have does not load
            PLUGINGLUE::OGRE::CVfsAudioFxClipLoader clipLoader;
            AUDIO::TAudioClipPtr clip;
            ASSERT_FALSE( clipLoader.LoadClip( "/sfx/missing.wav", clip ) );
            ASSERT_FALSE( clipLoader.LoadClip( "/sfx/noextension", clip ) );

            vfs.UnmountArchiveByName( "ogre_test_specialeffects" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAttachPoint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: GetAttachPoint gives the socket, the base without the socket, the ground point, and nothing for an unknown target" )
        try
        {
            SRig rig( false );
            ASSERT_TRUE( rig.ok );
            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 5, 0, 0 ), Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Y ) );
            CFixedSocket hand( Ogre::Vector3( 5, 1, 0 ), Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Z ) );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base, 1.0f, &hand ) );
            const PLUGINGLUE::OGRE::TEffectTargetId bare = rig.visualPlayer.RegisterTarget( TTarget( base ) );
            ASSERT_TRUE( 0 != target && 0 != bare );

            Ogre::Vector3 p;
            // the socket; its own frame turns the offset
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "hand", Ogre::Vector3::ZERO, p ) && Near( p, Ogre::Vector3( 5, 1, 0 ) ) );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "hand", Ogre::Vector3( 0, 1, 0 ), p ) && Near( p, Ogre::Vector3( 4, 1, 0 ) ) );

            // a socket that is not there, no socket named, a target without sockets: the base, the offset in its frame
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "missing", Ogre::Vector3::ZERO, p ) && Near( p, Ogre::Vector3( 5, 0, 0 ) ) );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "", Ogre::Vector3::ZERO, p ) && Near( p, Ogre::Vector3( 5, 0, 0 ) ) );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( bare, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "hand", Ogre::Vector3( 0, 0, 1 ), p ) && Near( p, Ogre::Vector3( 6, 0, 0 ) ) );

            // the ground: the height of the ground below the base, the offset in the world axes
            rig.visualPlayer.SetGroundHeight( 2.0f );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_GROUND, "hand", Ogre::Vector3::ZERO, p ) && Near( p, Ogre::Vector3( 5, 2, 0 ) ) );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_GROUND, "", Ogre::Vector3( 0, 0, 1 ), p ) && Near( p, Ogre::Vector3( 5, 2, 1 ) ) );

            // the base moves, the point with it
            base->setPosition( 7, 0, 0 );
            ASSERT_TRUE( rig.visualPlayer.GetAttachPoint( bare, PLUGINGLUE::OGRE::EFFECTATTACH_GROUND, "", Ogre::Vector3::ZERO, p ) && Near( p, Ogre::Vector3( 7, 2, 0 ) ) );

            // nothing for the world, an unknown target, a released one
            ASSERT_FALSE( rig.visualPlayer.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_WORLD, "", Ogre::Vector3::ZERO, p ) );
            ASSERT_FALSE( rig.visualPlayer.GetAttachPoint( 0, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "", Ogre::Vector3::ZERO, p ) );
            ASSERT_TRUE( rig.visualPlayer.ReleaseTarget( bare ) );
            ASSERT_FALSE( rig.visualPlayer.GetAttachPoint( bare, PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET, "", Ogre::Vector3::ZERO, p ) );
            rig.visualPlayer.ReleaseTarget( target );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestParts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect player: parts start at their start time, a start age starts the due ones with their age" )
        try
        {
            SRig rig;
            ASSERT_TRUE( rig.ok );
            ASSERT_TRUE( rig.library.Add( MakeSpell( "spell/cast" ) ) );
            ASSERT_FALSE( rig.player.IsInitialized() );
            ASSERT_TRUE( rig.Start() && rig.player.IsInitialized() );
            ASSERT_FALSE( rig.player.Initialize( &rig.library, &rig.visualPlayer, &rig.audioLibrary, &rig.audioPlayer ) );

            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 1, 0, 0 ) );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base ) );

            // unknown ids and targets
            ASSERT_TRUE( 0 == rig.player.Play( "spell/unknown", target ) );
            ASSERT_TRUE( 0 == rig.player.Play( "spell/cast", 0 ) );
            ASSERT_TRUE( 0 == rig.player.PlayAt( "spell/unknown", Ogre::Vector3::ZERO ) );

            // at the start only the visual part plays
            const TPlayer::THandle handle = rig.player.Play( "spell/cast", target );
            ASSERT_TRUE( 0 != handle && rig.player.IsPlaying( handle ) );
            GUCEF::vector< UInt32 > parts;
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 2 == parts.size() );
            ASSERT_TRUE( 0 != parts[ 0 ] && 0 == parts[ 1 ] );
            ASSERT_TRUE( rig.visualPlayer.IsPlaying( parts[ 0 ] ) && 0 == rig.audioPlayer.GetStats().plays );

            // the audio part follows at 0.5 seconds, 0.1 into it when it starts; the audio player then advances it by the whole step
            rig.Update( 0.4f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 == parts[ 1 ] );
            rig.Update( 0.2f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 1 ] );
            ASSERT_TRUE( rig.audioPlayer.IsPlaying( parts[ 1 ] ) && NearFloat( 0.3f, rig.audioPlayer.GetAge( parts[ 1 ] ) ) );
            ASSERT_TRUE( NearFloat( 0.6f, rig.player.GetAge( handle ) ) );

            // stopping stops every part
            ASSERT_TRUE( rig.player.Stop( handle, true ) );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) || rig.visualPlayer.IsPlaying( parts[ 0 ] ) || rig.audioPlayer.IsPlaying( parts[ 1 ] ) );
            ASSERT_FALSE( rig.player.Stop( handle ) );
            ASSERT_TRUE( -1.0f == rig.player.GetAge( handle ) );

            // a start age of 1.0 starts both at once, the audio part 0.5 into it
            TPlayer::SPlayParams seek;
            seek.visual.startAge = 1.0f;
            const TPlayer::THandle seeked = rig.player.Play( "spell/cast", target, seek );
            ASSERT_TRUE( 0 != seeked );
            ASSERT_TRUE( rig.player.GetPartHandles( seeked, parts ) && 0 != parts[ 0 ] && 0 != parts[ 1 ] );
            ASSERT_TRUE( NearFloat( 0.5f, rig.audioPlayer.GetAge( parts[ 1 ] ) ) && NearFloat( 1.0f, rig.visualPlayer.GetAge( parts[ 0 ] ) ) );
            ASSERT_TRUE( NearFloat( 1.0f, rig.player.GetAge( seeked ) ) );

            // the volume and pitch of the play and the part reach the sound
            rig.player.StopAll();
            ASSERT_FALSE( rig.player.IsPlaying( seeked ) );
            TDefinition loud = MakeSpell( "spell/loud" );
            loud.parts[ 1 ].startTime = 0.0f;
            loud.parts[ 1 ].volume = 0.5f;
            ASSERT_TRUE( rig.library.Add( loud ) );
            TPlayer::SPlayParams quiet;
            quiet.volume = 0.5f;
            const TPlayer::THandle loudHandle = rig.player.Play( "spell/loud", target, quiet );
            ASSERT_TRUE( 0 != loudHandle && rig.player.GetPartHandles( loudHandle, parts ) && 0 != parts[ 1 ] );
            GUCEF::vector< AUDIO::TAudioVoicePtr > voices;
            ASSERT_TRUE( 1 == rig.audioPlayer.GetVoices( parts[ 1 ], voices ) );

            rig.player.StopAll();
            rig.visualPlayer.ReleaseTarget( target );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestFollow( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect player: a sound that follows moves with its target, one that does not stays, a world play stays at its point" )
        try
        {
            SRig rig;
            ASSERT_TRUE( rig.ok );

            TDefinition def;
            def.id = "spell/follow";
            TPart follows = MakePart( "follows", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/hum", 0.0f );
            follows.offset = MATH::TFloat32Vector3D( 0.0f, 2.0f, 0.0f );
            TPart stays = MakePart( "stays", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/bang", 0.0f );
            stays.offset = MATH::TFloat32Vector3D( 0.0f, 2.0f, 0.0f );
            stays.follow = false;
            TPart hand = MakePart( "hand", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/hum", 0.0f );
            hand.socket = "hand";
            def.parts.push_back( follows );
            def.parts.push_back( stays );
            def.parts.push_back( hand );
            ASSERT_TRUE( rig.library.Add( def ) && rig.Start() );

            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 1, 0, 0 ) );
            CFixedSocket socket( Ogre::Vector3( 1, 1, 0 ), Ogre::Quaternion::IDENTITY );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base, 1.0f, &socket ) );

            const TPlayer::THandle handle = rig.player.Play( "spell/follow", target );
            GUCEF::vector< UInt32 > parts;
            ASSERT_TRUE( 0 != handle && rig.player.GetPartHandles( handle, parts ) && 3 == parts.size() && 0 != parts[ 0 ] && 0 != parts[ 1 ] && 0 != parts[ 2 ] );

            Ogre::Vector3 p;
            ASSERT_TRUE( rig.VoicePosition( parts[ 0 ], p ) && Near( p, Ogre::Vector3( 1, 2, 0 ) ) );
            ASSERT_TRUE( rig.VoicePosition( parts[ 1 ], p ) && Near( p, Ogre::Vector3( 1, 2, 0 ) ) );
            ASSERT_TRUE( rig.VoicePosition( parts[ 2 ], p ) && Near( p, Ogre::Vector3( 1, 1, 0 ) ) );

            // the target moves, and its socket
            base->setPosition( 5, 0, 0 );
            socket.position = Ogre::Vector3( 5, 1, 3 );
            rig.Update( Step );
            ASSERT_TRUE( rig.VoicePosition( parts[ 0 ], p ) && Near( p, Ogre::Vector3( 5, 2, 0 ) ) );
            ASSERT_TRUE( rig.VoicePosition( parts[ 1 ], p ) && Near( p, Ogre::Vector3( 1, 2, 0 ) ) );
            ASSERT_TRUE( rig.VoicePosition( parts[ 2 ], p ) && Near( p, Ogre::Vector3( 5, 1, 3 ) ) );

            // the target is released: the sounds stay where they were and the play goes on
            rig.visualPlayer.ReleaseTarget( target );
            rig.Update( Step );
            ASSERT_TRUE( rig.VoicePosition( parts[ 0 ], p ) && Near( p, Ogre::Vector3( 5, 2, 0 ) ) && rig.player.IsPlaying( handle ) );
            rig.player.StopAll();

            // at a world point
            const TPlayer::THandle world = rig.player.PlayAt( "spell/follow", Ogre::Vector3( 10, 0, 10 ) );
            ASSERT_TRUE( 0 != world && rig.player.GetPartHandles( world, parts ) && 3 == parts.size() );
            ASSERT_TRUE( rig.VoicePosition( parts[ 0 ], p ) && Near( p, Ogre::Vector3( 10, 2, 10 ) ) );
            rig.Update( Step );
            ASSERT_TRUE( rig.VoicePosition( parts[ 0 ], p ) && Near( p, Ogre::Vector3( 10, 2, 10 ) ) );
            rig.player.StopAll();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLifetime( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect player: ends with its last part or its duration, loops, and skips the audio parts without an audio player" )
        try
        {
            SRig rig;
            ASSERT_TRUE( rig.ok );
            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 1, 0, 0 ) );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base ) );

            // no duration: until the last part ended; the audio part (a 4 second clip) is waited for from 0.5
            ASSERT_TRUE( rig.library.Add( MakeSpell( "spell/open" ) ) && rig.Start() );
            TPlayer::THandle handle = rig.player.Play( "spell/open", target );
            ASSERT_TRUE( 0 != handle );
            GUCEF::vector< UInt32 > parts;
            rig.Update( 0.6f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 1 ] && rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.visualPlayer.Stop( parts[ 0 ], true ) );
            rig.Update( Step );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.audioPlayer.Stop( parts[ 1 ] ) );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            rig.Update( Step );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) == false );

            // a duration ends the play and what still plays
            TDefinition timed = MakeSpell( "spell/timed" );
            timed.duration = 1.0f;
            ASSERT_TRUE( rig.library.Add( timed ) );
            handle = rig.player.Play( "spell/timed", target );
            rig.Update( 0.7f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && rig.player.IsPlaying( handle ) && rig.audioPlayer.IsPlaying( parts[ 1 ] ) );
            const UInt32 visualPart = parts[ 0 ];
            const UInt32 audioPart = parts[ 1 ];
            rig.Update( 0.4f );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            ASSERT_FALSE( rig.visualPlayer.IsPlaying( visualPart ) || rig.audioPlayer.IsPlaying( audioPart ) );

            // looping: every part starts again with the age wrapped; the audio part waits for 0.5 again
            TDefinition loop = MakeSpell( "spell/loop" );
            loop.duration = 1.0f;
            loop.looping = true;
            ASSERT_TRUE( rig.library.Add( loop ) );
            handle = rig.player.Play( "spell/loop", target );
            rig.Update( 0.7f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 1 ] );
            const UInt32 firstAudio = parts[ 1 ];
            rig.Update( 0.5f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) && NearFloat( 0.2f, rig.player.GetAge( handle ) ) );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 0 ] && 0 == parts[ 1 ] );
            ASSERT_FALSE( rig.audioPlayer.IsPlaying( firstAudio ) );
            rig.Update( 0.4f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 1 ] && rig.audioPlayer.IsPlaying( parts[ 1 ] ) );
            ASSERT_TRUE( rig.player.Stop( handle, true ) );
            ASSERT_FALSE( rig.audioPlayer.IsPlaying( parts[ 1 ] ) );

            // without an audio player the audio parts are skipped silently
            rig.player.Shutdown();
            ASSERT_FALSE( rig.player.IsInitialized() );
            ASSERT_TRUE( rig.Start( false ) );
            handle = rig.player.Play( "spell/open", target );
            ASSERT_TRUE( 0 != handle );
            rig.Update( 0.6f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, parts ) && 0 != parts[ 0 ] && 0 == parts[ 1 ] && rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.visualPlayer.Stop( parts[ 0 ], true ) );
            rig.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );

            // an audio effect that is not in the library does not play either
            TDefinition missing;
            missing.id = "spell/missing";
            missing.parts.push_back( MakePart( "gone", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/gone", 0.0f ) );
            ASSERT_TRUE( rig.library.Add( missing ) );
            rig.player.Shutdown();
            ASSERT_TRUE( rig.Start() );
            handle = rig.player.Play( "spell/missing", target );
            ASSERT_TRUE( 0 != handle && rig.player.GetPartHandles( handle, parts ) && 0 == parts[ 0 ] );
            rig.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );

            rig.visualPlayer.ReleaseTarget( target );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

const char* const SparksTemplate = "gucef/test/specialeffects/sparks";
const char* const SparksMaterial = "gucef/test/specialeffects/spark";

/** Sparks that stay where they are born: 30 per second, each living 0.5 seconds */
bool
MakeSparksTemplate( void )
{GUCEF_TRACE;

    Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
    if ( GUCEF_NULL != psm.getTemplate( SparksTemplate ) )
        return true;
    try
    {
        if ( !Ogre::MaterialManager::getSingleton().resourceExists( SparksMaterial, Ogre::RGN_INTERNAL ) )
            Ogre::MaterialManager::getSingleton().create( SparksMaterial, Ogre::RGN_INTERNAL )->getTechnique( 0 )->getPass( 0 )->setLightingEnabled( false );
        Ogre::ParticleSystem* tmpl = psm.createTemplate( SparksTemplate, Ogre::RGN_INTERNAL );
        tmpl->setMaterialName( SparksMaterial, Ogre::RGN_INTERNAL );
        tmpl->setParticleQuota( 100 );
        tmpl->setDefaultDimensions( 0.1f, 0.1f );
        tmpl->setRenderer( "billboard" );
        Ogre::ParticleEmitter* emitter = tmpl->addEmitter( "Point" );
        emitter->setParameter( "emission_rate", "30" );
        emitter->setParameter( "velocity", "0" );
        emitter->setParameter( "time_to_live", "0.5" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Special effect tests: no particle template: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

/** Sparks on the base of the target for 'duration' seconds */
TVisualDefinition
MakeSparks( const char* id, Float32 duration )
{GUCEF_TRACE;

    TVisualDefinition def;
    def.id = id;
    def.duration = duration;
    def.fadeOutTime = 0.0f;
    PLUGINGLUE::OGRE::SEffectLayer layer;
    layer.name = "sparks";
    layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE;
    layer.attach = PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET;
    layer.particleTemplate = SparksTemplate;
    layer.worldSpace = true;
    def.layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The sparks with a sound part on their layer */
TDefinition
MakeCrackle( const char* id, PLUGINGLUE::OGRE::TSpecialEffectTrigger trigger )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    def.parts.push_back( MakePart( "sparks", PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX, "fx/sparks", 0.0f ) );
    TPart crackle = MakePart( "crackle", PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX, "sfx/hum", 0.0f );
    crackle.vfxPart = "sparks";
    crackle.layer = "sparks";
    crackle.trigger = trigger;
    def.parts.push_back( crackle );
    return def;
}

/*-------------------------------------------------------------------------*/

void
TestDefinitionVersion2( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect definition: triggers, layers, clip start, curves over the particle age, overrides and the loop count go through the DataNode and JSON forms" )
        try
        {
            TDefinition def = MakeCrackle( "spell/crackle", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PERSISTENT );
            def.duration = 2.0f;
            def.looping = true;
            def.loopCount = 3;
            TPart& crackle = def.parts[ 1 ];
            crackle.clipStart = 0.25f;
            crackle.maxPlaysPerUpdate = 4;
            crackle.volumeOverAge.AddKey( 0.0f, 1.0f );
            crackle.volumeOverAge.AddKey( 1.0f, 0.0f );
            crackle.pitchOverAge.AddKey( 0.5f, 1.5f );
            crackle.volumeOverTime.AddKey( 0.0f, 0.5f );
            crackle.volumeOverTime.AddKey( 2.1f, 0.5f );
            crackle.volumeOverTime.AddKey( 3.1f, 0.0f );
            crackle.pitchOverTime.AddKey( 0.0f, 1.0f );
            crackle.pitchOverTime.AddKey( 1.0f, 2.0f );
            crackle.volumeAfterStop.AddKey( 0.0f, 1.0f );
            crackle.volumeAfterStop.AddKey( 0.3f, 0.0f );
            for ( UInt32 k=0; k<crackle.volumeOverTime.GetKeyCount(); ++k )
                crackle.volumeOverTime.SetTangentMode( k, MATH::CURVETANGENT_LINEAR );
            crackle.volumeAfterStop.SetTangentMode( 0, MATH::CURVETANGENT_LINEAR );
            crackle.volumeAfterStop.SetTangentMode( 1, MATH::CURVETANGENT_LINEAR );
            crackle.overrideAttenuation = true;
            crackle.attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_LINEAR, 1.0f, 30.0f, 1.0f );
            crackle.attenuation.lowPass = true;
            crackle.overrideConcurrency = true;
            crackle.maxInstances = 6;
            crackle.resolution = AUDIO::AUDIOFXRESOLUTION_STOP_QUIETEST;

            CORE::CString problem;
            ASSERT_TRUE( def.Validate( problem ) );
            ASSERT_TRUE( def.FindLayerPart( crackle ) == &def.parts[ 0 ] );

            CORE::CDataNode node( "specialeffect", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( def.Serialize( node, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, settings ) );
            ASSERT_TRUE( back.looping && 3 == back.loopCount && 2 == back.parts.size() );
            const TPart& read = back.parts[ 1 ];
            ASSERT_TRUE( PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PERSISTENT == read.trigger && read.layer == "sparks" && read.vfxPart == "sparks" );
            ASSERT_TRUE( NearFloat( 0.25f, read.clipStart ) && 4 == read.maxPlaysPerUpdate );
            ASSERT_TRUE( 2 == read.volumeOverAge.GetKeyCount() && 1 == read.pitchOverAge.GetKeyCount() );
            ASSERT_TRUE( NearFloat( crackle.volumeOverAge.Evaluate( 0.3f ), read.volumeOverAge.Evaluate( 0.3f ) ) );
            ASSERT_TRUE( 3 == read.volumeOverTime.GetKeyCount() && 2 == read.pitchOverTime.GetKeyCount() && 2 == read.volumeAfterStop.GetKeyCount() );
            ASSERT_TRUE( NearFloat( 0.25f, read.volumeOverTime.Evaluate( 2.6f ) ) && NearFloat( 0.5f, read.volumeAfterStop.Evaluate( 0.15f ) ) );
            ASSERT_TRUE( read.overrideAttenuation && read.attenuation == crackle.attenuation );
            ASSERT_TRUE( read.overrideConcurrency && 6 == read.maxInstances && AUDIO::AUDIOFXRESOLUTION_STOP_QUIETEST == read.resolution );
            ASSERT_FALSE( back.parts[ 0 ].overrideAttenuation || back.parts[ 0 ].overrideConcurrency );

            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( def, json ) );
            TDefinition fromJson;
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( json, fromJson ) );
            ASSERT_TRUE( 3 == fromJson.loopCount && 2 == fromJson.parts[ 1 ].volumeOverAge.GetKeyCount() && fromJson.parts[ 1 ].attenuation == crackle.attenuation );
            ASSERT_TRUE( 3 == fromJson.parts[ 1 ].volumeOverTime.GetKeyCount() && 2 == fromJson.parts[ 1 ].pitchOverTime.GetKeyCount() && 2 == fromJson.parts[ 1 ].volumeAfterStop.GetKeyCount() );
            ASSERT_TRUE( NearFloat( 0.25f, fromJson.parts[ 1 ].volumeOverTime.Evaluate( 2.6f ) ) && NearFloat( 0.5f, fromJson.parts[ 1 ].volumeAfterStop.Evaluate( 0.15f ) ) );

            // the writer writes version 3; versions 2 and 3 read, 4 does not, and a document without the curves has none
            ASSERT_TRUE( 3 == TDefinition::FormatVersion && 3 == node.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( "{\"format\":\"gupsfx\",\"version\":2,\"id\":\"v2\",\"parts\":[{\"name\":\"a\",\"kind\":\"afx\",\"effect\":\"sfx/hum\"}]}", fromJson ) );
            ASSERT_TRUE( 0 == fromJson.parts[ 0 ].volumeOverTime.GetKeyCount() && 0 == fromJson.parts[ 0 ].pitchOverTime.GetKeyCount() && 0 == fromJson.parts[ 0 ].volumeAfterStop.GetKeyCount() );
            ASSERT_FALSE( TLibrary::ReadDefinitionFromJson( "{\"format\":\"gupsfx\",\"version\":4,\"id\":\"v4\",\"parts\":[{\"name\":\"a\",\"kind\":\"afx\",\"effect\":\"sfx/hum\"}]}", fromJson ) );

            // a version 1 document reads with the defaults of what it does not have
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( "{\"format\":\"gupsfx\",\"version\":1,\"id\":\"old\",\"parts\":[{\"name\":\"a\",\"kind\":\"afx\",\"effect\":\"sfx/hum\"}]}", fromJson ) );
            ASSERT_TRUE( PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_START == fromJson.parts[ 0 ].trigger && 0 == fromJson.loopCount && !fromJson.parts[ 0 ].overrideAttenuation );

            // the trigger names
            PLUGINGLUE::OGRE::TSpecialEffectTrigger trigger = PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_START;
            ASSERT_TRUE( TDefinition::StringToTrigger( "PerParticle", trigger ) && PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PER_PARTICLE == trigger );
            ASSERT_FALSE( TDefinition::StringToTrigger( "often", trigger ) );

            // a particle trigger needs a layer of a VFX part that is there
            TDefinition bad = def;
            bad.parts[ 1 ].layer = "";
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].vfxPart = "nothing";
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts.erase( bad.parts.begin() );
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].clipStart = -1.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].volumeAfterStop.AddKey( -0.1f, 1.0f );
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = def;
            bad.parts[ 1 ].attenuation.distance = AUDIO::CAudioAttenuation( MATH::DISTANCEMODEL_LINEAR, 30.0f, 1.0f, 1.0f );
            ASSERT_FALSE( bad.Validate( problem ) );
            // without vfxPart the first VFX part has the layer
            TDefinition first = def;
            first.parts[ 1 ].vfxPart = "";
            ASSERT_TRUE( first.Validate( problem ) && first.FindLayerPart( first.parts[ 1 ] ) == &first.parts[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestParticleSounds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect player: the particles of a followed layer are born and live with ids and ages; per particle and persistent sounds, a sound at its layer, the loop count" )
        try
        {
            ASSERT_TRUE( MakeSparksTemplate() );
            SRig rig;
            ASSERT_TRUE( rig.ok );
            ASSERT_TRUE( rig.visualLibrary.Add( MakeSparks( "fx/sparks", 2.0f ) ) );
            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 3, 0, 0 ) );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base ) );

            // the effect player: births once, with ids, live particles with their age
            GUCEF::vector< CORE::CString > tracked;
            tracked.push_back( "sparks" );
            TVisualPlayer::SPlayParams followed;
            followed.trackedLayers = &tracked;
            const PLUGINGLUE::OGRE::TEffectHandle sparks = rig.visualPlayer.Play( "fx/sparks", target, followed );
            const PLUGINGLUE::OGRE::TEffectHandle untracked = rig.visualPlayer.Play( "fx/sparks", target );
            ASSERT_TRUE( 0 != sparks && 0 != untracked );
            for ( UInt32 s=0; s<30; ++s )
                rig.visualPlayer.Update( Step );
            TVisualPlayer::TParticleVector births, live;
            ASSERT_TRUE( rig.visualPlayer.TakeParticleBirths( sparks, "sparks", births ) );
            ASSERT_TRUE( births.size() >= 13 && births.size() <= 16 );
            GUCEF::set< UInt64 > ids;
            for ( size_t b=0; b<births.size(); ++b )
            {
                ids.insert( births[ b ].id );
                ASSERT_TRUE( births[ b ].age >= 0.0f && births[ b ].age <= 0.5f + Step && NearFloat( 0.5f, births[ b ].lifetime ) );
                ASSERT_TRUE( Near( births[ b ].position, Ogre::Vector3( 3, 0, 0 ) ) );
            }
            ASSERT_TRUE( ids.size() == births.size() );
            ASSERT_TRUE( rig.visualPlayer.TakeParticleBirths( sparks, "sparks", births ) && births.empty() );
            ASSERT_TRUE( rig.visualPlayer.GetLiveParticles( sparks, "sparks", live ) && !live.empty() );
            for ( size_t l=0; l<live.size(); ++l )
                ASSERT_TRUE( ids.find( live[ l ].id ) != ids.end() && live[ l ].age <= live[ l ].lifetime );
            ASSERT_FALSE( rig.visualPlayer.TakeParticleBirths( untracked, "sparks", births ) );
            ASSERT_FALSE( rig.visualPlayer.TakeParticleBirths( sparks, "nothing", births ) );
            Ogre::Vector3 layerPosition;
            ASSERT_TRUE( rig.visualPlayer.GetLayerPosition( sparks, "sparks", layerPosition ) && Near( layerPosition, Ogre::Vector3( 3, 0, 0 ) ) );
            rig.visualPlayer.StopAll( true );

            // a start age: the births of the time skipped, older
            TVisualPlayer::SPlayParams seeking = followed;
            seeking.startAge = 1.0f;
            const PLUGINGLUE::OGRE::TEffectHandle seeked = rig.visualPlayer.Play( "fx/sparks", target, seeking );
            rig.visualPlayer.Update( Step );
            ASSERT_TRUE( rig.visualPlayer.TakeParticleBirths( seeked, "sparks", births ) && births.size() >= 29 );
            Float32 oldest = 0.0f;
            for ( size_t b=0; b<births.size(); ++b )
                oldest = births[ b ].age > oldest ? births[ b ].age : oldest;
            ASSERT_TRUE( oldest > 0.9f );
            rig.visualPlayer.StopAll( true );

            // per particle: a sound for every birth, where it was born
            ASSERT_TRUE( rig.library.Add( MakeCrackle( "spell/perparticle", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PER_PARTICLE ) ) );
            ASSERT_TRUE( rig.Start() );
            TPlayer::THandle handle = rig.player.Play( "spell/perparticle", target );
            ASSERT_TRUE( 0 != handle );
            for ( UInt32 u=0; u<10; ++u )
                rig.Update( 0.1f );
            rig.player.Update( 0.0f );
            GUCEF::vector< UInt32 > sounds;
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) );
            ASSERT_TRUE( sounds.size() >= 28 && sounds.size() <= 31 );
            Ogre::Vector3 heard;
            ASSERT_TRUE( rig.VoicePosition( sounds[ 0 ], heard ) && Near( heard, Ogre::Vector3( 3, 0, 0 ) ) );
            ASSERT_FALSE( rig.player.GetPartSounds( handle, 0, sounds ) );
            rig.player.StopAll();
            rig.Update( Step );
            ASSERT_TRUE( 0 == rig.audioPlayer.GetStats().plays );

            // at most so many plays per update
            TDefinition capped = MakeCrackle( "spell/capped", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PER_PARTICLE );
            capped.parts[ 1 ].maxPlaysPerUpdate = 1;
            ASSERT_TRUE( rig.library.Add( capped ) );
            handle = rig.player.Play( "spell/capped", target );
            for ( UInt32 u=0; u<10; ++u )
                rig.Update( 0.1f );
            rig.player.Update( 0.0f );
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && sounds.size() <= 10 && sounds.size() >= 9 );
            rig.player.StopAll();

            // the concurrency of the part over all its plays
            TDefinition limited = MakeCrackle( "spell/limited", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PER_PARTICLE );
            limited.parts[ 1 ].overrideConcurrency = true;
            limited.parts[ 1 ].maxInstances = 3;
            limited.parts[ 1 ].resolution = AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW;
            ASSERT_TRUE( rig.library.Add( limited ) );
            handle = rig.player.Play( "spell/limited", target );
            for ( UInt32 u=0; u<10; ++u )
                rig.Update( 0.1f );
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && 3 == sounds.size() );
            rig.player.StopAll();
            rig.Update( Step );

            // persistent: a sound per live particle, quieter as it ages, gone with it
            TDefinition persistent = MakeCrackle( "spell/persistent", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PERSISTENT );
            persistent.parts[ 1 ].volumeOverAge.AddKey( 0.0f, 1.0f );
            persistent.parts[ 1 ].volumeOverAge.AddKey( 1.0f, 0.0f );
            ASSERT_TRUE( rig.library.Add( persistent ) );
            handle = rig.player.Play( "spell/persistent", target );
            GUCEF::vector< UInt32 > visualParts;
            for ( UInt32 u=0; u<10; ++u )
                rig.Update( 0.1f );
            rig.player.Update( 0.0f );
            rig.audioPlayer.Update( 0.0f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, visualParts ) && 0 != visualParts[ 0 ] );
            ASSERT_TRUE( rig.visualPlayer.GetLiveParticles( visualParts[ 0 ], "sparks", live ) && !live.empty() );
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && sounds.size() == live.size() );
            bool quieter = false;
            for ( size_t s=0; s<sounds.size(); ++s )
            {
                const Float32 volume = rig.audioPlayer.GetVolume( sounds[ s ] );
                ASSERT_TRUE( volume >= 0.0f && volume <= 1.0f );
                quieter = quieter || volume < 0.8f;
            }
            ASSERT_TRUE( quieter );
            // the sparks end at 2 seconds and their particles half a second later: so do the sounds, and the play
            for ( UInt32 u=0; u<20 && rig.player.IsPlaying( handle ); ++u )
                rig.Update( 0.1f );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            rig.Update( Step );
            ASSERT_TRUE( 0 == rig.audioPlayer.GetStats().plays );

            // a START sound of a layer is where the layer is, and follows it
            TDefinition atLayer = MakeCrackle( "spell/atlayer", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_START );
            atLayer.parts[ 1 ].startTime = 0.1f;
            ASSERT_TRUE( rig.library.Add( atLayer ) );
            handle = rig.player.Play( "spell/atlayer", target );
            rig.Update( 0.05f );
            rig.Update( 0.1f );
            ASSERT_TRUE( rig.player.GetPartHandles( handle, visualParts ) && 0 != visualParts[ 1 ] );
            ASSERT_TRUE( rig.VoicePosition( visualParts[ 1 ], heard ) && Near( heard, Ogre::Vector3( 3, 0, 0 ) ) );
            base->setPosition( 5, 0, 0 );
            rig.Update( 0.05f );
            rig.Update( 0.05f );
            ASSERT_TRUE( rig.VoicePosition( visualParts[ 1 ], heard ) && Near( heard, Ogre::Vector3( 5, 0, 0 ) ) );
            rig.player.StopAll();

            // a loop count: two passes of a second, then the play ends
            TDefinition twice = MakeSpell( "spell/twice" );
            twice.duration = 1.0f;
            twice.looping = true;
            twice.loopCount = 2;
            ASSERT_TRUE( rig.library.Add( twice ) );
            handle = rig.player.Play( "spell/twice", target );
            rig.Update( 0.6f );
            rig.Update( 0.6f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) && NearFloat( 0.2f, rig.player.GetAge( handle ) ) );
            rig.Update( 0.6f );
            rig.Update( 0.3f );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );

            rig.player.StopAll();
            rig.visualPlayer.ReleaseTarget( target );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTimeCurves( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect player: a persistent sound follows the curve over the age of the play; a stop fades the sounds over volumeAfterStop, an immediate stop does not" )
        try
        {
            ASSERT_TRUE( MakeSparksTemplate() );
            SRig rig;
            ASSERT_TRUE( rig.ok );
            ASSERT_TRUE( rig.visualLibrary.Add( MakeSparks( "fx/sparks", 2.0f ) ) );
            Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 3, 0, 0 ) );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.visualPlayer.RegisterTarget( TTarget( base ) );

            // persistent: the volume follows the curve over the seconds of the play
            TDefinition persistent = MakeCrackle( "spell/overtime", PLUGINGLUE::OGRE::SPECIALEFFECTTRIGGER_PERSISTENT );
            persistent.parts[ 1 ].volumeOverTime.SetTangentMode( persistent.parts[ 1 ].volumeOverTime.AddKey( 0.0f, 1.0f ), MATH::CURVETANGENT_LINEAR );
            persistent.parts[ 1 ].volumeOverTime.SetTangentMode( persistent.parts[ 1 ].volumeOverTime.AddKey( 1.0f, 1.0f ), MATH::CURVETANGENT_LINEAR );
            persistent.parts[ 1 ].volumeOverTime.SetTangentMode( persistent.parts[ 1 ].volumeOverTime.AddKey( 2.0f, 0.0f ), MATH::CURVETANGENT_LINEAR );
            ASSERT_TRUE( rig.library.Add( persistent ) );
            ASSERT_TRUE( rig.Start() );
            TPlayer::THandle handle = rig.player.Play( "spell/overtime", target );
            ASSERT_TRUE( 0 != handle );
            for ( UInt32 u=0; u<15; ++u )
                rig.Update( 0.1f );
            rig.player.Update( 0.0f );
            rig.audioPlayer.Update( 0.0f );
            GUCEF::vector< UInt32 > sounds;
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && !sounds.empty() );
            for ( size_t s=0; s<sounds.size(); ++s )
                ASSERT_TRUE( NearFloat( 0.5f, rig.audioPlayer.GetVolume( sounds[ s ] ) ) );
            for ( UInt32 u=0; u<4; ++u )
                rig.Update( 0.1f );
            rig.player.Update( 0.0f );
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && !sounds.empty() );
            for ( size_t s=0; s<sounds.size(); ++s )
                ASSERT_TRUE( NearFloat( 0.1f, rig.audioPlayer.GetVolume( sounds[ s ] ) ) );
            rig.player.StopAll();
            rig.Update( Step );

            // a stop fades the sounds of the part that has the curve over the seconds after the stop
            TDefinition fading = MakeSpell( "spell/fading" );
            fading.parts[ 1 ].startTime = 0.0f;
            fading.parts[ 1 ].volumeAfterStop.SetTangentMode( fading.parts[ 1 ].volumeAfterStop.AddKey( 0.0f, 1.0f ), MATH::CURVETANGENT_LINEAR );
            fading.parts[ 1 ].volumeAfterStop.SetTangentMode( fading.parts[ 1 ].volumeAfterStop.AddKey( 0.4f, 0.0f ), MATH::CURVETANGENT_LINEAR );
            ASSERT_TRUE( rig.library.Add( fading ) );
            handle = rig.player.Play( "spell/fading", target );
            ASSERT_TRUE( 0 != handle );
            rig.Update( 0.5f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.player.Stop( handle ) );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            rig.Update( 0.2f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.player.GetPartSounds( handle, 1, sounds ) && 1 == sounds.size() );
            ASSERT_TRUE( NearFloat( 0.5f, rig.audioPlayer.GetVolume( sounds[ 0 ] ) ) );
            rig.Update( 0.25f );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            rig.Update( Step );
            ASSERT_TRUE( 0 == rig.audioPlayer.GetStats().plays );

            // an immediate stop does not fade, and ends a fade that is running
            handle = rig.player.Play( "spell/fading", target );
            rig.Update( 0.5f );
            ASSERT_TRUE( rig.player.Stop( handle, true ) );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            handle = rig.player.Play( "spell/fading", target );
            rig.Update( 0.5f );
            ASSERT_TRUE( rig.player.Stop( handle ) && rig.player.IsPlaying( handle ) );
            ASSERT_TRUE( rig.player.Stop( handle, true ) );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );
            rig.Update( Step );
            ASSERT_TRUE( 0 == rig.audioPlayer.GetStats().plays );

            // a part without the curve stops with the play
            ASSERT_TRUE( rig.library.Add( MakeSpell( "spell/plain" ) ) );
            handle = rig.player.Play( "spell/plain", target );
            rig.Update( 0.6f );
            ASSERT_TRUE( rig.player.Stop( handle ) );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );

            // the natural end of a play with a duration fades too
            TDefinition timed = fading;
            timed.id = "spell/timedfade";
            timed.duration = 1.0f;
            ASSERT_TRUE( rig.library.Add( timed ) );
            handle = rig.player.Play( "spell/timedfade", target );
            rig.Update( 0.55f );
            rig.Update( 0.55f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            rig.Update( 0.2f );
            ASSERT_TRUE( rig.player.IsPlaying( handle ) );
            rig.Update( 0.3f );
            ASSERT_FALSE( rig.player.IsPlaying( handle ) );

            rig.player.StopAll();
            rig.visualPlayer.ReleaseTarget( target );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpecialEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SpecialEffects" );

    TestDefinition();
    TestDefinitionVersion2();
    TestLibraryFiles();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Special effects: the Ogre systems with the OpenGL 3+ render system and a headless window" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Special effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestAttachPoint();
        TestParts();
        TestFollow();
        TestLifetime();
        TestParticleSounds();
        TestTimeCurves();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/

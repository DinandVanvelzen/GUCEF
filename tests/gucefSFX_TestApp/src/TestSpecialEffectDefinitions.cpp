/*
 *  gucefSFX_TestApp: GUCEF test application for the SFX module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#include "gucefSFX_CSpecialEffectLibrary.h"
#define GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CSPECIALEFFECTLIBRARY_H ? */

#ifndef GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H
#include "gucefSFX_CVfsAudioFxClipLoader.h"
#define GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H
#endif /* GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H ? */

#include "TestSupport.h"
#include "TestSpecialEffectDefinitions.h"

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

typedef SFX::CSpecialEffectDefinition      TDefinition;
typedef SFX::SSpecialEffectPart            TPart;
typedef SFX::CSpecialEffectLibrary         TLibrary;
typedef SFX::CEffectDefinition             TVisualDefinition;
typedef SFX::CEffectLibrary                TVisualLibrary;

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
NearFloat( Float32 a, Float32 b )
{GUCEF_TRACE;

    return fabsf( a - b ) < 1.0e-3f;
}

/*-------------------------------------------------------------------------*/

TPart
MakePart( const char* name, SFX::TSpecialEffectPartKind kind, const char* effect, Float32 startTime )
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
    def.m_id = id;
    def.m_duration = 3.0f;
    def.m_fadeOutTime = 0.0f;
    SFX::SEffectLayer layer;
    layer.name = "light";
    layer.kind = SFX::EFFECTLAYERKIND_LIGHT;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    def.m_layers.push_back( layer );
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

/** vfx "flash" at 0 and afx "hum" at 0.5 on the socket (the base) of the target, 2 above it */
TDefinition
MakeBurst( const char* id )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    TPart flash = MakePart( "flash", SFX::SPECIALEFFECTPART_VFX, "fx/flash", 0.0f );
    TPart hum = MakePart( "hum", SFX::SPECIALEFFECTPART_AFX, "sfx/hum", 0.5f );
    hum.attach = SFX::EFFECTATTACH_SOCKET;
    hum.offset = MATH::TFloat32Vector3D( 0.0f, 2.0f, 0.0f );
    def.parts.push_back( flash );
    def.parts.push_back( hum );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The sparks with a sound part on their layer */
TDefinition
MakeCrackle( const char* id, SFX::TSpecialEffectTrigger trigger )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    def.parts.push_back( MakePart( "sparks", SFX::SPECIALEFFECTPART_VFX, "fx/sparks", 0.0f ) );
    TPart crackle = MakePart( "crackle", SFX::SPECIALEFFECTPART_AFX, "sfx/hum", 0.0f );
    crackle.vfxPart = "sparks";
    crackle.layer = "sparks";
    crackle.trigger = trigger;
    def.parts.push_back( crackle );
    return def;
}

void
TestDefinition( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect definition: Validate, copy, kinds and the DataNode and JSON forms" )
        try
        {
            TDefinition def = MakeBurst( "burst/cast" );
            def.duration = 4.0f;
            def.looping = true;
            def.parts[ 1 ].volume = 0.5f;
            def.parts[ 1 ].pitch = 1.25f;
            def.parts[ 1 ].follow = false;
            def.parts[ 1 ].socket = "hand";
            def.parts[ 1 ].offset = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
            def.parts[ 0 ].attach = SFX::EFFECTATTACH_GROUND;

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
            SFX::TSpecialEffectPartKind kind = SFX::SPECIALEFFECTPART_VFX;
            ASSERT_TRUE( TDefinition::StringToPartKind( "AFX", kind ) && SFX::SPECIALEFFECTPART_AFX == kind );
            ASSERT_FALSE( TDefinition::StringToPartKind( "sfx", kind ) );
            ASSERT_TRUE( CORE::CString( "vfx" ) == TDefinition::PartKindToString( SFX::SPECIALEFFECTPART_VFX ) );

            // the DataNode form
            CORE::CDataNode node( "specialeffect", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( def.Serialize( node, settings ) );
            ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) == "gupsfx" );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, settings ) );
            ASSERT_TRUE( back.id == def.id && 4.0f == back.duration && back.looping && 2 == back.parts.size() );
            ASSERT_TRUE( back.parts[ 0 ].attach == SFX::EFFECTATTACH_GROUND && SFX::SPECIALEFFECTPART_VFX == back.parts[ 0 ].kind );
            ASSERT_TRUE( SFX::SPECIALEFFECTPART_AFX == back.parts[ 1 ].kind && 0.5f == back.parts[ 1 ].startTime );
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
            ASSERT_TRUE( library.Contains( "burst/cast" ) && 2 == library.Find( "burst/cast" )->parts.size() );
            TLibrary::TStringVector ids;
            library.GetIds( ids );
            ASSERT_TRUE( 1 == ids.size() );
            ASSERT_TRUE( library.Remove( "burst/cast" ) && !library.Remove( "burst/cast" ) && library.Find( "burst/cast" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDefinitionVersion2( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect definition: triggers, layers, clip start, curves over the particle age, overrides and the loop count go through the DataNode and JSON forms" )
        try
        {
            TDefinition def = MakeCrackle( "burst/crackle", SFX::SPECIALEFFECTTRIGGER_PERSISTENT );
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
            ASSERT_TRUE( SFX::SPECIALEFFECTTRIGGER_PERSISTENT == read.trigger && read.layer == "sparks" && read.vfxPart == "sparks" );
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
            ASSERT_TRUE( SFX::SPECIALEFFECTTRIGGER_START == fromJson.parts[ 0 ].trigger && 0 == fromJson.loopCount && !fromJson.parts[ 0 ].overrideAttenuation );

            // the trigger names
            SFX::TSpecialEffectTrigger trigger = SFX::SPECIALEFFECTTRIGGER_START;
            ASSERT_TRUE( TDefinition::StringToTrigger( "PerParticle", trigger ) && SFX::SPECIALEFFECTTRIGGER_PER_PARTICLE == trigger );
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
TestLibraryFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Special effect library: LoadDirectory reads the .gupsfx, .gupvfx and .gupafx of a VFS folder" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "specialeffects_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "sfx_test_specialeffects", true, false, "/sfx" ) );

            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( MakeBurst( "burst/file" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/effect.gupsfx", json ) );
            ASSERT_TRUE( TVisualLibrary::WriteDefinitionToJson( MakeFlash( "fx/file" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/sub/flash.gupvfx", json ) );
            ASSERT_TRUE( AUDIO::CAudioFxLibrary::WriteDefinitionToJson( MakeHum( "sfx/file", "hum.wav" ), json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/sub/hum.gupafx", json ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupsfx", "this is not json" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/other.txt", "{}" ) );

            // one file
            TLibrary single;
            bool replaced = true;
            ASSERT_TRUE( single.LoadFile( "/sfx/effect.gupsfx", &replaced ) && !replaced );
            ASSERT_TRUE( single.LoadFile( "/sfx/effect.gupsfx", &replaced ) && replaced );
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
            ASSERT_TRUE( 1 == failed.size() && library.Contains( "burst/file" ) && 0 == visual.GetCount() && !audio.Contains( "sfx/file" ) );

            // recursive: all three kinds, the clips of the audio effect resolved next to its file
            library.Clear();
            failed.clear();
            ASSERT_TRUE( 3 == library.LoadDirectory( "/sfx", true, &visual, &audio, &failed ) );
            ASSERT_TRUE( 1 == failed.size() );
            ASSERT_TRUE( library.Contains( "burst/file" ) && visual.Contains( "fx/file" ) && audio.Contains( "sfx/file" ) );
            const AUDIO::TAudioFxDefinitionPtr hum = audio.Find( "sfx/file" );
            ASSERT_TRUE( !hum.IsNULL() && 1 == hum->variations.size() && hum->variations[ 0 ].clip.HasSubstr( "sfx/sub" ) > -1 && hum->variations[ 0 ].clip.HasSubstr( "hum.wav" ) > -1 );

            // a kind can be skipped
            library.Clear();
            ASSERT_TRUE( 1 == library.LoadDirectory( "/sfx", true, GUCEF_NULL, GUCEF_NULL ) );

            // a clip the VFS does not have does not load
            SFX::CVfsAudioFxClipLoader clipLoader;
            AUDIO::TAudioClipPtr clip;
            ASSERT_FALSE( clipLoader.LoadClip( "/sfx/missing.wav", clip ) );
            ASSERT_FALSE( clipLoader.LoadClip( "/sfx/noextension", clip ) );

            vfs.UnmountArchiveByName( "sfx_test_specialeffects" );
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
PerformSpecialEffectDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefSFX.SpecialEffectDefinitions" );

    TestDefinition();
    TestDefinitionVersion2();
    TestLibraryFiles();
}

/*-------------------------------------------------------------------------*/

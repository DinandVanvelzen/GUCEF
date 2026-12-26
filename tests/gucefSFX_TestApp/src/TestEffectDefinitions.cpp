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

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#include "TestSupport.h"
#include "TestEffectDefinitions.h"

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

typedef SFX::CEffectDefinition     TDefinition;
typedef SFX::SEffectLayer          TLayer;
typedef SFX::CEffectLibrary        TLibrary;

const char* const FountainTemplate = "gucefSFX_TestApp/EffectFountain";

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

TDefinition
MakeParticleEffect( const char* id )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = 2.0f;
    def.m_fadeOutTime = 0.25f;
    def.m_category = "area";
    TLayer layer;
    layer.name = "sparks";
    layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    layer.attach = SFX::EFFECTATTACH_WORLD;
    layer.particleTemplate = FountainTemplate;
    layer.worldSpace = false;
    def.m_layers.push_back( layer );
    return def;
}

void
TestDefinitionData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect definition: defaults, validation and length" )
        try
        {
            TDefinition def;
            CORE::CString problem;
            ASSERT_FALSE( def.Validate( problem ) );            // no id

            def = MakeParticleEffect( "fx/a" );
            ASSERT_TRUE( def.Validate( problem ) );
            ASSERT_TRUE( 2.25f == def.GetLength() );
            def.m_looping = true;
            ASSERT_TRUE( 2.0f == def.GetLength() );
            def.m_looping = false;

            TLayer second = def.m_layers[ 0 ];
            def.m_layers.push_back( second );
            ASSERT_FALSE( def.Validate( problem ) );            // layer names are unique
            def.m_layers.pop_back();
            second.name = "second";
            second.particleTemplate = "";
            def.m_layers.push_back( second );
            ASSERT_FALSE( def.Validate( problem ) );            // a particle layer needs a template
            def.m_layers.pop_back();

            ASSERT_TRUE( GUCEF_NULL != def.FindLayer( "sparks" ) && GUCEF_NULL == def.FindLayer( "nope" ) );

            TLayer curved;
            curved.scaleCurve.AddPoint( 0.0f, 1.0f );
            curved.scaleCurve.AddPoint( 1.0f, 3.0f );
            curved.size = 2.0f;
            ASSERT_TRUE( fabsf( curved.GetSizeAt( 0.5f ) - 4.0f ) < 1e-5f );
            ASSERT_TRUE( 1.0f == curved.GetAlphaAt( 0.5f ) );

            for ( UInt32 k=0; k<SFX::EFFECTLAYERKIND_COUNT; ++k )
            {
                SFX::TEffectLayerKind back = SFX::EFFECTLAYERKIND_COUNT;
                ASSERT_TRUE( TDefinition::StringToLayerKind( TDefinition::LayerKindToString( (SFX::TEffectLayerKind) k ), back ) );
                ASSERT_TRUE( (UInt32) back == k );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDefinitionSerialization( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect definition: the DataNode form round trips, and as JSON" )
        try
        {
            TDefinition def = MakeParticleEffect( "fx/round" );
            def.m_priority = 4;
            def.m_neverEvict = true;
            def.m_lodDistance = 30.0f;
            def.m_layers[ 0 ].offset = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
            def.m_layers[ 0 ].orient = SFX::EFFECTORIENT_FACING;
            def.m_layers[ 0 ].rotation = MATH::TFloat32Vector3D( -90.0f, 45.0f, 10.0f );
            def.m_layers[ 0 ].scaleCurve.AddPoint( 0.0f, 1.0f );
            def.m_layers[ 0 ].scaleCurve.AddPoint( 1.0f, 0.5f );
            TLayer tint = TLayer();
            tint.name = "t";
            tint.kind = SFX::EFFECTLAYERKIND_TINT;
            tint.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.25f, 1.0f );
            tint.tintPriority = 3;
            tint.tintDissolveCurve.AddPoint( 0.0f, 0.0f );
            tint.tintDissolveCurve.AddPoint( 1.0f, 1.0f );
            def.m_layers.push_back( tint );

            CORE::CDataNode node;
            ASSERT_TRUE( def.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( back.m_id == def.m_id && back.m_priority == 4 && back.m_neverEvict && 30.0f == back.m_lodDistance );
            ASSERT_TRUE( 2 == back.m_layers.size() );
            ASSERT_TRUE( back.m_layers[ 0 ].offset.x == 1.0f && back.m_layers[ 0 ].offset.y == 2.0f && back.m_layers[ 0 ].offset.z == 3.0f );
            ASSERT_TRUE( back.m_layers[ 0 ].scaleCurve == def.m_layers[ 0 ].scaleCurve );
            ASSERT_TRUE( SFX::EFFECTORIENT_FACING == back.m_layers[ 0 ].orient );
            ASSERT_TRUE( -90.0f == back.m_layers[ 0 ].rotation.x && 45.0f == back.m_layers[ 0 ].rotation.y && 10.0f == back.m_layers[ 0 ].rotation.z );
            ASSERT_TRUE( SFX::EFFECTORIENT_ATTACH == back.m_layers[ 1 ].orient && 0.0f == back.m_layers[ 1 ].rotation.y );
            ASSERT_TRUE( back.m_layers[ 1 ].kind == SFX::EFFECTLAYERKIND_TINT && 3 == back.m_layers[ 1 ].tintPriority );
            ASSERT_TRUE( back.m_layers[ 1 ].tintDissolveCurve == tint.tintDissolveCurve );
            ASSERT_TRUE( 0.5f == back.m_layers[ 1 ].colour.g );

            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( def, json ) );
            TDefinition fromJson;
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( json, fromJson ) );
            ASSERT_TRUE( fromJson.m_id == def.m_id && 2 == fromJson.m_layers.size() && fromJson.m_layers[ 1 ].tintDissolveCurve == tint.tintDissolveCurve );
            ASSERT_TRUE( fromJson.m_priority == 4 && fromJson.m_neverEvict && 30.0f == fromJson.m_lodDistance );
            ASSERT_TRUE( fromJson.m_layers[ 0 ].scaleCurve == def.m_layers[ 0 ].scaleCurve && 1.0f == fromJson.m_layers[ 0 ].offset.x && 3.0f == fromJson.m_layers[ 0 ].offset.z );
            ASSERT_TRUE( SFX::EFFECTORIENT_FACING == fromJson.m_layers[ 0 ].orient && 45.0f == fromJson.m_layers[ 0 ].rotation.y );
            ASSERT_TRUE( json.HasSubstr( "\"orient\"" ) > -1 );
            TDefinition badOrient = def;
            badOrient.m_layers[ 0 ].orient = SFX::EFFECTORIENT_COUNT;
            CORE::CString problem;
            ASSERT_FALSE( badOrient.Validate( problem ) );
            ASSERT_FALSE( TLibrary::ReadDefinitionFromJson( "{ \"format\": \"nonsense\" }", fromJson ) );
            ASSERT_FALSE( TLibrary::ReadDefinitionFromJson( "not json", fromJson ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Effect definition: a gas layer and the meshes of a layer round trip as format version 2, as DataNode and as JSON; version 1 reads, a newer version is refused" )
        try
        {
            ASSERT_TRUE( 2 == TDefinition::FormatVersion );
            ASSERT_TRUE( SFX::EFFECTLAYERKIND_GAS < SFX::EFFECTLAYERKIND_COUNT );
            ASSERT_TRUE( "gas" == CORE::CString( TDefinition::LayerKindToString( SFX::EFFECTLAYERKIND_GAS ) ) );

            TDefinition def = MakeParticleEffect( "fx/gas" );
            def.m_layers[ 0 ].name = "sparks";
            def.m_layers[ 0 ].meshes.push_back( "debris_a.mesh" );
            def.m_layers[ 0 ].meshes.push_back( "debris_b.mesh" );

            TLayer gasLayer = TLayer();
            gasLayer.name = "fire";
            gasLayer.kind = SFX::EFFECTLAYERKIND_GAS;
            SFX::CGasDefinition& gas = gasLayer.gas;
            gas.m_extents[ 0 ] = 3.0f; gas.m_extents[ 1 ] = 4.0f; gas.m_extents[ 2 ] = 5.0f;
            gas.m_pivot[ 1 ] = 2.0f;
            gas.m_resolutionMaxAxis = 48;
            gas.m_densityBuoyancy = -2.0f; gas.m_temperatureBuoyancy = 0.3f;
            gas.m_dissipationModel = SFX::GASDISSIPATION_RECIPROCAL;
            gas.m_pressureIterations = 12;
            gas.m_openBoundary[ 3 ] = true;
            SFX::CGasDefinition::SSource sphere;
            sphere.position[ 1 ] = -1.0f; sphere.radius = 0.5f; sphere.density = 10.0f; sphere.temperature = 50.0f;
            gas.m_sources.push_back( sphere );
            SFX::CGasDefinition::SSource particles;
            particles.particleLayer = "sparks";
            particles.density = 1.0f; particles.splatCellsVelocity = 2; particles.falloff = false;
            gas.m_sources.push_back( particles );
            gas.m_lights[ 0 ].enabled = true; gas.m_lights[ 0 ].direction[ 0 ] = 1.0f; gas.m_lights[ 0 ].direction[ 1 ] = 1.0f; gas.m_lights[ 0 ].intensity = 3.0f;
            gas.m_temperatureRamp.clear();
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 1.0f, 0.5f, 0.25f ) );
            def.m_layers.push_back( gasLayer );

            CORE::CString problem;
            ASSERT_TRUE( def.Validate( problem ) );

            CORE::CDataNode node;
            ASSERT_TRUE( def.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == back.m_layers.size() && SFX::EFFECTLAYERKIND_GAS == back.m_layers[ 1 ].kind );
            ASSERT_TRUE( 2 == back.m_layers[ 0 ].meshes.size() && "debris_b.mesh" == back.m_layers[ 0 ].meshes[ 1 ] && back.m_layers[ 1 ].meshes.empty() );
            const SFX::CGasDefinition& b = back.m_layers[ 1 ].gas;
            ASSERT_TRUE( 4.0f == b.m_extents[ 1 ] && 5.0f == b.m_extents[ 2 ] && 2.0f == b.m_pivot[ 1 ] && 48 == b.m_resolutionMaxAxis );
            ASSERT_TRUE( -2.0f == b.m_densityBuoyancy && 0.3f == b.m_temperatureBuoyancy && SFX::GASDISSIPATION_RECIPROCAL == b.m_dissipationModel );
            ASSERT_TRUE( 12 == b.m_pressureIterations && b.m_openBoundary[ 3 ] && !b.m_openBoundary[ 2 ] );
            ASSERT_TRUE( 2 == b.m_sources.size() && b.m_sources[ 0 ].particleLayer.IsNULLOrEmpty() && -1.0f == b.m_sources[ 0 ].position[ 1 ] );
            ASSERT_TRUE( "sparks" == b.m_sources[ 1 ].particleLayer && 2 == b.m_sources[ 1 ].splatCellsVelocity && !b.m_sources[ 1 ].falloff );
            ASSERT_TRUE( b.m_lights[ 0 ].enabled && 3.0f == b.m_lights[ 0 ].intensity && !b.m_lights[ 1 ].enabled );
            ASSERT_TRUE( 2 == b.m_temperatureRamp.size() && 0.25f == b.m_temperatureRamp[ 1 ].colour[ 2 ] );

            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( def, json ) );
            ASSERT_TRUE( json.HasSubstr( "\"gas\"" ) > -1 && json.HasSubstr( "\"meshes\"" ) > -1 );
            TDefinition fromJson;
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( json, fromJson ) );
            ASSERT_TRUE( 2 == fromJson.m_layers.size() && SFX::EFFECTLAYERKIND_GAS == fromJson.m_layers[ 1 ].kind );
            ASSERT_TRUE( 2 == fromJson.m_layers[ 0 ].meshes.size() && 2 == fromJson.m_layers[ 1 ].gas.m_sources.size() && 48 == fromJson.m_layers[ 1 ].gas.m_resolutionMaxAxis );

            // a gas source names a particle layer of the same effect
            TDefinition bad = def;
            bad.m_layers[ 1 ].gas.m_sources[ 1 ].particleLayer = "missing";
            ASSERT_FALSE( bad.Validate( problem ) );
            bad.m_layers[ 1 ].gas.m_sources[ 1 ].particleLayer = "fire";          // a layer that is not a particle layer
            ASSERT_FALSE( bad.Validate( problem ) );

            // a version 1 document reads, a version newer than this one is refused
            TDefinition plain = MakeParticleEffect( "fx/plain" );
            CORE::CDataNode v1;
            ASSERT_TRUE( plain.Serialize( v1, CORE::CDataNodeSerializableSettings() ) );
            v1.SetAttribute( "version", (UInt32) 1 );
            TDefinition old;
            ASSERT_TRUE( old.Deserialize( v1, CORE::CDataNodeSerializableSettings() ) && 1 == old.m_layers.size() && old.m_layers[ 0 ].meshes.empty() );
            v1.SetAttribute( "version", (UInt32) 3 );
            TDefinition future;
            ASSERT_FALSE( future.Deserialize( v1, CORE::CDataNodeSerializableSettings() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLibrary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect library: add, find, replace, remove and reject invalid definitions" )
        try
        {
            TLibrary library;
            ASSERT_TRUE( 0 == library.GetCount() );
            ASSERT_FALSE( library.Add( TDefinition() ) );
            ASSERT_TRUE( library.Add( MakeParticleEffect( "fx/one" ) ) );
            ASSERT_TRUE( library.Add( MakeParticleEffect( "fx/two" ) ) );
            ASSERT_TRUE( 2 == library.GetCount() && library.Contains( "fx/one" ) );
            SFX::TEffectDefinitionPtr found = library.Find( "fx/two" );
            ASSERT_TRUE( found && found->m_id == "fx/two" );
            ASSERT_FALSE( library.Find( "fx/none" ) );
            TLibrary::TStringVector ids;
            library.GetIds( ids );
            ASSERT_TRUE( 2 == ids.size() );

            TDefinition changed = MakeParticleEffect( "fx/one" );
            changed.m_priority = 9;
            ASSERT_TRUE( library.Add( changed ) );
            ASSERT_TRUE( 2 == library.GetCount() && 9 == library.Find( "fx/one" )->m_priority );
            ASSERT_TRUE( 0 == found->m_priority );                // the holder of the old one keeps it

            ASSERT_TRUE( library.Remove( "fx/one" ) );
            ASSERT_FALSE( library.Remove( "fx/one" ) );
            library.Clear();
            ASSERT_TRUE( 0 == library.GetCount() );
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

    GUCEF_TESTFW_TESTCASE( "Effect library: SaveFile, LoadFile and LoadDirectory through the VFS" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "effects_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "sfx_test_effects", true, false, "/effects" ) );

            TDefinition one = MakeParticleEffect( "fx/file/one" );
            one.m_priority = 3;
            TDefinition two = MakeParticleEffect( "fx/file/two" );
            ASSERT_TRUE( TLibrary::SaveFile( one, "/effects/one.gupvfx" ) );
            ASSERT_TRUE( TLibrary::SaveFile( two, "/effects/sub/two.gupvfx" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupvfx", "this is not json" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/other.txt", "{}" ) );

            TLibrary library;
            bool replaced = true;
            ASSERT_TRUE( library.LoadFile( "/effects/one.gupvfx", &replaced ) );
            ASSERT_FALSE( replaced );
            ASSERT_TRUE( library.Contains( "fx/file/one" ) && 3 == library.Find( "fx/file/one" )->m_priority );
            ASSERT_TRUE( library.LoadFile( "/effects/one.gupvfx", &replaced ) );
            ASSERT_TRUE( replaced );
            ASSERT_FALSE( library.LoadFile( "/effects/broken.gupvfx" ) );
            ASSERT_FALSE( library.LoadFile( "/effects/missing.gupvfx" ) );

            library.Clear();
            TLibrary::TStringVector failed;
            ASSERT_TRUE( 1 == library.LoadDirectory( "/effects", false, &failed ) );
            ASSERT_TRUE( 1 == failed.size() );
            ASSERT_TRUE( library.Contains( "fx/file/one" ) && !library.Contains( "fx/file/two" ) );

            library.Clear();
            failed.clear();
            ASSERT_TRUE( 2 == library.LoadDirectory( "/effects", true, &failed ) );
            ASSERT_TRUE( library.Contains( "fx/file/two" ) && 1 == failed.size() );

            vfs.UnmountArchiveByName( "sfx_test_effects" );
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
PerformEffectDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefSFX.EffectDefinitions" );

    TestDefinitionData();
    TestDefinitionSerialization();
    TestLibrary();
    TestLibraryFiles();
}

/*-------------------------------------------------------------------------*/

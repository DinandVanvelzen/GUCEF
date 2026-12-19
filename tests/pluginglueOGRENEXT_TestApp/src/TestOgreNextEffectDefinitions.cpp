/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <math.h>

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextEffectDefinitions.h"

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

/** The namespace of the effect definitions of the OgreNext line, from the macro of the shared headers */
namespace EFFECT = GUCEF::PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE;

typedef EFFECT::CEffectDefinition     TDefinition;
typedef EFFECT::SEffectLayer          TLayer;
typedef EFFECT::CEffectLibrary        TLibrary;

const char* const FountainTemplate = "pluginglueOGRENEXT_TestApp/EffectFountain";

/*-------------------------------------------------------------------------*/

TDefinition
MakeParticleEffect( const char* id )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    def.duration = 2.0f;
    def.fadeOutTime = 0.25f;
    def.category = "area";
    TLayer layer;
    layer.name = "sparks";
    layer.kind = EFFECT::EFFECTLAYERKIND_PARTICLE;
    layer.attach = EFFECT::EFFECTATTACH_WORLD;
    layer.particleTemplate = FountainTemplate;
    layer.worldSpace = false;
    def.layers.push_back( layer );
    return def;
}

} // anonymous namespace

/*-------------------------------------------------------------------------*/

static void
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
            def.looping = true;
            ASSERT_TRUE( 2.0f == def.GetLength() );
            def.looping = false;

            TLayer second = def.layers[ 0 ];
            def.layers.push_back( second );
            ASSERT_FALSE( def.Validate( problem ) );            // layer names are unique
            def.layers.pop_back();
            second.name = "second";
            second.particleTemplate = "";
            def.layers.push_back( second );
            ASSERT_FALSE( def.Validate( problem ) );            // a particle layer needs a template
            def.layers.pop_back();

            ASSERT_TRUE( GUCEF_NULL != def.FindLayer( "sparks" ) && GUCEF_NULL == def.FindLayer( "nope" ) );

            TLayer curved;
            curved.scaleCurve.AddPoint( 0.0f, 1.0f );
            curved.scaleCurve.AddPoint( 1.0f, 3.0f );
            curved.size = 2.0f;
            ASSERT_TRUE( fabsf( curved.GetSizeAt( 0.5f ) - 4.0f ) < 1e-5f );
            ASSERT_TRUE( 1.0f == curved.GetAlphaAt( 0.5f ) );

            for ( UInt32 k=0; k<EFFECT::EFFECTLAYERKIND_COUNT; ++k )
            {
                EFFECT::TEffectLayerKind back = EFFECT::EFFECTLAYERKIND_COUNT;
                ASSERT_TRUE( TDefinition::StringToLayerKind( TDefinition::LayerKindToString( (EFFECT::TEffectLayerKind) k ), back ) );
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

static void
TestDefinitionSerialization( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect definition: the DataNode form round trips, and as JSON" )
        try
        {
            TDefinition def = MakeParticleEffect( "fx/round" );
            def.priority = 4;
            def.neverEvict = true;
            def.lodDistance = 30.0f;
            def.layers[ 0 ].offset = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
            def.layers[ 0 ].orient = EFFECT::EFFECTORIENT_FACING;
            def.layers[ 0 ].rotation = MATH::TFloat32Vector3D( -90.0f, 45.0f, 10.0f );
            def.layers[ 0 ].scaleCurve.AddPoint( 0.0f, 1.0f );
            def.layers[ 0 ].scaleCurve.AddPoint( 1.0f, 0.5f );
            TLayer tint = TLayer();
            tint.name = "t";
            tint.kind = EFFECT::EFFECTLAYERKIND_TINT;
            tint.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.25f, 1.0f );
            tint.tintPriority = 3;
            tint.tintDissolveCurve.AddPoint( 0.0f, 0.0f );
            tint.tintDissolveCurve.AddPoint( 1.0f, 1.0f );
            def.layers.push_back( tint );

            CORE::CDataNode node;
            ASSERT_TRUE( def.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( back.id == def.id && back.priority == 4 && back.neverEvict && 30.0f == back.lodDistance );
            ASSERT_TRUE( 2 == back.layers.size() );
            ASSERT_TRUE( back.layers[ 0 ].offset.x == 1.0f && back.layers[ 0 ].offset.y == 2.0f && back.layers[ 0 ].offset.z == 3.0f );
            ASSERT_TRUE( back.layers[ 0 ].scaleCurve == def.layers[ 0 ].scaleCurve );
            ASSERT_TRUE( EFFECT::EFFECTORIENT_FACING == back.layers[ 0 ].orient );
            ASSERT_TRUE( -90.0f == back.layers[ 0 ].rotation.x && 45.0f == back.layers[ 0 ].rotation.y && 10.0f == back.layers[ 0 ].rotation.z );
            ASSERT_TRUE( EFFECT::EFFECTORIENT_ATTACH == back.layers[ 1 ].orient && 0.0f == back.layers[ 1 ].rotation.y );
            ASSERT_TRUE( back.layers[ 1 ].kind == EFFECT::EFFECTLAYERKIND_TINT && 3 == back.layers[ 1 ].tintPriority );
            ASSERT_TRUE( back.layers[ 1 ].tintDissolveCurve == tint.tintDissolveCurve );
            ASSERT_TRUE( 0.5f == back.layers[ 1 ].colour.g );

            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString json;
            ASSERT_TRUE( TLibrary::WriteDefinitionToJson( def, json ) );
            TDefinition fromJson;
            ASSERT_TRUE( TLibrary::ReadDefinitionFromJson( json, fromJson ) );
            ASSERT_TRUE( fromJson.id == def.id && 2 == fromJson.layers.size() && fromJson.layers[ 1 ].tintDissolveCurve == tint.tintDissolveCurve );
            ASSERT_TRUE( fromJson.priority == 4 && fromJson.neverEvict && 30.0f == fromJson.lodDistance );
            ASSERT_TRUE( fromJson.layers[ 0 ].scaleCurve == def.layers[ 0 ].scaleCurve && 1.0f == fromJson.layers[ 0 ].offset.x && 3.0f == fromJson.layers[ 0 ].offset.z );
            ASSERT_TRUE( EFFECT::EFFECTORIENT_FACING == fromJson.layers[ 0 ].orient && 45.0f == fromJson.layers[ 0 ].rotation.y );
            ASSERT_TRUE( json.HasSubstr( "\"orient\"" ) > -1 );
            TDefinition badOrient = def;
            badOrient.layers[ 0 ].orient = EFFECT::EFFECTORIENT_COUNT;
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
}

/*-------------------------------------------------------------------------*/

static void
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
            EFFECT::TEffectDefinitionPtr found = library.Find( "fx/two" );
            ASSERT_TRUE( found && found->id == "fx/two" );
            ASSERT_FALSE( library.Find( "fx/none" ) );
            TLibrary::TStringVector ids;
            library.GetIds( ids );
            ASSERT_TRUE( 2 == ids.size() );

            TDefinition changed = MakeParticleEffect( "fx/one" );
            changed.priority = 9;
            ASSERT_TRUE( library.Add( changed ) );
            ASSERT_TRUE( 2 == library.GetCount() && 9 == library.Find( "fx/one" )->priority );
            ASSERT_TRUE( 0 == found->priority );                // the holder of the old one keeps it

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

static void
TestLibraryFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect library: SaveFile, LoadFile and LoadDirectory through the VFS" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "effects_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ognx_test_effects", true, false, "/effects" ) );

            TDefinition one = MakeParticleEffect( "fx/file/one" );
            one.priority = 3;
            TDefinition two = MakeParticleEffect( "fx/file/two" );
            ASSERT_TRUE( TLibrary::SaveFile( one, "/effects/one.gupvfx" ) );
            ASSERT_TRUE( TLibrary::SaveFile( two, "/effects/sub/two.gupvfx" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupvfx", "this is not json" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/other.txt", "{}" ) );

            TLibrary library;
            bool replaced = true;
            ASSERT_TRUE( library.LoadFile( "/effects/one.gupvfx", &replaced ) );
            ASSERT_FALSE( replaced );
            ASSERT_TRUE( library.Contains( "fx/file/one" ) && 3 == library.Find( "fx/file/one" )->priority );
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

            vfs.UnmountArchiveByName( "ognx_test_effects" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestLineNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect definition: the classes of the shared sources live in the namespace of the OgreNext line" )
        try
        {
            ASSERT_TRUE( 1 == GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT );
            ASSERT_TRUE( CORE::CString( "OgreNext" ) == CORE::CString( GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME ) );
            PLUGINGLUE::OGRENEXT::CEffectLibrary* library = static_cast< EFFECT::CEffectLibrary* >( GUCEF_NULL );
            ASSERT_TRUE( GUCEF_NULL == library );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformEffectDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.EffectDefinitions" );

    TestLineNames();
    TestDefinitionData();
    TestDefinitionSerialization();
    TestLibrary();
    TestLibraryFiles();
}

/*-------------------------------------------------------------------------*/

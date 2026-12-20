/*
 *  assetcookerOGRENEXT_TestApp: tests of the particle scripts of the cooker of OgreNext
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextParticles.h"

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

const char* const ParticlePluginGroup = "assetcookerOGRENEXT_TestApp_Particles";

/*-------------------------------------------------------------------------*/

/** The text of the particle template whose name holds the text in small letters; empty when there is none */
CORE::CString
GetTemplateText( const CORE::CString& script, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString::StringVector lines = script.ParseElements( '\n', false );
    CORE::CString text;
    bool inside = false;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        if ( lines[ l ].StartsWith( "particle_system " ) )
            inside = lines[ l ].Lowercase().HasSubstr( name ) >= 0;
        if ( inside )
            text += lines[ l ] + "\n";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** A node with a system whose particles are triangles, beside a mesh with a morph target when asked for */
void
BuildMeshParticleScene( CAssetScene& scene, bool hasMorphTarget )
{GUCEF_TRACE;

    CAssetMaterial stone;
    stone.name = "Stone";
    scene.materials.push_back( stone );
    static const Float32 positions[ 9 ] = { -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f };
    static const Float32 uvs[ 6 ] = { 0.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.0f };
    CAssetParticleSystem chips;
    chips.name = "Chips";
    chips.maxParticles = 20;
    chips.rateOverTime = CAssetParticleCurve( 10.0f );
    chips.startLifetime = CAssetParticleCurve( 1.0f );
    chips.startSpeed = CAssetParticleCurve( 1.0f );
    chips.startSize = CAssetParticleCurve( 0.5f );
    chips.renderer.mode = PARTICLERENDER_MESH;
    chips.renderer.mesh = 0;
    chips.renderer.blendMode = PARTICLEBLEND_ALPHA;
    chips.meshParticles.facing = PARTICLEMESHFACING_VELOCITY;
    for ( UInt32 m=0; m < ( hasMorphTarget ? 2u : 1u ); ++m )
    {
        CAssetMesh mesh;
        mesh.name = 0 == m ? "Chip" : "Bent";
        CAssetSubMesh subMesh;
        subMesh.positions.assign( positions, positions + 9 );
        subMesh.uvSets[ 0 ].assign( uvs, uvs + 6 );
        for ( UInt32 i=0; i<3; ++i )
            subMesh.indices.push_back( i );
        subMesh.materialIndex = 0;
        if ( 1 == m )
        {
            CAssetMorphTarget target;
            target.name = "Bend";
            target.positionDeltas.assign( 9, 0.25f );
            subMesh.morphTargets.push_back( target );
        }
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
        CAssetParticleSystem::SMeshEntry entry;
        entry.mesh = (Int32) m;
        entry.weight = (Float32) ( m + 2 );
        chips.meshParticles.meshes.push_back( entry );
    }
    const UInt32 root = scene.AddNode( "Debris" );
    scene.particleSystems.push_back( chips );
    scene.nodes[ root ].particleSystem = 0;
    // with the morph target the mesh is also that of a node
    if ( hasMorphTarget )
        scene.nodes[ scene.AddNode( "Lying", (Int32) root ) ].mesh = 0;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformOgreNextParticleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Particles" );

    GUCEF_TESTFW_TESTCASE( "Particles: the sprite sheet renderer gets the cells that the source plays: a random or a fixed one, a row per particle, a frame curve and passes over the life" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", ParticlePluginGroup ) );
        ASSERT_TRUE( WriteTestPicture( "work/sheets/src/sheet.png", 255, 255, 255, 255 ) );
        CAssetScene scene;
        BuildSheetParticleScene( scene, "work/sheets/src/sheet.png" );
        CCookSettings settings;
        CConversionReport report;
        ASSERT_TRUE( WriteCookTestAsset( scene, "sheets", "fx/sheets.fbx", settings ) && CookTestAssets( "ogrenext", "sheets", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const CORE::CString script = ReadTestText( "work/sheets/out/" + FindCookedFile( report, "work/sheets/out", ".particle" ) );

        static const char* const names[] = { "randomcell", "fixedcell", "randomrow", "backwards", "passes" };
        for ( UInt32 n=0; n<5; ++n )
        {
            const CORE::CString text = GetTemplateText( script, names[ n ] );
            ASSERT_TRUE( text.HasSubstr( "renderer gucef_sprite_sheet" ) >= 0 && text.HasSubstr( "stacks 2" ) >= 0 && text.HasSubstr( "slices 4" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "TextureAnimator" ) < 0 && text.HasSubstr( "GucefSpriteSheet" ) < 0 );
        }
        ASSERT_TRUE( GetTemplateText( script, names[ 0 ] ).HasSubstr( "duration -1" ) >= 0 && GetTemplateText( script, names[ 0 ] ).HasSubstr( "random_offset true" ) >= 0 );
        ASSERT_TRUE( GetTemplateText( script, names[ 1 ] ).HasSubstr( "texcoord_start 5" ) >= 0 && GetTemplateText( script, names[ 1 ] ).HasSubstr( "texcoord_count 1" ) >= 0 );
        ASSERT_TRUE( GetTemplateText( script, names[ 2 ] ).HasSubstr( "random_row true" ) >= 0 && GetTemplateText( script, names[ 2 ] ).HasSubstr( "texcoord_count 4" ) >= 0 );
        ASSERT_TRUE( GetTemplateText( script, names[ 3 ] ).HasSubstr( "frame_curve 0 1 1" ) >= 0 );
        ASSERT_TRUE( GetTemplateText( script, names[ 4 ] ).HasSubstr( "duration 0.5" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    UnloadCookTestPlugins( ParticlePluginGroup );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: a mesh particle system gets the mesh renderer with the cooked mesh and its materials, the mesh is cooked although no node shows it, and a mesh with morph targets is left out with a line of the report" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", ParticlePluginGroup ) );
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            const CORE::CString folder( 0 == pass ? "meshparticles" : "morphparticles" );
            CAssetScene scene;
            BuildMeshParticleScene( scene, 1 == pass );
            CCookSettings settings;
            CConversionReport report;
            ASSERT_TRUE( WriteCookTestAsset( scene, folder, "fx/debris.fbx", settings ) && CookTestAssets( "ogrenext", folder, "out", settings, report ) );
            ASSERT_TRUE( 0 == CountReportedErrors( report ) );
            const CORE::CString out = "work/" + folder + "/out";
            const CORE::CString script = GetTemplateText( ReadTestText( out + "/" + FindCookedFile( report, out, ".particle" ) ), "chips" );
            ASSERT_TRUE( script.HasSubstr( "renderer gucef_mesh" ) >= 0 && script.HasSubstr( "facing velocity" ) >= 0 && script.HasSubstr( "renderer billboard" ) < 0 );
            // twice the corner that is the farthest from the origin
            const Int32 sizeAt = script.HasSubstr( "reference_size " );
            ASSERT_TRUE( sizeAt >= 0 && IsNearValue( (Float32) atof( script.C_String() + sizeAt + 15 ), 1.4142136f, 0.001f ) );
            const CORE::CString meshName = FindCookedFile( report, out, ".mesh" );
            ASSERT_TRUE( !meshName.IsNULLOrEmpty() && meshName.HasSubstr( "Chip" ) >= 0 );
            ASSERT_TRUE( script.HasSubstr( "mesh " + meshName + " 2 " ) >= 0 && script.HasSubstr( " materials " ) >= 0 && script.HasSubstr( "Bent" ) < 0 );
            // the materials that the script names are in the document of the materials
            const CORE::CString materials = ReadTestText( out + "/" + FindCookedFile( report, out, ".material.json" ) );
            const CORE::CString::StringVector words = script.ParseElements( ' ', false );
            CORE::CString materialName;
            for ( size_t w=0; w+1<words.size(); ++w )
                if ( "materials" == words[ w ] )
                    materialName = words[ w + 1 ].ParseElements( '\n', false )[ 0 ].Trim( true ).Trim( false );
            materialName = materialName.ReplaceChar( '"', ' ' ).Trim( true ).Trim( false );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Mesh particles: the mesh is " << meshName << ", its material " << materialName );
            ASSERT_TRUE( !materialName.IsNULLOrEmpty() && materials.HasSubstr( "\"" + materialName + "\"" ) >= 0 );
            ASSERT_TRUE( ( 1 == pass ) == ReportHasItem( report, REPORTITEM_SKIPPED, "morph" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    UnloadCookTestPlugins( ParticlePluginGroup );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

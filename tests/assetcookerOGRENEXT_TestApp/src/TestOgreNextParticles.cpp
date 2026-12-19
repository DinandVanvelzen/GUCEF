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
}

/*-------------------------------------------------------------------------*/

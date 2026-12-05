/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#include "TestPmGuiFixtures.h"
#include "TestPmGuiSkeleton.h"

using namespace GUCEF;
using namespace PmGuiTest;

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPmGuiSkeletonTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.Skeleton" );

    GUCEF_TESTFW_TESTCASE( "Module global: it is there and holds the table of texts" )
    try
    {
        PRODMANGUI::CPRODMANGuiGlobal* global = PRODMANGUI::CPRODMANGuiGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        ASSERT_TRUE( global == PRODMANGUI::CPRODMANGuiGlobal::Instance() );
        ASSERT_TRUE( "Install" == global->GetTexts().Get( PRODMANGUI::CProductTexts::TEXT_INSTALL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texts: every id has a text and a key of its own, a translation replaces by id and by key, {0} and {1} are filled in" )
    try
    {
        PRODMANGUI::CProductTexts texts;
        CORE::CString::StringSet keys;
        for ( UInt32 i=0; i<(UInt32) PRODMANGUI::CProductTexts::TEXT_COUNT; ++i )
        {
            const PRODMANGUI::CProductTexts::TTextId id = (PRODMANGUI::CProductTexts::TTextId) i;
            ASSERT_FALSE( texts.Get( id ).IsNULLOrEmpty() );
            ASSERT_TRUE( texts.Get( id ) == PRODMANGUI::CProductTexts::GetDefaultText( id ) );
            const CORE::CString key = PRODMANGUI::CProductTexts::GetKey( id );
            ASSERT_FALSE( key.IsNULLOrEmpty() );
            ASSERT_TRUE( keys.find( key ) == keys.end() );
            keys.insert( key );
        }
        ASSERT_TRUE( texts.Get( PRODMANGUI::CProductTexts::TEXT_COUNT ).IsNULLOrEmpty() );
        ASSERT_FALSE( texts.Set( PRODMANGUI::CProductTexts::TEXT_COUNT, "x" ) );

        ASSERT_TRUE( texts.Set( PRODMANGUI::CProductTexts::TEXT_PLAY, "Spielen" ) );
        ASSERT_TRUE( "Spielen" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
        ASSERT_TRUE( texts.SetByKey( "action.install", "Installieren" ) );
        ASSERT_TRUE( "Installieren" == texts.Get( PRODMANGUI::CProductTexts::TEXT_INSTALL ) );
        ASSERT_FALSE( texts.SetByKey( "no.such.key", "x" ) );

        PRODMANGUI::CProductTexts copy( texts );
        ASSERT_TRUE( "Spielen" == copy.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
        texts.Reset();
        ASSERT_TRUE( "Play" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) && "Spielen" == copy.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );

        ASSERT_TRUE( "Version 1.2, channel stable" == texts.Format( PRODMANGUI::CProductTexts::TEXT_VERSION_CHANNEL, "1.2", "stable" ) );
        ASSERT_TRUE( "Buy for $5" == texts.Format( PRODMANGUI::CProductTexts::TEXT_BUY_FOR, "$5" ) );
        ASSERT_TRUE( "a-b-a" == PRODMANGUI::CProductTexts::FormatPattern( "{0}-{1}-{0}", "a", "b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texts: the default texts are the English defaults of the shared table of gucefGUI, a language file translates them by key whichever came first, an override of an instance wins" )
    try
    {
        GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
        const CORE::CString languageBefore = strings.GetLanguage();

        PRODMANGUI::CProductTexts texts;
        // the table has the defaults after the first lookup
        ASSERT_TRUE( "Install" == texts.Get( PRODMANGUI::CProductTexts::TEXT_INSTALL ) );
        PRODMANGUI::CProductTexts::RegisterDefaultTexts();
        for ( UInt32 i=0; i<(UInt32) PRODMANGUI::CProductTexts::TEXT_COUNT; ++i )
        {
            const CORE::CString key = PRODMANGUI::CProductTexts::GetKey( (PRODMANGUI::CProductTexts::TTextId) i );
            ASSERT_TRUE( strings.HasDefaultText( "en", key ) && PRODMANGUI::CProductTexts::GetDefaultText( (PRODMANGUI::CProductTexts::TTextId) i ) == strings.GetInLanguage( "en", key ) );
        }

        // a translation of an application, loaded after the defaults are in
        GUI::CLocalizedStrings::TTextMap german;
        german[ "action.play" ] = "Spielen";
        german[ "status.version" ] = "Version {0} (deutsch)";
        ASSERT_TRUE( strings.AddTable( "de", german ) );
        ASSERT_TRUE( "Play" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
        ASSERT_TRUE( strings.SetLanguage( "de" ) );
        ASSERT_TRUE( "Spielen" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
        // what the file does not translate is English
        ASSERT_TRUE( "Install" == texts.Get( PRODMANGUI::CProductTexts::TEXT_INSTALL ) );
        ASSERT_TRUE( "Version 2.0 (deutsch)" == texts.Format( PRODMANGUI::CProductTexts::TEXT_VERSION, "2.0" ) );

        // an instance with an override keeps it in every language; one without follows the language
        PRODMANGUI::CProductTexts own;
        own.Set( PRODMANGUI::CProductTexts::TEXT_PLAY, "Los" );
        ASSERT_TRUE( "Los" == own.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) && "Spielen" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
        own.Reset();
        ASSERT_TRUE( "Spielen" == own.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );

        ASSERT_TRUE( strings.SetLanguage( "en" ) );
        ASSERT_TRUE( "Play" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );

        // the translation that was loaded stays loaded, the defaults do not replace it
        PRODMANGUI::CProductTexts::RegisterDefaultTexts();
        strings.SetLanguage( "de" );
        ASSERT_TRUE( "Spielen" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );

        strings.SetTable( "de", GUI::CLocalizedStrings::TTextMap() );
        strings.SetLanguage( languageBefore );
        ASSERT_TRUE( "Play" == texts.Get( PRODMANGUI::CProductTexts::TEXT_PLAY ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Accent colour: parsed from the text of the content pack, and for any accent the text on it, the hover fill and the bar stay readable" )
    try
    {
        PRODMANGUI::CAccentColour accent;
        ASSERT_FALSE( accent.IsSet() );
        ASSERT_TRUE( accent.SetFromText( "#3366CC" ) && accent.IsSet() );
        ASSERT_TRUE( GUI::CColour( 51, 102, 204, 255 ) == accent.GetColour() );
        ASSERT_TRUE( accent.SetFromText( "10,20,30" ) && GUI::CColour( 10, 20, 30, 255 ) == accent.GetColour() );
        ASSERT_FALSE( accent.SetFromText( "not a colour" ) );
        ASSERT_TRUE( accent.IsSet() && GUI::CColour( 10, 20, 30, 255 ) == accent.GetColour() );
        ASSERT_TRUE( accent.SetFromText( "#11223344" ) && 255 == accent.GetColour().a );
        ASSERT_TRUE( accent.SetFromText( CORE::CString::Empty ) && !accent.IsSet() );

        const Float32 white = PRODMANGUI::CAccentColour::GetContrastRatio( GUI::CColour( 0, 0, 0, 255 ), GUI::CColour( 255, 255, 255, 255 ) );
        ASSERT_TRUE( white > 20.9f && white < 21.1f );
        ASSERT_TRUE( 1.0f == PRODMANGUI::CAccentColour::GetContrastRatio( GUI::CColour( 7, 7, 7, 255 ), GUI::CColour( 7, 7, 7, 255 ) ) );

        const GUI::CColour track( 34, 37, 45, 255 );
        UInt32 checked = 0;
        for ( UInt32 r=0; r<=256; r+=32 )
        {
            for ( UInt32 g=0; g<=256; g+=32 )
            {
                for ( UInt32 b=0; b<=256; b+=32 )
                {
                    PRODMANGUI::CAccentColour sweep( GUI::CColour( (UInt8) ( r > 255 ? 255 : r ), (UInt8) ( g > 255 ? 255 : g ), (UInt8) ( b > 255 ? 255 : b ), 255 ) );
                    ++checked;
                    ASSERT_TRUE( sweep.GetTextContrast() >= PRODMANGUI::CAccentColour::MinimumTextContrast );
                    const Float32 normal = PRODMANGUI::CAccentColour::GetContrastRatio( sweep.GetColour(), sweep.GetTextColour() );
                    const Float32 hover = PRODMANGUI::CAccentColour::GetContrastRatio( sweep.GetHoverColour(), sweep.GetTextColour() );
                    const Float32 pressed = PRODMANGUI::CAccentColour::GetContrastRatio( sweep.GetPressedColour(), sweep.GetTextColour() );
                    ASSERT_TRUE( hover >= normal - 0.01f && pressed >= hover - 0.01f );
                    ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( sweep.GetBarColour( track ), track ) >= PRODMANGUI::CAccentColour::MinimumShapeContrast );
                    const GUI::CColour disabled = sweep.GetDisabledColour();
                    ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( disabled, PRODMANGUI::CAccentColour::GetReadableTextColour( disabled ) ) >= PRODMANGUI::CAccentColour::MinimumTextContrast );
                }
            }
        }
        ASSERT_TRUE( checked > 700 );
        ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( PRODMANGUI::CAccentColour::GetFocusRingColour( GUI::CColour( 24, 26, 32, 255 ) ), GUI::CColour( 24, 26, 32, 255 ) ) >= PRODMANGUI::CAccentColour::MinimumShapeContrast );
        ASSERT_TRUE( PRODMANGUI::CAccentColour::GetFocusRingColour( GUI::CColour( 240, 240, 240, 255 ) ) == GUI::CColour( 0, 0, 0, 255 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Forms and the queue model construct without a context and refuse to build without one" )
    try
    {
        PRODMANGUI::CProductActionForm action;
        PRODMANGUI::CProductStatusBarForm statusBar;
        PRODMANGUI::CProductListForm list;
        PRODMANGUI::CUpdateBannerForm banner;
        PRODMANGUI::CUpdateQueueModel queue;
        ASSERT_FALSE( action.Build() );
        ASSERT_FALSE( statusBar.Build() );
        ASSERT_FALSE( list.Build() );
        ASSERT_FALSE( banner.Build() );
        ASSERT_FALSE( action.Build( GUCEF_NULL ) );
        ASSERT_TRUE( 0 == queue.GetEntryCount() && 0 == list.GetProductCount() );
        ASSERT_TRUE( PRODMANGUI::CUpdateBannerForm::BANNER_HIDDEN == banner.GetBannerState() && !banner.IsBannerShown() );
        ASSERT_TRUE( !action.GetView().IsVisible() && !action.GetView().HasAction() );

        // the sink over a manager without a manager says so
        PRODMANGUI::CProductManagerActionSink sink;
        CORE::CString reason;
        ASSERT_FALSE( sink.Invoke( "x", PRODMAN::CProductStatus::PRODUCTACTION_PLAY, reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        // showing a folder needs no manager, an empty folder is refused
        ASSERT_FALSE( sink.OpenFolder( "x", CORE::CString::Empty, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

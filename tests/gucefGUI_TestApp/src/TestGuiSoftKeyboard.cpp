/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestInputSupport.h"
#include "gucefGUI_TestFakeSoftKeyboardWindow.h"
#include "gucefGUI_TestFakeHardwareKeyboardDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUITEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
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

namespace {

/** A context in a window with or without a platform on-screen keyboard, with an editbox, a read only editbox and a button */
struct SKeyboardScene
{
    typedef CORE::CTSharedPtr< CFakeSoftKeyboardWindow, MT::CMutex > TFakeWindowPtr;

    TFakeWindowPtr windowImpl;
    CLayerTestContext context;
    GUI::CWidget* edit;
    GUI::CWidget* readOnly;
    GUI::CWidget* button;

    explicit SKeyboardScene( bool windowHasKeyboard, TFakeWindowPtr window = TFakeWindowPtr() )
        : windowImpl( window.IsNULL() ? TFakeWindowPtr( GUCEF_NEW CFakeSoftKeyboardWindow( windowHasKeyboard ) ) : window )
        , context( GUI::TWindowContextPtr( windowImpl ) )
        , edit( GUCEF_NULL ), readOnly( GUCEF_NULL ), button( GUCEF_NULL )
    {
        GUI::CWidget* root = context.CreateWidget( "Panel", "App", GUCEF_NULL );
        root->SetProperty( "Size", "1,0 1,0" );
        edit = context.CreateWidget( "Editbox", "Name", root );
        edit->SetProperty( "Position", "0,10 0,10" );
        edit->SetProperty( "Size", "0,300 0,24" );
        readOnly = context.CreateWidget( "Editbox", "Fixed", root );
        readOnly->SetProperty( "Position", "0,10 0,40" );
        readOnly->SetProperty( "Size", "0,300 0,24" );
        readOnly->SetBoolProperty( GUI::EWidgetProperty_ReadOnly, true );
        button = context.CreateWidget( "Button", "Go", root );
        button->SetProperty( "Position", "0,10 0,70" );
        button->SetProperty( "Size", "0,100 0,24" );
        context.ShowRoot( root, false );
    }

    CFakeSoftKeyboardWindow& Window( void ) { return *windowImpl.GetPointerAlways(); }

    /** Whether the built in keyboard exists and is shown */
    bool BuiltinShown( void ) const
    {
        GUI::COnScreenKeyboardForm* form = context.GetBuiltinSoftKeyboard();
        return GUCEF_NULL != form && form->IsVisible();
    }

    private:

    SKeyboardScene( const SKeyboardScene& src );
    SKeyboardScene& operator=( const SKeyboardScene& src );
};

/** Puts a driver in the input controller that says whether a hardware keyboard is attached, and takes it out again */
struct SHardwareKeyboardScope
{
    INPUT::CInputController& controller;
    CORE::CString previousDefault;
    INPUT::TInputDriverPtr driverPtr;
    CFakeHardwareKeyboardDriver* driver;

    SHardwareKeyboardScope( void )
        : controller( INPUT::CInputGlobal::Instance()->GetInputController() )
        , previousDefault( controller.GetDefaultDriver() )
        , driverPtr( GUCEF_NEW CFakeHardwareKeyboardDriver() )
        , driver( static_cast< CFakeHardwareKeyboardDriver* >( driverPtr.GetPointerAlways() ) )
    {
        controller.RegisterDriver( driverPtr );
    }

    ~SHardwareKeyboardScope()
    {
        controller.UnregisterDriver( driverPtr->GetName() );
        controller.SetDefaultDriver( previousDefault );
    }

    private:

    SHardwareKeyboardScope( const SHardwareKeyboardScope& src );
    SHardwareKeyboardScope& operator=( const SHardwareKeyboardScope& src );
};

}

/*-------------------------------------------------------------------------*/

void
PerformGuiSoftKeyboardTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.SoftKeyboard" );

    GUCEF_TESTFW_TESTCASE( "Preference: the keyboard of gucefGUI comes first and the one of the platform second, and the order can be set from a list of names" )
    try
    {
        SKeyboardScene scene( true );
        const GUI::CGUIContext::TSoftKeyboardKindVector& preference = scene.context.GetSoftKeyboardPreference();
        ASSERT_TRUE( 2 == preference.size() && GUI::SOFTKEYBOARD_BUILTIN == preference[ 0 ] && GUI::SOFTKEYBOARD_PLATFORM == preference[ 1 ] );
        ASSERT_TRUE( "Builtin;Platform" == scene.context.GetSoftKeyboardPreferenceAsString() );

        ASSERT_TRUE( scene.context.SetSoftKeyboardPreference( " platform ; BUILTIN" ) );
        ASSERT_TRUE( "Platform;Builtin" == scene.context.GetSoftKeyboardPreferenceAsString() );

        // a list that is not understood changes nothing
        ASSERT_FALSE( scene.context.SetSoftKeyboardPreference( "Platform;Holographic" ) );
        ASSERT_FALSE( scene.context.SetSoftKeyboardPreference( "" ) );
        ASSERT_TRUE( "Platform;Builtin" == scene.context.GetSoftKeyboardPreferenceAsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Show: by default the keyboard of gucefGUI is used, also where the window has one of the platform" )
    try
    {
        SKeyboardScene scene( true );
        ASSERT_FALSE( scene.BuiltinShown() );
        ASSERT_TRUE( scene.context.ShowSoftKeyboard() );
        ASSERT_TRUE( scene.BuiltinShown() );
        ASSERT_TRUE( 0 == scene.Window().showCount );

        ASSERT_TRUE( scene.context.HideSoftKeyboard() );
        ASSERT_FALSE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Show: with the platform first the keyboard of the window is used, and the one of gucefGUI only where the window has none" )
    try
    {
        SKeyboardScene withPlatform( true );
        ASSERT_TRUE( withPlatform.context.SetSoftKeyboardPreference( "Platform;Builtin" ) );
        ASSERT_TRUE( withPlatform.context.ShowSoftKeyboard() );
        ASSERT_TRUE( 1 == withPlatform.Window().showCount );
        ASSERT_TRUE( GUCEF_NULL == withPlatform.context.GetBuiltinSoftKeyboard() );

        SKeyboardScene withoutPlatform( false );
        ASSERT_TRUE( withoutPlatform.context.SetSoftKeyboardPreference( "Platform;Builtin" ) );
        ASSERT_TRUE( withoutPlatform.context.ShowSoftKeyboard() );
        ASSERT_TRUE( 0 == withoutPlatform.Window().showCount );
        ASSERT_TRUE( withoutPlatform.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Show: a preference that lists only the platform shows nothing in a window that has none" )
    try
    {
        SKeyboardScene scene( false );
        ASSERT_TRUE( scene.context.SetSoftKeyboardPreference( "Platform" ) );
        ASSERT_FALSE( scene.context.ShowSoftKeyboard() );
        ASSERT_FALSE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Focus: in a window of a device without keyboard the keyboard is shown for a widget that can be typed in and hidden for one that cannot" )
    try
    {
        SHardwareKeyboardScope keyboards;
        SKeyboardScene scene( true );

        ASSERT_FALSE( scene.edit->IsReadOnly() );
        ASSERT_TRUE( scene.readOnly->IsReadOnly() );
        ASSERT_TRUE( scene.button->IsReadOnly() );

        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.BuiltinShown() );

        ASSERT_TRUE( scene.context.SetFocus( scene.button ) );
        ASSERT_FALSE( scene.BuiltinShown() );

        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.BuiltinShown() );

        ASSERT_TRUE( scene.context.SetFocus( scene.readOnly ) );
        ASSERT_FALSE( scene.BuiltinShown() );

        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.context.SetFocus( GUCEF_NULL ) );
        ASSERT_FALSE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Focus: a window of a desktop shows no keyboard by itself, the application can ask for it or switch the following on" )
    try
    {
        SHardwareKeyboardScope keyboards;
        SKeyboardScene scene( false );

        ASSERT_TRUE( GUI::SOFTKEYBOARDFOLLOW_AUTO == scene.context.GetSoftKeyboardFollowMode() );
        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_FALSE( scene.BuiltinShown() );

        ASSERT_TRUE( scene.context.ShowSoftKeyboard() );
        ASSERT_TRUE( scene.BuiltinShown() );
        ASSERT_TRUE( scene.context.HideSoftKeyboard() );

        scene.context.SetSoftKeyboardFollowMode( GUI::SOFTKEYBOARDFOLLOW_ALWAYS );
        ASSERT_TRUE( scene.context.SetFocus( scene.button ) );
        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Focus: with the following switched off a device without keyboard shows none by itself, and the application can still ask for one" )
    try
    {
        SHardwareKeyboardScope keyboards;
        SKeyboardScene scene( true );
        scene.context.SetSoftKeyboardFollowMode( GUI::SOFTKEYBOARDFOLLOW_NEVER );

        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_FALSE( scene.BuiltinShown() );
        ASSERT_TRUE( scene.context.ShowSoftKeyboard() );
        ASSERT_TRUE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hardware keyboard: it holds back the keyboard that follows the focus, not the one the application asks for" )
    try
    {
        SHardwareKeyboardScope keyboards;
        SKeyboardScene scene( true );

        keyboards.driver->hardwareKeyboard = true;
        ASSERT_TRUE( keyboards.controller.HasHardwareKeyboard() );
        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_FALSE( scene.BuiltinShown() );

        // someone bound a key to it: it shows, a keyboard is attached or not
        ASSERT_TRUE( scene.context.ShowSoftKeyboard() );
        ASSERT_TRUE( scene.BuiltinShown() );
        ASSERT_TRUE( scene.context.HideSoftKeyboard() );

        // the application decides that the keyboard that follows the focus shows with a hardware keyboard too
        scene.context.SetSoftKeyboardWithHardwareKeyboard( true );
        ASSERT_TRUE( scene.context.SetFocus( scene.button ) );
        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.BuiltinShown() );

        // a keyboard that is detached again: the default applies again
        scene.context.SetSoftKeyboardWithHardwareKeyboard( false );
        keyboards.driver->hardwareKeyboard = false;
        ASSERT_FALSE( keyboards.controller.HasHardwareKeyboard() );
        ASSERT_TRUE( scene.context.SetFocus( scene.button ) );
        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Focus: a platform keyboard that follows the focus is shown and hidden through the window" )
    try
    {
        SHardwareKeyboardScope keyboards;
        SKeyboardScene scene( true );
        ASSERT_TRUE( scene.context.SetSoftKeyboardPreference( "Platform" ) );

        ASSERT_TRUE( scene.context.SetFocus( scene.edit ) );
        ASSERT_TRUE( 1 == scene.Window().showCount );
        ASSERT_TRUE( scene.context.SetFocus( scene.button ) );
        ASSERT_TRUE( 1 == scene.Window().hideCount );
        ASSERT_FALSE( scene.BuiltinShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

/** A field at a given place of a screen */
class CColourScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* holder;
    GUI::CColourFieldForm form;

    CColourScene( Int32 x = 20, Int32 y = 20, bool alpha = false )
        : contextPtr( CreateFormContext() )
        , context( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() )
        , holder( GUCEF_NULL )
        , form()
    {
        context->SetLogicalResolution( 640, 480 );
        GUI::CWidget* screen = MakeScreen( context );
        holder = context->CreateWidget( "Panel", "Holder", screen );
        holder->SetProperty( "Position", "0," + CORE::Int32ToString( x ) + " 0," + CORE::Int32ToString( y ) );
        holder->SetProperty( "Size", "0,220 0,32" );
        form.SetAlphaEnabled( alpha );
        form.Build( holder );
        context->RenderFrame( 16 );
    }

    GUI::CWidget* Line( void )
    {
        return form.GetWidget( "Value" );
    }
};

CORE::CString
Text( GUI::CWidget* widget )
{
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString( "<no widget>" );
}

GUI::CColour
LastColour( const CEventRecorder& recorder )
{
    GUI::CColourFieldForm::TColourEventData* data = recorder.Last< GUI::CColourFieldForm::TColourEventData >();
    return GUCEF_NULL != data ? data->GetData() : GUI::CColour( 1, 2, 3, 4 );
}

/** A scene of the field with its popup open, with alpha */
class CColourFormScene : public CFormScene
{
    public:

    GUI::CColourFieldForm form;

    explicit CColourFormScene( GUI::CGUIContext* context ) : CFormScene(), form()
    {
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* holder = context->CreateWidget( "Panel", "Holder", screen );
        holder->SetProperty( "Position", "0,20 0,20" );
        holder->SetProperty( "Size", "0,300 0,56" );      // a row high enough for the font at twice its size too
        form.SetAlphaEnabled( true );
        form.Build( holder );
        form.SetColour( GUI::CColour( 200, 100, 50, 128 ) );
        context->FlushChanges();
        form.OpenPopup();
        context->FlushChanges();
    }

    virtual ~CColourFormScene()
    {
        form.ClosePopup();
    }
};

CFormScene*
BuildColourScene( GUI::CGUIContext* context )
{
    return new CColourFormScene( context );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiColourFieldFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.ColourFieldForm" );

    GUCEF_TESTFW_TESTCASE( "ColourField: A colour that is set shows as text, with alpha when it has alpha, and notifies nothing" )
    try
    {
        CColourScene scene;
        CEventRecorder changed( &scene.form, GUI::CColourFieldForm::ColourChangedEvent );
        CEventRecorder committed( &scene.form, GUI::CColourFieldForm::ColourCommittedEvent );
        ASSERT_TRUE( HasWidget( scene.form, "Swatch" ) && HasWidget( scene.form, "SwatchArt" ) && HasWidget( scene.form, "Value" ) );
        ASSERT_TRUE( "255,255,255" == Text( scene.Line() ) && !scene.form.IsAlphaEnabled() );

        scene.form.SetColour( GUI::CColour( 10, 20, 30, 40 ) );
        ASSERT_TRUE( "10,20,30" == Text( scene.Line() ) && "10,20,30" == scene.form.GetColourText() && "#0a141e" == scene.form.GetColourHexText() );
        ASSERT_TRUE( 255 == scene.form.GetColour().a );
        scene.form.SetAlphaEnabled( true );
        scene.form.SetColour( GUI::CColour( 10, 20, 30, 40 ) );
        ASSERT_TRUE( "10,20,30,40" == Text( scene.Line() ) && "#0a141e28" == scene.form.GetColourHexText() );
        ASSERT_TRUE( 0 == changed.count && 0 == committed.count );

        // the swatch is drawn: over a checker while the colour lets light through
        scene.context->RenderFrame( 16 );
        GUI::CDrawSurface* art = static_cast< GUI::CDrawSurface* >( scene.form.GetWidget( "SwatchArt" ) );
        ASSERT_TRUE( art->GetCommands().size() > 3 && art->GetCommands().back().colour == GUI::CColour( 10, 20, 30, 40 ) );
        scene.form.SetColour( GUI::CColour( 10, 20, 30, 255 ) );
        ASSERT_TRUE( 1 == art->GetCommands().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ColourField: A text that is confirmed changes and commits the colour; a text that is no colour is refused" )
    try
    {
        CColourScene scene;
        CEventRecorder changed( &scene.form, GUI::CColourFieldForm::ColourChangedEvent );
        CEventRecorder committed( &scene.form, GUI::CColourFieldForm::ColourCommittedEvent );

        TypeInto( scene.context, scene.Line(), "10,20,30", true );
        ASSERT_TRUE( 1 == changed.count && 1 == committed.count );
        ASSERT_TRUE( LastColour( committed ) == GUI::CColour( 10, 20, 30, 255 ) && scene.form.GetColour() == GUI::CColour( 10, 20, 30, 255 ) );

        // typing without confirming changes nothing; leaving the line confirms
        TypeInto( scene.context, scene.Line(), "#ff8000", false );
        ASSERT_TRUE( 1 == changed.count );
        scene.context->SetFocus( GUCEF_NULL );
        ASSERT_TRUE( 2 == changed.count && 2 == committed.count && "255,128,0" == Text( scene.Line() ) );

        // the same colour again is no change
        TypeInto( scene.context, scene.Line(), "#FF8000", true );
        ASSERT_TRUE( 2 == changed.count && 2 == committed.count && "255,128,0" == Text( scene.Line() ) );

        // no colour: the colour that was comes back
        TypeInto( scene.context, scene.Line(), "300,0,0", true );
        ASSERT_TRUE( 2 == changed.count && "255,128,0" == Text( scene.Line() ) );
        CORE::CString problem;
        ASSERT_FALSE( scene.form.EnterColourText( "red", &problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );

        // alpha of a text is ignored without alpha, and taken with it
        ASSERT_TRUE( scene.form.EnterColourText( "1,2,3,4" ) && scene.form.GetColour() == GUI::CColour( 1, 2, 3, 255 ) && 3 == changed.count );
        scene.form.SetAlphaEnabled( true );
        ASSERT_TRUE( scene.form.EnterColourText( "#01020304" ) && scene.form.GetColour() == GUI::CColour( 1, 2, 3, 4 ) && "1,2,3,4" == Text( scene.Line() ) );
        ASSERT_TRUE( 4 == changed.count && 4 == committed.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ColourField: The popup changes live with its sliders, spinners and hex line, and commits once when it closes" )
    try
    {
        CColourScene scene;
        scene.form.SetColour( GUI::CColour( 0, 0, 0 ) );
        CEventRecorder changed( &scene.form, GUI::CColourFieldForm::ColourChangedEvent );
        CEventRecorder committed( &scene.form, GUI::CColourFieldForm::ColourCommittedEvent );
        ASSERT_FALSE( scene.form.IsPopupOpen() );
        ASSERT_TRUE( GUCEF_NULL == scene.form.GetPopupWidget( "RedSlider" ) );

        ClickWidget( scene.context, scene.form.GetWidget( "Swatch" ) );
        scene.context->RenderFrame( 600 );
        ASSERT_TRUE( scene.form.IsPopupOpen() && GUCEF_NULL != scene.context->GetPopup() );
        ASSERT_TRUE( GUCEF_NULL != scene.form.GetPopupWidget( "RedSlider" ) && GUCEF_NULL == scene.form.GetPopupWidget( "AlphaSlider" ) );

        // a drag along the red slider changes the colour while it is held
        GUI::CWidget* slider = scene.form.GetPopupWidget( "RedSlider" );
        scene.context->FlushChanges();
        const GUI::CRect rect = slider->GetRect();
        const Int32 y = rect.top + rect.height / 2;
        scene.context->InjectMouseMove( rect.left + rect.width / 2, y );
        scene.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        const UInt32 afterPress = changed.count;
        ASSERT_TRUE( afterPress >= 1 && scene.form.GetColour().r > 100 && scene.form.GetColour().r < 160 );
        scene.context->InjectMouseMove( rect.Right() + 40, y );
        ASSERT_TRUE( changed.count > afterPress && 255 == scene.form.GetColour().r );
        scene.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 0 == committed.count && "255,0,0" == Text( scene.Line() ) );
        ASSERT_TRUE( 255 == scene.form.GetPopupWidget( "RedSpinner" )->GetIntProperty( GUI::EWidgetProperty_Value ) );
        ASSERT_TRUE( "#ff0000" == Text( scene.form.GetPopupWidget( "Hex" ) ) );

        // the spinner of green, and the hex line
        ASSERT_TRUE( scene.form.GetPopupWidget( "GreenSpinner" )->ChangeValueByUser( GUI::EWidgetProperty_Value, "100" ) );
        ASSERT_TRUE( scene.form.GetColour() == GUI::CColour( 255, 100, 0 ) );
        ASSERT_TRUE( 100 == scene.form.GetPopupWidget( "GreenSlider" )->GetIntProperty( GUI::EWidgetProperty_Value ) );
        TypeInto( scene.context, scene.form.GetPopupWidget( "Hex" ), "#102030", true );
        ASSERT_TRUE( scene.form.GetColour() == GUI::CColour( 16, 32, 48 ) && "16,32,48" == Text( scene.Line() ) );
        ASSERT_TRUE( 48 == scene.form.GetPopupWidget( "BlueSlider" )->GetIntProperty( GUI::EWidgetProperty_Value ) );
        ASSERT_TRUE( 0 == committed.count );

        // Done closes: one commit with the colour
        scene.context->RenderFrame( 600 );
        ClickWidget( scene.context, scene.form.GetPopupWidget( "Done" ) );
        ASSERT_FALSE( scene.form.IsPopupOpen() );
        ASSERT_TRUE( 1 == committed.count && LastColour( committed ) == GUI::CColour( 16, 32, 48 ) );

        // opened and closed without a change: nothing
        ASSERT_TRUE( scene.form.OpenPopup() );
        ASSERT_TRUE( scene.form.ClosePopup() );
        ASSERT_FALSE( scene.form.ClosePopup() );
        ASSERT_TRUE( 1 == committed.count );

        // a click outside closes and commits, and so does Escape
        ASSERT_TRUE( scene.form.OpenPopup() );
        scene.form.GetPopupWidget( "RedSpinner" )->ChangeValueByUser( GUI::EWidgetProperty_Value, "7" );
        scene.context->RenderFrame( 600 );
        ClickAt( scene.context, 620, 460 );
        ASSERT_FALSE( scene.form.IsPopupOpen() );
        ASSERT_TRUE( 2 == committed.count );
        ASSERT_TRUE( scene.form.OpenPopup() );
        scene.form.GetPopupWidget( "RedSpinner" )->ChangeValueByUser( GUI::EWidgetProperty_Value, "8" );
        PressKey( scene.context, INPUT::KEYCODE_ESCAPE );
        ASSERT_FALSE( scene.form.IsPopupOpen() );
        ASSERT_TRUE( 3 == committed.count && LastColour( committed ) == GUI::CColour( 8, 32, 48 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ColourField: With alpha the popup has a row for it; the popup stays on the screen; a field goes with its popup open" )
    try
    {
        CColourScene scene( 600, 440, true );
        CEventRecorder committed( &scene.form, GUI::CColourFieldForm::ColourCommittedEvent );
        ASSERT_TRUE( scene.form.OpenPopup() );
        scene.context->RenderFrame( 16 );
        ASSERT_TRUE( GUCEF_NULL != scene.form.GetPopupWidget( "AlphaSlider" ) );
        scene.form.GetPopupWidget( "AlphaSpinner" )->ChangeValueByUser( GUI::EWidgetProperty_Value, "64" );
        ASSERT_TRUE( 64 == scene.form.GetColour().a );

        // the field is in the lower right corner: the popup is above it and not past the edges
        const GUI::CRect popup = scene.context->GetPopup()->GetRect();
        ASSERT_TRUE( popup.left >= 0 && popup.top >= 0 && popup.Right() <= 640 && popup.Bottom() <= 480 );
        ASSERT_TRUE( popup.Bottom() <= 440 );

        // taking alpha away closes the popup, which commits the change
        scene.form.SetAlphaEnabled( false );
        ASSERT_TRUE( !scene.form.IsPopupOpen() && 255 == scene.form.GetColour().a && 1 == committed.count );

        {
            GUI::CWidget* other = scene.context->CreateWidget( "Panel", "Other", scene.holder->GetParentWidget() );
            other->SetProperty( "Size", "0,200 0,32" );
            GUI::CColourFieldForm second;
            ASSERT_TRUE( second.Build( other ) && second.OpenPopup() );
            scene.context->RenderFrame( 16 );
        }
        ASSERT_TRUE( GUCEF_NULL == scene.context->GetPopup() );
        scene.context->RenderFrame( 16 );
        ASSERT_FALSE( scene.form.Build( GUCEF_NULL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormRenderTests( "colour field", &BuildColourScene );
    RunFormLintBaseline( "ColourField", &BuildColourScene );
}

/*-------------------------------------------------------------------------*/

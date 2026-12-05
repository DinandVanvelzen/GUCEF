/*
 *  AssetWorkbenchLib: the test strip of the rig, as a form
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

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#include "AssetWorkbenchLib_CRigTestStripForm.h"

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CRigTestStripForm::SettingsChangedEvent = "GUCEF::ASSETWORKBENCH::CRigTestStripForm::SettingsChangedEvent";
const CORE::CEvent CRigTestStripForm::ResetRequestedEvent = "GUCEF::ASSETWORKBENCH::CRigTestStripForm::ResetRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
RowSize( Int32 height )
{
    return "1,0 0," + CORE::Int32ToString( height );
}

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddLabel( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, Int32 height )
{
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( parent, "Label", name, "0,0 0,0", RowSize( height ) );
    Set( label, GUI::EWidgetProperty_Text, text );
    Set( label, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return label;
}

/** A row with a name at the left, a slider in the middle and what the slider says at the right */
void
AddSlider( CORE::CDataNode& parent, const CORE::CString& label, const CORE::CString& name, const char* minimum, const char* maximum, const CORE::CString& tooltip )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", name + "Row", "0,0 0,0", RowSize( 28 ) );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *row, "Label", name + "Label", "0,0 0,0", "0,72 1,0" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( text, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* slider = GUI::CFormLayout::AddWidgetNode( *row, "Slider", name, "0,76 0,2", "1,-148 1,-4" );
    Set( slider, GUI::EWidgetProperty_Min, minimum );
    Set( slider, GUI::EWidgetProperty_Max, maximum );
    Set( slider, GUI::EWidgetProperty_Step, "1" );
    Set( slider, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* value = GUI::CFormLayout::AddWidgetNode( *row, "Label", name + "Value", "1,-68 0,0", "0,68 1,0" );
    Set( value, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( value, GUI::EWidgetProperty_HTextAlign, "Right" );
    Set( value, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, const char* position, const char* size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    Set( button, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return button;
}

void
SetText( GUI::CWidget* widget, const CORE::CString& text )
{
    if ( GUCEF_NULL != widget && widget->GetProperty( GUI::EWidgetProperty_Text ) != text )
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
}

void
SetSliderValue( GUI::CWidget* widget, Float32 value )
{
    if ( GUCEF_NULL != widget && (Int32) floorf( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) + 0.5f ) != (Int32) floorf( value + 0.5f ) )
        widget->SetProperty( GUI::EWidgetProperty_Value, CORE::Int32ToString( (Int32) floorf( value + 0.5f ) ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigTestStripForm::RegisterEvents( void )
{GUCEF_TRACE;

    SettingsChangedEvent.Initialize();
    ResetRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigTestStripForm::CRigTestStripForm( void )
    : GUI::CFormEx()
    , m_settings()
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigTestStripForm::CRigTestStripForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_settings()
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigTestStripForm::~CRigTestStripForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigTestStripForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( layout, "VBox", "Content", "0,0 0,0", "1,0 1,0" );
    Set( content, GUI::EWidgetProperty_Spacing, "2" );
    CORE::CDataNode* title = AddLabel( *content, "Title", "Test the deformation", 22 );
    Set( title, GUI::EWidgetProperty_Tooltip, "Bends the selected bone to see how the mesh follows. Nothing of it is saved" );
    CORE::CDataNode* chain = GUI::CFormLayout::AddWidgetNode( *content, "Checkbox", "Chain", "0,0 0,0", RowSize( 24 ) );
    Set( chain, GUI::EWidgetProperty_Text, "The whole chain below it" );
    Set( chain, GUI::EWidgetProperty_Tooltip, "On: the bend and twist are spread over the selected joint and the chain below it (a curl). Off: the joint alone" );
    AddSlider( *content, "Bend", "Bend", "-90", "90", "degrees about the side axis of the bone; positive lifts" );
    AddSlider( *content, "Twist", "Twist", "-90", "90", "degrees about the axis of the bone" );
    AddSlider( *content, "Stretch", "Stretch", "50", "200", "percent along the bone" );
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "ResetRow", "0,0 0,0", RowSize( 28 ) );
    AddButton( *row, "Reset", "Reset pose", "0,0 0,0", "1,0 1,0", "Every bone back in its rest pose" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback valueCallback( this, &CRigTestStripForm::OnValueChanged );
    const char* const fields[ 4 ] = { "Chain", "Bend", "Twist", "Stretch" };
    for ( UInt32 i=0; i<4; ++i )
    {
        GUI::CWidget* widget = GetWidget( fields[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, valueCallback );
    }
    TEventCallback buttonCallback( this, &CRigTestStripForm::OnButtonActivated );
    GUI::CWidget* reset = GetWidget( "Reset" );
    if ( GUCEF_NULL != reset )
        SubscribeTo( reset, GUI::CWidget::ActivatedEvent, buttonCallback );
    ShowSettings();
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::ShowSettings( void )
{GUCEF_TRACE;

    m_showing = true;
    SetSliderValue( GetWidget( "Bend" ), m_settings.bendDegrees );
    SetSliderValue( GetWidget( "Twist" ), m_settings.twistDegrees );
    SetSliderValue( GetWidget( "Stretch" ), m_settings.stretch * 100.0f );
    GUI::CWidget* chain = GetWidget( "Chain" );
    if ( GUCEF_NULL != chain && chain->GetBoolProperty( GUI::EWidgetProperty_Checked ) != m_settings.wholeChain )
        chain->SetBoolProperty( GUI::EWidgetProperty_Checked, m_settings.wholeChain );
    SetText( GetWidget( "BendValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.bendDegrees, 0 ) + " deg" );
    SetText( GetWidget( "TwistValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.twistDegrees, 0 ) + " deg" );
    SetText( GetWidget( "StretchValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.stretch, 2 ) + " x" );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::SetSettings( const CRigPoseTester::SSettings& settings )
{GUCEF_TRACE;

    if ( settings.wholeChain == m_settings.wholeChain && settings.bendDegrees == m_settings.bendDegrees &&
         settings.twistDegrees == m_settings.twistDegrees && settings.stretch == m_settings.stretch )
        return;
    m_settings = settings;
    ShowSettings();
}

/*-------------------------------------------------------------------------*/

const CRigPoseTester::SSettings&
CRigTestStripForm::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    CRigPoseTester::SSettings settings = m_settings;
    GUI::CWidget* widget = GetWidget( "Chain" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.wholeChain = widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
    widget = GetWidget( "Bend" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.bendDegrees = floorf( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) + 0.5f );
    widget = GetWidget( "Twist" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.twistDegrees = floorf( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) + 0.5f );
    widget = GetWidget( "Stretch" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.stretch = floorf( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) + 0.5f ) / 100.0f;
    settings.Clamp();
    if ( settings.wholeChain == m_settings.wholeChain && settings.bendDegrees == m_settings.bendDegrees &&
         settings.twistDegrees == m_settings.twistDegrees && settings.stretch == m_settings.stretch )
        return;
    m_settings = settings;
    ShowSettings();
    NotifyObservers( SettingsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PressReset();
}

/*-------------------------------------------------------------------------*/

void
CRigTestStripForm::PressReset( void )
{GUCEF_TRACE;

    m_settings.bendDegrees = 0.0f;
    m_settings.twistDegrees = 0.0f;
    m_settings.stretch = 1.0f;
    ShowSettings();
    NotifyObservers( ResetRequestedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CRigTestStripForm::SetOptionValue( const CORE::CString& option, const CORE::CString& value )
{GUCEF_TRACE;

    CRigPoseTester::SSettings settings = m_settings;
    if ( "bend" == option )
        settings.bendDegrees = CORE::StringToFloat( value, 0.0f );
    else if ( "twist" == option )
        settings.twistDegrees = CORE::StringToFloat( value, 0.0f );
    else if ( "stretch" == option )
        settings.stretch = CORE::StringToFloat( value, 1.0f );
    else if ( "chain" == option && ( "on" == value || "off" == value ) )
        settings.wholeChain = "on" == value;
    else
        return false;
    settings.Clamp();
    m_settings = settings;
    ShowSettings();
    NotifyObservers( SettingsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigTestStripForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CRigTestStripForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

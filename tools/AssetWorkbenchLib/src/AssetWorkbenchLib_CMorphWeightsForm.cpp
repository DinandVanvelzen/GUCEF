/*
 *  AssetWorkbenchLib: the morph weights form: a slider per morph target of the model shown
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "AssetWorkbenchLib_CMorphWeightsForm.h"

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

const CORE::CEvent CMorphWeightsForm::WeightChangedEvent = "GUCEF::ASSETWORKBENCH::CMorphWeightsForm::WeightChangedEvent";
const CORE::CEvent CMorphWeightsForm::ResetRequestedEvent = "GUCEF::ASSETWORKBENCH::CMorphWeightsForm::ResetRequestedEvent";
const CORE::CEvent CMorphWeightsForm::CloseRequestedEvent = "GUCEF::ASSETWORKBENCH::CMorphWeightsForm::CloseRequestedEvent";

const Float32 CMorphWeightsForm::NormalMinimum = 0.0f;
const Float32 CMorphWeightsForm::NormalMaximum = 1.0f;
const Float32 CMorphWeightsForm::ExtendedMinimum = -1.0f;
const Float32 CMorphWeightsForm::ExtendedMaximum = 2.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The height of the rows of buttons at the bottom, which stay in view while the rows scroll */
const Int32 ButtonRowHeight = 32;
const Int32 ExtendedRowHeight = 28;
const Int32 MinimumRowHeight = 28;

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddLabel( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, Int32 height, bool wrap )
{
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( parent, "Label", name, "0,0 0,0", "1,0 0," + CORE::Int32ToString( height ) );
    Set( label, GUI::EWidgetProperty_Text, text );
    Set( label, GUI::EWidgetProperty_VTextAlign, wrap ? "Top" : "Center" );
    Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    if ( wrap )
        Set( label, GUI::EWidgetProperty_WordWrap, "true" );
    return label;
}

/** Two decimals are what a slider shows */
CORE::CString
Number( Float32 value )
{
    const Int32 hundredths = (Int32) ( value * 100.0f + ( value < 0.0f ? -0.5f : 0.5f ) );
    CORE::CString text = CORE::Int32ToString( hundredths / 100 );
    Int32 rest = hundredths % 100;
    if ( rest < 0 )
        rest = -rest;
    if ( hundredths < 0 && hundredths > -100 )
        text = "-0";
    return text + "." + ( rest < 10 ? "0" : "" ) + CORE::Int32ToString( rest );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMorphWeightsForm::SRow::SRow( void )
    : name()
    , panel( GUCEF_NULL )
    , label( GUCEF_NULL )
    , slider( GUCEF_NULL )
    , value( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::RegisterEvents( void )
{GUCEF_TRACE;

    WeightChangedEvent.Initialize();
    ResetRequestedEvent.Initialize();
    CloseRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CMorphWeightsForm::CMorphWeightsForm( void )
    : GUI::CFormEx()
    , m_rows()
    , m_generation( 0 )
    , m_showing( false )
    , m_editable( true )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CMorphWeightsForm::CMorphWeightsForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_rows()
    , m_generation( 0 )
    , m_showing( false )
    , m_editable( true )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CMorphWeightsForm::~CMorphWeightsForm()
{GUCEF_TRACE;

    ClearRows();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMorphWeightsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CMorphWeightsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    const Int32 bottom = ButtonRowHeight + ExtendedRowHeight + 16;
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "MorphWeightsRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* scroll = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "MorphWeights", "0,0 0,0", "1,0 1,-" + CORE::Int32ToString( bottom ) );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    Set( content, GUI::EWidgetProperty_Padding, "8" );
    Set( content, GUI::EWidgetProperty_Spacing, "6" );
    Set( content, GUI::EWidgetProperty_AutoHeight, "true" );

    CORE::CDataNode* title = AddLabel( *content, "Title", "Morph weights", 26, false );
    Set( title, GUI::EWidgetProperty_Tooltip, "How far each morph target of the model is applied: 0 is the rest shape, 1 the full target" );
    CORE::CDataNode* rows = GUI::CFormLayout::AddWidgetNode( *content, "VBox", "Rows", "0,0 0,0", "1,0 0,0" );
    Set( rows, GUI::EWidgetProperty_Spacing, "4" );
    Set( rows, GUI::EWidgetProperty_AutoHeight, "true" );
    AddLabel( *content, "Status", CORE::CString::Empty, 44, true );

    const CORE::CString extendedPosition = "0,8 1,-" + CORE::Int32ToString( ButtonRowHeight + ExtendedRowHeight + 8 );
    CORE::CDataNode* extended = GUI::CFormLayout::AddWidgetNode( *root, "Checkbox", "ExtendedRange", extendedPosition, "1,-16 0," + CORE::Int32ToString( ExtendedRowHeight ) );
    Set( extended, GUI::EWidgetProperty_Text, "Extended range (-1 to 2)" );
    Set( extended, GUI::EWidgetProperty_Tooltip, "Lets the sliders go from -1 to 2: a target pushed beyond its full shape, or the opposite way" );

    const CORE::CString buttonsPosition = "0,8 1,-" + CORE::Int32ToString( ButtonRowHeight + 4 );
    CORE::CDataNode* buttons = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ButtonRow", buttonsPosition, "1,-16 0," + CORE::Int32ToString( ButtonRowHeight ) );
    CORE::CDataNode* reset = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "Reset", "0,0 0,0", "0.5,-4 1,0" );
    Set( reset, GUI::EWidgetProperty_Text, "Reset" );
    Set( reset, GUI::EWidgetProperty_Tooltip, "Puts every weight back to 0: the rest shape of the model" );
    CORE::CDataNode* close = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "Close", "0.5,4 0,0", "0.5,-5 1,0" );
    Set( close, GUI::EWidgetProperty_Text, "Close" );
    Set( close, GUI::EWidgetProperty_Tooltip, "Closes the form; the weights stay as they are" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CMorphWeightsForm::OnButtonActivated );
    const char* const buttons[ 2 ] = { "Reset", "Close" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CWidget* extended = GetWidget( "ExtendedRange" );
    if ( GUCEF_NULL != extended )
    {
        TEventCallback rangeCallback( this, &CMorphWeightsForm::OnRangeChanged );
        SubscribeTo( extended, GUI::CWidget::ValueChangedEvent, rangeCallback );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CMorphWeightsForm::GetRowHeight( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* title = GetWidget( "Title" );
    if ( GUCEF_NULL == context || GUCEF_NULL == title )
        return MinimumRowHeight;
    const Int32 height = context->GetLineHeight( title->GetPropertyRef( GUI::EWidgetProperty_Font ) ) + 10;
    return height > MinimumRowHeight ? height : MinimumRowHeight;
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::ClearRows( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        if ( GUCEF_NULL != m_rows[ r ].slider )
            UnsubscribeFrom( m_rows[ r ].slider );
        if ( GUCEF_NULL != context && GUCEF_NULL != m_rows[ r ].panel )
            context->DestroyWidget( m_rows[ r ].panel );
    }
    m_rows.clear();
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::SetWeights( const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    bool same = names.size() == m_rows.size();
    for ( size_t r=0; same && r<m_rows.size(); ++r )
        same = m_rows[ r ].name == names[ r ];
    if ( same )
    {
        ShowValues( values );
        return;
    }

    ClearRows();
    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* host = GetWidget( "Rows" );
    if ( GUCEF_NULL == context || GUCEF_NULL == host )
        return;
    ++m_generation;
    const CORE::CString tag = "_" + CORE::UInt32ToString( m_generation ) + "_";
    const CORE::CString rowSize = "1,0 0," + CORE::Int32ToString( GetRowHeight() );
    GUI::CWidget* extended = GetWidget( "ExtendedRange" );
    const bool wide = GUCEF_NULL != extended && extended->GetBoolProperty( GUI::EWidgetProperty_Checked );
    TEventCallback sliderCallback( this, &CMorphWeightsForm::OnSliderChanged );
    for ( size_t n=0; n<names.size(); ++n )
    {
        SRow row;
        row.name = names[ n ];
        row.panel = context->CreateWidget( "Panel", "Weight" + tag + CORE::UInt32ToString( (UInt32) n ), host );
        if ( GUCEF_NULL == row.panel )
            continue;
        row.panel->SetProperty( GUI::EWidgetProperty_Size, rowSize );
        row.panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        const CORE::CString tooltip = "The weight of the morph target " + names[ n ] + ": 0 is the rest shape, 1 the full target";
        row.label = context->CreateWidget( "Label", "Name", row.panel );
        if ( GUCEF_NULL != row.label )
        {
            row.label->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
            row.label->SetProperty( GUI::EWidgetProperty_Size, "0.4,-4 1,0" );
            row.label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
            row.label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
            row.label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
            row.label->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
        }
        row.slider = context->CreateWidget( "Slider", "Value", row.panel );
        if ( GUCEF_NULL != row.slider )
        {
            row.slider->SetProperty( GUI::EWidgetProperty_Position, "0.4,4 0,0" );
            row.slider->SetProperty( GUI::EWidgetProperty_Size, "0.6,-4 1,0" );
            row.slider->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
            row.slider->SetProperty( GUI::EWidgetProperty_Min, CORE::FloatToString( wide ? ExtendedMinimum : NormalMinimum ) );
            row.slider->SetProperty( GUI::EWidgetProperty_Max, CORE::FloatToString( wide ? ExtendedMaximum : NormalMaximum ) );
            row.slider->SetProperty( GUI::EWidgetProperty_Step, "0.01" );
            row.slider->SetEnabled( m_editable );
            SubscribeTo( row.slider, GUI::CWidget::ValueChangedEvent, sliderCallback );
        }
        m_rows.push_back( row );
    }
    ShowValues( values );
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::ShowRow( SRow& row, Float32 value )
{GUCEF_TRACE;

    row.value = value;
    if ( GUCEF_NULL != row.slider && row.slider->GetFloatProperty( GUI::EWidgetProperty_Value ) != value )
        row.slider->SetProperty( GUI::EWidgetProperty_Value, CORE::FloatToString( value ) );
    if ( GUCEF_NULL != row.label )
        row.label->SetProperty( GUI::EWidgetProperty_Text, row.name + " " + Number( value ) );
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::ShowValues( const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    m_showing = true;
    for ( size_t r=0; r<m_rows.size() && r<values.size(); ++r )
        ShowRow( m_rows[ r ], values[ r ] );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::SetEditable( bool editable, const CORE::CString& status )
{GUCEF_TRACE;

    m_editable = editable;
    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( GUCEF_NULL != m_rows[ r ].slider && m_rows[ r ].slider->IsEnabled() != editable )
            m_rows[ r ].slider->SetEnabled( editable );
    GUI::CWidget* reset = GetWidget( "Reset" );
    if ( GUCEF_NULL != reset && reset->IsEnabled() != editable )
        reset->SetEnabled( editable );
    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL != label && label->GetProperty( GUI::EWidgetProperty_Text ) != status )
    {
        label->SetProperty( GUI::EWidgetProperty_Text, status );
        label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::IsEditable( void ) const
{GUCEF_TRACE;

    return m_editable;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMorphWeightsForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CMorphWeightsForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::ApplyRange( void )
{GUCEF_TRACE;

    GUI::CWidget* extended = GetWidget( "ExtendedRange" );
    const bool wide = GUCEF_NULL != extended && extended->GetBoolProperty( GUI::EWidgetProperty_Checked );
    const CORE::CString minimum = CORE::FloatToString( wide ? ExtendedMinimum : NormalMinimum );
    const CORE::CString maximum = CORE::FloatToString( wide ? ExtendedMaximum : NormalMaximum );
    const Float32 lowest = wide ? ExtendedMinimum : NormalMinimum;
    const Float32 highest = wide ? ExtendedMaximum : NormalMaximum;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        SRow& row = m_rows[ r ];
        if ( GUCEF_NULL == row.slider )
            continue;
        m_showing = true;
        row.slider->SetProperty( GUI::EWidgetProperty_Min, minimum );
        row.slider->SetProperty( GUI::EWidgetProperty_Max, maximum );
        // a weight the narrower range left behind is brought to the end of the range, and the model follows
        const Float32 kept = row.value < lowest ? lowest : ( row.value > highest ? highest : row.value );
        const bool moved = kept != row.value;
        ShowRow( row, kept );
        m_showing = false;
        if ( moved )
            NotifyWeight( row );
    }
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::SetExtendedRange( bool extended )
{GUCEF_TRACE;

    GUI::CWidget* check = GetWidget( "ExtendedRange" );
    if ( GUCEF_NULL == check || check->GetBoolProperty( GUI::EWidgetProperty_Checked ) == extended )
        return;
    m_showing = true;
    check->SetBoolProperty( GUI::EWidgetProperty_Checked, extended );
    m_showing = false;
    ApplyRange();
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::IsExtendedRange( void ) const
{GUCEF_TRACE;

    GUI::CWidget* check = const_cast< CMorphWeightsForm* >( this )->GetWidget( "ExtendedRange" );
    return GUCEF_NULL != check && check->GetBoolProperty( GUI::EWidgetProperty_Checked );
}

/*-------------------------------------------------------------------------*/

UInt32
CMorphWeightsForm::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMorphWeightsForm::GetRowName( UInt32 index ) const
{GUCEF_TRACE;

    static const CORE::CString empty;
    return index < m_rows.size() ? m_rows[ index ].name : empty;
}

/*-------------------------------------------------------------------------*/

Float32
CMorphWeightsForm::GetRowValue( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_rows.size() ? m_rows[ index ].value : 0.0f;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMorphWeightsForm::GetRowText( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_rows.size() && GUCEF_NULL != m_rows[ index ].label ? m_rows[ index ].label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::IsRowEnabled( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_rows.size() && GUCEF_NULL != m_rows[ index ].slider && m_rows[ index ].slider->IsEnabled();
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::NotifyWeight( const SRow& row )
{GUCEF_TRACE;

    CORE::TCloneableString data( row.name + "=" + CORE::FloatToString( row.value ) );
    NotifyObservers( WeightChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::SetWeightValue( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    if ( !m_editable )
        return false;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        SRow& row = m_rows[ r ];
        if ( row.name != name || GUCEF_NULL == row.slider )
            continue;
        const bool wide = IsExtendedRange();
        const Float32 lowest = wide ? ExtendedMinimum : NormalMinimum;
        const Float32 highest = wide ? ExtendedMaximum : NormalMaximum;
        m_showing = true;
        row.slider->SetProperty( GUI::EWidgetProperty_Value, CORE::FloatToString( value < lowest ? lowest : ( value > highest ? highest : value ) ) );
        m_showing = false;
        OnSliderChanged( row.slider, GUI::CWidget::ValueChangedEvent, GUCEF_NULL );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMorphWeightsForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::OnSliderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing || !m_editable )
        return;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        SRow& row = m_rows[ r ];
        if ( notifier != row.slider || GUCEF_NULL == row.slider )
            continue;
        const bool wide = IsExtendedRange();
        const Float32 lowest = wide ? ExtendedMinimum : NormalMinimum;
        const Float32 highest = wide ? ExtendedMaximum : NormalMaximum;
        Float32 value = row.slider->GetFloatProperty( GUI::EWidgetProperty_Value );
        value = value < lowest ? lowest : ( value > highest ? highest : value );
        m_showing = true;
        ShowRow( row, value );
        m_showing = false;
        NotifyWeight( row );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::OnRangeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    ApplyRange();
}

/*-------------------------------------------------------------------------*/

void
CMorphWeightsForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "Reset" ) )
        NotifyObservers( ResetRequestedEvent );
    else
    if ( notifier == GetWidget( "Close" ) )
        NotifyObservers( CloseRequestedEvent );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

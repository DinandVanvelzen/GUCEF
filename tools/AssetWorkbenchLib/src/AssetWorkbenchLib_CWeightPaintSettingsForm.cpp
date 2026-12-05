/*
 *  AssetWorkbenchLib: the settings of weight painting, as a form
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

#include "AssetWorkbenchLib_CWeightPaintSettingsForm.h"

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

const CORE::CEvent CWeightPaintSettingsForm::SettingsChangedEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintSettingsForm::SettingsChangedEvent";
const CORE::CEvent CWeightPaintSettingsForm::BoneChosenEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintSettingsForm::BoneChosenEvent";
const CORE::CEvent CWeightPaintSettingsForm::CompactChangedEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintSettingsForm::CompactChangedEvent";
const CORE::CEvent CWeightPaintSettingsForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintSettingsForm::ActionRequestedEvent";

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
CWeightPaintSettingsForm::RegisterEvents( void )
{GUCEF_TRACE;

    SettingsChangedEvent.Initialize();
    BoneChosenEvent.Initialize();
    CompactChangedEvent.Initialize();
    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWeightPaintSettingsForm::CWeightPaintSettingsForm( void )
    : GUI::CFormEx()
    , m_settings()
    , m_minimumRadius( 0.001f )
    , m_maximumRadius( 1.0f )
    , m_bones()
    , m_bone()
    , m_compact( true )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWeightPaintSettingsForm::CWeightPaintSettingsForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_settings()
    , m_minimumRadius( 0.001f )
    , m_maximumRadius( 1.0f )
    , m_bones()
    , m_bone()
    , m_compact( true )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWeightPaintSettingsForm::~CWeightPaintSettingsForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSettingsForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    // everything scrolls in a low view; Done stays in view below
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "WeightPaintRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* scroll = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "WeightPaintScroll", "0,0 0,0", "1,0 1,-44" );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    Set( content, GUI::EWidgetProperty_Padding, "8" );
    Set( content, GUI::EWidgetProperty_Spacing, "4" );
    Set( content, GUI::EWidgetProperty_AutoHeight, "true" );

    CORE::CDataNode* title = AddLabel( *content, "Title", "Weight paint", 22 );
    Set( title, GUI::EWidgetProperty_Tooltip, "Paint how much each bone moves the model: drag on the model" );
    CORE::CDataNode* bone = GUI::CFormLayout::AddWidgetNode( *content, "Combobox", "Bone", "0,0 0,0", RowSize( 28 ) );
    Set( bone, GUI::EWidgetProperty_Tooltip, "The bone that is painted. Also: click a joint in the bone tree, or press B with the pointer over the model" );
    Set( bone, GUI::EWidgetProperty_DropDownRows, "12" );
    CORE::CDataNode* mode = GUI::CFormLayout::AddWidgetNode( *content, "Combobox", "Mode", "0,0 0,0", RowSize( 28 ) );
    Set( mode, GUI::EWidgetProperty_Items, "Add\nSubtract\nSmooth\nSet value" );
    Set( mode, GUI::EWidgetProperty_Tooltip, "What the brush does (key M). While painting, Shift smooths and Ctrl subtracts" );
    AddSlider( *content, "Radius", "Radius", "0", "1000", "the size of the brush ( [ and ] keys, Ctrl+wheel)" );
    AddSlider( *content, "Strength", "Strength", "1", "100", "what the middle of the brush does in one stroke (Shift+[ and Shift+], Shift+wheel)" );
    AddSlider( *content, "Value", "Value", "0", "100", "the weight the mode Set value paints" );
    CORE::CDataNode* falloff = GUI::CFormLayout::AddWidgetNode( *content, "Combobox", "Falloff", "0,0 0,0", RowSize( 28 ) );
    Set( falloff, GUI::EWidgetProperty_Items, "Smooth falloff\nLinear falloff\nConstant (hard edge)" );
    Set( falloff, GUI::EWidgetProperty_Tooltip, "How the strength falls off from the middle of the brush to its edge" );
    CORE::CDataNode* surface = GUI::CFormLayout::AddWidgetNode( *content, "Checkbox", "Surface", "0,0 0,0", RowSize( 24 ) );
    Set( surface, GUI::EWidgetProperty_Text, "Measure along the surface" );
    Set( surface, GUI::EWidgetProperty_Tooltip, "On: the brush does not reach through a thin part to its other side. Off: straight distance" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *content, "Label", "Status", "0,0 0,0", RowSize( 52 ) );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* history = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "HistoryRow", "0,0 0,0", RowSize( 28 ) );
    AddButton( *history, "Undo", "Undo", "0,0 0,0", "0.5,-3 1,0", "Takes the last stroke back (Ctrl+Z)" );
    AddButton( *history, "Redo", "Redo", "0.5,3 0,0", "0.5,-3 1,0", "Does it again (Ctrl+Y)" );
    CORE::CDataNode* extension = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "Extension", "0,0 0,0", RowSize( ExtensionHeight ) );
    Set( extension, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* store = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "SaveRow", "0,0 0,0", RowSize( 28 ) );
    AddButton( *store, "Save", "Save", "0,0 0,0", "0.4,-3 1,0", "Writes the rig edit document (Ctrl+S)" );
    AddButton( *store, "Cook", "Apply and cook", "0.4,3 0,0", "0.6,-3 1,0", "Saves, converts and cooks the model with the painted weights, and shows the result" );
    CORE::CDataNode* exportRow = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "ExportRow", "0,0 0,0", RowSize( 28 ) );
    AddButton( *exportRow, "Export", "Export rigged glTF...", "0,0 0,0", "1,0 1,0", "Writes the model with its skeleton and the painted weights as glTF into a folder, for other tools" );
    CORE::CDataNode* compact = GUI::CFormLayout::AddWidgetNode( *content, "Checkbox", "Compact", "0,0 0,0", RowSize( 24 ) );
    Set( compact, GUI::EWidgetProperty_Text, "Merge strokes on save" );
    Set( compact, GUI::EWidgetProperty_Tooltip, "On save, strokes that follow one another become one set of weights: a smaller document. Undo keeps every stroke while the model is open" );
    CORE::CDataNode* buttons = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ButtonRow", "0,8 1,-38", "1,-16 0,32" );
    AddButton( *buttons, "Done", "Done painting", "0,0 0,0", "1,0 1,0", "Ends weight painting (Esc in the 3D view); the changes stay and can be saved" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback valueCallback( this, &CWeightPaintSettingsForm::OnValueChanged );
    const char* const fields[ 8 ] = { "Bone", "Mode", "Radius", "Strength", "Value", "Falloff", "Surface", "Compact" };
    for ( UInt32 i=0; i<8; ++i )
    {
        GUI::CWidget* widget = GetWidget( fields[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, valueCallback );
    }
    TEventCallback buttonCallback( this, &CWeightPaintSettingsForm::OnButtonActivated );
    const char* const buttons[ 6 ] = { "Undo", "Redo", "Save", "Cook", "Export", "Done" };
    for ( UInt32 i=0; i<6; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    ShowSettings();
    SetBones( CORE::CString::StringVector( m_bones ) );
    SetCompact( m_compact );
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWeightPaintSettingsForm::GetExtensionPlace( void )
{GUCEF_TRACE;

    return GetWidget( "Extension" );
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintSettingsForm::RadiusOfSlider( Float32 position ) const
{GUCEF_TRACE;

    // logarithmic: fine steps for a small brush
    return m_minimumRadius * powf( m_maximumRadius / m_minimumRadius, position / 1000.0f );
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintSettingsForm::SliderOfRadius( Float32 radius ) const
{GUCEF_TRACE;

    if ( !( radius > m_minimumRadius ) )
        return 0.0f;
    const Float32 position = 1000.0f * logf( radius / m_minimumRadius ) / logf( m_maximumRadius / m_minimumRadius );
    return position > 1000.0f ? 1000.0f : position;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetSettings( const SWeightBrushSettings& settings, Float32 minimumRadius, Float32 maximumRadius )
{GUCEF_TRACE;

    const bool same = settings.IsEqual( m_settings ) && minimumRadius == m_minimumRadius && maximumRadius == m_maximumRadius;
    m_settings = settings;
    if ( minimumRadius > 0.0f && maximumRadius > minimumRadius )
    {
        m_minimumRadius = minimumRadius;
        m_maximumRadius = maximumRadius;
    }
    if ( !same )
        ShowSettings();
}

/*-------------------------------------------------------------------------*/

const SWeightBrushSettings&
CWeightPaintSettingsForm::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::ShowSettings( void )
{GUCEF_TRACE;

    m_showing = true;
    GUI::CWidget* widget = GetWidget( "Mode" );
    if ( GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) != (Int32) m_settings.mode )
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, (Int32) m_settings.mode );
    widget = GetWidget( "Falloff" );
    if ( GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) != (Int32) m_settings.falloff )
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, (Int32) m_settings.falloff );
    SetSliderValue( GetWidget( "Radius" ), SliderOfRadius( m_settings.radius ) );
    SetSliderValue( GetWidget( "Strength" ), m_settings.strength * 100.0f );
    SetSliderValue( GetWidget( "Value" ), m_settings.value * 100.0f );
    widget = GetWidget( "Value" );
    if ( GUCEF_NULL != widget )
        widget->SetEnabled( SWeightBrushSettings::MODE_SET == m_settings.mode );
    widget = GetWidget( "Surface" );
    if ( GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked ) != m_settings.alongSurface )
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, m_settings.alongSurface );
    ShowTexts();
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::ShowTexts( void )
{GUCEF_TRACE;

    SetText( GetWidget( "RadiusValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.radius, 3 ) + " m" );
    SetText( GetWidget( "StrengthValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.strength * 100.0f, 0 ) + " %" );
    SetText( GetWidget( "ValueValue" ), GUI::CPropertyRowDescriptor::NumberToText( m_settings.value, 2 ) );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_bones = names;
    GUI::CWidget* widget = GetWidget( "Bone" );
    if ( GUCEF_NULL == widget )
        return;
    CORE::CString items = "(pick a bone)";
    for ( size_t i=0; i<names.size(); ++i )
        items += "\n" + names[ i ];
    m_showing = true;
    widget->SetProperty( GUI::EWidgetProperty_Items, items );
    m_showing = false;
    SetBone( m_bone );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetBone( const CORE::CString& name )
{GUCEF_TRACE;

    m_bone = name;
    GUI::CWidget* widget = GetWidget( "Bone" );
    if ( GUCEF_NULL == widget )
        return;
    Int32 index = 0;
    for ( size_t i=0; i<m_bones.size(); ++i )
        if ( m_bones[ i ] == name )
            index = (Int32) i + 1;
    if ( widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) != index )
    {
        m_showing = true;
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, index );
        m_showing = false;
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWeightPaintSettingsForm::GetBone( void ) const
{GUCEF_TRACE;

    return m_bone;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CWeightPaintSettingsForm::GetBones( void ) const
{GUCEF_TRACE;

    return m_bones;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label || label->GetProperty( GUI::EWidgetProperty_Text ) == status )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWeightPaintSettingsForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CWeightPaintSettingsForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetActionsEnabled( bool undo, bool redo, bool save, bool cook, bool exportModel )
{GUCEF_TRACE;

    const char* const buttons[ 5 ] = { "Undo", "Redo", "Save", "Cook", "Export" };
    const bool enabled[ 5 ] = { undo, redo, save, cook, exportModel };
    for ( UInt32 i=0; i<5; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget && widget->IsEnabled() != enabled[ i ] )
            widget->SetEnabled( enabled[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::SetCompact( bool compact )
{GUCEF_TRACE;

    m_compact = compact;
    GUI::CWidget* widget = GetWidget( "Compact" );
    if ( GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked ) != compact )
    {
        m_showing = true;
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, compact );
        m_showing = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSettingsForm::GetCompact( void ) const
{GUCEF_TRACE;

    return m_compact;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CWidget* widget = GetWidget( "Bone" );
    if ( notifier == widget && GUCEF_NULL != widget )
    {
        const Int32 index = widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex );
        const CORE::CString bone = index > 0 && (size_t) index <= m_bones.size() ? m_bones[ index - 1 ] : CORE::CString::Empty;
        if ( bone != m_bone && !bone.IsNULLOrEmpty() )
        {
            m_bone = bone;
            NotifyObservers( BoneChosenEvent );
        }
        return;
    }
    widget = GetWidget( "Compact" );
    if ( notifier == widget && GUCEF_NULL != widget )
    {
        m_compact = widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
        NotifyObservers( CompactChangedEvent );
        return;
    }
    SWeightBrushSettings settings = m_settings;
    widget = GetWidget( "Mode" );
    if ( notifier == widget && GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) >= 0 )
        settings.mode = static_cast< SWeightBrushSettings::EMode >( widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );
    widget = GetWidget( "Falloff" );
    if ( notifier == widget && GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) >= 0 )
        settings.falloff = static_cast< SWeightBrushSettings::EFalloff >( widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );
    widget = GetWidget( "Radius" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.radius = RadiusOfSlider( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) );
    widget = GetWidget( "Strength" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.strength = widget->GetFloatProperty( GUI::EWidgetProperty_Value ) / 100.0f;
    widget = GetWidget( "Value" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.value = widget->GetFloatProperty( GUI::EWidgetProperty_Value ) / 100.0f;
    widget = GetWidget( "Surface" );
    if ( notifier == widget && GUCEF_NULL != widget )
        settings.alongSurface = widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
    settings.Clamp();
    if ( settings.IsEqual( m_settings ) )
        return;
    m_settings = settings;
    ShowSettings();
    NotifyObservers( SettingsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintSettingsForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const char* const buttons[ 6 ] = { "Undo", "Redo", "Save", "Cook", "Export", "Done" };
    const char* const actions[ 6 ] = { "undo", "redo", "save", "cook", "export", "done" };
    for ( UInt32 i=0; i<6; ++i )
    {
        if ( notifier == GetWidget( buttons[ i ] ) )
        {
            CORE::TCloneableString action( actions[ i ] );
            NotifyObservers( ActionRequestedEvent, &action );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSettingsForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintSettingsForm::SetOptionValue( const CORE::CString& option, const CORE::CString& value )
{GUCEF_TRACE;

    if ( "bone" == option )
    {
        for ( size_t i=0; i<m_bones.size(); ++i )
        {
            if ( m_bones[ i ] != value )
                continue;
            SetBone( value );
            NotifyObservers( BoneChosenEvent );
            return true;
        }
        return false;
    }
    SWeightBrushSettings settings = m_settings;
    if ( "mode" == option )
    {
        if ( !SWeightBrushSettings::ParseMode( value, settings.mode ) )
            return false;
    }
    else if ( "falloff" == option )
    {
        if ( !SWeightBrushSettings::ParseFalloff( value, settings.falloff ) )
            return false;
    }
    else if ( "radius" == option )
        settings.radius = CORE::StringToFloat( value, settings.radius );
    else if ( "strength" == option )
        settings.strength = CORE::StringToFloat( value, settings.strength * 100.0f ) / 100.0f;
    else if ( "value" == option )
        settings.value = CORE::StringToFloat( value, settings.value * 100.0f ) / 100.0f;
    else if ( "surface" == option && ( "on" == value || "off" == value ) )
        settings.alongSurface = "on" == value;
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
CWeightPaintSettingsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWeightPaintSettingsForm";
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

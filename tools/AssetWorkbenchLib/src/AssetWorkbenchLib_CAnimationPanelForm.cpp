/*
 *  AssetWorkbenchLib: the animation panel: what plays, its parameters, root motion and layer clip, as a form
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

#include "AssetWorkbenchLib_CAnimationPanelForm.h"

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

const CORE::CEvent CAnimationPanelForm::ParameterChangedEvent = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm::ParameterChangedEvent";
const CORE::CEvent CAnimationPanelForm::TriggerPressedEvent = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm::TriggerPressedEvent";
const CORE::CEvent CAnimationPanelForm::RootMotionChangedEvent = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm::RootMotionChangedEvent";
const CORE::CEvent CAnimationPanelForm::LayerClipChangedEvent = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm::LayerClipChangedEvent";
const CORE::CEvent CAnimationPanelForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm::ActionRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The height of the buttons at the bottom, which stay in view while the rest scrolls */
const Int32 ButtonRowHeight = 32;
const Int32 MinimumRowHeight = 28;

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
AddLabel( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, Int32 height, bool wrap )
{
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( parent, "Label", name, "0,0 0,0", RowSize( height ) );
    Set( label, GUI::EWidgetProperty_Text, text );
    Set( label, GUI::EWidgetProperty_VTextAlign, wrap ? "Top" : "Center" );
    Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    if ( wrap )
        Set( label, GUI::EWidgetProperty_WordWrap, "true" );
    return label;
}

CORE::CDataNode*
AddField( CORE::CDataNode& parent, const CORE::CString& label, const char* type, const CORE::CString& name, const CORE::CString& tooltip )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", name + "Row", "0,0 0,0", RowSize( 30 ) );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *row, "Label", name + "Label", "0,0 0,0", "0.4,-4 1,0" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( text, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( *row, type, name, "0.4,4 0,0", "0.6,-4 1,0" );
    Set( widget, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    return widget;
}

CORE::CString
Number( Float32 value )
{
    // two decimals are what a slider shows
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

CAnimationPanelForm::SRow::SRow( void )
    : name()
    , type( ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT )
    , panel( GUCEF_NULL )
    , label( GUCEF_NULL )
    , value( GUCEF_NULL )
    , slider( false )
    , minimum( 0.0f )
    , maximum( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::RegisterEvents( void )
{GUCEF_TRACE;

    ParameterChangedEvent.Initialize();
    TriggerPressedEvent.Initialize();
    RootMotionChangedEvent.Initialize();
    LayerClipChangedEvent.Initialize();
    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CAnimationPanelForm::CAnimationPanelForm( void )
    : GUI::CFormEx()
    , m_rows()
    , m_layerClips()
    , m_generation( 0 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAnimationPanelForm::CAnimationPanelForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_rows()
    , m_layerClips()
    , m_generation( 0 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAnimationPanelForm::~CAnimationPanelForm()
{GUCEF_TRACE;

    ClearRows();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationPanelForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAnimationPanelForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPanelForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    const CORE::CString scrollSize = "1,0 1,-" + CORE::Int32ToString( ButtonRowHeight + 8 );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "AnimationPanelRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* scroll = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "AnimationPanel", "0,0 0,0", scrollSize );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    Set( content, GUI::EWidgetProperty_Padding, "8" );
    Set( content, GUI::EWidgetProperty_Spacing, "6" );
    Set( content, GUI::EWidgetProperty_AutoHeight, "true" );

    CORE::CDataNode* title = AddLabel( *content, "Title", "Animation", 26, false );
    Set( title, GUI::EWidgetProperty_Tooltip, "What plays on the skeleton: choose it in the list of the time line" );
    AddLabel( *content, "Description", CORE::CString::Empty, 44, true );
    CORE::CDataNode* rootMotion = AddField( *content, "Root motion", "Combobox", "RootMotion",
                                      "in place keeps the model where it is; extract reports how far it moved; apply moves its root with the motion" );
    Set( rootMotion, GUI::EWidgetProperty_Items, "In place\nExtract\nApply" );
    AddField( *content, "Layer clip", "Combobox", "LayerClip", "the clip the layers of the graph play (the upper body of a serpent graph): a placeholder motion, or the clips the graph names" );
    CORE::CDataNode* params = GUI::CFormLayout::AddWidgetNode( *content, "VBox", "Parameters", "0,0 0,0", "1,0 0,0" );
    Set( params, GUI::EWidgetProperty_Spacing, "4" );
    Set( params, GUI::EWidgetProperty_AutoHeight, "true" );
    CORE::CDataNode* morph = GUI::CFormLayout::AddWidgetNode( *content, "Button", "MorphWeights", "0,0 0,0", "1,0 0,30" );
    Set( morph, GUI::EWidgetProperty_Text, "Morph weights..." );
    Set( morph, GUI::EWidgetProperty_Tooltip, "Sets the weight of each morph target of the model with a slider" );
    AddLabel( *content, "Status", CORE::CString::Empty, 88, true );

    const CORE::CString buttonsPosition = "0,8 1,-" + CORE::Int32ToString( ButtonRowHeight + 4 );
    CORE::CDataNode* buttons = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ButtonRow", buttonsPosition, "1,-16 0," + CORE::Int32ToString( ButtonRowHeight ) );
    CORE::CDataNode* map = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "MapRig", "0,0 0,0", "0.5,-4 1,0" );
    Set( map, GUI::EWidgetProperty_Text, "Map rig..." );
    Set( map, GUI::EWidgetProperty_Tooltip, "Shows the roles the auto mapper gave the bones, with their confidence, to fix and save as the rig mapping of the model" );
    CORE::CDataNode* library = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "Library", "0.5,4 0,0", "0.5,-5 1,0" );
    Set( library, GUI::EWidgetProperty_Text, "Clip library..." );
    Set( library, GUI::EWidgetProperty_Tooltip, "Browses the clips of the clip library by profile and tag, and plays one retargeted on this model" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback choiceCallback( this, &CAnimationPanelForm::OnChoiceChanged );
    const char* const choices[ 2 ] = { "RootMotion", "LayerClip" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* widget = GetWidget( choices[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, choiceCallback );
    }
    TEventCallback buttonCallback( this, &CAnimationPanelForm::OnButtonActivated );
    const char* const buttons[ 3 ] = { "MapRig", "Library", "MorphWeights" };
    for ( UInt32 i=0; i<3; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    SetRootMotionMode( 0 );
    SetLayerClips( CORE::CString::StringVector(), CORE::CString::Empty, false );
    SetMorphWeightsAvailable( false );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetMorphWeightsAvailable( bool available )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "MorphWeights" );
    if ( GUCEF_NULL != widget && widget->IsEnabled() != available )
        widget->SetEnabled( available );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetSource( const CORE::CString& title, const CORE::CString& description )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Title" );
    if ( GUCEF_NULL != widget )
    {
        widget->SetProperty( GUI::EWidgetProperty_Text, title );
        widget->SetProperty( GUI::EWidgetProperty_Tooltip, title );
    }
    widget = GetWidget( "Description" );
    if ( GUCEF_NULL != widget )
    {
        widget->SetProperty( GUI::EWidgetProperty_Text, description );
        widget->SetProperty( GUI::EWidgetProperty_Tooltip, description );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationPanelForm::GetRowHeight( void )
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
CAnimationPanelForm::ClearRows( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        if ( GUCEF_NULL != m_rows[ r ].value )
            UnsubscribeFrom( m_rows[ r ].value );
        if ( GUCEF_NULL != context && GUCEF_NULL != m_rows[ r ].panel )
            context->DestroyWidget( m_rows[ r ].panel );
    }
    m_rows.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationPanelForm::RowText( const SRow& row, const CORE::CString& value ) const
{GUCEF_TRACE;

    if ( ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER == row.type || ANIMATION::ANIMATIONPARAMETERTYPE_BOOL == row.type || !row.slider )
        return row.name;
    return row.name + " " + value;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetParameters( const ANIMATION::CAnimationParameterBlock* parameters )
{GUCEF_TRACE;

    ClearRows();
    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* host = GetWidget( "Parameters" );
    if ( GUCEF_NULL == parameters || GUCEF_NULL == context || GUCEF_NULL == host )
        return;
    ++m_generation;
    const CORE::CString tag = "_" + CORE::UInt32ToString( m_generation ) + "_";
    const CORE::CString rowSize = "1,0 0," + CORE::Int32ToString( GetRowHeight() );
    TEventCallback valueCallback( this, &CAnimationPanelForm::OnRowValueChanged );
    TEventCallback activateCallback( this, &CAnimationPanelForm::OnRowActivated );
    for ( UInt32 p=0; p<parameters->GetParameterCount(); ++p )
    {
        const ANIMATION::CAnimationParameterBlock::SParameterInfo& info = parameters->GetParameterInfo( p );
        SRow row;
        row.name = info.name;
        row.type = info.type;
        row.panel = context->CreateWidget( "Panel", "Param" + tag + CORE::UInt32ToString( p ), host );
        if ( GUCEF_NULL == row.panel )
            continue;
        row.panel->SetProperty( GUI::EWidgetProperty_Size, rowSize );
        row.panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        const bool number = ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT == info.type || ANIMATION::ANIMATIONPARAMETERTYPE_INT == info.type;
        row.slider = number && info.hasRange && info.maximum > info.minimum;
        row.minimum = info.minimum;
        row.maximum = info.maximum;
        CORE::CString tooltip;
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER == info.type )
        {
            row.value = context->CreateWidget( "Button", "Value", row.panel );
            if ( GUCEF_NULL != row.value )
            {
                row.value->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,1" );
                row.value->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,-2" );
                row.value->SetProperty( GUI::EWidgetProperty_Text, info.name );
                row.value->SetProperty( GUI::EWidgetProperty_Tooltip, "Fires the trigger " + info.name + " of the graph (it acts while the time line plays)" );
                SubscribeTo( row.value, GUI::CWidget::ActivatedEvent, activateCallback );
            }
            m_rows.push_back( row );
            continue;
        }
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_BOOL == info.type )
        {
            row.value = context->CreateWidget( "Checkbox", "Value", row.panel );
            if ( GUCEF_NULL != row.value )
            {
                row.value->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
                row.value->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
                row.value->SetProperty( GUI::EWidgetProperty_Text, info.name );
                row.value->SetProperty( GUI::EWidgetProperty_Tooltip, "The bool parameter " + info.name + " of the graph" );
                SubscribeTo( row.value, GUI::CWidget::ValueChangedEvent, valueCallback );
            }
            m_rows.push_back( row );
            continue;
        }
        row.label = context->CreateWidget( "Label", "Name", row.panel );
        if ( GUCEF_NULL != row.label )
        {
            row.label->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
            row.label->SetProperty( GUI::EWidgetProperty_Size, "0.4,-4 1,0" );
            row.label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
            row.label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
            row.label->SetProperty( GUI::EWidgetProperty_Text, info.name );
            row.label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
            tooltip = row.slider ? "The parameter " + info.name + " of the graph, from " + Number( info.minimum ) + " to " + Number( info.maximum )
                                 : ( number ? "The parameter " + info.name + " of the graph: a number" : "The parameter " + info.name + " of the graph: x y z, in the space of the model" );
            row.label->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
        }
        row.value = context->CreateWidget( row.slider ? "Slider" : "Editbox", "Value", row.panel );
        if ( GUCEF_NULL != row.value )
        {
            row.value->SetProperty( GUI::EWidgetProperty_Position, "0.4,4 0,0" );
            row.value->SetProperty( GUI::EWidgetProperty_Size, "0.6,-4 1,0" );
            row.value->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
            if ( row.slider )
            {
                row.value->SetProperty( GUI::EWidgetProperty_Min, CORE::FloatToString( info.minimum ) );
                row.value->SetProperty( GUI::EWidgetProperty_Max, CORE::FloatToString( info.maximum ) );
                row.value->SetProperty( GUI::EWidgetProperty_Step, ANIMATION::ANIMATIONPARAMETERTYPE_INT == info.type ? CORE::CString( "1" ) : CORE::FloatToString( ( info.maximum - info.minimum ) / 100.0f ) );
            }
            SubscribeTo( row.value, GUI::CWidget::ValueChangedEvent, valueCallback );
        }
        m_rows.push_back( row );
    }
    ShowValues( *parameters );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::ShowValues( const ANIMATION::CAnimationParameterBlock& parameters )
{GUCEF_TRACE;

    m_showing = true;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        SRow& row = m_rows[ r ];
        const UInt32 index = parameters.GetParameterIndex( row.name );
        if ( ANIMATION::CAnimationParameterBlock::InvalidIndex == index || GUCEF_NULL == row.value )
            continue;
        switch ( row.type )
        {
            case ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT:
            case ANIMATION::ANIMATIONPARAMETERTYPE_INT:
            {
                const Float32 value = ANIMATION::ANIMATIONPARAMETERTYPE_INT == row.type ? (Float32) parameters.GetInt( index ) : parameters.GetFloat( index );
                if ( row.slider )
                {
                    if ( row.value->GetFloatProperty( GUI::EWidgetProperty_Value ) != value )
                        row.value->SetProperty( GUI::EWidgetProperty_Value, CORE::FloatToString( value ) );
                    if ( GUCEF_NULL != row.label )
                        row.label->SetProperty( GUI::EWidgetProperty_Text, RowText( row, Number( value ) ) );
                }
                else
                if ( CORE::StringToFloat( row.value->GetProperty( GUI::EWidgetProperty_Text ) ) != value )
                    row.value->SetProperty( GUI::EWidgetProperty_Text, Number( value ) );
                break;
            }
            case ANIMATION::ANIMATIONPARAMETERTYPE_BOOL:
            {
                if ( row.value->GetBoolProperty( GUI::EWidgetProperty_Checked ) != parameters.GetBool( index ) )
                    row.value->SetBoolProperty( GUI::EWidgetProperty_Checked, parameters.GetBool( index ) );
                break;
            }
            case ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR2:
            case ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3:
            {
                Float32 x = 0.0f, y = 0.0f, z = 0.0f;
                parameters.GetVector( index, x, y, z );
                CORE::CString text = Number( x ) + " " + Number( y );
                if ( ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3 == row.type )
                    text += " " + Number( z );
                if ( row.value->GetProperty( GUI::EWidgetProperty_Text ).IsNULLOrEmpty() )
                    row.value->SetProperty( GUI::EWidgetProperty_Text, text );
                break;
            }
            default:
                break;
        }
    }
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetRootMotionMode( Int32 mode )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "RootMotion" );
    if ( GUCEF_NULL == widget || widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) == mode )
        return;
    m_showing = true;
    widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, mode );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetLayerClips( const CORE::CString::StringVector& motions, const CORE::CString& current, bool enabled )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "LayerClip" );
    if ( GUCEF_NULL == widget )
        return;
    m_showing = true;
    if ( motions != m_layerClips )
    {
        m_layerClips = motions;
        CORE::CString items = "As the graph names";
        for ( size_t i=0; i<motions.size(); ++i )
            items += "\n" + motions[ i ];
        widget->SetProperty( GUI::EWidgetProperty_Items, items );
    }
    Int32 selected = 0;
    for ( size_t i=0; i<m_layerClips.size(); ++i )
        if ( m_layerClips[ i ].Equals( current, false ) )
            selected = (Int32) i + 1;
    if ( widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) != selected )
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, selected );
    widget->SetEnabled( enabled );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label || label->GetProperty( GUI::EWidgetProperty_Text ) == status )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationPanelForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CAnimationPanelForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationPanelForm::GetParameterRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::NotifyParameter( const SRow& row, const CORE::CString& value )
{GUCEF_TRACE;

    CORE::TCloneableString data( row.name + "=" + value );
    NotifyObservers( ParameterChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPanelForm::SetParameterValue( const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        SRow& row = m_rows[ r ];
        if ( !row.name.Equals( name, false ) || GUCEF_NULL == row.value )
            continue;
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER == row.type )
        {
            OnRowActivated( row.value, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
            return true;
        }
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_BOOL == row.type )
            row.value->SetBoolProperty( GUI::EWidgetProperty_Checked, CORE::StringToBool( value, false ) );
        else
        if ( row.slider )
            row.value->SetProperty( GUI::EWidgetProperty_Value, value );
        else
            row.value->SetProperty( GUI::EWidgetProperty_Text, value );
        OnRowValueChanged( row.value, GUI::CWidget::ValueChangedEvent, GUCEF_NULL );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPanelForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::OnRowValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        const SRow& row = m_rows[ r ];
        if ( notifier != row.value || GUCEF_NULL == row.value )
            continue;
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_BOOL == row.type )
            NotifyParameter( row, row.value->GetBoolProperty( GUI::EWidgetProperty_Checked ) ? "on" : "off" );
        else
        if ( row.slider )
        {
            const Float32 value = row.value->GetFloatProperty( GUI::EWidgetProperty_Value );
            if ( GUCEF_NULL != row.label )
                row.label->SetProperty( GUI::EWidgetProperty_Text, RowText( row, Number( value ) ) );
            NotifyParameter( row, CORE::FloatToString( value ) );
        }
        else
        {
            // a field: only a value that reads as the type is passed on
            const CORE::CString text = row.value->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false );
            const UInt32 parts = (UInt32) text.ReplaceChar( ',', ' ' ).ParseElements( ' ', false ).size();
            const UInt32 wanted = ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3 == row.type ? 3 : ( ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR2 == row.type ? 2 : 1 );
            if ( parts == wanted )
                NotifyParameter( row, text );
        }
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::OnRowActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        if ( notifier != m_rows[ r ].value )
            continue;
        CORE::TCloneableString data( m_rows[ r ].name );
        NotifyObservers( TriggerPressedEvent, &data );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CWidget* widget = static_cast< GUI::CWidget* >( notifier );
    const Int32 index = widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex );
    if ( index < 0 )
        return;
    if ( notifier == GetWidget( "RootMotion" ) )
    {
        CORE::TCloneableInt32 data( index );
        NotifyObservers( RootMotionChangedEvent, &data );
    }
    else
    if ( notifier == GetWidget( "LayerClip" ) )
    {
        CORE::TCloneableString data( index > 0 && index <= (Int32) m_layerClips.size() ? m_layerClips[ index - 1 ] : CORE::CString::Empty );
        NotifyObservers( LayerClipChangedEvent, &data );
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationPanelForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const char* action = "library";
    if ( notifier == GetWidget( "MapRig" ) )
        action = "map";
    else
    if ( notifier == GetWidget( "MorphWeights" ) )
        action = "morph";
    CORE::TCloneableString data( action );
    NotifyObservers( ActionRequestedEvent, &data );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  AssetWorkbenchLib: the options of a bone chain that is added, as a form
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

#include "AssetWorkbenchLib_CChainOptionsForm.h"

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

const CORE::CEvent CChainOptionsForm::OptionsChangedEvent = "GUCEF::ASSETWORKBENCH::CChainOptionsForm::OptionsChangedEvent";
const CORE::CEvent CChainOptionsForm::CreateRequestedEvent = "GUCEF::ASSETWORKBENCH::CChainOptionsForm::CreateRequestedEvent";
const CORE::CEvent CChainOptionsForm::CancelRequestedEvent = "GUCEF::ASSETWORKBENCH::CChainOptionsForm::CancelRequestedEvent";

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

/** A row with a label at the left and a widget at the right */
CORE::CDataNode*
AddField( CORE::CDataNode& parent, const CORE::CString& label, const char* type, const CORE::CString& name, const CORE::CString& tooltip )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", name + "Row", "0,0 0,0", RowSize( 28 ) );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *row, "Label", name + "Label", "0,0 0,0", "0.42,-4 1,0" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( text, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( *row, type, name, "0.42,4 0,0", "0.58,-4 1,0" );
    Set( widget, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    return widget;
}

CORE::CDataNode*
AddCheck( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, const CORE::CString& tooltip )
{
    CORE::CDataNode* check = GUI::CFormLayout::AddWidgetNode( parent, "Checkbox", name, "0,0 0,0", RowSize( 28 ) );
    Set( check, GUI::EWidgetProperty_Text, text );
    Set( check, GUI::EWidgetProperty_Tooltip, text + ": " + tooltip );
    Set( check, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return check;
}

bool
ParseOnOff( const CORE::CString& value, bool& on )
{
    const CORE::CString v = value.Lowercase();
    if ( "on" == v || "true" == v || "yes" == v || "1" == v )
    {
        on = true;
        return true;
    }
    if ( "off" == v || "false" == v || "no" == v || "0" == v )
    {
        on = false;
        return true;
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CChainOptionsForm::RegisterEvents( void )
{GUCEF_TRACE;

    OptionsChangedEvent.Initialize();
    CreateRequestedEvent.Initialize();
    CancelRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CChainOptionsForm::CChainOptionsForm( void )
    : GUI::CFormEx()
    , m_options()
    , m_attach()
    , m_replaced()
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CChainOptionsForm::CChainOptionsForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_options()
    , m_attach()
    , m_replaced()
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CChainOptionsForm::~CChainOptionsForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CChainOptionsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CChainOptionsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CChainOptionsForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    // the options scroll in a low view; Create and Cancel stay in view below them
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ChainOptionsRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* scroll = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "ChainOptions", "0,0 0,0", "1,0 1,-44" );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    Set( content, GUI::EWidgetProperty_Padding, "8" );
    Set( content, GUI::EWidgetProperty_Spacing, "6" );
    Set( content, GUI::EWidgetProperty_AutoHeight, "true" );

    CORE::CDataNode* title = AddLabel( *content, "Title", "Add chain", 26 );
    Set( title, GUI::EWidgetProperty_Tooltip, "A chain of bones fitted along the middle of the model from the selected joint to the point clicked" );
    AddField( *content, "Name", "Editbox", "ChainName", "the joints are named <name>_01, <name>_02, ..." );
    CORE::CDataNode* bones = AddField( *content, "Bones", "Spinner", "BoneCount", "the number of bones of the chain. Click the sides or turn the wheel" );
    Set( bones, GUI::EWidgetProperty_Min, CORE::UInt32ToString( SChainOptions::MinBoneCount ) );
    Set( bones, GUI::EWidgetProperty_Max, CORE::UInt32ToString( SChainOptions::MaxBoneCount ) );
    Set( bones, GUI::EWidgetProperty_Step, "1" );
    Set( bones, GUI::EWidgetProperty_Decimals, "0" );
    CORE::CDataNode* spacing = AddField( *content, "Spacing", "Combobox", "Spacing", "tapered: the bones get shorter towards the tip, as a tail needs; even: all the same length" );
    Set( spacing, GUI::EWidgetProperty_Items, "Tapered\nEven" );
    AddCheck( *content, "Replace", "Replace existing descendants", "the joints below the selected joint are removed; their weights go to the nearest new bone" );
    CORE::CDataNode* replaced = AddLabel( *content, "Replaced", CORE::CString::Empty, 24 );
    Set( replaced, GUI::EWidgetProperty_TextColour, "220,150,140,255" );
    AddCheck( *content, "AutoWeights", "Auto weights after creating", "the region of the chain gets automatic skin weights, so the new bones move the mesh" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *content, "Label", "Status", "0,0 0,0", RowSize( 72 ) );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* buttons = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "ButtonRow", "0,8 1,-38", "1,-16 0,32" );
    CORE::CDataNode* create = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "Create", "0,0 0,0", "0.5,-4 1,0" );
    Set( create, GUI::EWidgetProperty_Text, "Create" );
    Set( create, GUI::EWidgetProperty_Tooltip, "Adds the chain that is shown (Enter in the 3D view)" );
    CORE::CDataNode* cancel = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "Cancel", "0.5,4 0,0", "0.5,-4 1,0" );
    Set( cancel, GUI::EWidgetProperty_Text, "Cancel" );
    Set( cancel, GUI::EWidgetProperty_Tooltip, "Adds nothing and ends Add chain (Esc in the 3D view)" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback valueCallback( this, &CChainOptionsForm::OnValueChanged );
    const char* const fields[ 5 ] = { "ChainName", "BoneCount", "Spacing", "Replace", "AutoWeights" };
    for ( UInt32 i=0; i<5; ++i )
    {
        GUI::CWidget* widget = GetWidget( fields[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, valueCallback );
    }
    TEventCallback buttonCallback( this, &CChainOptionsForm::OnButtonActivated );
    const char* const buttons[ 2 ] = { "Create", "Cancel" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    ShowOptions();
    ShowReplaced();
    SetCreateEnabled( false );
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::SetOptions( const SChainOptions& options )
{GUCEF_TRACE;

    m_options = options;
    m_options.Clamp();
    ShowOptions();
    ShowReplaced();
}

/*-------------------------------------------------------------------------*/

const SChainOptions&
CChainOptionsForm::GetOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::SetAttach( const CORE::CString& attach )
{GUCEF_TRACE;

    m_attach = attach;
    GUI::CWidget* title = GetWidget( "Title" );
    if ( GUCEF_NULL != title )
        title->SetProperty( GUI::EWidgetProperty_Text, attach.IsNULLOrEmpty() ? CORE::CString( "Add chain" ) : "Add chain from " + attach );
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::SetReplacedJoints( const CORE::CString::StringVector& joints )
{GUCEF_TRACE;

    m_replaced = joints;
    ShowReplaced();
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::ShowReplaced( void )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Replaced" );
    if ( GUCEF_NULL == label )
        return;
    CORE::CString text;
    if ( m_options.replaceDescendants )
    {
        if ( m_replaced.empty() )
            text = "No joints below it: nothing is removed";
        else
        {
            text = "Removed: " + m_replaced.front();
            if ( m_replaced.size() > 1 )
                text += " .. " + m_replaced.back() + " (" + CORE::UInt32ToString( (UInt32) m_replaced.size() ) + " joints)";
        }
    }
    label->SetProperty( GUI::EWidgetProperty_Text, text );
    CORE::CString all;
    for ( size_t i=0; i<m_replaced.size(); ++i )
        all += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + m_replaced[ i ];
    label->SetProperty( GUI::EWidgetProperty_Tooltip, all.IsNULLOrEmpty() ? CORE::CString( "The joints that are removed" ) : "The joints that are removed: " + all );
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CChainOptionsForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CChainOptionsForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::SetCreateEnabled( bool enabled )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( "Create" );
    if ( GUCEF_NULL != button )
        button->SetEnabled( enabled );
}

/*-------------------------------------------------------------------------*/

bool
CChainOptionsForm::IsCreateEnabled( void ) const
{GUCEF_TRACE;

    GUI::CWidget* button = const_cast< CChainOptionsForm* >( this )->GetWidget( "Create" );
    return GUCEF_NULL != button && button->IsEnabled();
}

/*-------------------------------------------------------------------------*/

bool
CChainOptionsForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChainOptionsForm::SetOptionValue( const CORE::CString& option, const CORE::CString& value )
{GUCEF_TRACE;

    SChainOptions options = m_options;
    const CORE::CString key = option.Lowercase();
    if ( "name" == key )
    {
        if ( value.IsNULLOrEmpty() )
            return false;
        options.name = value;
    }
    else
    if ( "bones" == key )
    {
        const UInt32 count = CORE::StringToUInt32( value, 0 );
        if ( count < (UInt32) SChainOptions::MinBoneCount || count > (UInt32) SChainOptions::MaxBoneCount )
            return false;
        options.boneCount = count;
    }
    else
    if ( "spacing" == key )
    {
        const CORE::CString v = value.Lowercase();
        if ( "tapered" != v && "even" != v )
            return false;
        options.tapered = "tapered" == v;
    }
    else
    if ( "replace" == key )
    {
        if ( !ParseOnOff( value, options.replaceDescendants ) )
            return false;
    }
    else
    if ( "weights" == key )
    {
        if ( !ParseOnOff( value, options.autoWeights ) )
            return false;
    }
    else
    {
        return false;
    }
    m_options = options;
    m_options.Clamp();
    ShowOptions();
    ShowReplaced();
    NotifyObservers( OptionsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::ShowOptions( void )
{GUCEF_TRACE;

    m_showing = true;
    GUI::CWidget* widget = GetWidget( "ChainName" );
    if ( GUCEF_NULL != widget && widget->GetProperty( GUI::EWidgetProperty_Text ) != m_options.name )
        widget->SetProperty( GUI::EWidgetProperty_Text, m_options.name );
    widget = GetWidget( "BoneCount" );
    if ( GUCEF_NULL != widget && (UInt32) ( widget->GetFloatProperty( GUI::EWidgetProperty_Value ) + 0.5f ) != m_options.boneCount )
        widget->SetProperty( GUI::EWidgetProperty_Value, CORE::UInt32ToString( m_options.boneCount ) );
    widget = GetWidget( "Spacing" );
    if ( GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) != ( m_options.tapered ? 0 : 1 ) )
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, m_options.tapered ? 0 : 1 );
    widget = GetWidget( "Replace" );
    if ( GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked ) != m_options.replaceDescendants )
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, m_options.replaceDescendants );
    widget = GetWidget( "AutoWeights" );
    if ( GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked ) != m_options.autoWeights )
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, m_options.autoWeights );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

bool
CChainOptionsForm::ReadOptions( void )
{GUCEF_TRACE;

    SChainOptions options = m_options;
    GUI::CWidget* widget = GetWidget( "ChainName" );
    if ( GUCEF_NULL != widget )
    {
        const CORE::CString name = widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false );
        if ( !name.IsNULLOrEmpty() )
            options.name = name;
    }
    widget = GetWidget( "BoneCount" );
    if ( GUCEF_NULL != widget )
    {
        const Float32 value = widget->GetFloatProperty( GUI::EWidgetProperty_Value );
        if ( value >= 1.0f )
            options.boneCount = (UInt32) ( value + 0.5f );
    }
    widget = GetWidget( "Spacing" );
    if ( GUCEF_NULL != widget && widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) >= 0 )
        options.tapered = 0 == widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex );
    widget = GetWidget( "Replace" );
    if ( GUCEF_NULL != widget )
        options.replaceDescendants = widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
    widget = GetWidget( "AutoWeights" );
    if ( GUCEF_NULL != widget )
        options.autoWeights = widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
    options.Clamp();
    const bool changed = options.name != m_options.name || options.boneCount != m_options.boneCount || options.tapered != m_options.tapered ||
                         options.replaceDescendants != m_options.replaceDescendants || options.autoWeights != m_options.autoWeights;
    m_options = options;
    return changed;
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing || !ReadOptions() )
        return;
    ShowReplaced();
    NotifyObservers( OptionsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CChainOptionsForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "Create" ) )
    {
        ReadOptions();
        NotifyObservers( CreateRequestedEvent );
    }
    else
    if ( notifier == GetWidget( "Cancel" ) )
    {
        NotifyObservers( CancelRequestedEvent );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  gucefGUI: chooses a type of nodes by words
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CIGUICONTEXT_H
#include "gucefGUI_CIGUIContext.h"
#define GUCEF_GUI_CIGUICONTEXT_H
#endif /* GUCEF_GUI_CIGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#include "gucefGUI_CDiagramNodeSearchForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CDiagramNodeSearchForm::TypeChosenEvent = "GUCEF::GUI::CDiagramNodeSearchForm::TypeChosenEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 FormWidth = 260;
const Int32 FormHeight = 220;
const Int32 FieldHeight = 28;

/*-------------------------------------------------------------------------*/

CWidget*
FindInTree( CWidget& root, const CWidget* wanted )
{GUCEF_TRACE;

    if ( &root == wanted )
        return &root;
    const CWidget::TWidgetVector& children = root.GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        CWidget* found = FindInTree( *children[ i ], wanted );
        if ( GUCEF_NULL != found )
            return found;
    }
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------*/

CDiagramNodeSearchForm::CDiagramNodeSearchForm( CIGUIContext* context )
    : CFormEx( context )
    , m_board( GUCEF_NULL )
    , m_from()
    , m_fromIsSource( true )
    , m_typeIds()
    , m_previousFocus( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDiagramNodeSearchForm::~CDiagramNodeSearchForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::RegisterEvents( void )
{GUCEF_TRACE;

    TypeChosenEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramNodeSearchForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* panel = CFormLayout::AddWidgetNode( layout, "Panel", "DiagramNodeSearchForm", "0,0 0,0", CString( "0," ) + CORE::Int32ToString( FormWidth ) + " 0," + CORE::Int32ToString( FormHeight ) );
    CFormLayout::SetWidgetNodeProperty( *panel, EWidgetProperty_Visible, "false" );
    CFormLayout::SetWidgetNodeProperty( *panel, EWidgetProperty_BackgroundColour, "38,42,52,255" );
    const CString fieldHeight = CORE::Int32ToString( FieldHeight );
    CFormLayout::AddWidgetNode( *panel, "Editbox", "Words", "0,6 0,6", "1,-12 0," + fieldHeight );
    CFormLayout::AddWidgetNode( *panel, "Listbox", "Types", "0,6 0," + CORE::Int32ToString( FieldHeight + 12 ), "1,-12 1," + CORE::Int32ToString( -( FieldHeight + 18 ) ) );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();
    CWidget* words = GetWidget( "Words" );
    if ( GUCEF_NULL != words )
    {
        TEventCallback changedCallback( this, &CDiagramNodeSearchForm::OnWordsChanged );
        SubscribeTo( words, CEditbox::TextChangedEvent, changedCallback );
        TEventCallback keyCallback( this, &CDiagramNodeSearchForm::OnKeyDown );
        SubscribeTo( words, CWidget::KeyDownEvent, keyCallback );
    }
    CWidget* types = GetWidget( "Types" );
    if ( GUCEF_NULL != types )
    {
        TEventCallback clickCallback( this, &CDiagramNodeSearchForm::OnTypeClicked );
        SubscribeTo( types, CWidget::MouseClickEvent, clickCallback );
        TEventCallback keyCallback( this, &CDiagramNodeSearchForm::OnKeyDown );
        SubscribeTo( types, CWidget::KeyDownEvent, keyCallback );
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::Open( VECTORGFX::CBoardController& board, const VECTORGFX::CBoardConnectorEnd* from, bool fromIsSource, Int32 x, Int32 y )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    CWidget* parent = GUCEF_NULL != root ? root->GetParentWidget() : GUCEF_NULL;
    if ( GUCEF_NULL == parent || GUCEF_NULL == root->GetContext() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CDiagramNodeSearchForm: The form was not built" );
        return;
    }
    if ( !IsOpen() )
        m_previousFocus = root->GetContext()->GetFocus();
    m_board = &board;
    m_from = GUCEF_NULL != from ? *from : VECTORGFX::CBoardConnectorEnd();
    m_fromIsSource = fromIsSource;

    // all of it within the widget it is in
    const CRect& area = parent->GetRect();
    x -= area.left;
    y -= area.top;
    x = x + FormWidth > area.width ? area.width - FormWidth : x;
    y = y + FormHeight > area.height ? area.height - FormHeight : y;
    root->SetPosition( CUVector( CUDim( 0.0f, x > 0 ? x : 0 ), CUDim( 0.0f, y > 0 ? y : 0 ) ) );
    root->BringToFront();
    root->SetVisibility( true );
    CEditbox* words = GetWidgetAs< CEditbox >( "Words" );
    if ( GUCEF_NULL != words )
    {
        words->SetText( CString() );
        words->SetFocus();
    }
    UpdateTypes();
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::Close( void )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    if ( !IsOpen() || GUCEF_NULL == root )
        return;
    m_board = GUCEF_NULL;
    m_typeIds.clear();
    const CWidget* focus = root->GetContext()->GetFocus();
    const bool hadFocus = GUCEF_NULL != focus && ( focus == GetWidget( "Words" ) || focus == GetWidget( "Types" ) );
    root->SetVisibility( false );
    CWidget* top = root;
    while ( GUCEF_NULL != top->GetParentWidget() )
        top = top->GetParentWidget();
    CWidget* previous = hadFocus ? FindInTree( *top, m_previousFocus ) : GUCEF_NULL;
    m_previousFocus = GUCEF_NULL;
    if ( GUCEF_NULL != previous )
        previous->SetFocus();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramNodeSearchForm::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_board;
}

/*-------------------------------------------------------------------------*/

const CString::StringVector&
CDiagramNodeSearchForm::GetTypeIds( void ) const
{GUCEF_TRACE;

    return m_typeIds;
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::SetWords( const CString& words )
{GUCEF_TRACE;

    CEditbox* field = GetWidgetAs< CEditbox >( "Words" );
    if ( GUCEF_NULL != field )
        field->SetText( words );
    UpdateTypes();
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::UpdateTypes( void )
{GUCEF_TRACE;

    CEditbox* field = GetWidgetAs< CEditbox >( "Words" );
    CListbox* list = GetWidgetAs< CListbox >( "Types" );
    if ( GUCEF_NULL == m_board || GUCEF_NULL == field || GUCEF_NULL == list )
        return;
    const VECTORGFX::CBoardElementTypeRegistry& registry = m_board->GetContext().GetElementTypes();
    CString::StringVector typeIds;
    if ( 0 != m_from.GetElementId() )
    {
        CString::StringVector portIds;
        m_board->GetFittingTypes( m_from, m_fromIsSource, field->GetText(), typeIds, portIds );
    }
    else
        registry.Search( field->GetText(), typeIds );

    m_typeIds.clear();
    CListbox::TStringVector names;
    for ( size_t i=0; i<typeIds.size(); ++i )
    {
        // a row is made on a node, not at a place
        const VECTORGFX::CBoardElementType* type = registry.Find( typeIds[ i ] );
        if ( GUCEF_NULL == type || type->IsAttachment() )
            continue;
        m_typeIds.push_back( type->GetId() );
        names.push_back( type->GetName().IsNULLOrEmpty() ? type->GetId() : type->GetName() );
    }
    list->SetItems( names );
    list->SetSelectedIndex( names.empty() ? -1 : 0 );
    list->ScrollToRow( 0 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::Choose( Int32 index )
{GUCEF_TRACE;

    if ( index < 0 || index >= (Int32) m_typeIds.size() )
        return;
    CORE::TCloneableString typeId( m_typeIds[ index ] );
    Close();
    NotifyObservers( TypeChosenEvent, &typeId );
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::OnWordsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateTypes();
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::OnKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CKeyEventData* key = static_cast< CKeyEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    CListbox* list = GetWidgetAs< CListbox >( "Types" );
    if ( GUCEF_NULL == key || GUCEF_NULL == list || !IsOpen() )
        return;
    Int32 index = list->GetSelectedIndex();
    if ( INPUT::KEYCODE_ESCAPE == key->keyCode )
    {
        key->handled = true;
        Close();
    }
    else
    if ( INPUT::KEYCODE_RETURN == key->keyCode || INPUT::KEYCODE_NUMPADENTER == key->keyCode )
    {
        key->handled = true;
        Choose( index );
    }
    else
    if ( INPUT::KEYCODE_UP == key->keyCode || INPUT::KEYCODE_DOWN == key->keyCode )
    {
        key->handled = true;
        index += INPUT::KEYCODE_UP == key->keyCode ? -1 : 1;
        if ( index >= 0 && index < (Int32) m_typeIds.size() )
        {
            list->SetSelectedIndex( index );
            list->ScrollToRow( index );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramNodeSearchForm::OnTypeClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CPointerEventData* pointer = static_cast< CPointerEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    CListbox* list = GetWidgetAs< CListbox >( "Types" );
    if ( GUCEF_NULL == pointer || GUCEF_NULL == list || MOUSEBUTTON_LEFT != pointer->button || pointer->clickCount > 1 )
        return;
    pointer->handled = true;
    Choose( list->GetRowAt( pointer->localY ) );
}

/*-------------------------------------------------------------------------*/

const CString&
CDiagramNodeSearchForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CDiagramNodeSearchForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  AssetWorkbenchLib: the dialog that asks the person to allow a change of an agent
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

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentConfirmForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CEvent CWorkbenchAgentConfirmForm::AnsweredEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentConfirmForm::AnsweredEvent";

/*-------------------------------------------------------------------------*/

namespace {

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmForm::RegisterEvents( void )
{GUCEF_TRACE;

    AnsweredEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmForm::CWorkbenchAgentConfirmForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_open( false )
    , m_heading()
    , m_change()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentConfirmForm::~CWorkbenchAgentConfirmForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmForm::Build( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* window = GUI::CFormLayout::AddWidgetNode( layout, "Window", "AgentConfirmForm", "0.5,-320 0.5,-180", "0,640 0,360" );
    Set( window, GUI::EWidgetProperty_Title, "An agent asks to change something" );
    Set( window, GUI::EWidgetProperty_TitleHeight, "28" );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *window, "Panel", "Content", "0,0 0,28", "1,0 1,-28" );
    Set( content, GUI::EWidgetProperty_BackgroundColour, "30,32,40,255" );
    CORE::CDataNode* heading = GUI::CFormLayout::AddWidgetNode( *content, "Label", "Heading", "0,16 0,12", "1,-32 0,28" );
    Set( heading, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( heading, GUI::EWidgetProperty_VTextAlign, "Center" );
    CORE::CDataNode* change = GUI::CFormLayout::AddWidgetNode( *content, "Textbox", "Change", "0,16 0,46", "1,-32 1,-164" );
    Set( change, GUI::EWidgetProperty_WordWrap, "true" );
    Set( change, GUI::EWidgetProperty_ReadOnly, "true" );
    // room for two lines of the hint
    CORE::CDataNode* hint = GUI::CFormLayout::AddWidgetNode( *content, "Label", "Hint", "0,16 1,-112", "1,-32 0,60" );
    Set( hint, GUI::EWidgetProperty_WordWrap, "true" );
    Set( hint, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( hint, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* allow = GUI::CFormLayout::AddWidgetNode( *content, "Button", "Allow", "1,-256 1,-46", "0,112 0,34" );
    Set( allow, GUI::EWidgetProperty_Text, "Allow" );
    Set( allow, GUI::EWidgetProperty_Tooltip, "The agent makes this change now; it can be undone where changes of yours can" );
    CORE::CDataNode* deny = GUI::CFormLayout::AddWidgetNode( *content, "Button", "Deny", "1,-128 1,-46", "0,112 0,34" );
    Set( deny, GUI::EWidgetProperty_Text, "Deny" );
    Set( deny, GUI::EWidgetProperty_Tooltip, "Nothing is changed; the agent is told that you refused (Escape)" );
    if ( !LoadLayout( layout ) )
        return false;
    Hide();
    m_open = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CWorkbenchAgentConfirmForm::OnButtonActivated );
    GUI::CWidget* allow = GetWidget( "Allow" );
    if ( GUCEF_NULL != allow )
        SubscribeTo( allow, GUI::CWidget::ActivatedEvent, buttonCallback );
    GUI::CWidget* deny = GetWidget( "Deny" );
    if ( GUCEF_NULL != deny )
        SubscribeTo( deny, GUI::CWidget::ActivatedEvent, buttonCallback );
    GUI::CWidget* root = GetRootWidget();
    if ( GUCEF_NULL != root )
    {
        TEventCallback navigationCallback( this, &CWorkbenchAgentConfirmForm::OnNavigation );
        SubscribeTo( root, GUI::CWidget::NavigationEvent, navigationCallback );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmForm::Open( const CORE::CString& heading, const CORE::CString& change, const CORE::CString& hint )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() && !Build() )
        return false;
    m_heading = heading;
    m_change = change;
    const char* const names[ 3 ] = { "Heading", "Change", "Hint" };
    const CORE::CString* const texts[ 3 ] = { &heading, &change, &hint };
    for ( UInt32 i=0; i<3; ++i )
    {
        GUI::CWidget* widget = GetWidget( names[ i ] );
        if ( GUCEF_NULL != widget )
            widget->SetProperty( GUI::EWidgetProperty_Text, *texts[ i ] );
    }
    GUI::CWidget* title = GetWidget( "Heading" );
    if ( GUCEF_NULL != title )
        title->SetProperty( GUI::EWidgetProperty_Tooltip, heading );
    if ( !ShowModal() )
        return false;
    m_open = true;
    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* deny = GetWidget( "Deny" );
    if ( GUCEF_NULL != context && GUCEF_NULL != deny )
        context->SetFocus( deny );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmForm::Close( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    m_open = false;
    Hide();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmForm::Answer( bool allow )
{GUCEF_TRACE;

    if ( !m_open )
        return false;
    Close();
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent access: " << ( allow ? "Allow" : "Deny" ) );
    CORE::TCloneableBool eventData( allow );
    NotifyObservers( AnsweredEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentConfirmForm::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentConfirmForm::GetHeading( void ) const
{GUCEF_TRACE;

    return m_heading;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentConfirmForm::GetChange( void ) const
{GUCEF_TRACE;

    return m_change;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Answer( notifier == static_cast< CORE::CNotifier* >( GetWidget( "Allow" ) ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentConfirmForm::OnNavigation( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CNavigationEventData* navigation = static_cast< GUI::CNavigationEventData* >( eventData );
    if ( GUCEF_NULL != navigation && GUI::NAVIGATION_CANCEL == navigation->direction && GUI::EVENTPHASE_TUNNEL != navigation->phase && m_open )
    {
        navigation->handled = true;
        Answer( false );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAgentConfirmForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentConfirmForm";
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

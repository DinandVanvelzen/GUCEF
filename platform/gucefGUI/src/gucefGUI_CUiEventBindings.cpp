/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#include "gucefGUI_CUiEventBindings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CString
TrimText( const CString& text )
{
    return text.Trim( true ).Trim( false );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUiEventBindings::CBinding::CBinding( const CString& entry, const CString& eventName, const CORE::CEvent* event, const CString& handlerName, const CString::StringVector& arguments )
    : m_entry( entry )
    , m_eventName( eventName )
    , m_event( event )
    , m_handlerName( handlerName )
    , m_arguments( arguments )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventBindings::CBinding::GetEntry( void ) const
{GUCEF_TRACE;

    return m_entry;
}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventBindings::CBinding::GetEventName( void ) const
{GUCEF_TRACE;

    return m_eventName;
}

/*-------------------------------------------------------------------------*/

const CORE::CEvent*
CUiEventBindings::CBinding::GetEvent( void ) const
{GUCEF_TRACE;

    return m_event;
}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventBindings::CBinding::GetHandlerName( void ) const
{GUCEF_TRACE;

    return m_handlerName;
}

/*-------------------------------------------------------------------------*/

const CString::StringVector&
CUiEventBindings::CBinding::GetArguments( void ) const
{GUCEF_TRACE;

    return m_arguments;
}

/*-------------------------------------------------------------------------*/

CUiEventBindings::CUiEventBindings( void )
    : CORE::CObservingNotifier()
    , m_handlers()
    , m_bindings()
    , m_reportedHandlers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUiEventBindings::~CUiEventBindings()
{GUCEF_TRACE;

    UnsubscribeAllFromNotifier();
}

/*-------------------------------------------------------------------------*/

bool
CUiEventBindings::RegisterHandler( const CString& name, CIUiEventHandler* handler )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || GUCEF_NULL == handler )
        return false;
    m_handlers[ name ] = handler;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUiEventBindings::UnregisterHandler( const CString& name )
{GUCEF_TRACE;

    return 0 != m_handlers.erase( name );
}

/*-------------------------------------------------------------------------*/

UInt32
CUiEventBindings::UnregisterHandler( CIUiEventHandler* handler )
{GUCEF_TRACE;

    UInt32 removed = 0;
    THandlerMap::iterator i = m_handlers.begin();
    while ( i != m_handlers.end() )
    {
        if ( (*i).second == handler )
        {
            m_handlers.erase( i++ );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

bool
CUiEventBindings::HasHandler( const CString& name ) const
{GUCEF_TRACE;

    return m_handlers.find( name ) != m_handlers.end();
}

/*-------------------------------------------------------------------------*/

bool
CUiEventBindings::ParseBinding( const CString& entry, CString& eventName, CString& handlerName, CString::StringVector& arguments )
{GUCEF_TRACE;

    eventName.Clear();
    handlerName.Clear();
    arguments.clear();

    // scanned by bytes: the separators are ASCII
    const CString text = TrimText( entry );
    const char* chars = text.C_String();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 equals = 0;
    while ( equals < bytes && '=' != chars[ equals ] )
        ++equals;
    if ( 0 == equals || equals >= bytes )
        return false;
    eventName = TrimText( CString( chars, equals ) );

    // the handler is what follows up to the '(' and the arguments are between that and the closing ')'
    const UInt32 callStart = equals + 1;
    UInt32 open = callStart;
    while ( open < bytes && '(' != chars[ open ] )
        ++open;
    UInt32 argumentStart = bytes;
    UInt32 argumentEnd = bytes;
    if ( open < bytes )
    {
        if ( ')' != chars[ bytes - 1 ] )
            return false;
        argumentStart = open + 1;
        argumentEnd = bytes - 1;
    }
    handlerName = TrimText( CString( chars + callStart, open - callStart ) );
    if ( eventName.IsNULLOrEmpty() || handlerName.IsNULLOrEmpty() )
        return false;

    // the arguments are separated by commas outside of quotes; the quotes are not part of an argument
    bool hasArguments = false;
    for ( UInt32 i=argumentStart; i<argumentEnd; ++i )
        hasArguments = hasArguments || ' ' != chars[ i ];
    if ( !hasArguments )
        return true;
    CString current;
    char quote = '\0';
    for ( UInt32 i=argumentStart; i<=argumentEnd; ++i )
    {
        const char c = i < argumentEnd ? chars[ i ] : ',';
        if ( '\0' != quote )
        {
            if ( c == quote )
                quote = '\0';
            else
                current += c;
        }
        else
        if ( ( '"' == c || '\'' == c ) && TrimText( current ).IsNULLOrEmpty() )
        {
            quote = c;
            current.Clear();
        }
        else
        if ( ',' == c )
        {
            arguments.push_back( TrimText( current ) );
            current.Clear();
        }
        else
        {
            current += c;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CEvent*
CUiEventBindings::FindEvent( const CString& eventName )
{GUCEF_TRACE;

    if ( eventName == "Clicked" || eventName == "Activated" )
        return &CWidget::ActivatedEvent;
    if ( eventName == "MouseClick" )
        return &CWidget::MouseClickEvent;
    if ( eventName == "DoubleClicked" )
        return &CWidget::MouseDoubleClickEvent;
    if ( eventName == "MouseDown" )
        return &CWidget::MouseDownEvent;
    if ( eventName == "MouseUp" )
        return &CWidget::MouseUpEvent;
    if ( eventName == "MouseEnter" )
        return &CWidget::MouseFocusReceivedEvent;
    if ( eventName == "MouseLeave" )
        return &CWidget::MouseFocusLostEvent;
    if ( eventName == "ValueChanged" )
        return &CWidget::ValueChangedEvent;
    if ( eventName == "ItemActivated" )
        return &CWidget::ItemActivatedEvent;
    if ( eventName == "KeyDown" )
        return &CWidget::KeyDownEvent;
    if ( eventName == "KeyUp" )
        return &CWidget::KeyUpEvent;
    if ( eventName == "TextInput" )
        return &CWidget::TextInputEvent;
    if ( eventName == "FocusReceived" )
        return &CWidget::KeyboardFocusReceivedEvent;
    if ( eventName == "FocusLost" )
        return &CWidget::KeyboardFocusLostEvent;
    if ( eventName == "PropertyChanged" )
        return &CWidget::PropertyChangedEvent;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUiEventBindings::BindWidget( CWidget& widget, UInt32& made )
{GUCEF_TRACE;

    if ( widget.HasProperty( EWidgetProperty_Bindings ) )
    {
        CString::StringVector entries = widget.GetStringListProperty( EWidgetProperty_Bindings );
        CORE::CNotifier* notifier = static_cast< CORE::CNotifier* >( &widget );
        for ( UInt32 i=0; i<(UInt32)entries.size(); ++i )
        {
            if ( TrimText( entries[ i ] ).IsNULLOrEmpty() )
                continue;
            CString eventName, handlerName;
            CString::StringVector arguments;
            if ( !ParseBinding( entries[ i ], eventName, handlerName, arguments ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UiEventBindings: \"" << widget.GetNamePath() << "\" has the binding \"" << entries[ i ] << "\" that is not of the form Event=Handler(arguments)" );
                continue;
            }
            const CORE::CEvent* event = FindEvent( eventName );
            if ( GUCEF_NULL == event )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UiEventBindings: \"" << widget.GetNamePath() << "\" binds the event \"" << eventName << "\" which is not known" );
                continue;
            }

            TBindingVector& bound = m_bindings[ notifier ];
            bool known = false;
            for ( UInt32 b=0; b<(UInt32)bound.size(); ++b )
                known = known || bound[ b ].GetEntry() == entries[ i ];
            if ( known )
                continue;
            // the destruction of the widget reaches OnNotify(); the events of the bindings go to OnWidgetEvent()
            TEventCallback callback( this, &CUiEventBindings::OnWidgetEvent );
            SubscribeTo( notifier, *event, callback );
            bound.push_back( CBinding( entries[ i ], eventName, event, handlerName, arguments ) );
            ++made;
        }
    }
    const CWidget::TWidgetVector& children = widget.GetChildren();
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
        BindWidget( *children[ i ], made );
}

/*-------------------------------------------------------------------------*/

UInt32
CUiEventBindings::BindTree( CWidget& root )
{GUCEF_TRACE;

    UInt32 made = 0;
    BindWidget( root, made );
    return made;
}

/*-------------------------------------------------------------------------*/

void
CUiEventBindings::UnbindTree( CWidget& root )
{GUCEF_TRACE;

    CORE::CNotifier* notifier = static_cast< CORE::CNotifier* >( &root );
    TBindingMap::iterator i = m_bindings.find( notifier );
    if ( i != m_bindings.end() )
    {
        UnsubscribeFrom( notifier );
        m_bindings.erase( i );
    }
    const CWidget::TWidgetVector& children = root.GetChildren();
    for ( UInt32 c=0; c<(UInt32)children.size(); ++c )
        UnbindTree( *children[ c ] );
}

/*-------------------------------------------------------------------------*/

void
CUiEventBindings::FindUnregisteredHandlers( const CWidget& root, CString::StringVector& names ) const
{GUCEF_TRACE;

    if ( root.HasProperty( EWidgetProperty_Bindings ) )
    {
        CString::StringVector entries = root.GetStringListProperty( EWidgetProperty_Bindings );
        for ( UInt32 i=0; i<(UInt32)entries.size(); ++i )
        {
            CString eventName, handlerName;
            CString::StringVector arguments;
            if ( !ParseBinding( entries[ i ], eventName, handlerName, arguments ) || HasHandler( handlerName ) )
                continue;
            bool listed = false;
            for ( UInt32 n=0; n<(UInt32)names.size(); ++n )
                listed = listed || names[ n ] == handlerName;
            if ( !listed )
                names.push_back( handlerName );
        }
    }
    const CWidget::TWidgetVector& children = root.GetChildren();
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
        FindUnregisteredHandlers( *children[ i ], names );
}

/*-------------------------------------------------------------------------*/

UInt32
CUiEventBindings::GetBindingCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( TBindingMap::const_iterator i = m_bindings.begin(); i != m_bindings.end(); ++i )
        count += (UInt32) (*i).second.size();
    return count;
}

/*-------------------------------------------------------------------------*/

void
CUiEventBindings::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a widget that goes takes its bindings with it
    if ( CORE::CNotifier::DestructionEvent == eventId )
        m_bindings.erase( notifier );
}

/*-------------------------------------------------------------------------*/

void
CUiEventBindings::OnWidgetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    TBindingMap::iterator found = m_bindings.find( notifier );
    if ( found == m_bindings.end() )
        return;

    // a routed event reaches the widget in three phases and also for the widgets below it: the binding is for the event about the widget itself
    const CRoutedEventData* routed = CRoutedEventData::FromCloneable( eventData );
    CWidget* widget = static_cast< CWidget* >( notifier );
    if ( GUCEF_NULL != routed && ( routed->source != widget || EVENTPHASE_TARGET != routed->phase ) )
        return;

    // the handlers may change the bindings: the entries to call are copied first
    const TBindingVector bound = (*found).second;
    for ( UInt32 i=0; i<(UInt32)bound.size(); ++i )
    {
        if ( *bound[ i ].GetEvent() != eventId )
            continue;
        THandlerMap::iterator handler = m_handlers.find( bound[ i ].GetHandlerName() );
        if ( handler == m_handlers.end() )
        {
            if ( m_reportedHandlers.insert( bound[ i ].GetHandlerName() ).second )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UiEventBindings: The handler \"" << bound[ i ].GetHandlerName() << "\" that \"" << widget->GetNamePath() << "\" calls for " << bound[ i ].GetEventName() << " is not registered" );
            continue;
        }
        const CUiEventCall call( widget, bound[ i ].GetEventName(), bound[ i ].GetHandlerName(), bound[ i ].GetArguments(), routed );
        (*handler).second->OnUiEvent( call );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

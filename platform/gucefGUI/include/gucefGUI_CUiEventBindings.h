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


#ifndef GUCEF_GUI_CUIEVENTBINDINGS_H
#define GUCEF_GUI_CUIEVENTBINDINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CIUIEVENTHANDLER_H
#include "gucefGUI_CIUiEventHandler.h"
#define GUCEF_GUI_CIUIEVENTHANDLER_H
#endif /* GUCEF_GUI_CIUIEVENTHANDLER_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Events of widgets as data: the Bindings property of a widget lists entries "Event=Handler(argument,argument)" (the entries of a
 *  string list property, one per line in a layout file), and an application registers handlers by name. BindTree() subscribes to
 *  the events the entries name on a widget and everything below it; when such an event happens at the widget, the handler of
 *  that name is called with a CUiEventCall. CForm::SetEventBindings() makes a form bind the layout it loads.
 *
 *  Event names: Clicked and Activated (the widget was activated: a button was clicked or accepted with the keyboard), MouseClick,
 *  DoubleClicked, MouseDown, MouseUp, MouseEnter, MouseLeave, ValueChanged, ItemActivated, KeyDown, KeyUp, TextInput,
 *  FocusReceived, FocusLost, PropertyChanged. An argument may be written in single or double quotes to hold a comma.
 *
 *  A name that no handler is registered under is reported in the log once, when the first event of that name happens: a handler may
 *  be registered after the layout was loaded. The bindings do not own the handlers; a handler is unregistered before it goes.
 */
class GUCEF_GUI_PUBLIC_CPP CUiEventBindings : public CORE::CObservingNotifier
{
    public:

    CUiEventBindings( void );

    virtual ~CUiEventBindings();

    /** Registers a handler under a name, replacing the one of that name; false for an empty name or no handler */
    bool RegisterHandler( const CString& name, CIUiEventHandler* handler );

    bool UnregisterHandler( const CString& name );

    /** Unregisters every name of the handler; the number of names that went */
    UInt32 UnregisterHandler( CIUiEventHandler* handler );

    bool HasHandler( const CString& name ) const;

    /**
     *  Subscribes to the events that the Bindings of the widget and of every widget below it name; the number of bindings that were made.
     *  An entry that is no binding or names an event that does not exist is reported in the log and skipped, and so is an entry that
     *  is bound already.
     */
    UInt32 BindTree( CWidget& root );

    /** Takes the subscriptions of the widget and of everything below it away */
    void UnbindTree( CWidget& root );

    /** The names of the handlers that the bindings in the tree of the widget call and that no handler is registered under, each once */
    void FindUnregisteredHandlers( const CWidget& root, CString::StringVector& names ) const;

    /** The number of bindings that are subscribed */
    UInt32 GetBindingCount( void ) const;

    /**
     *  Reads an entry "Event=Handler(argument,argument)"; the parentheses are optional for a handler without arguments. False for an
     *  entry that has no event or no handler name.
     */
    static bool ParseBinding( const CString& entry, CString& eventName, CString& handlerName, CString::StringVector& arguments );

    /** The event that a binding names, NULL for a name that is not one of the list above */
    static const CORE::CEvent* FindEvent( const CString& eventName );

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CUiEventBindings( const CUiEventBindings& src );
    CUiEventBindings& operator=( const CUiEventBindings& src );

    /** One entry of the Bindings of a widget */
    class CBinding
    {
        public:

        CBinding( const CString& entry, const CString& eventName, const CORE::CEvent* event, const CString& handlerName, const CString::StringVector& arguments );

        const CString& GetEntry( void ) const;
        const CString& GetEventName( void ) const;
        const CORE::CEvent* GetEvent( void ) const;
        const CString& GetHandlerName( void ) const;
        const CString::StringVector& GetArguments( void ) const;

        private:

        CString m_entry;
        CString m_eventName;
        const CORE::CEvent* m_event;
        CString m_handlerName;
        CString::StringVector m_arguments;
    };

    typedef GUCEF::vector< CBinding > TBindingVector;
    typedef GUCEF::map< CORE::CNotifier*, TBindingVector > TBindingMap;
    typedef GUCEF::map< CString, CIUiEventHandler* > THandlerMap;
    typedef CORE::CTEventHandlerFunctor< CUiEventBindings > TEventCallback;

    void BindWidget( CWidget& widget, UInt32& made );
    void OnWidgetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    private:

    THandlerMap m_handlers;
    TBindingMap m_bindings;
    GUCEF::set< CString > m_reportedHandlers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CUIEVENTBINDINGS_H ? */

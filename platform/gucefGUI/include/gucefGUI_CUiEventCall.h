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


#ifndef GUCEF_GUI_CUIEVENTCALL_H
#define GUCEF_GUI_CUIEVENTCALL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

class CWidget;
class CRoutedEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a handler gets when an event of a widget calls it by name (see CUiEventBindings): the widget the event is about, the name of the
 *  event as the binding wrote it, the name of the handler, the arguments of the binding in the order they were written (without the
 *  quotes around them) and the data of the event, which is NULL for an event that carries none. The call is valid during the handler.
 */
class GUCEF_GUI_PUBLIC_CPP CUiEventCall
{
    public:

    CUiEventCall( CWidget* source, const CString& eventName, const CString& handlerName, const CString::StringVector& arguments, const CRoutedEventData* eventData );

    CWidget* GetSource( void ) const;

    const CString& GetEventName( void ) const;

    const CString& GetHandlerName( void ) const;

    const CString::StringVector& GetArguments( void ) const;

    /** The argument with the index, empty when the binding has fewer */
    const CString& GetArgument( UInt32 index ) const;

    const CRoutedEventData* GetEventData( void ) const;

    private:

    CWidget* m_source;
    CString m_eventName;
    CString m_handlerName;
    CString::StringVector m_arguments;
    const CRoutedEventData* m_eventData;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CUIEVENTCALL_H ? */

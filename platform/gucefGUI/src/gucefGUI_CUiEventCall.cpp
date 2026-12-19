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

#include "gucefGUI_CUiEventCall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUiEventCall::CUiEventCall( CWidget* source, const CString& eventName, const CString& handlerName, const CString::StringVector& arguments, const CRoutedEventData* eventData )
    : m_source( source )
    , m_eventName( eventName )
    , m_handlerName( handlerName )
    , m_arguments( arguments )
    , m_eventData( eventData )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CUiEventCall::GetSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventCall::GetEventName( void ) const
{GUCEF_TRACE;

    return m_eventName;
}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventCall::GetHandlerName( void ) const
{GUCEF_TRACE;

    return m_handlerName;
}

/*-------------------------------------------------------------------------*/

const CString::StringVector&
CUiEventCall::GetArguments( void ) const
{GUCEF_TRACE;

    return m_arguments;
}

/*-------------------------------------------------------------------------*/

const CString&
CUiEventCall::GetArgument( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_arguments.size() ? m_arguments[ index ] : CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CRoutedEventData*
CUiEventCall::GetEventData( void ) const
{GUCEF_TRACE;

    return m_eventData;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

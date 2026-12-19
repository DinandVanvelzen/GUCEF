/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include "gucefINPUT_CInputActionEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputActionEventData::CInputActionEventData( const CString& actionName, const TInputTriggerEvent event, const CInputValue& value, const Float64 elapsedSeconds, const Float64 triggeredSeconds, const Float32 holdProgress )
    : m_actionName( actionName )
    , m_event( event )
    , m_value( value )
    , m_elapsedSeconds( elapsedSeconds )
    , m_triggeredSeconds( triggeredSeconds )
    , m_holdProgress( holdProgress )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEventData::CInputActionEventData( const CInputActionEventData& src )
    : CORE::CICloneable( src )
    , m_actionName( src.m_actionName )
    , m_event( src.m_event )
    , m_value( src.m_value )
    , m_elapsedSeconds( src.m_elapsedSeconds )
    , m_triggeredSeconds( src.m_triggeredSeconds )
    , m_holdProgress( src.m_holdProgress )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEventData::~CInputActionEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CInputActionEventData::GetActionName( void ) const
{GUCEF_TRACE;

    return m_actionName;
}

/*-------------------------------------------------------------------------*/

TInputTriggerEvent
CInputActionEventData::GetEvent( void ) const
{GUCEF_TRACE;

    return m_event;
}

/*-------------------------------------------------------------------------*/

const CInputValue&
CInputActionEventData::GetValue( void ) const
{GUCEF_TRACE;

    return m_value;
}

/*-------------------------------------------------------------------------*/

Float64
CInputActionEventData::GetElapsedSeconds( void ) const
{GUCEF_TRACE;

    return m_elapsedSeconds;
}

/*-------------------------------------------------------------------------*/

Float64
CInputActionEventData::GetTriggeredSeconds( void ) const
{GUCEF_TRACE;

    return m_triggeredSeconds;
}

/*-------------------------------------------------------------------------*/

Float32
CInputActionEventData::GetHoldProgress( void ) const
{GUCEF_TRACE;

    return m_holdProgress;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CInputActionEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CInputActionEventData( *this );
}

/*-------------------------------------------------------------------------*/

CString
CInputActionEventData::EventToString( const TInputTriggerEvent event )
{GUCEF_TRACE;

    switch ( event )
    {
        case INPUTTRIGGEREVENT_TRIGGERED: return "triggered";
        case INPUTTRIGGEREVENT_STARTED: return "started";
        case INPUTTRIGGEREVENT_ONGOING: return "ongoing";
        case INPUTTRIGGEREVENT_COMPLETED: return "completed";
        case INPUTTRIGGEREVENT_CANCELED: return "canceled";
        default: return "none";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

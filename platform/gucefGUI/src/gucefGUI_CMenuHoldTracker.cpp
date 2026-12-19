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

#include "gucefGUI_CMenuHoldTracker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CMenuHoldTracker::DefaultHoldSeconds = 0.6f;
const Float32 CMenuHoldTracker::MinimumHoldSeconds = 0.3f;
const Float32 CMenuHoldTracker::MaximumHoldSeconds = 1.5f;
const UInt32 CMenuHoldTracker::DefaultPressTwiceWindowMs = 1500;
const UInt32 CMenuHoldTracker::ProgressSteps = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuHoldTracker::CMenuHoldTracker( void )
    : m_start( 0 )
    , m_item( -1 )
    , m_control( 0 )
    , m_holdMs( 600 )
    , m_windowMs( DefaultPressTwiceWindowMs )
    , m_state( STATE_IDLE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuHoldTracker::SetHoldSeconds( Float32 seconds )
{GUCEF_TRACE;

    if ( seconds < MinimumHoldSeconds )
        seconds = MinimumHoldSeconds;
    if ( seconds > MaximumHoldSeconds )
        seconds = MaximumHoldSeconds;
    m_holdMs = (UInt32) ( seconds * 1000.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

Float32
CMenuHoldTracker::GetHoldSeconds( void ) const
{GUCEF_TRACE;

    return (Float32) m_holdMs / 1000.0f;
}

/*-------------------------------------------------------------------------*/

void
CMenuHoldTracker::SetPressTwiceWindowMs( UInt32 milliseconds )
{GUCEF_TRACE;

    m_windowMs = milliseconds;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuHoldTracker::GetPressTwiceWindowMs( void ) const
{GUCEF_TRACE;

    return m_windowMs;
}

/*-------------------------------------------------------------------------*/

CMenuHoldTracker::EResult
CMenuHoldTracker::Press( Int32 item, UInt32 control, bool pressTwice, UInt64 nowMs )
{GUCEF_TRACE;

    if ( STATE_AWAITING_SECOND_PRESS == m_state && item == m_item && control == m_control && nowMs - m_start <= (UInt64) m_windowMs )
    {
        m_state = STATE_IDLE;
        m_item = -1;
        return RESULT_CONFIRMED;
    }
    m_item = item;
    m_control = control;
    m_start = nowMs;
    if ( pressTwice )
    {
        m_state = STATE_AWAITING_SECOND_PRESS;
        return RESULT_ARMED;
    }
    m_state = STATE_HOLDING;
    return RESULT_STARTED;
}

/*-------------------------------------------------------------------------*/

CMenuHoldTracker::EResult
CMenuHoldTracker::Release( UInt32 control, UInt64 nowMs )
{GUCEF_TRACE;

    if ( STATE_HOLDING != m_state || control != m_control )
        return RESULT_NONE;
    m_state = STATE_IDLE;
    m_item = -1;
    return nowMs - m_start >= (UInt64) m_holdMs ? RESULT_COMPLETED : RESULT_CANCELED;
}

/*-------------------------------------------------------------------------*/

CMenuHoldTracker::EResult
CMenuHoldTracker::Update( UInt64 nowMs )
{GUCEF_TRACE;

    if ( STATE_HOLDING == m_state && nowMs - m_start >= (UInt64) m_holdMs )
    {
        m_state = STATE_IDLE;
        return RESULT_COMPLETED;
    }
    if ( STATE_AWAITING_SECOND_PRESS == m_state && nowMs - m_start > (UInt64) m_windowMs )
    {
        m_state = STATE_IDLE;
        m_item = -1;
        return RESULT_EXPIRED;
    }
    return RESULT_NONE;
}

/*-------------------------------------------------------------------------*/

CMenuHoldTracker::EResult
CMenuHoldTracker::Cancel( void )
{GUCEF_TRACE;

    const bool holding = STATE_HOLDING == m_state;
    m_state = STATE_IDLE;
    m_item = -1;
    return holding ? RESULT_CANCELED : RESULT_NONE;
}

/*-------------------------------------------------------------------------*/

CMenuHoldTracker::EState
CMenuHoldTracker::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CMenuHoldTracker::IsHolding( void ) const
{GUCEF_TRACE;

    return STATE_HOLDING == m_state;
}

/*-------------------------------------------------------------------------*/

Int32
CMenuHoldTracker::GetItem( void ) const
{GUCEF_TRACE;

    return m_item;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuHoldTracker::GetControl( void ) const
{GUCEF_TRACE;

    return m_control;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuHoldTracker::GetProgressStep( UInt64 nowMs ) const
{GUCEF_TRACE;

    if ( STATE_HOLDING != m_state || 0 == m_holdMs )
        return 0;
    const UInt64 elapsed = nowMs - m_start;
    if ( elapsed >= (UInt64) m_holdMs )
        return ProgressSteps;
    return (UInt32) ( elapsed * ProgressSteps / m_holdMs );
}

/*-------------------------------------------------------------------------*/

Float32
CMenuHoldTracker::GetProgress( UInt64 nowMs ) const
{GUCEF_TRACE;

    return (Float32) GetProgressStep( nowMs ) / (Float32) ProgressSteps;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

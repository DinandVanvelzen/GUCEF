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

#include <string.h>

#include "gucefINPUT_CTouchSurface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CTouchSurface::TouchPointEvent = "GUCEF::INPUT::CTouchSurface::TouchPointEvent";
const CORE::CEvent CTouchSurface::TouchFrameEvent = "GUCEF::INPUT::CTouchSurface::TouchFrameEvent";
const char* CTouchSurface::DeviceType = "GUCEF::INPUT::CTouchSurface";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTouchSurface::RegisterEvents( void )
{GUCEF_TRACE;

    TouchPointEvent.Initialize();
    TouchFrameEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTouchSurface::CTouchSurface( CInputDriver& inputDriver, Int32 deviceId, Int32 contextId )
    : CAbstractInputDevice()
    , m_inputDriver( &inputDriver )
    , m_deviceId( deviceId )
    , m_contextId( contextId )
    , m_pending()
    , m_lastFrame()
    , m_frame()
    , m_frameSerial( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    m_lastFrame.SetDeviceId( deviceId );
    m_lastFrame.SetContextId( contextId );
}

/*-------------------------------------------------------------------------*/

CTouchSurface::~CTouchSurface()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CTouchSurface::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CTouchSurface";
    return typeName;
}

/*-------------------------------------------------------------------------*/

Int32 CTouchSurface::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
Int32 CTouchSurface::GetContextId( void ) const {GUCEF_TRACE; return m_contextId; }
const CTouchFrame& CTouchSurface::GetLastFrame( void ) const {GUCEF_TRACE; return m_lastFrame; }
UInt32 CTouchSurface::GetActiveContactCount( void ) const {GUCEF_TRACE; return m_lastFrame.GetActivePointCount(); }
CInputDriver* CTouchSurface::GetInputDriver( void ) {GUCEF_TRACE; return m_inputDriver; }

/*-------------------------------------------------------------------------*/

void
CTouchSurface::SetPendingPoint( const CTouchPoint& point, UInt64 timestamp )
{GUCEF_TRACE;

    const Int32 index = m_pending.FindPoint( point.GetTouchId() );
    if ( index >= 0 )
    {
        // a second report of the same contact in one frame: the last one counts, an end stays an end
        CTouchPoint& existing = m_pending.GetPoint( (UInt32) index );
        const ETouchPhase earlier = existing.GetPhase();
        existing = point;
        if ( TOUCHPHASE_BEGAN == earlier && point.IsActive() )
            existing.SetPhase( TOUCHPHASE_BEGAN );
    }
    else
    {
        m_pending.AddPoint( point );
    }
    if ( 0 == point.GetTimestampInMicroseconds() )
        m_pending.GetPoint( (UInt32) m_pending.FindPoint( point.GetTouchId() ) ).SetTimestampInMicroseconds( timestamp );
}

/*-------------------------------------------------------------------------*/

void
CTouchSurface::EndFrame( UInt64 timestamp )
{GUCEF_TRACE;

    m_frame.Clear();
    m_frame.SetDeviceId( m_deviceId );
    m_frame.SetContextId( m_contextId );
    m_frame.SetFrameSerial( ++m_frameSerial );
    m_frame.SetTimestampInMicroseconds( timestamp );

    // what touched and was not reported is stationary
    for ( UInt32 i=0; i<m_lastFrame.GetPointCount(); ++i )
    {
        const CTouchPoint& earlier = m_lastFrame.GetPoint( i );
        if ( earlier.IsActive() && m_pending.FindPoint( earlier.GetTouchId() ) < 0 )
        {
            CTouchPoint stationary( earlier );
            stationary.SetPhase( TOUCHPHASE_STATIONARY );
            stationary.SetPreviousPosition( earlier.GetX(), earlier.GetY() );
            m_frame.AddPoint( stationary );
        }
    }

    for ( UInt32 i=0; i<m_pending.GetPointCount(); ++i )
    {
        CTouchPoint point( m_pending.GetPoint( i ) );
        const Int32 earlierIndex = m_lastFrame.FindPoint( point.GetTouchId() );
        if ( earlierIndex >= 0 && m_lastFrame.GetPoint( (UInt32) earlierIndex ).IsActive() )
        {
            const CTouchPoint& earlier = m_lastFrame.GetPoint( (UInt32) earlierIndex );
            point.SetPreviousPosition( earlier.GetX(), earlier.GetY() );
            point.SetStart( earlier.GetStartX(), earlier.GetStartY(), earlier.GetStartTimestampInMicroseconds() );
            if ( TOUCHPHASE_BEGAN == point.GetPhase() )
                point.SetPhase( TOUCHPHASE_MOVED );
        }
        else
        {
            // a contact that ends in the frame it began in still began: it is reported with its end
            point.SetPreviousPosition( point.GetX(), point.GetY() );
            point.SetStart( point.GetX(), point.GetY(), point.GetTimestampInMicroseconds() );
            if ( TOUCHPHASE_MOVED == point.GetPhase() || TOUCHPHASE_STATIONARY == point.GetPhase() )
                point.SetPhase( TOUCHPHASE_BEGAN );
        }
        m_frame.AddPoint( point );
    }
    m_pending.Clear();

    for ( UInt32 i=0; i<m_frame.GetPointCount(); ++i )
    {
        const CTouchPoint& point = m_frame.GetPoint( i );
        if ( TOUCHPHASE_STATIONARY != point.GetPhase() )
        {
            CTouchPointEventData eData( m_deviceId, m_contextId, point );
            if ( !NotifyObservers( TouchPointEvent, &eData ) )
                return;
        }
    }
    m_lastFrame = m_frame;
    NotifyObservers( TouchFrameEvent, &m_frame );
}

/*-------------------------------------------------------------------------*/

void
CTouchSurface::CancelAll( UInt64 timestamp )
{GUCEF_TRACE;

    m_pending.Clear();
    for ( UInt32 i=0; i<m_lastFrame.GetPointCount(); ++i )
    {
        const CTouchPoint& earlier = m_lastFrame.GetPoint( i );
        if ( earlier.IsActive() )
        {
            CTouchPoint cancelled( earlier );
            cancelled.SetPhase( TOUCHPHASE_CANCELLED );
            cancelled.SetFlags( cancelled.GetFlags() | (UInt32) TOUCHPOINTFLAG_CANCELLED_BY_SYSTEM );
            cancelled.SetTimestampInMicroseconds( timestamp );
            m_pending.AddPoint( cancelled );
        }
    }
    if ( m_pending.GetPointCount() > 0 )
        EndFrame( timestamp );
}

/*-------------------------------------------------------------------------*/

const char*
CTouchSurface::GetDeviceType( void ) const
{GUCEF_TRACE;

    return DeviceType;
}

/*-------------------------------------------------------------------------*/

bool
CTouchSurface::IsDeviceType( const char* deviceType ) const
{GUCEF_TRACE;

    return GUCEF_NULL != deviceType && 0 == strcmp( deviceType, DeviceType );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

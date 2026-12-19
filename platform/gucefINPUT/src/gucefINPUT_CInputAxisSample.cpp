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

#include <math.h>

#include "gucefINPUT_CInputAxisSample.h"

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

CInputAxisSample::CInputAxisSample( void )
    : m_rawX( 0.0f )
    , m_rawY( 0.0f )
    , m_rawMagnitude( 0.0f )
    , m_processedX( 0.0f )
    , m_processedY( 0.0f )
    , m_processedMagnitude( 0.0f )
    , m_innerDeadZone( 0.0f )
    , m_outerDeadZone( 1.0f )
    , m_timestamp( 0 )
    , m_frameSerial( 0 )
    , m_releasing( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputAxisSample::CInputAxisSample( Float32 x, Float32 y, bool releasing )
    : m_rawX( 0.0f )
    , m_rawY( 0.0f )
    , m_rawMagnitude( 0.0f )
    , m_processedX( 0.0f )
    , m_processedY( 0.0f )
    , m_processedMagnitude( 0.0f )
    , m_innerDeadZone( 0.0f )
    , m_outerDeadZone( 1.0f )
    , m_timestamp( 0 )
    , m_frameSerial( 0 )
    , m_releasing( releasing )
{GUCEF_TRACE;

    SetRaw( x, y );
    SetProcessed( x, y );
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetRaw( Float32 x, Float32 y )
{GUCEF_TRACE;

    m_rawX = x;
    m_rawY = y;
    m_rawMagnitude = (Float32) sqrt( x * x + y * y );
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetRawX( void ) const
{GUCEF_TRACE;

    return m_rawX;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetRawY( void ) const
{GUCEF_TRACE;

    return m_rawY;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetRawMagnitude( void ) const
{GUCEF_TRACE;

    return m_rawMagnitude;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetProcessed( Float32 x, Float32 y )
{GUCEF_TRACE;

    m_processedX = x;
    m_processedY = y;
    m_processedMagnitude = (Float32) sqrt( x * x + y * y );
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetProcessedX( void ) const
{GUCEF_TRACE;

    return m_processedX;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetProcessedY( void ) const
{GUCEF_TRACE;

    return m_processedY;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetProcessedMagnitude( void ) const
{GUCEF_TRACE;

    return m_processedMagnitude;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetDeadZones( Float32 inner, Float32 outer )
{GUCEF_TRACE;

    m_innerDeadZone = inner;
    m_outerDeadZone = outer;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetInnerDeadZone( void ) const
{GUCEF_TRACE;

    return m_innerDeadZone;
}

/*-------------------------------------------------------------------------*/

Float32
CInputAxisSample::GetOuterDeadZone( void ) const
{GUCEF_TRACE;

    return m_outerDeadZone;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetReleasing( bool releasing )
{GUCEF_TRACE;

    m_releasing = releasing;
}

/*-------------------------------------------------------------------------*/

bool
CInputAxisSample::IsReleasing( void ) const
{GUCEF_TRACE;

    return m_releasing;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetTimestampInMicroseconds( UInt64 timestamp )
{GUCEF_TRACE;

    m_timestamp = timestamp;
}

/*-------------------------------------------------------------------------*/

UInt64
CInputAxisSample::GetTimestampInMicroseconds( void ) const
{GUCEF_TRACE;

    return m_timestamp;
}

/*-------------------------------------------------------------------------*/

void
CInputAxisSample::SetFrameSerial( UInt64 serial )
{GUCEF_TRACE;

    m_frameSerial = serial;
}

/*-------------------------------------------------------------------------*/

UInt64
CInputAxisSample::GetFrameSerial( void ) const
{GUCEF_TRACE;

    return m_frameSerial;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefINPUT_CTriggerResponse.h"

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

const Float32 CTriggerResponse::DefaultInnerDeadZone = 0.05f;
const Float32 CTriggerResponse::DefaultOuterDeadZone = 0.98f;
const Float32 CTriggerResponse::DefaultPressThreshold = 0.5f;
const Float32 CTriggerResponse::DefaultReleaseThreshold = 0.35f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTriggerResponse::CTriggerResponse( void )
    : m_innerDeadZone( DefaultInnerDeadZone )
    , m_outerDeadZone( DefaultOuterDeadZone )
    , m_curveExponent( 1.0f )
    , m_pressThreshold( DefaultPressThreshold )
    , m_releaseThreshold( DefaultReleaseThreshold )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTriggerResponse::SetDeadZones( Float32 inner, Float32 outer )
{GUCEF_TRACE;

    if ( inner < 0.0f )
        inner = 0.0f;
    if ( outer > 1.0f )
        outer = 1.0f;
    if ( outer < inner + 0.05f )
        outer = inner + 0.05f;
    m_innerDeadZone = inner;
    m_outerDeadZone = outer;
}

/*-------------------------------------------------------------------------*/

Float32 CTriggerResponse::GetInnerDeadZone( void ) const {GUCEF_TRACE; return m_innerDeadZone; }
Float32 CTriggerResponse::GetOuterDeadZone( void ) const {GUCEF_TRACE; return m_outerDeadZone; }
Float32 CTriggerResponse::GetCurveExponent( void ) const {GUCEF_TRACE; return m_curveExponent; }
Float32 CTriggerResponse::GetPressThreshold( void ) const {GUCEF_TRACE; return m_pressThreshold; }
Float32 CTriggerResponse::GetReleaseThreshold( void ) const {GUCEF_TRACE; return m_releaseThreshold; }

/*-------------------------------------------------------------------------*/

void
CTriggerResponse::SetCurveExponent( Float32 exponent )
{GUCEF_TRACE;

    m_curveExponent = exponent > 0.0f ? exponent : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CTriggerResponse::SetButtonThresholds( Float32 press, Float32 release )
{GUCEF_TRACE;

    if ( release > press )
        release = press;
    m_pressThreshold = press;
    m_releaseThreshold = release;
}

/*-------------------------------------------------------------------------*/

Float32
CTriggerResponse::Process( Float32 raw ) const
{GUCEF_TRACE;

    if ( raw <= m_innerDeadZone )
        return 0.0f;
    Float32 scaled = ( raw - m_innerDeadZone ) / ( m_outerDeadZone - m_innerDeadZone );
    if ( scaled > 1.0f )
        scaled = 1.0f;
    if ( 1.0f != m_curveExponent )
        scaled = powf( scaled, m_curveExponent );
    return scaled;
}

/*-------------------------------------------------------------------------*/

bool
CTriggerResponse::IsPressed( Float32 raw, bool wasPressed ) const
{GUCEF_TRACE;

    if ( wasPressed )
        return raw >= m_releaseThreshold;
    return raw >= m_pressThreshold;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

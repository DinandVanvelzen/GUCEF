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

#include "gucefINPUT_CHapticEffect.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float32
ClampUnit( Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHapticEffect::CHapticEffect( void )
    : m_lowFrequency( 0.0f )
    , m_highFrequency( 0.0f )
    , m_leftTrigger( 0.0f )
    , m_rightTrigger( 0.0f )
    , m_duration( 0 )
    , m_attack( 0 )
    , m_decay( 0 )
    , m_devicePattern( DEVICEHAPTICPATTERN_TICK )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHapticEffect::CHapticEffect( Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds, EDeviceHapticPattern devicePattern )
    : m_lowFrequency( ClampUnit( lowFrequency ) )
    , m_highFrequency( ClampUnit( highFrequency ) )
    , m_leftTrigger( 0.0f )
    , m_rightTrigger( 0.0f )
    , m_duration( durationInMilliseconds )
    , m_attack( 0 )
    , m_decay( 0 )
    , m_devicePattern( devicePattern )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CHapticEffect::SetLowFrequency( Float32 strength ) {GUCEF_TRACE; m_lowFrequency = ClampUnit( strength ); }
Float32 CHapticEffect::GetLowFrequency( void ) const {GUCEF_TRACE; return m_lowFrequency; }
void CHapticEffect::SetHighFrequency( Float32 strength ) {GUCEF_TRACE; m_highFrequency = ClampUnit( strength ); }
Float32 CHapticEffect::GetHighFrequency( void ) const {GUCEF_TRACE; return m_highFrequency; }
void CHapticEffect::SetLeftTrigger( Float32 strength ) {GUCEF_TRACE; m_leftTrigger = ClampUnit( strength ); }
Float32 CHapticEffect::GetLeftTrigger( void ) const {GUCEF_TRACE; return m_leftTrigger; }
void CHapticEffect::SetRightTrigger( Float32 strength ) {GUCEF_TRACE; m_rightTrigger = ClampUnit( strength ); }
Float32 CHapticEffect::GetRightTrigger( void ) const {GUCEF_TRACE; return m_rightTrigger; }
void CHapticEffect::SetDurationInMilliseconds( UInt32 duration ) {GUCEF_TRACE; m_duration = duration; }
UInt32 CHapticEffect::GetDurationInMilliseconds( void ) const {GUCEF_TRACE; return m_duration; }
void CHapticEffect::SetEnvelope( UInt32 attackInMilliseconds, UInt32 decayInMilliseconds ) {GUCEF_TRACE; m_attack = attackInMilliseconds; m_decay = decayInMilliseconds; }
UInt32 CHapticEffect::GetAttackInMilliseconds( void ) const {GUCEF_TRACE; return m_attack; }
UInt32 CHapticEffect::GetDecayInMilliseconds( void ) const {GUCEF_TRACE; return m_decay; }
bool CHapticEffect::HasEnvelope( void ) const {GUCEF_TRACE; return m_attack > 0 || m_decay > 0; }
void CHapticEffect::SetDevicePattern( EDeviceHapticPattern pattern ) {GUCEF_TRACE; m_devicePattern = pattern; }
EDeviceHapticPattern CHapticEffect::GetDevicePattern( void ) const {GUCEF_TRACE; return m_devicePattern; }

/*-------------------------------------------------------------------------*/

Float32
CHapticEffect::GetEnvelopeFactor( UInt32 elapsedInMilliseconds ) const
{GUCEF_TRACE;

    if ( elapsedInMilliseconds >= m_duration )
        return 0.0f;
    Float32 factor = 1.0f;
    if ( m_attack > 0 && elapsedInMilliseconds < m_attack )
        factor = (Float32) elapsedInMilliseconds / (Float32) m_attack;
    const UInt32 remaining = m_duration - elapsedInMilliseconds;
    if ( m_decay > 0 && remaining < m_decay )
    {
        const Float32 decayFactor = (Float32) remaining / (Float32) m_decay;
        if ( decayFactor < factor )
            factor = decayFactor;
    }
    return factor;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefINPUT_CTouchPoint.h"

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

CTouchPoint::CTouchPoint( void )
    : m_touchId( -1 )
    , m_phase( TOUCHPHASE_BEGAN )
    , m_x( 0.0f )
    , m_y( 0.0f )
    , m_previousX( 0.0f )
    , m_previousY( 0.0f )
    , m_startX( 0.0f )
    , m_startY( 0.0f )
    , m_startTimestamp( 0 )
    , m_pressure( -1.0f )
    , m_majorAxis( 0.0f )
    , m_minorAxis( 0.0f )
    , m_toolType( TOUCHTOOLTYPE_FINGER )
    , m_flags( 0 )
    , m_timestamp( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CTouchPoint::SetTouchId( Int32 touchId ) {GUCEF_TRACE; m_touchId = touchId; }
Int32 CTouchPoint::GetTouchId( void ) const {GUCEF_TRACE; return m_touchId; }
void CTouchPoint::SetPhase( ETouchPhase phase ) {GUCEF_TRACE; m_phase = phase; }
ETouchPhase CTouchPoint::GetPhase( void ) const {GUCEF_TRACE; return m_phase; }
bool CTouchPoint::IsActive( void ) const {GUCEF_TRACE; return TOUCHPHASE_ENDED != m_phase && TOUCHPHASE_CANCELLED != m_phase; }
void CTouchPoint::SetPosition( Float32 x, Float32 y ) {GUCEF_TRACE; m_x = x; m_y = y; }
Float32 CTouchPoint::GetX( void ) const {GUCEF_TRACE; return m_x; }
Float32 CTouchPoint::GetY( void ) const {GUCEF_TRACE; return m_y; }
void CTouchPoint::SetPreviousPosition( Float32 x, Float32 y ) {GUCEF_TRACE; m_previousX = x; m_previousY = y; }
Float32 CTouchPoint::GetPreviousX( void ) const {GUCEF_TRACE; return m_previousX; }
Float32 CTouchPoint::GetPreviousY( void ) const {GUCEF_TRACE; return m_previousY; }
void CTouchPoint::SetStart( Float32 x, Float32 y, UInt64 timestampInMicroseconds ) {GUCEF_TRACE; m_startX = x; m_startY = y; m_startTimestamp = timestampInMicroseconds; }
Float32 CTouchPoint::GetStartX( void ) const {GUCEF_TRACE; return m_startX; }
Float32 CTouchPoint::GetStartY( void ) const {GUCEF_TRACE; return m_startY; }
UInt64 CTouchPoint::GetStartTimestampInMicroseconds( void ) const {GUCEF_TRACE; return m_startTimestamp; }
void CTouchPoint::SetPressure( Float32 pressure ) {GUCEF_TRACE; m_pressure = pressure; }
Float32 CTouchPoint::GetPressure( void ) const {GUCEF_TRACE; return m_pressure; }
void CTouchPoint::SetContactSize( Float32 majorAxisInMm, Float32 minorAxisInMm ) {GUCEF_TRACE; m_majorAxis = majorAxisInMm; m_minorAxis = minorAxisInMm; }
Float32 CTouchPoint::GetContactMajorAxisInMm( void ) const {GUCEF_TRACE; return m_majorAxis; }
Float32 CTouchPoint::GetContactMinorAxisInMm( void ) const {GUCEF_TRACE; return m_minorAxis; }
void CTouchPoint::SetToolType( ETouchToolType toolType ) {GUCEF_TRACE; m_toolType = toolType; }
ETouchToolType CTouchPoint::GetToolType( void ) const {GUCEF_TRACE; return m_toolType; }
void CTouchPoint::SetFlags( UInt32 flags ) {GUCEF_TRACE; m_flags = flags; }
UInt32 CTouchPoint::GetFlags( void ) const {GUCEF_TRACE; return m_flags; }
void CTouchPoint::SetTimestampInMicroseconds( UInt64 timestamp ) {GUCEF_TRACE; m_timestamp = timestamp; }
UInt64 CTouchPoint::GetTimestampInMicroseconds( void ) const {GUCEF_TRACE; return m_timestamp; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

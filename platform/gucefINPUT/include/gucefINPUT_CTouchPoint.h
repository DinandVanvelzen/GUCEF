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

#ifndef GUCEF_INPUT_CTOUCHPOINT_H
#define GUCEF_INPUT_CTOUCHPOINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_TOUCHTYPES_H
#include "gucefINPUT_TouchTypes.h"
#define GUCEF_INPUT_TOUCHTYPES_H
#endif /* GUCEF_INPUT_TOUCHTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One contact of a touch surface in one touch frame: its id (stable while the contact lasts), its phase, its position
 *  in window pixels with the previous and the start position, the time it began, pressure (0..1, -1 when unknown),
 *  contact size in mm (0 when unknown), what touches, flags and the time stamp in microseconds.
 */
class GUCEF_INPUT_PUBLIC_CPP CTouchPoint
{
    public:

    CTouchPoint( void );

    void SetTouchId( Int32 touchId );
    Int32 GetTouchId( void ) const;

    void SetPhase( ETouchPhase phase );
    ETouchPhase GetPhase( void ) const;

    /** Whether the contact still touches after this frame: not ended and not cancelled */
    bool IsActive( void ) const;

    void SetPosition( Float32 x, Float32 y );
    Float32 GetX( void ) const;
    Float32 GetY( void ) const;

    void SetPreviousPosition( Float32 x, Float32 y );
    Float32 GetPreviousX( void ) const;
    Float32 GetPreviousY( void ) const;

    void SetStart( Float32 x, Float32 y, UInt64 timestampInMicroseconds );
    Float32 GetStartX( void ) const;
    Float32 GetStartY( void ) const;
    UInt64 GetStartTimestampInMicroseconds( void ) const;

    void SetPressure( Float32 pressure );
    Float32 GetPressure( void ) const;

    void SetContactSize( Float32 majorAxisInMm, Float32 minorAxisInMm );
    Float32 GetContactMajorAxisInMm( void ) const;
    Float32 GetContactMinorAxisInMm( void ) const;

    void SetToolType( ETouchToolType toolType );
    ETouchToolType GetToolType( void ) const;

    /** A combination of ETouchPointFlag */
    void SetFlags( UInt32 flags );
    UInt32 GetFlags( void ) const;

    void SetTimestampInMicroseconds( UInt64 timestamp );
    UInt64 GetTimestampInMicroseconds( void ) const;

    private:

    Int32 m_touchId;
    ETouchPhase m_phase;
    Float32 m_x;
    Float32 m_y;
    Float32 m_previousX;
    Float32 m_previousY;
    Float32 m_startX;
    Float32 m_startY;
    UInt64 m_startTimestamp;
    Float32 m_pressure;
    Float32 m_majorAxis;
    Float32 m_minorAxis;
    ETouchToolType m_toolType;
    UInt32 m_flags;
    UInt64 m_timestamp;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CTOUCHPOINT_H ? */

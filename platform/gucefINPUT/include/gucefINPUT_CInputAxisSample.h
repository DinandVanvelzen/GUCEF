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

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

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
 *  The value of a 2D (or 1D: y is 0) analog action in one input pulse: the raw vector (after mapping and calibration,
 *  before the dead zone), the processed vector (after the dead zone and the response curve), the magnitude of each, the
 *  inner and outer dead zone in use, whether the raw magnitude is falling fast (Releasing: a stick that springs back
 *  through its centre), the time stamp of the device in microseconds and the serial of the input frame.
 *
 *  A value class with the fields the menus read. The stick processing that fills it (dead zones, response curves,
 *  anti-snapback) and its delivery as action values are part of the gamepad and action work of gucefINPUT, which
 *  extends this class; here it is set by whoever has the values (a test, an input driver).
 */
class GUCEF_INPUT_PUBLIC_CPP CInputAxisSample
{
    public:

    CInputAxisSample( void );

    /** A sample with the processed vector; the raw vector is the same and the magnitudes are their lengths */
    CInputAxisSample( Float32 x, Float32 y, bool releasing = false );

    void SetRaw( Float32 x, Float32 y );
    Float32 GetRawX( void ) const;
    Float32 GetRawY( void ) const;
    Float32 GetRawMagnitude( void ) const;

    void SetProcessed( Float32 x, Float32 y );
    Float32 GetProcessedX( void ) const;
    Float32 GetProcessedY( void ) const;
    Float32 GetProcessedMagnitude( void ) const;

    void SetDeadZones( Float32 inner, Float32 outer );
    Float32 GetInnerDeadZone( void ) const;
    Float32 GetOuterDeadZone( void ) const;

    /** The raw magnitude is falling fast: a stick that is let go */
    void SetReleasing( bool releasing );
    bool IsReleasing( void ) const;

    void SetTimestampInMicroseconds( UInt64 timestamp );
    UInt64 GetTimestampInMicroseconds( void ) const;

    void SetFrameSerial( UInt64 serial );
    UInt64 GetFrameSerial( void ) const;

    private:

    Float32 m_rawX;
    Float32 m_rawY;
    Float32 m_rawMagnitude;
    Float32 m_processedX;
    Float32 m_processedY;
    Float32 m_processedMagnitude;
    Float32 m_innerDeadZone;
    Float32 m_outerDeadZone;
    UInt64 m_timestamp;
    UInt64 m_frameSerial;
    bool m_releasing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

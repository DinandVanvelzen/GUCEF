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

#ifndef GUCEF_INPUT_CSTICKDIRECTIONFILTER_H
#define GUCEF_INPUT_CSTICKDIRECTIONFILTER_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A direction of a stick used as a D-pad */
enum EInputStickDirection
{
    INPUTSTICKDIRECTION_NONE = 0    ,
    INPUTSTICKDIRECTION_UP          ,
    INPUTSTICKDIRECTION_DOWN        ,
    INPUTSTICKDIRECTION_LEFT        ,
    INPUTSTICKDIRECTION_RIGHT       ,
    INPUTSTICKDIRECTION_UP_LEFT     ,
    INPUTSTICKDIRECTION_UP_RIGHT    ,
    INPUTSTICKDIRECTION_DOWN_LEFT   ,
    INPUTSTICKDIRECTION_DOWN_RIGHT  ,

    INPUTSTICKDIRECTION_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns a stick into directions, as a D-pad: radial hysteresis (a direction is taken at the take threshold and kept
 *  down to the keep threshold), angular hysteresis (a held direction is kept until the stick is past the border of its
 *  sector by the hysteresis angle) and auto-repeat (a first repeat after the repeat delay, then one per interval).
 *  Four sectors (up, down, left, right) or eight (with the diagonals). Y is positive down.
 */
class GUCEF_INPUT_PUBLIC_CPP CStickDirectionFilter
{
    public:

    static const Float32 DefaultTakeThreshold;
    static const Float32 DefaultKeepThreshold;
    static const Float32 DefaultAngularHysteresisInDegrees;
    static const UInt32 DefaultRepeatDelayInMilliseconds;
    static const UInt32 DefaultRepeatIntervalInMilliseconds;

    CStickDirectionFilter( void );

    void SetThresholds( Float32 take, Float32 keep );
    Float32 GetTakeThreshold( void ) const;
    Float32 GetKeepThreshold( void ) const;

    void SetAngularHysteresisInDegrees( Float32 degrees );
    Float32 GetAngularHysteresisInDegrees( void ) const;

    /** 4 or 8 */
    void SetSectorCount( UInt32 sectorCount );
    UInt32 GetSectorCount( void ) const;

    /** A delay of 0 turns auto-repeat off */
    void SetRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds );
    UInt32 GetRepeatDelayInMilliseconds( void ) const;
    UInt32 GetRepeatIntervalInMilliseconds( void ) const;

    /** Feeds a stick vector; afterwards the Has* queries describe what this update did */
    void Update( Float32 x, Float32 y, UInt64 timeInMicroseconds );

    /** The direction held now, INPUTSTICKDIRECTION_NONE at rest */
    EInputStickDirection GetDirection( void ) const;

    /** A direction was taken in the last update (from rest or from another direction) */
    bool HasPressed( void ) const;

    /** The held direction repeated in the last update */
    bool HasRepeated( void ) const;

    /** The direction held before the last update was let go in it */
    bool HasReleased( void ) const;

    /** The direction let go in the last update */
    EInputStickDirection GetReleasedDirection( void ) const;

    void Reset( void );

    private:

    EInputStickDirection SectorOf( Float32 angleInDegrees, Float32 widening ) const;

    Float32 m_takeThreshold;
    Float32 m_keepThreshold;
    Float32 m_angularHysteresis;
    UInt32 m_sectorCount;
    UInt32 m_repeatDelay;
    UInt32 m_repeatInterval;
    EInputStickDirection m_direction;
    EInputStickDirection m_releasedDirection;
    UInt64 m_nextRepeat;
    bool m_pressed;
    bool m_repeated;
    bool m_released;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CSTICKDIRECTIONFILTER_H ? */

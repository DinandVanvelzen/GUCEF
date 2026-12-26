/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CSPRITEANIMATION_H
#define GUCEF_IMAGE_CSPRITEANIMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The course of an animated sprite, without its pictures: how long every frame is shown, from how many directions it can be seen,
 *  whether it comes round again, and the events a program hangs on its frames (a shot, a footstep). All sizes of a sprite
 *  (CSpriteSheet) share one course, so a player (CSpritePlayer) does not notice when another size is shown.
 *
 *  Direction d of D shows the subject turned d * 360/D degrees counter clockwise, seen from above, from how it stands in direction 0.
 */
class GUCEF_IMAGE_EXPORT_CPP CSpriteAnimation
{
    public:

    enum ELimits
    {
        MAX_FRAMES              = 1024  ,
        MAX_DIRECTIONS          = 64    ,
        MAX_PICTURES            = 4096  ,   /**< frames times directions */
        MAX_FRAME_DURATION_MS   = 60000 ,
        MAX_EVENTS              = 1024
    };

    /** Something that happens when a frame starts to show */
    class SEvent
    {
        public:

        CORE::CString name;
        UInt32 frame;

        SEvent( void ) : name(), frame( 0 ) {}
    };

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< SEvent > TEventVector;

    CSpriteAnimation( void );

    CSpriteAnimation( const CSpriteAnimation& src );

    ~CSpriteAnimation();

    CSpriteAnimation& operator=( const CSpriteAnimation& src );

    /** Sets the course and drops the events. False with the reason, and nothing changes, for numbers outside the limits or a duration of 0 */
    bool Set( const CORE::CString& name, const TUInt32Vector& durationsInMs, UInt32 directions, bool loops, CORE::CString& reason );

    const CORE::CString& GetName( void ) const;

    UInt32 GetFrameCount( void ) const;

    /** 0 for a frame that is not there */
    UInt32 GetFrameDurationInMs( UInt32 frame ) const;

    UInt32 GetTotalDurationInMs( void ) const;

    UInt32 GetDirectionCount( void ) const;

    /** The direction nearest to an angle in degrees (any number of turns); halfway between two it is the next one. 0 for what is no angle */
    UInt32 GetDirectionForAngle( Float32 degrees ) const;

    /** Whether the animation is made to be repeated */
    bool IsLooping( void ) const;

    /** Whether the other has the same name, frames, durations, directions and loop; the events do not count */
    bool IsSameCourse( const CSpriteAnimation& other ) const;

    /** Hangs an event on a frame, behind those the frame has. False without a name, for a frame that is not there and past MAX_EVENTS */
    bool AddEvent( const CORE::CString& name, UInt32 frame );

    void ClearEvents( void );

    /** The events in the order of their frames */
    const TEventVector& GetEvents( void ) const;

    private:

    CORE::CString m_name;
    TUInt32Vector m_durations;
    UInt32 m_totalDuration;
    UInt32 m_directions;
    bool m_loops;
    TEventVector m_events;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CSPRITEANIMATION_H ? */

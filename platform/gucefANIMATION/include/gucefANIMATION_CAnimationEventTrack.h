/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H
#define GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The events of a clip, ordered by time (events at the same time keep the order they were added in). An event has a
 *  name, kept as an id of the module's CAnimationNameTable, an integer and a float payload and optionally a string
 *  payload from the string table of the track ("footstep" with the foot as integer, "sound" with the cue name).
 *
 *  Adding allocates; every query is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationEventTrack
{
    public:

    struct SEvent
    {
        Float32 time;
        UInt32 id;              /**< of the name in the module's name table */
        Int32 intValue;
        Float32 floatValue;
        Int32 stringIndex;      /**< into the string table, -1 for no string payload */

        SEvent( void ) : time( 0.0f ), id( 0 ), intValue( 0 ), floatValue( 0.0f ), stringIndex( -1 ) {}
    };

    CAnimationEventTrack( void );

    /** False, adding nothing, for an empty name, a negative or non-finite time or a non-finite float payload */
    bool AddEvent( Float32 time                                              ,
                   const CORE::CString& name                                 ,
                   Int32 intValue = 0                                        ,
                   Float32 floatValue = 0.0f                                 ,
                   const CORE::CString& stringValue = CORE::CString::Empty   );

    void Clear( void );

    UInt32 GetEventCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetEventCount() */
    const SEvent& GetEvent( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The times of the events, contiguous and ascending (see CTimeWindowEventCollector); NULL without events */
    const Float32* GetTimes( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CORE::CString& GetEventName( UInt32 index ) const;

    /** The string payload, empty when the event has none */
    const CORE::CString& GetEventString( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< SEvent > TEventVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< CORE::CString > TStringVector;

    TEventVector m_events;
    TFloat32Vector m_times;
    TStringVector m_strings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H ? */

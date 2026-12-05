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

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#define GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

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
 *  The clip events that an update crossed, in the order they were crossed, with the source that played them and its
 *  weight. The capacity is fixed when the buffer is made or resized; an update that crosses more events than fit
 *  counts the rest as overflow and never grows the buffer. The first overflow of a buffer is logged once.
 *
 *  Records point at the clip of their source, which the binding of that source keeps alive; read them before the
 *  binding is released. Every member except the constructor and SetCapacity() is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationEventBuffer
{
    public:

    /** The capacity of a buffer that states none */
    static const UInt32 DefaultCapacity = 32;

    struct SRecord
    {
        const CAnimationClip* clip;     /**< the clip of the event */
        UInt32 eventIndex;              /**< into the event track of the clip */
        UInt32 id;                      /**< the name id of the event (CAnimationNameTable) */
        Float32 time;                   /**< clip-local time of the event */
        Int32 intValue;
        Float32 floatValue;
        Int32 stringIndex;              /**< -1 for no string payload */
        Float32 weight;                 /**< the weight of the source when it fired */
        UInt32 source;                  /**< the id the source was given (CAnimationPlayer::SetSourceId()) */
        SRecord( void );
    };

    explicit CAnimationEventBuffer( UInt32 capacity = DefaultCapacity );
    CAnimationEventBuffer( const CAnimationEventBuffer& src );
    ~CAnimationEventBuffer();
    CAnimationEventBuffer& operator=( const CAnimationEventBuffer& src );

    /** Allocates; empties the buffer */
    void SetCapacity( UInt32 capacity );

    UInt32 GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Empties the buffer for the next update; the overflow total is kept */
    void Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False, counting an overflow, when the buffer is full */
    bool Add( const SRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Adds an event of a clip as a record.
     *
     *  @return false, counting an overflow, when the buffer is full; false without one for an invalid event index
     */
    bool AddEvent( const CAnimationClip& clip, UInt32 eventIndex, Float32 weight, UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Counts events that did not fit without adding them, for producers that know they will not fit */
    void CountOverflow( UInt32 events ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool IsFull( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetCount() */
    const SRecord& GetRecord( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The string payload of a record, empty when it has none */
    const CORE::CString& GetString( const SRecord& record ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The events that did not fit since the last Clear() */
    UInt32 GetOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The events that did not fit over the life of the buffer */
    UInt64 GetTotalOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< SRecord > TRecordVector;

    TRecordVector m_records;        /**< sized to the capacity once */
    UInt32 m_count;
    UInt32 m_overflow;
    UInt64 m_totalOverflow;
    bool m_overflowLogged;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H ? */

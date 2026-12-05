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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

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
 *  The data of the events of a CAnimationGraphInstance. The instance keeps one object per
 *  event kind and refills it for every event, so dispatching allocates nothing: the texts are references into the
 *  definition, the clip and the name table, valid during the notification. An observer that keeps the data clones it;
 *  a clone owns copies of the texts.
 *  - AnimationNotifyEvent: event id and name, int, float and string payloads, source node, weight, clip time;
 *  - StateEnteredEvent, StateExitedEvent: state machine node and state ids;
 *  - TransitionStartedEvent, TransitionEndedEvent: state machine node, from and to state ids, interrupted flag;
 *  - ClipEndedEvent: the source node.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphEventData : public CORE::CICloneable
{
    public:

    CAnimationGraphEventData( void );

    /** A copy that owns its texts */
    CAnimationGraphEventData( const CAnimationGraphEventData& src );

    virtual ~CAnimationGraphEventData() GUCEF_VIRTUAL_OVERRIDE;

    CAnimationGraphEventData& operator=( const CAnimationGraphEventData& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The id of the event name in the module's name table */
    UInt32 GetEventId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetEventName( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Int32 GetIntValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 GetFloatValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    /** The string payload, empty for none */
    const CORE::CString& GetStringValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    /** The index of the node in the graph definition */
    UInt32 GetSourceNode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetSourceNodeId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    /** The weight of the source when the event fired */
    Float32 GetWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    /** The clip-local time of the event */
    Float32 GetClipTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetFromState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetToState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool GetInterrupted( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Fills the data of an AnimationNotifyEvent; the texts must outlive the use of the data */
    void SetNotify( UInt32 eventId                      ,
                    const CORE::CString* eventName      ,
                    Int32 intValue                      ,
                    Float32 floatValue                  ,
                    const CORE::CString* stringValue    ,
                    UInt32 sourceNode                   ,
                    const CORE::CString* sourceNodeId   ,
                    Float32 weight                      ,
                    Float32 clipTime                    ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Fills the data of a ClipEndedEvent */
    void SetSource( UInt32 sourceNode, const CORE::CString* sourceNodeId ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Fills the data of the state and transition events; 'toState' is NULL for the state events */
    void SetStates( UInt32 stateMachineNode                 ,
                    const CORE::CString* stateMachineId     ,
                    const CORE::CString* fromState          ,
                    const CORE::CString* toState            ,
                    bool interrupted                        ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    void Reset( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void TakeOwnership( const CAnimationGraphEventData& src );

    private:

    const CORE::CString* m_eventName;
    const CORE::CString* m_stringValue;
    const CORE::CString* m_sourceNodeId;
    const CORE::CString* m_fromState;
    const CORE::CString* m_toState;
    CORE::CString m_ownedTexts[ 5 ];    /**< copies: the texts of a clone */
    UInt32 m_eventId;
    Int32 m_intValue;
    Float32 m_floatValue;
    UInt32 m_sourceNode;
    Float32 m_weight;
    Float32 m_clipTime;
    bool m_interrupted;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H ? */

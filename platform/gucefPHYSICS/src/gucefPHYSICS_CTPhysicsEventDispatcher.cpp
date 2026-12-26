/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSEVENTS_H
#include "gucefPHYSICS_CPhysicsEvents.h"
#define GUCEF_PHYSICS_CPHYSICSEVENTS_H
#endif /* GUCEF_PHYSICS_CPHYSICSEVENTS_H ? */

#include "gucefPHYSICS_CTPhysicsEventDispatcher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsEventDispatcher< T, TPosition >::CTPhysicsEventDispatcher( void )
    : CORE::CObserver()
    , m_attachedNotifier( GUCEF_NULL )
    , m_listeners()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsEventDispatcher< T, TPosition >::~CTPhysicsEventDispatcher()
{
    DetachFromNotifier();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::AttachToNotifier( CORE::CNotifier* worldNotifier )
{
    if ( m_attachedNotifier == worldNotifier )
        return;
    DetachFromNotifier();
    if ( GUCEF_NULL == worldNotifier )
        return;
    m_attachedNotifier = worldNotifier;
    SubscribeTo( m_attachedNotifier, CPhysicsEvents::ContactEventsEvent );
    SubscribeTo( m_attachedNotifier, CPhysicsEvents::SensorEventsEvent );
    SubscribeTo( m_attachedNotifier, CPhysicsEvents::BodyEventsEvent );
    SubscribeTo( m_attachedNotifier, CPhysicsEvents::JointBreakEventsEvent );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::DetachFromNotifier( void )
{
    if ( GUCEF_NULL == m_attachedNotifier )
        return;
    UnsubscribeFrom( *m_attachedNotifier );
    m_attachedNotifier = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
size_t
CTPhysicsEventDispatcher< T, TPosition >::FindFirstIndex( UInt64 userId ) const
{
    size_t lo = 0;
    size_t hi = m_listeners.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2U;
        if ( m_listeners[ mid ].userId < userId )
            lo = mid + 1U;
        else
            hi = mid;
    }
    return lo;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::RegisterListener( UInt64 userId, TListener* listener )
{
    if ( GUCEF_NULL == listener )
        return;
    const size_t start = FindFirstIndex( userId );
    size_t pos = start;
    while ( pos < m_listeners.size() && m_listeners[ pos ].userId == userId )
    {
        if ( m_listeners[ pos ].listener == listener )
            return;
        ++pos;
    }
    SListenerEntry entry;
    entry.userId = userId;
    entry.listener = listener;
    m_listeners.insert( m_listeners.begin() + static_cast< ptrdiff_t >( pos ), entry );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::UnregisterListener( UInt64 userId, TListener* listener )
{
    size_t pos = FindFirstIndex( userId );
    while ( pos < m_listeners.size() && m_listeners[ pos ].userId == userId )
    {
        if ( m_listeners[ pos ].listener == listener )
        {
            m_listeners.erase( m_listeners.begin() + static_cast< ptrdiff_t >( pos ) );
            return;
        }
        ++pos;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::ClearListeners( void )
{
    m_listeners.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::DispatchStepEvents( const TStepEvents& events ) const
{
    if ( m_listeners.empty() )
        return;

    for ( size_t i = 0; i < events.m_contactBegins.size(); ++i )
    {
        const typename TStepEvents::TContactBegin& rec = events.m_contactBegins[ i ];
        for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
            m_listeners[ p ].listener->OnContactBegin( rec );
        if ( rec.userIdB != rec.userIdA )
        {
            for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                m_listeners[ p ].listener->OnContactBegin( rec );
        }
    }

    for ( size_t i = 0; i < events.m_contactEnds.size(); ++i )
    {
        const typename TStepEvents::TContactEnd& rec = events.m_contactEnds[ i ];
        for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
            m_listeners[ p ].listener->OnContactEnd( rec );
        if ( rec.userIdB != rec.userIdA )
        {
            for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                m_listeners[ p ].listener->OnContactEnd( rec );
        }
    }

    for ( size_t i = 0; i < events.m_hits.size(); ++i )
    {
        const typename TStepEvents::THit& rec = events.m_hits[ i ];
        for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
            m_listeners[ p ].listener->OnHit( rec );
        if ( rec.userIdB != rec.userIdA )
        {
            for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                m_listeners[ p ].listener->OnHit( rec );
        }
    }

    for ( size_t i = 0; i < events.m_forceReports.size(); ++i )
    {
        const typename TStepEvents::TForceReport& rec = events.m_forceReports[ i ];
        for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
            m_listeners[ p ].listener->OnContactForceReport( rec );
        if ( rec.userIdB != rec.userIdA )
        {
            for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                m_listeners[ p ].listener->OnContactForceReport( rec );
        }
    }

    for ( size_t i = 0; i < events.m_sensorEvents.size(); ++i )
    {
        const typename TStepEvents::TSensorEvent& rec = events.m_sensorEvents[ i ];
        for ( size_t p = FindFirstIndex( rec.sensorUserId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.sensorUserId; ++p )
            m_listeners[ p ].listener->OnSensorEvent( rec );
        if ( rec.otherUserId != rec.sensorUserId )
        {
            for ( size_t p = FindFirstIndex( rec.otherUserId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.otherUserId; ++p )
                m_listeners[ p ].listener->OnSensorEvent( rec );
        }
    }

    for ( size_t i = 0; i < events.m_bodySleepEvents.size(); ++i )
    {
        const typename TStepEvents::TBodySleep& rec = events.m_bodySleepEvents[ i ];
        for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
            m_listeners[ p ].listener->OnBodySleep( rec );
    }

    for ( size_t i = 0; i < events.m_bodyMoveEvents.size(); ++i )
    {
        const typename TStepEvents::TBodyMove& rec = events.m_bodyMoveEvents[ i ];
        for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
            m_listeners[ p ].listener->OnBodyMove( rec );
    }

    for ( size_t i = 0; i < events.m_jointBreakEvents.size(); ++i )
    {
        const typename TStepEvents::TJointBreak& rec = events.m_jointBreakEvents[ i ];
        for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
            m_listeners[ p ].listener->OnJointBreak( rec );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsEventDispatcher< T, TPosition >::OnNotify( CORE::CNotifier*,
                                                    const CORE::CEvent& eventId,
                                                    CORE::CICloneable* eventData )
{
    if ( m_listeners.empty() || GUCEF_NULL == eventData )
        return;

    const TStepEvents* events = static_cast< const TStepEvents* >( eventData );
    if ( eventId == CPhysicsEvents::ContactEventsEvent )
    {
        for ( size_t i = 0; i < events->m_contactBegins.size(); ++i )
        {
            const typename TStepEvents::TContactBegin& rec = events->m_contactBegins[ i ];
            for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
                m_listeners[ p ].listener->OnContactBegin( rec );
            if ( rec.userIdB != rec.userIdA )
            {
                for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                    m_listeners[ p ].listener->OnContactBegin( rec );
            }
        }
        for ( size_t i = 0; i < events->m_contactEnds.size(); ++i )
        {
            const typename TStepEvents::TContactEnd& rec = events->m_contactEnds[ i ];
            for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
                m_listeners[ p ].listener->OnContactEnd( rec );
            if ( rec.userIdB != rec.userIdA )
            {
                for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                    m_listeners[ p ].listener->OnContactEnd( rec );
            }
        }
        for ( size_t i = 0; i < events->m_hits.size(); ++i )
        {
            const typename TStepEvents::THit& rec = events->m_hits[ i ];
            for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
                m_listeners[ p ].listener->OnHit( rec );
            if ( rec.userIdB != rec.userIdA )
            {
                for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                    m_listeners[ p ].listener->OnHit( rec );
            }
        }
        for ( size_t i = 0; i < events->m_forceReports.size(); ++i )
        {
            const typename TStepEvents::TForceReport& rec = events->m_forceReports[ i ];
            for ( size_t p = FindFirstIndex( rec.userIdA ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdA; ++p )
                m_listeners[ p ].listener->OnContactForceReport( rec );
            if ( rec.userIdB != rec.userIdA )
            {
                for ( size_t p = FindFirstIndex( rec.userIdB ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userIdB; ++p )
                    m_listeners[ p ].listener->OnContactForceReport( rec );
            }
        }
    }
    else if ( eventId == CPhysicsEvents::SensorEventsEvent )
    {
        for ( size_t i = 0; i < events->m_sensorEvents.size(); ++i )
        {
            const typename TStepEvents::TSensorEvent& rec = events->m_sensorEvents[ i ];
            for ( size_t p = FindFirstIndex( rec.sensorUserId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.sensorUserId; ++p )
                m_listeners[ p ].listener->OnSensorEvent( rec );
            if ( rec.otherUserId != rec.sensorUserId )
            {
                for ( size_t p = FindFirstIndex( rec.otherUserId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.otherUserId; ++p )
                    m_listeners[ p ].listener->OnSensorEvent( rec );
            }
        }
    }
    else if ( eventId == CPhysicsEvents::BodyEventsEvent )
    {
        for ( size_t i = 0; i < events->m_bodySleepEvents.size(); ++i )
        {
            const typename TStepEvents::TBodySleep& rec = events->m_bodySleepEvents[ i ];
            for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
                m_listeners[ p ].listener->OnBodySleep( rec );
        }
        for ( size_t i = 0; i < events->m_bodyMoveEvents.size(); ++i )
        {
            const typename TStepEvents::TBodyMove& rec = events->m_bodyMoveEvents[ i ];
            for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
                m_listeners[ p ].listener->OnBodyMove( rec );
        }
    }
    else if ( eventId == CPhysicsEvents::JointBreakEventsEvent )
    {
        for ( size_t i = 0; i < events->m_jointBreakEvents.size(); ++i )
        {
            const typename TStepEvents::TJointBreak& rec = events->m_jointBreakEvents[ i ];
            for ( size_t p = FindFirstIndex( rec.userId ); p < m_listeners.size() && m_listeners[ p ].userId == rec.userId; ++p )
                m_listeners[ p ].listener->OnJointBreak( rec );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const CORE::CString&
CTPhysicsEventDispatcher< T, TPosition >::GetClassTypeName( void ) const
{
    static const CORE::CString typeName = "GUCEF::PHYSICS::CTPhysicsEventDispatcher";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

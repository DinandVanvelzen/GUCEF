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

#ifndef GUCEF_PHYSICS_CTPHYSICSEVENTDISPATCHER_H
#define GUCEF_PHYSICS_CTPHYSICSEVENTDISPATCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#include "gucefPHYSICS_CTPhysicsStepEvents.h"
#define GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Typed per-object event listener interface used with CTPhysicsEventDispatcher
 *  for callers wanting single-record callbacks without polling batches (design §11.3).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CIPhysicsObjectEventListener
{
    public:

    virtual ~CIPhysicsObjectEventListener() {}

    virtual void OnContactBegin( const SPhysicsContactBeginRecord< T, TPosition >& ) {}
    virtual void OnContactEnd( const SPhysicsContactEndRecord& ) {}
    virtual void OnHit( const SPhysicsHitRecord< T, TPosition >& ) {}
    virtual void OnContactForceReport( const SPhysicsContactForceReport< T, TPosition >& ) {}
    virtual void OnSensorEvent( const SPhysicsSensorEventRecord& ) {}
    virtual void OnBodySleep( const SPhysicsBodySleepRecord& ) {}
    virtual void OnBodyMove( const SPhysicsBodyMoveRecord< T, TPosition >& ) {}
    virtual void OnJointBreak( const SPhysicsJointBreakRecord< T >& ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  Subscribes to batched CPhysicsEvents on a world notifier and forwards records
 *  to listeners registered by body or collider userId (sorted table, zero cost when
 *  empty; design §11.3).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsEventDispatcher : public CORE::CObserver
{
    public:

    typedef CIPhysicsObjectEventListener< T, TPosition > TListener;
    typedef CTPhysicsStepEvents< T, TPosition > TStepEvents;

    CTPhysicsEventDispatcher( void );
    virtual ~CTPhysicsEventDispatcher() GUCEF_VIRTUAL_OVERRIDE;

    void AttachToNotifier( CORE::CNotifier* worldNotifier );
    void DetachFromNotifier( void );

    void RegisterListener( UInt64 userId, TListener* listener );
    void UnregisterListener( UInt64 userId, TListener* listener );
    void ClearListeners( void );

    void DispatchStepEvents( const TStepEvents& events ) const;

    virtual void OnNotify( CORE::CNotifier* notifier,
                           const CORE::CEvent& eventId,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    // GUCEF_STRUCT_JUSTIFIED: sorted lookup entry mapping userId to registered listener pointer
    struct SListenerEntry
    {
        UInt64 userId;
        TListener* listener;
    };

    size_t FindFirstIndex( UInt64 userId ) const;

    CTPhysicsEventDispatcher( const CTPhysicsEventDispatcher& src );
    CTPhysicsEventDispatcher& operator=( const CTPhysicsEventDispatcher& src );

    CORE::CNotifier* m_attachedNotifier;
    GUCEF::vector< SListenerEntry > m_listeners;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsEventDispatcher< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSEVENTDISPATCHER_H ? */

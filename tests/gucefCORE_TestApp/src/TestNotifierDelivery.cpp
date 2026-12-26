/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_MT_CREADWRITELOCK_H
#include "gucefMT_CReadWriteLock.h"
#define GUCEF_MT_CREADWRITELOCK_H
#endif /* GUCEF_MT_CREADWRITELOCK_H ? */

#ifndef GUCEF_CORE_COBSERVERSWITCH_H
#include "gucefCORE_CObserverSwitch.h"
#define GUCEF_CORE_COBSERVERSWITCH_H
#endif /* GUCEF_CORE_COBSERVERSWITCH_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <algorithm>
#include <functional>
#include <new>

#include "TestNotifierDelivery.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::CORE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CEvent&
DeliveryTestEvent( void )
{
    static const CEvent event( "GUCEF::CORE::TestNotifierDelivery::DeliveryTestEvent" );
    event.EnsureInitialized();
    return event;
}

/*-------------------------------------------------------------------------*/

/** How the observers of a delivery are subscribed and how the event goes out */
enum EDeliveryKind
{
    DELIVERYKIND_ONE_EVENT = 0,     /**< subscribed to the test event, which is sent */
    DELIVERYKIND_ALL_EVENTS,        /**< subscribed to all events, the test event is sent */
    DELIVERYKIND_MODIFY_BROADCAST   /**< subscribed to all events, the modify event goes to every observer */
};

/*-------------------------------------------------------------------------*/

class CDeliveryTestNotifier : public CNotifier
{
    public:

    CDeliveryTestNotifier( void ) : CNotifier() {}
    virtual ~CDeliveryTestNotifier() {}

    void Send( EDeliveryKind kind )
    {
        if ( DELIVERYKIND_MODIFY_BROADCAST == kind )
            NotifyObservers();
        else
            NotifyObservers( DeliveryTestEvent() );
    }

    /** Sends the test event to the given observer only */
    void SendTo( CObserver& observer )
    {
        NotifySpecificObserver( observer, DeliveryTestEvent() );
    }

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CString typeName = "CDeliveryTestNotifier";
        return typeName;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Counts the deliveries of the test event (or the modify event) and, at its first one, subscribes another observer
 *  and unsubscribes another one, as it was told to
 */
class CDeliveryTestObserver : public CObserver
{
    public:

    CNotifier* notifier;
    EDeliveryKind kind;
    CDeliveryTestObserver* toSubscribe;
    CDeliveryTestObserver* toUnsubscribe;
    UInt32 received;
    UInt32 destructionEvents;
    bool unsubscribedBeforeItsTurn;
    bool receivedAfterUnsubscribe;

    CDeliveryTestObserver( void )
        : CObserver()
        , notifier( GUCEF_NULL )
        , kind( DELIVERYKIND_ONE_EVENT )
        , toSubscribe( GUCEF_NULL )
        , toUnsubscribe( GUCEF_NULL )
        , received( 0 )
        , destructionEvents( 0 )
        , unsubscribedBeforeItsTurn( false )
        , receivedAfterUnsubscribe( false )
    {}

    virtual ~CDeliveryTestObserver() { UnsubscribeAllFromObserver(); }

    void Subscribe( void )
    {
        if ( DELIVERYKIND_ONE_EVENT == kind )
            SubscribeTo( notifier, DeliveryTestEvent() );
        else
            SubscribeTo( notifier );
    }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CNotifier::DestructionEvent == eventId )
        {
            ++destructionEvents;
            return;
        }
        const CEvent& expected = DELIVERYKIND_MODIFY_BROADCAST == kind ? CNotifier::ModifyEvent : DeliveryTestEvent();
        if ( expected != eventId )
            return;

        ++received;
        if ( unsubscribedBeforeItsTurn )
            receivedAfterUnsubscribe = true;

        if ( GUCEF_NULL != toSubscribe )
        {
            toSubscribe->Subscribe();
            toSubscribe = GUCEF_NULL;
        }
        if ( GUCEF_NULL != toUnsubscribe )
        {
            if ( 0 == toUnsubscribe->received )
                toUnsubscribe->unsubscribedBeforeItsTurn = true;
            if ( DELIVERYKIND_ONE_EVENT == kind )
                notifier->Unsubscribe( toUnsubscribe, DeliveryTestEvent() );
            else
                notifier->Unsubscribe( toUnsubscribe );
            toUnsubscribe = GUCEF_NULL;
        }
    }
};

typedef GUCEF::vector< CDeliveryTestObserver* > TDeliveryTestObservers;

/*-------------------------------------------------------------------------*/

/** What an observer throws from a delivery */
struct SDeliveryTestFailure {};

/**
 *  An observer that throws from the first delivery of the test event (or the modify event) it gets, and counts the
 *  deliveries after that
 */
class CDeliveryThrowingObserver : public CDeliveryTestObserver
{
    public:

    bool thrown;

    CDeliveryThrowingObserver( void ) : CDeliveryTestObserver(), thrown( false ) {}

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CEvent& expected = DELIVERYKIND_MODIFY_BROADCAST == kind ? CNotifier::ModifyEvent : DeliveryTestEvent();
        if ( !thrown && expected == eventId )
        {
            thrown = true;
            throw SDeliveryTestFailure();
        }
        CDeliveryTestObserver::OnNotify( sender, eventId, eventData );
    }
};

/*-------------------------------------------------------------------------*/

/** An observer that throws when it is told that it is unsubscribed */
class CUnsubscribeThrowingObserver : public CObserver
{
    public:

    CUnsubscribeThrowingObserver( void ) : CObserver() {}

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CNotifier::UnsubscribeEvent == eventId )
            throw SDeliveryTestFailure();
    }
};

/*-------------------------------------------------------------------------*/

/** A gateway notifier on a pulse generator, as application objects are */
class CPulseGatewayNotifier : public CTSGNotifier
{
    public:

    CPulseGatewayNotifier( const PulseGeneratorPtr& pulseGenerator ) : CTSGNotifier( pulseGenerator, true, false ) {}
    virtual ~CPulseGatewayNotifier() { SignalUpcomingDestruction(); }

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CString typeName = "CPulseGatewayNotifier";
        return typeName;
    }
};

/*-------------------------------------------------------------------------*/

/** A gateway notifier that mails an event to its own thread, as thread safe notifiers do for other threads */
class CMailingGatewayNotifier : public CPulseGatewayNotifier
{
    public:

    CMailingGatewayNotifier( const PulseGeneratorPtr& pulseGenerator ) : CPulseGatewayNotifier( pulseGenerator ) {}

    void Mail( void ) { NotifyObserversFromThread( DeliveryTestEvent() ); }
};

/*-------------------------------------------------------------------------*/

/** Notes whether the gateway reports mail while its own mail is delivered */
class CMailDuringDeliveryObserver : public CObserver
{
    public:

    CMailingGatewayNotifier* gateway;
    UInt32 received;
    bool hadMailInDelivery;

    CMailDuringDeliveryObserver( void ) : CObserver(), gateway( GUCEF_NULL ), received( 0 ), hadMailInDelivery( false ) {}
    virtual ~CMailDuringDeliveryObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* notifier, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DeliveryTestEvent() != eventId )
            return;
        ++received;
        hadMailInDelivery = gateway->HasMail();
    }
};

/*-------------------------------------------------------------------------*/

/** Destroys a gateway notifier when it gets a pulse */
class CGatewayDestroyingObserver : public CObserver
{
    public:

    CPulseGatewayNotifier* gateway;

    CGatewayDestroyingObserver( void ) : CObserver(), gateway( GUCEF_NULL ) {}
    virtual ~CGatewayDestroyingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CPulseGenerator::PulseEvent == eventId && GUCEF_NULL != gateway )
        {
            GUCEF_DELETE gateway;
            gateway = GUCEF_NULL;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** The outcome of one delivery to many observers */
struct SDeliveryOutcome
{
    UInt64 cpuTimeInNs;     /**< CPU time the delivering thread used for the first event */
    UInt32 wrongFirst;      /**< observers whose count after the first event is not what it should be */
    UInt32 wrongSecond;     /**< the same after a second event, which nobody changes subscriptions for */

    SDeliveryOutcome( void ) : cpuTimeInNs( 0 ), wrongFirst( 0 ), wrongSecond( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  Delivers the event of the given kind to 'count' observers. Every second one subscribes a newcomer when it gets
 *  the event, every fourth one (from the second) unsubscribes another one of the original observers. Which of them
 *  have had their turn by then depends on the order of delivery, which the expectations do not assume.
 */
SDeliveryOutcome
DeliverWhileSubscriptionsChange( UInt32 count, EDeliveryKind kind )
{
    SDeliveryOutcome outcome;
    CDeliveryTestNotifier notifier;
    TDeliveryTestObservers originals;
    TDeliveryTestObservers newcomers;
    GUCEF::vector< bool > isVictim( count, false );

    for ( UInt32 i=0; i<count; ++i )
    {
        CDeliveryTestObserver* observer = GUCEF_NEW CDeliveryTestObserver();
        observer->notifier = &notifier;
        observer->kind = kind;
        originals.push_back( observer );
    }
    for ( UInt32 i=0; i<count/2; ++i )
    {
        CDeliveryTestObserver* observer = GUCEF_NEW CDeliveryTestObserver();
        observer->notifier = &notifier;
        observer->kind = kind;
        newcomers.push_back( observer );
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( 0 == i % 2 )
            originals[ i ]->toSubscribe = newcomers[ i / 2 ];
        if ( 1 == i % 4 )
        {
            UInt32 victim = ( i + 2 ) % count;
            originals[ i ]->toUnsubscribe = originals[ victim ];
            isVictim[ victim ] = true;
        }
        originals[ i ]->Subscribe();
    }

    const UInt64 cpuTimeAtStart = MT::GetCurrentThreadCpuTimeInNs();
    notifier.Send( kind );
    outcome.cpuTimeInNs = MT::GetCurrentThreadCpuTimeInNs() - cpuTimeAtStart;

    // every observer subscribed when its turn came got the event once, an observer unsubscribed before its turn never
    for ( UInt32 i=0; i<count; ++i )
    {
        const CDeliveryTestObserver& observer = *originals[ i ];
        bool right = isVictim[ i ] ? ( observer.received <= 1 && !observer.receivedAfterUnsubscribe && ( !observer.unsubscribedBeforeItsTurn || 0 == observer.received ) )
                                   : 1 == observer.received;
        if ( !right )
            ++outcome.wrongFirst;
    }
    for ( UInt32 i=0; i<newcomers.size(); ++i )
    {
        if ( 1 != newcomers[ i ]->received )
            ++outcome.wrongFirst;
    }

    // and the subscriptions made during the delivery hold: the next event reaches the newcomers, not the unsubscribed
    for ( UInt32 i=0; i<count; ++i )
        originals[ i ]->received = 0;
    for ( UInt32 i=0; i<newcomers.size(); ++i )
        newcomers[ i ]->received = 0;
    notifier.Send( kind );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( originals[ i ]->received != ( isVictim[ i ] ? 0u : 1u ) )
            ++outcome.wrongSecond;
    }
    for ( UInt32 i=0; i<newcomers.size(); ++i )
    {
        if ( 1 != newcomers[ i ]->received )
            ++outcome.wrongSecond;
    }

    for ( UInt32 i=0; i<originals.size(); ++i )
        GUCEF_DELETE originals[ i ];
    for ( UInt32 i=0; i<newcomers.size(); ++i )
        GUCEF_DELETE newcomers[ i ];
    return outcome;
}

/*-------------------------------------------------------------------------*/

/**
 *  Delivers to a small and to an eight times larger set of observers, checks the outcome of every delivery and that
 *  the time grew linearly: eight times as many observers may take up to three times eight as long (allocation and
 *  cache effects), a delivery that starts over after every change takes about sixty four times as long.
 *  The time is the CPU time of the delivering thread: what the delivery costs, without the time the thread waits for
 *  a processor, which on a loaded machine is most of the wall clock time of a delivery and falls on either size alike
 *  or not at all. Both sizes are delivered in turns, eight small ones for every large one, so that they get the same
 *  amount of work and whatever else slows the processor down slows both. The turns go on until the large ones add up
 *  to a time that is well above the granularity of the CPU time on any platform
 */
void
CheckDeliveryScaling( EDeliveryKind kind, const char* name )
{
    const UInt32 smallCount = 1000;
    const UInt32 sizeFactor = 8;
    const UInt32 largeCount = sizeFactor * smallCount;
    const UInt64 minimumCpuTimeInNs = 200000000;
    const UInt32 minimumTurns = 2;
    const UInt32 maximumTurns = 100;
    UInt64 smallNs = 0;
    UInt64 largeNs = 0;
    UInt32 turns = 0;
    while ( turns < maximumTurns && ( turns < minimumTurns || largeNs < minimumCpuTimeInNs ) )
    {
        UInt32 wrong = 0;
        for ( UInt32 i=0; i<sizeFactor; ++i )
        {
            SDeliveryOutcome small = DeliverWhileSubscriptionsChange( smallCount, kind );
            smallNs += small.cpuTimeInNs;
            wrong += small.wrongFirst + small.wrongSecond;
        }
        SDeliveryOutcome large = DeliverWhileSubscriptionsChange( largeCount, kind );
        largeNs += large.cpuTimeInNs;
        ++turns;

        if ( 0 != wrong + large.wrongFirst + large.wrongSecond )
        {
            GUCEF_LOG( LOGLEVEL_IMPORTANT, "NotifierDelivery (" << name << "): observers with the wrong number of events: " << wrong
                       << " of " << sizeFactor << " deliveries to " << smallCount << ", " << large.wrongFirst << " and " << large.wrongSecond << " of " << largeCount );
        }
        ASSERT_TRUE( 0 == wrong );
        ASSERT_TRUE( 0 == large.wrongFirst && 0 == large.wrongSecond );
    }

    // per delivery: a turn has 'sizeFactor' small ones for one large one
    ASSERT_TRUE( smallNs > 0 && largeNs > 0 );
    const Float64 smallMs = smallNs / 1000000.0 / ( (Float64) turns * sizeFactor );
    const Float64 largeMs = largeNs / 1000000.0 / turns;
    const Float64 ratio = smallMs > 0.0 ? largeMs / smallMs : 0.0;
    GUCEF_LOG( LOGLEVEL_IMPORTANT, "NotifierDelivery (" << name << "): delivery while subscriptions change: " << smallCount << " observers "
               << smallMs << " ms, " << largeCount << " observers " << largeMs << " ms of CPU time (" << turns << " turns), ratio " << ratio );
    ASSERT_TRUE( ratio < 24.0 );
}

/*-------------------------------------------------------------------------*/

class CReusedObserverStorage;

/** An observer that counts the subscribe and unsubscribe events it gets, and can destroy itself on its first unsubscribe event */
class CRequestTargetObserver : public CObserver
{
    public:

    UInt32 subscribeEvents;
    UInt32 unsubscribeEvents;
    CReusedObserverStorage* destroyOnUnsubscribe;

    CRequestTargetObserver( void ) : CObserver(), subscribeEvents( 0 ), unsubscribeEvents( 0 ), destroyOnUnsubscribe( GUCEF_NULL ) {}
    virtual ~CRequestTargetObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/**
 *  The storage of an observer that is destroyed and built again at the same address, as the allocator does for a
 *  request that outlives the observer it was made for: a request that is carried out for the address reaches
 *  whatever lives there then
 */
class CReusedObserverStorage
{
    public:

    CRequestTargetObserver* observer;

    CReusedObserverStorage( void ) : observer( GUCEF_NULL ) { Rebuild(); }
    ~CReusedObserverStorage() { Destroy(); }

    CRequestTargetObserver* Rebuild( void )
    {
        Destroy();
        observer = new ( m_storage ) CRequestTargetObserver();
        return observer;
    }

    void Destroy( void )
    {
        if ( GUCEF_NULL != observer )
        {
            CRequestTargetObserver* old = observer;
            observer = GUCEF_NULL;
            old->~CRequestTargetObserver();
        }
    }

    private:

    UInt64 m_storage[ ( sizeof( CRequestTargetObserver ) + sizeof( UInt64 ) - 1 ) / sizeof( UInt64 ) ];
};

/*-------------------------------------------------------------------------*/

void
CRequestTargetObserver::OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData )
{
    if ( CNotifier::SubscribeEvent == eventId )
    {
        ++subscribeEvents;
    }
    else
    if ( CNotifier::UnsubscribeEvent == eventId )
    {
        ++unsubscribeEvents;
        if ( GUCEF_NULL != destroyOnUnsubscribe )
        {
            // gone before the next request for this address is carried out, nothing of this object is used after it
            CReusedObserverStorage* storage = destroyOnUnsubscribe;
            destroyOnUnsubscribe = GUCEF_NULL;
            storage->Rebuild();
        }
    }
}

/*-------------------------------------------------------------------------*/

/** What the requester does to the target during a delivery */
enum ERequestKind
{
    REQUESTKIND_UNSUBSCRIBE_ALL = 0,    /**< Unsubscribe( observer ) */
    REQUESTKIND_UNSUBSCRIBE_EVENT,      /**< Unsubscribe( observer, event ) */
    REQUESTKIND_UNSUBSCRIBE_TWICE       /**< Unsubscribe( observer ) twice, the target destroys itself when it hears of the first */
};

/**
 *  Asks the notifier, during a delivery, to unsubscribe the target. The target is destroyed in the same delivery
 *  unless it destroys itself, and an observer is built at its address
 */
class CRequestingObserver : public CObserver
{
    public:

    CNotifier* notifier;
    CReusedObserverStorage* target;
    ERequestKind kind;
    bool destroyTarget;

    CRequestingObserver( void ) : CObserver(), notifier( GUCEF_NULL ), target( GUCEF_NULL ), kind( REQUESTKIND_UNSUBSCRIBE_ALL ), destroyTarget( true ) {}
    virtual ~CRequestingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DeliveryTestEvent() != eventId || GUCEF_NULL == target )
            return;

        CReusedObserverStorage* storage = target;
        target = GUCEF_NULL;
        switch ( kind )
        {
            case REQUESTKIND_UNSUBSCRIBE_ALL :
            {
                notifier->Unsubscribe( storage->observer );
                break;
            }
            case REQUESTKIND_UNSUBSCRIBE_EVENT :
            {
                notifier->Unsubscribe( storage->observer, DeliveryTestEvent() );
                break;
            }
            case REQUESTKIND_UNSUBSCRIBE_TWICE :
            {
                notifier->Unsubscribe( storage->observer );
                notifier->Unsubscribe( storage->observer );
                storage->observer->destroyOnUnsubscribe = storage;
                return;
            }
        }
        if ( destroyTarget )
            storage->Rebuild();
    }
};

/*-------------------------------------------------------------------------*/

/** An event that is sent while the test event is being delivered */
const CEvent&
MailedTestEvent( void )
{
    static const CEvent event( "GUCEF::CORE::TestNotifierDelivery::MailedTestEvent" );
    event.EnsureInitialized();
    return event;
}

/*-------------------------------------------------------------------------*/

/** A notifier with a lock of its own that an observer destroys. Its members are gone with it, the lock included */
class CDoomedNotifier : public CNotifier
{
    public:

    explicit CDoomedNotifier( UInt32* destroyedCount )
        : CNotifier()
        , m_lock()
        , m_destroyedCount( destroyedCount )
        , m_unlockDelayedFor( GUCEF_NULL )
        , m_unlockDelayedForThread( 0 )
        , m_waiting( 0 )
    {}
    virtual ~CDoomedNotifier() { ++(*m_destroyedCount); }

    bool Modify( void ) { return NotifyObservers(); }
    bool Send( const CEvent& eventId ) { return NotifyObservers( eventId ); }
    bool SendTo( CObserver& observer, const CEvent& eventId ) { return NotifySpecificObserver( observer, eventId ); }

    const UInt32* GetDestroyedCount( void ) const { return m_destroyedCount; }

    /** The calls that wait for the lock or hold it */
    UInt32 GetLockUsers( void ) const { return m_waiting.Load(); }

    /** Once the calling thread let go of the lock it waits until the flag is set, for 5 seconds at most */
    void DelayUnlockFor( MT::CTAtomic< UInt32 >* flag )
    {
        m_unlockDelayedForThread = MT::GetCurrentThreadID();
        m_unlockDelayedFor = flag;
    }

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CString typeName = "CDoomedNotifier";
        return typeName;
    }

    protected:

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_waiting;
        return m_lock.Lock( lockWaitTimeoutInMs );
    }

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CTAtomic< UInt32 >* flag = GUCEF_NULL;
        if ( GUCEF_NULL != m_unlockDelayedFor && MT::GetCurrentThreadID() == m_unlockDelayedForThread )
        {
            flag = m_unlockDelayedFor;
            m_unlockDelayedFor = GUCEF_NULL;
        }
        --m_waiting;
        const MT::TLockStatus status = m_lock.Unlock();
        for ( UInt32 i=0; GUCEF_NULL != flag && 0 == flag->Load() && i<5000; ++i )
            MT::ThreadDelay( 1 );
        return status;
    }

    private:

    MT::CMutex m_lock;
    UInt32* m_destroyedCount;
    mutable MT::CTAtomic< UInt32 >* m_unlockDelayedFor;
    TThreadId m_unlockDelayedForThread;
    mutable MT::CTAtomic< UInt32 > m_waiting;
};

/*-------------------------------------------------------------------------*/

/** How an observer gets rid of the notifier that calls it */
enum EDoomKind
{
    DOOMKIND_DELETE = 0,        /**< deletes it */
    DOOMKIND_DELETE_AND_THROW,  /**< deletes it and throws */
    DOOMKIND_SCHEDULE           /**< schedules it for destruction */
};

/** What an observer asks of the notifier while it gets the test event or the modify event */
enum EDoomRequest
{
    DOOMREQUEST_NONE = 0,
    DOOMREQUEST_SUBSCRIBE,
    DOOMREQUEST_UNSUBSCRIBE,
    DOOMREQUEST_SEND,
    DOOMREQUEST_SEND_TO,
    DOOMREQUEST_MODIFY
};

/*-------------------------------------------------------------------------*/

/** Destroys the notifier when it gets a given event, through OnNotify() or through a functor */
class CDoomingObserver : public CObserver
{
    public:

    typedef CTEventHandlerFunctor< CDoomingObserver > TFunctor;

    CDoomedNotifier* notifier;
    CEvent destroyOn;
    EDoomKind kind;
    EDoomRequest firstRequest;      /**< asked for right before the notifier is destroyed */
    UInt32 destructionEvents;
    bool scheduleWaited;            /**< whether the notifier was still there right after it was scheduled for destruction */

    CDoomingObserver( void ) : CObserver(), notifier( GUCEF_NULL ), destroyOn(), kind( DOOMKIND_DELETE ), firstRequest( DOOMREQUEST_NONE ), destructionEvents( 0 ), scheduleWaited( false ) {}
    virtual ~CDoomingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CNotifier::DestructionEvent == eventId )
            ++destructionEvents;
        else
            OnEvent( sender, eventId, eventData );
    }

    void OnEvent( CNotifier* sender, const CEvent& eventId, CICloneable* eventData )
    {
        if ( GUCEF_NULL == notifier || !destroyOn.IsInitialized() || !( eventId == destroyOn ) )
            return;

        CDoomedNotifier* doomed = notifier;
        notifier = GUCEF_NULL;
        if ( DOOMREQUEST_MODIFY == firstRequest )
            doomed->Modify();
        if ( DOOMREQUEST_SEND == firstRequest )
            doomed->Send( MailedTestEvent() );
        if ( DOOMKIND_SCHEDULE == kind )
        {
            const UInt32* destroyedCount = doomed->GetDestroyedCount();
            doomed->ScheduleForDestruction();
            scheduleWaited = 0 == *destroyedCount;
            return;
        }
        GUCEF_DELETE doomed;
        if ( DOOMKIND_DELETE_AND_THROW == kind )
            throw SDeliveryTestFailure();
    }
};

/*-------------------------------------------------------------------------*/

/** Makes a request about another observer when it gets the test event or the modify event */
class CDoomRequestObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    CDoomingObserver* target;
    EDoomRequest request;

    CDoomRequestObserver( void ) : CObserver(), notifier( GUCEF_NULL ), target( GUCEF_NULL ), request( DOOMREQUEST_NONE ) {}
    virtual ~CDoomRequestObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( DeliveryTestEvent() == eventId ) && !( CNotifier::ModifyEvent == eventId ) )
            return;
        const EDoomRequest toMake = request;
        request = DOOMREQUEST_NONE;
        switch ( toMake )
        {
            case DOOMREQUEST_SUBSCRIBE: { notifier->Subscribe( target ); break; }
            case DOOMREQUEST_UNSUBSCRIBE: { notifier->Unsubscribe( target ); break; }
            case DOOMREQUEST_SEND: { notifier->Send( MailedTestEvent() ); break; }
            case DOOMREQUEST_SEND_TO: { notifier->SendTo( *target, MailedTestEvent() ); break; }
            case DOOMREQUEST_MODIFY: { notifier->Modify(); break; }
            default: break;
        }
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  At the test event: asks to be unsubscribed and to have another observer subscribed. Destroys the notifier when it is
 *  told that it is unsubscribed
 */
class CLeavingObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    CObserver* late;
    EDoomKind kind;

    CLeavingObserver( void ) : CObserver(), notifier( GUCEF_NULL ), late( GUCEF_NULL ), kind( DOOMKIND_DELETE ) {}
    virtual ~CLeavingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DeliveryTestEvent() == eventId )
        {
            notifier->Unsubscribe( this );
            notifier->Subscribe( late );
        }
        if ( CNotifier::UnsubscribeEvent == eventId )
        {
            if ( DOOMKIND_SCHEDULE == kind )
                notifier->ScheduleForDestruction();
            else
                GUCEF_DELETE notifier;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Counts what it gets, and what it gets after the notifier is gone */
class CDoomWitness : public CObserver
{
    public:

    const UInt32* destroyedCount;
    UInt32 received;
    UInt32 receivedTooLate;
    UInt32 destructionEvents;

    CDoomWitness( void ) : CObserver(), destroyedCount( GUCEF_NULL ), received( 0 ), receivedTooLate( 0 ), destructionEvents( 0 ) {}
    virtual ~CDoomWitness() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CNotifier::DestructionEvent == eventId )
        {
            ++destructionEvents;
            return;
        }
        ++received;
        if ( 0 != *destroyedCount )
            ++receivedTooLate;
    }
};

/*-------------------------------------------------------------------------*/

/** The call into the notifier in which the observer destroys it */
enum EDoomCall
{
    DOOMCALL_SEND = 0,
    DOOMCALL_MODIFY,
    DOOMCALL_SEND_TO,
    DOOMCALL_SUBSCRIBE,
    DOOMCALL_SUBSCRIBE_EVENT,
    DOOMCALL_UNSUBSCRIBE
};

/** How the observer that destroys the notifier is subscribed before the call */
enum EDoomSubscription
{
    DOOMSUBSCRIPTION_NONE = 0,
    DOOMSUBSCRIPTION_EVENT,         /**< to the test event and the mailed event, through OnNotify() */
    DOOMSUBSCRIPTION_FUNCTOR,       /**< to the test event and the mailed event, through a functor */
    DOOMSUBSCRIPTION_ALL            /**< to all events */
};

/*-------------------------------------------------------------------------*/

/**
 *  Has an observer destroy the notifier in the given call, in each of the ways it can
 *  @param destroyOn the event at which it does
 *  @param request what another observer asks of the notifier during the call: the observer gets destroyOn by that then
 *  @param firstRequest what the observer asks of the notifier itself right before it destroys it
 */
void
CheckNotifierDestroyedInCall( EDoomCall callKind             ,
                              EDoomSubscription subscription ,
                              const CEvent& destroyOn        ,
                              EDoomRequest request           ,
                              EDoomRequest firstRequest = DOOMREQUEST_NONE )
{
    const EDoomKind kinds[] = { DOOMKIND_DELETE, DOOMKIND_DELETE_AND_THROW, DOOMKIND_SCHEDULE };
    for ( UInt32 k=0; k<3; ++k )
    {
        UInt32 destroyed = 0;
        CDoomedNotifier* notifier = GUCEF_NEW CDoomedNotifier( &destroyed );

        CDoomWitness witnessOfAll;
        CDoomWitness witnessOfEvent;
        witnessOfAll.destroyedCount = witnessOfEvent.destroyedCount = &destroyed;
        witnessOfAll.SubscribeTo( notifier );
        witnessOfEvent.SubscribeTo( notifier, DeliveryTestEvent() );

        CDoomingObserver doomer;
        CDoomingObserver::TFunctor functor( &doomer, &CDoomingObserver::OnEvent );
        if ( DOOMSUBSCRIPTION_ALL == subscription )
            doomer.SubscribeTo( notifier );
        if ( DOOMSUBSCRIPTION_EVENT == subscription )
        {
            doomer.SubscribeTo( notifier, DeliveryTestEvent() );
            doomer.SubscribeTo( notifier, MailedTestEvent() );
        }
        if ( DOOMSUBSCRIPTION_FUNCTOR == subscription )
        {
            doomer.SubscribeTo( notifier, DeliveryTestEvent(), functor );
            doomer.SubscribeTo( notifier, MailedTestEvent(), functor );
        }

        CDoomRequestObserver requester;
        requester.notifier = notifier;
        requester.target = &doomer;
        requester.request = request;
        if ( DOOMREQUEST_NONE != request )
            requester.SubscribeTo( notifier );

        doomer.notifier = notifier;
        doomer.destroyOn = destroyOn;
        doomer.kind = kinds[ k ];
        doomer.firstRequest = firstRequest;

        bool alive = false;
        bool thrown = false;
        try
        {
            switch ( callKind )
            {
                case DOOMCALL_SEND: { alive = notifier->Send( DeliveryTestEvent() ); break; }
                case DOOMCALL_MODIFY: { alive = notifier->Modify(); break; }
                case DOOMCALL_SEND_TO:
                {
                    if ( DOOMREQUEST_NONE == request )
                        alive = notifier->SendTo( doomer, DeliveryTestEvent() );
                    else
                        alive = notifier->SendTo( requester, DeliveryTestEvent() );
                    break;
                }
                case DOOMCALL_SUBSCRIBE: { alive = notifier->Subscribe( &doomer ); break; }
                case DOOMCALL_SUBSCRIBE_EVENT: { alive = notifier->Subscribe( &doomer, DeliveryTestEvent() ); break; }
                case DOOMCALL_UNSUBSCRIBE: { notifier->Unsubscribe( &doomer ); break; }
            }
        }
        catch ( const SDeliveryTestFailure& )
        {
            thrown = true;
        }

        ASSERT_TRUE( ( DOOMKIND_DELETE_AND_THROW == kinds[ k ] ) == thrown );
        ASSERT_FALSE( alive );
        ASSERT_TRUE( 1 == destroyed );
        ASSERT_TRUE( ( DOOMKIND_SCHEDULE == kinds[ k ] ) == doomer.scheduleWaited );

        // the observers were told once, are linked no longer and got nothing after that
        ASSERT_TRUE( 1 == witnessOfAll.destructionEvents && 1 == witnessOfEvent.destructionEvents );
        ASSERT_TRUE( 0 == witnessOfAll.receivedTooLate && 0 == witnessOfEvent.receivedTooLate );
        ASSERT_TRUE( 0 == witnessOfAll.GetNotifierCount() && 0 == witnessOfEvent.GetNotifierCount() );
        ASSERT_TRUE( 0 == doomer.GetNotifierCount() && 0 == requester.GetNotifierCount() );
    }
}

/*-------------------------------------------------------------------------*/

/** Leaves the mailed test event waiting in the mailbox of the notifier */
class CMailLeavingObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;

    CMailLeavingObserver( void ) : CObserver(), notifier( GUCEF_NULL ), m_breaksMail( false ) {}
    virtual ~CMailLeavingObserver() { UnsubscribeAllFromObserver(); }

    /** @return whether the mail was left: this observer throws from the delivery of the mail before it */
    bool LeaveMail( void )
    {
        try
        {
            notifier->Send( DeliveryTestEvent() );
        }
        catch ( const SDeliveryTestFailure& )
        {
            return true;
        }
        return false;
    }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( DeliveryTestEvent() == eventId ) )
            return;
        if ( m_breaksMail )
            throw SDeliveryTestFailure();
        m_breaksMail = true;
        notifier->Send( DeliveryTestEvent() );
        notifier->Send( MailedTestEvent() );
    }

    private:

    bool m_breaksMail;
};

/*-------------------------------------------------------------------------*/

/** Records the events it gets, in their order */
class CDeliveryRecorder : public CObserver
{
    public:

    GUCEF::vector< CEvent > events;

    CDeliveryRecorder( void ) : CObserver(), events() {}
    virtual ~CDeliveryRecorder() { UnsubscribeAllFromObserver(); }

    /** @return whether the events it got are these, in this order */
    bool Got( const CEvent& first, const CEvent& second ) const
    {
        return 2 == events.size() && first == events[ 0 ] && second == events[ 1 ];
    }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DeliveryTestEvent() == eventId || MailedTestEvent() == eventId || CNotifier::ModifyEvent == eventId )
            events.push_back( eventId );
    }
};

/*-------------------------------------------------------------------------*/

/** Sends the mailed test event when it gets the modify event, and throws after that when it is told to */
class CModifyAnsweringObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    bool throws;

    CModifyAnsweringObserver( void ) : CObserver(), notifier( GUCEF_NULL ), throws( false ) {}
    virtual ~CModifyAnsweringObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( CNotifier::ModifyEvent == eventId ) )
            return;
        notifier->Send( MailedTestEvent() );
        if ( throws )
            throw SDeliveryTestFailure();
    }
};

/*-------------------------------------------------------------------------*/

/** A notifier with a lock of its own that observes other notifiers, and that can destroy itself or another notifier at an event */
class CDoomedObservingNotifier : public CObservingNotifier
{
    public:

    typedef CTEventHandlerFunctor< CDoomedObservingNotifier > TFunctor;

    CEvent destroyOn;           /**< the event at which it destroys itself */
    CNotifier* toDestroy;       /**< destroyed at the unsubscribe event of another notifier */
    UInt32 lockedCalls;         /**< the calls it got while its own lock was held */
    UInt32 unsubscribeEvents;

    explicit CDoomedObservingNotifier( UInt32* destroyedCount )
        : CObservingNotifier()
        , destroyOn()
        , toDestroy( GUCEF_NULL )
        , lockedCalls( 0 )
        , unsubscribeEvents( 0 )
        , m_lock()
        , m_lockDepth( 0 )
        , m_destroyedCount( destroyedCount )
    {}
    virtual ~CDoomedObservingNotifier() { ++(*m_destroyedCount); }

    void OnEvent( CNotifier* sender, const CEvent& eventId, CICloneable* eventData ) { OnNotify( sender, eventId, eventData ); }

    protected:

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 != m_lockDepth )
            ++lockedCalls;
        if ( CNotifier::UnsubscribeEvent == eventId )
        {
            ++unsubscribeEvents;
            if ( GUCEF_NULL != toDestroy && sender != toDestroy )
            {
                CNotifier* doomed = toDestroy;
                toDestroy = GUCEF_NULL;
                GUCEF_DELETE doomed;
            }
        }
        // an event that was never given a name cannot be compared
        if ( destroyOn.IsInitialized() && eventId == destroyOn )
            GUCEF_DELETE this;
    }

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const MT::TLockStatus status = m_lock.Lock( lockWaitTimeoutInMs );
        ++m_lockDepth;
        return status;
    }

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        --m_lockDepth;
        return m_lock.Unlock();
    }

    private:

    MT::CMutex m_lock;
    mutable UInt32 m_lockDepth;
    UInt32* m_destroyedCount;
};

/*-------------------------------------------------------------------------*/

/** Mails an event to its notifier when it gets the test event, and throws after that when it is told to */
class CMailingObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    bool throws;
    UInt32 mailReceived;

    CMailingObserver( void ) : CObserver(), notifier( GUCEF_NULL ), throws( false ), mailReceived( 0 ) {}
    virtual ~CMailingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( MailedTestEvent() == eventId )
            ++mailReceived;
        if ( !( DeliveryTestEvent() == eventId ) )
            return;
        notifier->Send( MailedTestEvent() );
        if ( throws )
            throw SDeliveryTestFailure();
    }
};

/*-------------------------------------------------------------------------*/

/** Sends an event to one observer when it gets the modify event, and sees whether the mail of that waited */
class CNestedSendToObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    CMailingObserver* target;
    bool mailWaited;

    CNestedSendToObserver( void ) : CObserver(), notifier( GUCEF_NULL ), target( GUCEF_NULL ), mailWaited( false ) {}
    virtual ~CNestedSendToObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( CNotifier::ModifyEvent == eventId ) )
            return;
        notifier->SendTo( *target, DeliveryTestEvent() );
        mailWaited = 0 == target->mailReceived;
    }
};

/*-------------------------------------------------------------------------*/

/** An observer switch with a lock of its own */
class CLockedObserverSwitch : public CObserverSwitch
{
    public:

    explicit CLockedObserverSwitch( UInt32* destroyedCount )
        : CObserverSwitch()
        , m_lock()
        , m_lockDepth( 0 )
        , m_destroyedCount( destroyedCount )
    {}
    virtual ~CLockedObserverSwitch() { ++(*m_destroyedCount); }

    UInt32 GetLockDepth( void ) const { return m_lockDepth; }

    protected:

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const MT::TLockStatus status = m_lock.Lock( lockWaitTimeoutInMs );
        ++m_lockDepth;
        return status;
    }

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        --m_lockDepth;
        return m_lock.Unlock();
    }

    private:

    MT::CMutex m_lock;
    mutable UInt32 m_lockDepth;
    UInt32* m_destroyedCount;
};

/*-------------------------------------------------------------------------*/

/** What an observer of a switch does when it gets the test event */
enum ESwitchAction
{
    SWITCHACTION_NONE = 0,
    SWITCHACTION_REMOVE_SELF,
    SWITCHACTION_REMOVE_NEXT,
    SWITCHACTION_REMOVE_ALL,
    SWITCHACTION_DESTROY_SELF,
    SWITCHACTION_DESTROY_NEXT,
    SWITCHACTION_DESTROY_ALL,
    SWITCHACTION_CHANGE_GROUP,
    SWITCHACTION_THROW,
    SWITCHACTION_DESTROY_SWITCH,
    SWITCHACTION_DESTROY_SWITCH_AND_THROW,
    SWITCHACTION_DESTROY_SOURCE,
    SWITCHACTION_COUNT
};

/*-------------------------------------------------------------------------*/

class CSwitchTestObserver;

/** What the observers of a switch share. The observers are in the order in which the switch calls them */
class CSwitchTestSetup
{
    public:

    enum { ObserverCount = 4 };

    CSwitchTestObserver* observers[ ObserverCount ];
    UInt32 received[ ObserverCount ];
    UInt32 switchesDestroyed;
    UInt32 sourcesDestroyed;
    CLockedObserverSwitch* observerSwitch;
    CDoomedNotifier* source;
    ESwitchAction action;
    UInt32 actor;               /**< the observer that acts */

    CSwitchTestSetup( ESwitchAction whatToDo, UInt32 whoActs );
    ~CSwitchTestSetup();

    void DestroyObserver( UInt32 index );

    private:

    CSwitchTestSetup( const CSwitchTestSetup& src );                /**< not implemented */
    CSwitchTestSetup& operator=( const CSwitchTestSetup& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

class CSwitchTestObserver : public CObserver
{
    public:

    CSwitchTestSetup* setup;
    UInt32 index;

    CSwitchTestObserver( void ) : CObserver(), setup( GUCEF_NULL ), index( 0 ) {}
    virtual ~CSwitchTestObserver() {}

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( DeliveryTestEvent() == eventId ) )
            return;
        CSwitchTestSetup& theSetup = *setup;
        const UInt32 self = index;
        ++theSetup.received[ self ];
        if ( self != theSetup.actor )
            return;
        const ESwitchAction action = theSetup.action;
        theSetup.action = SWITCHACTION_NONE;
        const UInt32 next = self + 1;
        switch ( action )
        {
            case SWITCHACTION_REMOVE_SELF: { theSetup.observerSwitch->RemoveObserverFromGroup( "group", *this ); break; }
            case SWITCHACTION_REMOVE_NEXT:
            {
                if ( next < CSwitchTestSetup::ObserverCount )
                    theSetup.observerSwitch->RemoveObserverFromGroup( "group", *theSetup.observers[ next ] );
                break;
            }
            case SWITCHACTION_REMOVE_ALL:
            {
                for ( UInt32 i=0; i<CSwitchTestSetup::ObserverCount; ++i )
                    theSetup.observerSwitch->RemoveObserverFromGroup( "group", *theSetup.observers[ i ] );
                break;
            }
            case SWITCHACTION_DESTROY_NEXT:
            {
                if ( next < CSwitchTestSetup::ObserverCount )
                    theSetup.DestroyObserver( next );
                break;
            }
            case SWITCHACTION_DESTROY_ALL:
            {
                for ( UInt32 i=0; i<CSwitchTestSetup::ObserverCount; ++i )
                    theSetup.DestroyObserver( i );
                break;
            }
            case SWITCHACTION_DESTROY_SELF: { theSetup.DestroyObserver( self ); break; }
            case SWITCHACTION_CHANGE_GROUP: { theSetup.observerSwitch->SetActiveGroup( "other" ); break; }
            case SWITCHACTION_DESTROY_SWITCH:
            case SWITCHACTION_DESTROY_SWITCH_AND_THROW:
            {
                CLockedObserverSwitch* observerSwitch = theSetup.observerSwitch;
                theSetup.observerSwitch = GUCEF_NULL;
                GUCEF_DELETE observerSwitch;
                break;
            }
            case SWITCHACTION_DESTROY_SOURCE:
            {
                CDoomedNotifier* source = theSetup.source;
                theSetup.source = GUCEF_NULL;
                GUCEF_DELETE source;
                break;
            }
            default: { break; }
        }
        if ( SWITCHACTION_THROW == action || SWITCHACTION_DESTROY_SWITCH_AND_THROW == action )
            throw SDeliveryTestFailure();
    }
};

/*-------------------------------------------------------------------------*/

CSwitchTestSetup::CSwitchTestSetup( ESwitchAction whatToDo, UInt32 whoActs )
    : switchesDestroyed( 0 )
    , sourcesDestroyed( 0 )
    , observerSwitch( GUCEF_NULL )
    , source( GUCEF_NULL )
    , action( whatToDo )
    , actor( whoActs )
{
    observerSwitch = GUCEF_NEW CLockedObserverSwitch( &switchesDestroyed );
    source = GUCEF_NEW CDoomedNotifier( &sourcesDestroyed );
    for ( UInt32 i=0; i<ObserverCount; ++i )
        observers[ i ] = GUCEF_NEW CSwitchTestObserver();
    std::sort( observers, observers + ObserverCount, std::less< CSwitchTestObserver* >() );
    observerSwitch->SetActiveGroup( "group" );
    for ( UInt32 i=0; i<ObserverCount; ++i )
    {
        received[ i ] = 0;
        observers[ i ]->setup = this;
        observers[ i ]->index = i;
        observers[ i ]->SubscribeTo( observerSwitch );
        observerSwitch->AddObserverToGroup( "group", *observers[ i ] );
    }
    observerSwitch->SubscribeTo( source );
}

/*-------------------------------------------------------------------------*/

CSwitchTestSetup::~CSwitchTestSetup()
{
    for ( UInt32 i=0; i<ObserverCount; ++i )
        DestroyObserver( i );
    GUCEF_DELETE observerSwitch;
    GUCEF_DELETE source;
}

/*-------------------------------------------------------------------------*/

void
CSwitchTestSetup::DestroyObserver( UInt32 index )
{
    CSwitchTestObserver* observer = observers[ index ];
    observers[ index ] = GUCEF_NULL;
    GUCEF_DELETE observer;
}

/*-------------------------------------------------------------------------*/

/** Sends the test event through a switch to four observers of which one does something to the switch or the others */
void
CheckObserverSwitch( ESwitchAction action, UInt32 actor )
{
    CSwitchTestSetup setup( action, actor );
    bool thrown = false;
    try
    {
        setup.source->Send( DeliveryTestEvent() );
    }
    catch ( const SDeliveryTestFailure& )
    {
        thrown = true;
    }
    ASSERT_TRUE( ( SWITCHACTION_THROW == action || SWITCHACTION_DESTROY_SWITCH_AND_THROW == action ) == thrown );

    const bool endsWalk = SWITCHACTION_REMOVE_ALL == action || SWITCHACTION_DESTROY_ALL == action || SWITCHACTION_THROW <= action;
    const bool skipsNext = SWITCHACTION_REMOVE_NEXT == action || SWITCHACTION_DESTROY_NEXT == action;
    for ( UInt32 i=0; i<CSwitchTestSetup::ObserverCount; ++i )
    {
        const bool expected = i <= actor || !( endsWalk || ( skipsNext && actor + 1 == i ) );
        ASSERT_TRUE( ( expected ? 1u : 0u ) == setup.received[ i ] );
    }

    const bool switchDestroyed = SWITCHACTION_DESTROY_SWITCH == action || SWITCHACTION_DESTROY_SWITCH_AND_THROW == action;
    ASSERT_TRUE( ( switchDestroyed ? 1u : 0u ) == setup.switchesDestroyed );
    ASSERT_TRUE( ( SWITCHACTION_DESTROY_SOURCE == action ? 1u : 0u ) == setup.sourcesDestroyed );
    if ( !switchDestroyed )
    {
        // it let go of its lock
        ASSERT_TRUE( 0 == setup.observerSwitch->GetLockDepth() );
    }
}

/*-------------------------------------------------------------------------*/

/** A notifier with a reader/writer lock */
class CReadWriteLockedNotifier : public CNotifier
{
    public:

    CReadWriteLockedNotifier( void ) : CNotifier(), m_lock( true ) {}
    virtual ~CReadWriteLockedNotifier() {}

    bool Send( const CEvent& eventId ) { return NotifyObservers( eventId ); }

    protected:

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE { return m_lock.Lock( lockWaitTimeoutInMs ); }
    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_lock.Unlock(); }

    private:

    MT::CReadWriteLock m_lock;
};

/*-------------------------------------------------------------------------*/

/** Has a notifier with a reader/writer lock destroyed by its observer, on a thread of its own */
class CReadWriteLockedDoomThread : public MT::CActiveObject, public CObserver
{
    public:

    CReadWriteLockedDoomThread( void ) : MT::CActiveObject(), CObserver(), m_notifier( GUCEF_NULL ), m_done( 0 ) {}
    virtual ~CReadWriteLockedDoomThread() {}

    bool IsDone( void ) const { return 0 != m_done.Load(); }

    virtual bool OnThreadStart( void* taskData ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskData ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_notifier = GUCEF_NEW CReadWriteLockedNotifier();
        SubscribeTo( m_notifier );
        if ( !m_notifier->Send( DeliveryTestEvent() ) )
            m_done = 1;
        return true;
    }

    virtual void OnNotify( CNotifier* sender, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DeliveryTestEvent() == eventId )
            GUCEF_DELETE m_notifier;
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }
    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE { return MT::LOCKSTATUS_NOT_APPLICABLE; }
    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE { return MT::LOCKSTATUS_NOT_APPLICABLE; }

    private:

    CReadWriteLockedNotifier* m_notifier;
    MT::CTAtomic< UInt32 > m_done;
};

/*-------------------------------------------------------------------------*/

/** Sends the test event on a thread of its own, once */
class CDoomSenderThread : public MT::CActiveObject
{
    public:

    explicit CDoomSenderThread( CDoomedNotifier* notifier ) : MT::CActiveObject(), done( 0 ), alive( false ), m_notifier( notifier ) {}
    virtual ~CDoomSenderThread() {}

    MT::CTAtomic< UInt32 > done;
    bool alive;

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        alive = m_notifier->Send( DeliveryTestEvent() );
        done.Store( 1 );
        return true;
    }

    private:

    CDoomedNotifier* m_notifier;
};

/*-------------------------------------------------------------------------*/

/**
 *  At its first event: has another thread wait for the lock of the notifier, then schedules the notifier for
 *  destruction. The thread that delivers gives the other one the time to do its delivery before it goes on
 */
class CDoomWhileWaitedForObserver : public CObserver
{
    public:

    CDoomedNotifier* notifier;
    CDoomSenderThread* sender;
    UInt32 received;
    bool senderWaited;

    CDoomWhileWaitedForObserver( void ) : CObserver(), notifier( GUCEF_NULL ), sender( GUCEF_NULL ), received( 0 ), senderWaited( false ) {}
    virtual ~CDoomWhileWaitedForObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CNotifier* origin, const CEvent& eventId, CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( DeliveryTestEvent() == eventId ) || 1 != ++received )
            return;
        sender->Activate();
        for ( UInt32 i=0; notifier->GetLockUsers() < 2 && i<5000; ++i )
            MT::ThreadDelay( 1 );
        senderWaited = 2 == notifier->GetLockUsers();
        notifier->ScheduleForDestruction();
        notifier->DelayUnlockFor( &sender->done );
    }
};

}

/*-------------------------------------------------------------------------*/

void
PerformNotifierDeliveryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "NotifierDelivery" );

    GUCEF_TESTFW_TESTCASE( "Observers of one event that subscribe and unsubscribe others during its delivery: each gets it once, in time linear in their number" )
        try
        {
            CheckDeliveryScaling( DELIVERYKIND_ONE_EVENT, "one event" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Observers of all events that subscribe and unsubscribe others during a delivery: each gets it once, in time linear in their number" )
        try
        {
            CheckDeliveryScaling( DELIVERYKIND_ALL_EVENTS, "all events" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The modify event broadcast while observers subscribe and unsubscribe others: each gets it once, in time linear in their number" )
        try
        {
            CheckDeliveryScaling( DELIVERYKIND_MODIFY_BROADCAST, "modify broadcast" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer subscribed to an event while the notifier delivers gets the destruction event of the notifier" )
        try
        {
            CDeliveryTestNotifier* notifier = GUCEF_NEW CDeliveryTestNotifier();
            CDeliveryTestObserver first;
            CDeliveryTestObserver late;
            first.notifier = notifier;
            late.notifier = notifier;
            first.toSubscribe = &late;
            first.Subscribe();

            notifier->Send( DELIVERYKIND_ONE_EVENT );
            ASSERT_TRUE( 1 == late.received );
            ASSERT_TRUE( 1 == late.GetNotifierCount() );

            GUCEF_DELETE notifier;
            ASSERT_TRUE( 1 == first.destructionEvents );
            ASSERT_TRUE( 1 == late.destructionEvents );
            ASSERT_TRUE( 0 == late.GetNotifierCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A gateway notifier destroyed by a handler of a pulse of its own pulse generator leaves no request for itself behind" )
        try
        {
            // while the pulse generator delivers, a request to unsubscribe is mail; a request made for the gateway's
            // observer as it shuts down would be carried out after the gateway is gone
            PulseGeneratorPtr pulseGenerator = CPulseGenerator::CreateSharedObj();
            CGatewayDestroyingObserver destroyer;
            destroyer.SubscribeTo( pulseGenerator.GetPointerAlways(), CPulseGenerator::PulseEvent );
            for ( UInt32 i=0; i<20; ++i )
            {
                destroyer.gateway = GUCEF_NEW CPulseGatewayNotifier( pulseGenerator );
                pulseGenerator->ForceDirectPulse();
                ASSERT_TRUE( GUCEF_NULL == destroyer.gateway );
                pulseGenerator->ForceDirectPulse();
            }
            ASSERT_TRUE( 0 == pulseGenerator->GetNrOfPeriodicPulseRequestors() );
            destroyer.UnsubscribeAllFromObserver();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A gateway notifier has mail while events mailed to its thread wait or are being delivered, and none once they were delivered" )
        try
        {
            // the owner of a reference that may be the last one lets go of it once HasMail() is false, on the
            // notifier's thread: the notifier then never goes inside the delivery of its own mail
            PulseGeneratorPtr pulseGenerator = CPulseGenerator::CreateSharedObj();
            CMailingGatewayNotifier gateway( pulseGenerator );
            CMailDuringDeliveryObserver observer;
            observer.gateway = &gateway;
            observer.SubscribeTo( &gateway, DeliveryTestEvent() );
            ASSERT_FALSE( gateway.HasMail() );
            gateway.Mail();
            gateway.Mail();
            ASSERT_TRUE( gateway.HasMail() );
            pulseGenerator->ForceDirectPulse();
            ASSERT_TRUE( 2 == observer.received );
            ASSERT_TRUE( observer.hadMailInDelivery );
            ASSERT_FALSE( gateway.HasMail() );
            observer.UnsubscribeAllFromObserver();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that throws from a delivery: the exception leaves the notification, and the notifier delivers its later events, carries out subscriptions and is destroyed as usual" )
        try
        {
            const EDeliveryKind kinds[] = { DELIVERYKIND_ONE_EVENT, DELIVERYKIND_ALL_EVENTS, DELIVERYKIND_MODIFY_BROADCAST };
            for ( UInt32 k=0; k<3; ++k )
            {
                CDeliveryTestNotifier* notifier = GUCEF_NEW CDeliveryTestNotifier();
                CDeliveryThrowingObserver thrower;
                CDeliveryTestObserver counter;
                CDeliveryTestObserver late;
                thrower.notifier = counter.notifier = late.notifier = notifier;
                thrower.kind = counter.kind = late.kind = kinds[ k ];
                thrower.Subscribe();
                counter.Subscribe();

                bool thrown = false;
                try
                {
                    notifier->Send( kinds[ k ] );
                }
                catch ( const SDeliveryTestFailure& )
                {
                    thrown = true;
                }
                ASSERT_TRUE( thrown );

                // the observers walked after the one that threw did not get that event; the next one reaches all of them
                const UInt32 counterReceived = counter.received;
                notifier->Send( kinds[ k ] );
                const bool delivered = ( counterReceived + 1 == counter.received ) && ( 1 == thrower.received );
                ASSERT_TRUE( delivered );

                late.Subscribe();
                notifier->Send( kinds[ k ] );
                ASSERT_TRUE( 1 == late.received );

                // a notifier left busy would be destroyed while busy (an assert): it is left alone then
                if ( delivered && 1 == late.received )
                {
                    GUCEF_DELETE notifier;
                    ASSERT_TRUE( 1 == counter.destructionEvents && 1 == late.destructionEvents );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that throws from an event sent to it alone: the exception leaves the notification, and the notifier delivers its later events and is destroyed as usual" )
        try
        {
            const EDeliveryKind kinds[] = { DELIVERYKIND_ONE_EVENT, DELIVERYKIND_ALL_EVENTS };
            for ( UInt32 k=0; k<2; ++k )
            {
                CDeliveryTestNotifier* notifier = GUCEF_NEW CDeliveryTestNotifier();
                CDeliveryThrowingObserver thrower;
                CDeliveryTestObserver counter;
                thrower.notifier = counter.notifier = notifier;
                thrower.kind = counter.kind = kinds[ k ];
                thrower.Subscribe();
                counter.Subscribe();

                bool thrown = false;
                try
                {
                    notifier->SendTo( thrower );
                }
                catch ( const SDeliveryTestFailure& )
                {
                    thrown = true;
                }
                ASSERT_TRUE( thrown );

                notifier->SendTo( counter );
                notifier->Send( kinds[ k ] );
                const bool delivered = ( 2 == counter.received ) && ( 1 == thrower.received );
                ASSERT_TRUE( delivered );

                // a notifier left busy would be destroyed while busy (an assert): it is left alone then
                if ( delivered )
                {
                    GUCEF_DELETE notifier;
                    ASSERT_TRUE( 1 == counter.destructionEvents && 1 == thrower.destructionEvents );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A request to unsubscribe an observer that was never subscribed leaves nothing behind, also when the observer is gone before the delivery ends" )
        try
        {
            const ERequestKind kinds[] = { REQUESTKIND_UNSUBSCRIBE_ALL, REQUESTKIND_UNSUBSCRIBE_EVENT };
            for ( UInt32 k=0; k<2; ++k )
            {
                CDeliveryTestNotifier notifier;
                CReusedObserverStorage target;
                CRequestingObserver requester;
                requester.notifier = &notifier;
                requester.target = &target;
                requester.kind = kinds[ k ];
                requester.SubscribeTo( &notifier, DeliveryTestEvent() );

                notifier.Send( DELIVERYKIND_ONE_EVENT );

                // the observer that lives at the address now never asked for anything and hears of nothing
                ASSERT_TRUE( 0 == target.observer->unsubscribeEvents );
                ASSERT_TRUE( 0 == target.observer->subscribeEvents );
                ASSERT_TRUE( 0 == target.observer->GetNotifierCount() );
                requester.UnsubscribeAllFromObserver();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A request to unsubscribe a subscribed observer made during a delivery is gone with the observer when it is destroyed before the delivery ends" )
        try
        {
            const ERequestKind kinds[] = { REQUESTKIND_UNSUBSCRIBE_ALL, REQUESTKIND_UNSUBSCRIBE_EVENT, REQUESTKIND_UNSUBSCRIBE_TWICE };
            for ( UInt32 k=0; k<3; ++k )
            {
                CDeliveryTestNotifier notifier;
                CReusedObserverStorage target;
                CRequestingObserver requester;
                requester.notifier = &notifier;
                requester.target = &target;
                requester.kind = kinds[ k ];
                requester.SubscribeTo( &notifier, DeliveryTestEvent() );
                target.observer->SubscribeTo( &notifier, DeliveryTestEvent() );
                ASSERT_TRUE( 1 == target.observer->subscribeEvents );

                notifier.Send( DELIVERYKIND_ONE_EVENT );

                // whatever lives at the address now was built after the target was destroyed and hears of nothing
                ASSERT_TRUE( GUCEF_NULL != target.observer );
                ASSERT_TRUE( 0 == target.observer->unsubscribeEvents );
                ASSERT_TRUE( 0 == target.observer->subscribeEvents );
                ASSERT_TRUE( 0 == target.observer->GetNotifierCount() );
                requester.UnsubscribeAllFromObserver();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets an event: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_EVENT, DeliveryTestEvent(), DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier in a functor: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_FUNCTOR, DeliveryTestEvent(), DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer of all events that destroys the notifier when it gets one: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_ALL, DeliveryTestEvent(), DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets the modify event: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_MODIFY, DOOMSUBSCRIPTION_ALL, CNotifier::ModifyEvent, DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets an event sent to it alone: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND_TO, DOOMSUBSCRIPTION_EVENT, DeliveryTestEvent(), DOOMREQUEST_NONE );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND_TO, DOOMSUBSCRIPTION_ALL, DeliveryTestEvent(), DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier in a functor for an event sent to it alone: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND_TO, DOOMSUBSCRIPTION_FUNCTOR, DeliveryTestEvent(), DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it is told that it is subscribed: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SUBSCRIBE, DOOMSUBSCRIPTION_NONE, CNotifier::SubscribeEvent, DOOMREQUEST_NONE );
            CheckNotifierDestroyedInCall( DOOMCALL_SUBSCRIBE_EVENT, DOOMSUBSCRIPTION_NONE, CNotifier::SubscribeEvent, DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it is told that it is unsubscribed: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_UNSUBSCRIBE, DOOMSUBSCRIPTION_ALL, CNotifier::UnsubscribeEvent, DOOMREQUEST_NONE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when a request to subscribe it is carried out during a delivery: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_NONE, CNotifier::SubscribeEvent, DOOMREQUEST_SUBSCRIBE );
            CheckNotifierDestroyedInCall( DOOMCALL_MODIFY, DOOMSUBSCRIPTION_NONE, CNotifier::SubscribeEvent, DOOMREQUEST_SUBSCRIBE );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND_TO, DOOMSUBSCRIPTION_NONE, CNotifier::SubscribeEvent, DOOMREQUEST_SUBSCRIBE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when a request to unsubscribe it is carried out during a delivery: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_ALL, CNotifier::UnsubscribeEvent, DOOMREQUEST_UNSUBSCRIBE );
            CheckNotifierDestroyedInCall( DOOMCALL_MODIFY, DOOMSUBSCRIPTION_ALL, CNotifier::UnsubscribeEvent, DOOMREQUEST_UNSUBSCRIBE );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND_TO, DOOMSUBSCRIPTION_ALL, CNotifier::UnsubscribeEvent, DOOMREQUEST_UNSUBSCRIBE );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets an event that was sent during a delivery: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_EVENT, MailedTestEvent(), DOOMREQUEST_SEND );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_FUNCTOR, MailedTestEvent(), DOOMREQUEST_SEND );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_ALL, MailedTestEvent(), DOOMREQUEST_SEND );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_EVENT, MailedTestEvent(), DOOMREQUEST_SEND_TO );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_FUNCTOR, MailedTestEvent(), DOOMREQUEST_SEND_TO );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_ALL, MailedTestEvent(), DOOMREQUEST_SEND_TO );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets a modify event that another observer sent during a delivery: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_ALL, CNotifier::ModifyEvent, DOOMREQUEST_MODIFY );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that sends an event or the modify event and then destroys the notifier that is delivering: the call ends without the notifier" )
        try
        {
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_EVENT, DeliveryTestEvent(), DOOMREQUEST_NONE, DOOMREQUEST_MODIFY );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_FUNCTOR, DeliveryTestEvent(), DOOMREQUEST_NONE, DOOMREQUEST_MODIFY );
            CheckNotifierDestroyedInCall( DOOMCALL_SEND, DOOMSUBSCRIPTION_EVENT, DeliveryTestEvent(), DOOMREQUEST_NONE, DOOMREQUEST_SEND );
            CheckNotifierDestroyedInCall( DOOMCALL_MODIFY, DOOMSUBSCRIPTION_ALL, CNotifier::ModifyEvent, DOOMREQUEST_NONE, DOOMREQUEST_SEND );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier when it gets mail that is delivered because another observer unsubscribes or is destroyed: the call ends without the notifier" )
        try
        {
            // an exception from the delivery of mail leaves the mail behind it waiting for the next call into the notifier
            const EDoomKind kinds[] = { DOOMKIND_DELETE, DOOMKIND_SCHEDULE };
            for ( UInt32 k=0; k<2; ++k )
            {
                for ( UInt32 way=0; way<3; ++way )
                {
                    UInt32 destroyed = 0;
                    CDoomedNotifier* notifier = GUCEF_NEW CDoomedNotifier( &destroyed );
                    CDoomingObserver doomer;
                    CMailLeavingObserver mailer;
                    CDoomWitness witness;
                    witness.destroyedCount = &destroyed;
                    CObserver* leaver = &witness;
                    if ( 2 == way )
                        leaver = GUCEF_NEW CObserver();
                    doomer.SubscribeTo( notifier, MailedTestEvent() );
                    mailer.SubscribeTo( notifier );
                    leaver->SubscribeTo( notifier );
                    doomer.notifier = mailer.notifier = notifier;
                    doomer.destroyOn = MailedTestEvent();
                    doomer.kind = kinds[ k ];

                    ASSERT_TRUE( mailer.LeaveMail() );
                    ASSERT_TRUE( 0 == destroyed );
                    if ( 0 == way )
                        notifier->Unsubscribe( leaver );
                    if ( 1 == way )
                        notifier->Unsubscribe( leaver, DeliveryTestEvent() );
                    if ( 2 == way )
                        GUCEF_DELETE leaver;
                    ASSERT_TRUE( 1 == destroyed );
                    ASSERT_TRUE( 0 == doomer.GetNotifierCount() && 0 == mailer.GetNotifierCount() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that destroys the notifier while a request to subscribe another observer waits: the other observer is not left linked to it" )
        try
        {
            const EDoomKind kinds[] = { DOOMKIND_DELETE, DOOMKIND_SCHEDULE };
            for ( UInt32 k=0; k<2; ++k )
            {
                // the only observer asks to be unsubscribed and has the other one subscribed after that: it is told that
                // it is unsubscribed when the notifier has no observers left
                UInt32 destroyed = 0;
                CDoomedNotifier* notifier = GUCEF_NEW CDoomedNotifier( &destroyed );
                CDoomWitness late;
                late.destroyedCount = &destroyed;
                CLeavingObserver leaver;
                leaver.notifier = notifier;
                leaver.late = &late;
                leaver.kind = kinds[ k ];
                leaver.SubscribeTo( notifier );

                ASSERT_FALSE( notifier->Send( DeliveryTestEvent() ) );
                ASSERT_TRUE( 1 == destroyed );
                ASSERT_TRUE( 0 == leaver.GetNotifierCount() );
                ASSERT_TRUE( 0 == late.GetNotifierCount() );
                ASSERT_TRUE( 0 == late.received );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event sent to an observer that is not subscribed to it leaves the notifier able to deliver its later events" )
        try
        {
            CDeliveryTestNotifier notifier;
            CDeliveryTestObserver stranger;
            CDeliveryTestObserver counter;
            counter.notifier = &notifier;
            counter.Subscribe();

            notifier.SendTo( stranger );
            notifier.Send( DELIVERYKIND_ONE_EVENT );
            ASSERT_TRUE( 0 == stranger.received );
            ASSERT_TRUE( 1 == counter.received );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that throws when it is told that it is unsubscribed leaves the notifier able to deliver its later events" )
        try
        {
            CDeliveryTestNotifier notifier;
            CUnsubscribeThrowingObserver thrower;
            CDeliveryTestObserver counter;
            counter.notifier = &notifier;
            counter.Subscribe();
            thrower.SubscribeTo( &notifier );

            bool thrown = false;
            try
            {
                notifier.Unsubscribe( &thrower );
            }
            catch ( const SDeliveryTestFailure& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );
            notifier.Send( DELIVERYKIND_ONE_EVENT );
            ASSERT_TRUE( 1 == counter.received );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A thread that waits for the lock of a notifier while it is scheduled for destruction does its delivery first, and the notifier is destroyed once" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier* notifier = GUCEF_NEW CDoomedNotifier( &destroyed );
            CDoomSenderThread sender( notifier );
            CDoomWhileWaitedForObserver observer;
            observer.notifier = notifier;
            observer.sender = &sender;
            observer.SubscribeTo( notifier, DeliveryTestEvent() );

            const bool alive = notifier->Send( DeliveryTestEvent() );
            for ( UInt32 i=0; 0 == sender.done.Load() && i<5000; ++i )
                MT::ThreadDelay( 1 );

            ASSERT_TRUE( observer.senderWaited );
            ASSERT_TRUE( 1 == sender.done.Load() );
            ASSERT_TRUE( sender.alive );
            ASSERT_TRUE( 2 == observer.received );
            ASSERT_FALSE( alive );
            ASSERT_TRUE( 1 == destroyed );
            sender.Deactivate( false, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event that an observer sends while the modify event goes out is delivered when that call ends, before an event sent after it" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier notifier( &destroyed );
            CModifyAnsweringObserver answerer;
            CDeliveryRecorder recorder;
            answerer.notifier = &notifier;
            answerer.SubscribeTo( &notifier );
            recorder.SubscribeTo( &notifier );

            ASSERT_TRUE( notifier.Modify() );
            ASSERT_TRUE( recorder.Got( CNotifier::ModifyEvent, MailedTestEvent() ) );

            recorder.events.clear();
            ASSERT_TRUE( notifier.Send( DeliveryTestEvent() ) );
            ASSERT_TRUE( 1 == recorder.events.size() && DeliveryTestEvent() == recorder.events[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event that an observer sends while the modify event goes out is delivered when that call ends, also when an observer throws" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier notifier( &destroyed );
            CModifyAnsweringObserver answerer;
            CDeliveryRecorder recorder;
            answerer.notifier = &notifier;
            answerer.throws = true;
            answerer.SubscribeTo( &notifier );
            recorder.SubscribeTo( &notifier, MailedTestEvent() );

            bool thrown = false;
            try
            {
                notifier.Modify();
            }
            catch ( const SDeliveryTestFailure& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );
            UInt32 mailed = 0;
            for ( size_t i=0; i<recorder.events.size(); ++i )
                if ( MailedTestEvent() == recorder.events[ i ] )
                    ++mailed;
            ASSERT_TRUE( 1 == mailed );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event sent during a modify event that goes out while another event is delivered waits until that delivery ends" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier notifier( &destroyed );
            CDoomRequestObserver requester;
            CModifyAnsweringObserver answerer;
            GUCEF::vector< CDeliveryRecorder* > recorders;
            requester.notifier = answerer.notifier = &notifier;
            requester.request = DOOMREQUEST_MODIFY;
            requester.SubscribeTo( &notifier );
            answerer.SubscribeTo( &notifier );
            for ( UInt32 i=0; i<8; ++i )
            {
                recorders.push_back( GUCEF_NEW CDeliveryRecorder() );
                recorders[ i ]->SubscribeTo( &notifier );
            }

            ASSERT_TRUE( notifier.Send( DeliveryTestEvent() ) );

            // the test event and the modify event come in the order of the walk, the mail is the last for everyone
            for ( UInt32 i=0; i<8; ++i )
            {
                ASSERT_TRUE( 3 == recorders[ i ]->events.size() );
                ASSERT_TRUE( MailedTestEvent() == recorders[ i ]->events[ 2 ] );
                GUCEF_DELETE recorders[ i ];
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A notifier that destroys itself when it is told that it is subscribed to or unsubscribed from another notifier: its own call ends without it" )
        try
        {
            for ( UInt32 way=0; way<7; ++way )
            {
                UInt32 destroyed = 0;
                UInt32 otherDestroyed = 0;
                CDoomedNotifier other( &otherDestroyed );
                CDoomedNotifier another( &otherDestroyed );
                CMailLeavingObserver mailer;
                CDoomedObservingNotifier* notifier = GUCEF_NEW CDoomedObservingNotifier( &destroyed );
                CDoomedObservingNotifier::TFunctor functor( notifier, &CDoomedObservingNotifier::OnEvent );
                switch ( way )
                {
                    case 0 :
                    {
                        notifier->destroyOn = CNotifier::SubscribeEvent;
                        notifier->SubscribeTo( &other );
                        break;
                    }
                    case 1 :
                    {
                        notifier->destroyOn = CNotifier::SubscribeEvent;
                        notifier->SubscribeTo( &other, DeliveryTestEvent() );
                        break;
                    }
                    case 2 :
                    {
                        notifier->destroyOn = CNotifier::SubscribeEvent;
                        notifier->SubscribeTo( &other, DeliveryTestEvent(), functor );
                        break;
                    }
                    case 3 :
                    {
                        notifier->SubscribeTo( &other );
                        notifier->destroyOn = CNotifier::UnsubscribeEvent;
                        notifier->UnsubscribeFrom( &other );
                        break;
                    }
                    case 4 :
                    {
                        notifier->SubscribeTo( &other );
                        notifier->SubscribeTo( &another, DeliveryTestEvent() );
                        notifier->destroyOn = CNotifier::UnsubscribeEvent;
                        notifier->UnsubscribeAllFromObserver();
                        break;
                    }
                    case 5 :
                    {
                        // it gets mail that waited, delivered by the call that cancels a subscription it does not have
                        mailer.notifier = &other;
                        mailer.SubscribeTo( &other );
                        notifier->SubscribeTo( &other, MailedTestEvent() );
                        ASSERT_TRUE( mailer.LeaveMail() );
                        notifier->destroyOn = MailedTestEvent();
                        notifier->UnsubscribeFrom( &other, DeliveryTestEvent() );
                        break;
                    }
                    case 6 :
                    {
                        // the same for a subscription it has already
                        mailer.notifier = &other;
                        mailer.SubscribeTo( &other );
                        notifier->SubscribeTo( &other );
                        ASSERT_TRUE( mailer.LeaveMail() );
                        notifier->destroyOn = MailedTestEvent();
                        notifier->SubscribeTo( &other );
                        break;
                    }
                }
                ASSERT_TRUE( 1 == destroyed );
                ASSERT_TRUE( 0 == otherDestroyed );

                // the other notifiers work on without it
                CDeliveryRecorder recorder;
                recorder.SubscribeTo( &other );
                recorder.SubscribeTo( &another );
                ASSERT_TRUE( other.Modify() );
                ASSERT_TRUE( another.Modify() );
                ASSERT_TRUE( 2 == recorder.events.size() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A notifier that destroys itself when the notifier it observes is destroyed" )
        try
        {
            UInt32 destroyed = 0;
            UInt32 otherDestroyed = 0;
            CDoomedNotifier* other = GUCEF_NEW CDoomedNotifier( &otherDestroyed );
            CDoomedObservingNotifier* notifier = GUCEF_NEW CDoomedObservingNotifier( &destroyed );
            CDoomWitness witness;
            witness.destroyedCount = &otherDestroyed;
            witness.SubscribeTo( other );
            notifier->SubscribeTo( other );
            notifier->destroyOn = CNotifier::DestructionEvent;
            GUCEF_DELETE other;
            ASSERT_TRUE( 1 == destroyed && 1 == otherDestroyed );
            ASSERT_TRUE( 1 == witness.destructionEvents );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer that unsubscribes from all notifiers and destroys one of them on the way: that one is not called" )
        try
        {
            // the notifiers are walked in the order of their addresses
            for ( UInt32 doomed=0; doomed<2; ++doomed )
            {
                UInt32 destroyed = 0;
                UInt32 notifierDestroyed[ 2 ] = { 0, 0 };
                CDoomedNotifier* notifiers[ 2 ];
                notifiers[ 0 ] = GUCEF_NEW CDoomedNotifier( &notifierDestroyed[ 0 ] );
                notifiers[ 1 ] = GUCEF_NEW CDoomedNotifier( &notifierDestroyed[ 1 ] );
                const UInt32 first = std::less< CNotifier* >()( notifiers[ 0 ], notifiers[ 1 ] ) ? 0 : 1;
                const UInt32 doomedIndex = 0 == doomed ? first : 1 - first;
                CDoomedObservingNotifier observer( &destroyed );
                observer.SubscribeTo( notifiers[ 0 ] );
                observer.SubscribeTo( notifiers[ 1 ] );
                observer.toDestroy = notifiers[ doomedIndex ];
                observer.UnsubscribeAllFromObserver();

                // it is destroyed when the other one is unsubscribed from: after its own turn, or before it
                ASSERT_TRUE( 1 == notifierDestroyed[ doomedIndex ] );
                ASSERT_TRUE( 0 == notifierDestroyed[ 1 - doomedIndex ] );
                ASSERT_TRUE( 0 == observer.GetObserverNotifierCount() );
                ASSERT_TRUE( ( 0 == doomed ? 2u : 1u ) == observer.unsubscribeEvents );
                GUCEF_DELETE notifiers[ 1 - doomedIndex ];
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A notifier that subscribes to another notifier is told so without its own lock" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier other( &destroyed );
            CDoomedObservingNotifier notifier( &destroyed );
            CDoomedObservingNotifier::TFunctor functor( &notifier, &CDoomedObservingNotifier::OnEvent );
            notifier.SubscribeTo( &other );
            notifier.UnsubscribeFrom( &other );
            notifier.SubscribeTo( &other, DeliveryTestEvent() );
            notifier.UnsubscribeAllFromObserver();
            notifier.SubscribeTo( &other, DeliveryTestEvent(), functor );
            notifier.UnsubscribeFrom( &other );
            ASSERT_TRUE( 3 == notifier.unsubscribeEvents );
            ASSERT_TRUE( 0 == notifier.lockedCalls );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event that an observer sends while an event goes to it alone is delivered when that call ends" )
        try
        {
            for ( UInt32 perEvent=0; perEvent<2; ++perEvent )
            {
                for ( UInt32 throws=0; throws<2; ++throws )
                {
                    UInt32 destroyed = 0;
                    CDoomedNotifier notifier( &destroyed );
                    CMailingObserver mailer;
                    mailer.notifier = &notifier;
                    mailer.throws = 0 != throws;
                    if ( 0 != perEvent )
                    {
                        mailer.SubscribeTo( &notifier, DeliveryTestEvent() );
                        mailer.SubscribeTo( &notifier, MailedTestEvent() );
                    }
                    else
                    {
                        mailer.SubscribeTo( &notifier );
                    }
                    bool thrown = false;
                    try
                    {
                        ASSERT_TRUE( notifier.SendTo( mailer, DeliveryTestEvent() ) );
                    }
                    catch ( const SDeliveryTestFailure& )
                    {
                        thrown = true;
                    }
                    ASSERT_TRUE( ( 0 != throws ) == thrown );
                    ASSERT_TRUE( 1 == mailer.mailReceived );
                    ASSERT_TRUE( notifier.Modify() );
                    ASSERT_TRUE( 1 == mailer.mailReceived );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An event sent while an event goes to one observer during another delivery waits until that delivery ends" )
        try
        {
            UInt32 destroyed = 0;
            CDoomedNotifier notifier( &destroyed );
            CMailingObserver mailer;
            CNestedSendToObserver nested;
            mailer.notifier = nested.notifier = &notifier;
            nested.target = &mailer;
            mailer.SubscribeTo( &notifier );
            nested.SubscribeTo( &notifier );
            ASSERT_TRUE( notifier.Modify() );
            ASSERT_TRUE( nested.mailWaited );
            ASSERT_TRUE( 1 == mailer.mailReceived );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer takes itself out of the group during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_REMOVE_SELF, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer takes the next one out of the group during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_REMOVE_NEXT, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer empties the group during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_REMOVE_ALL, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys itself during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_SELF, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys the next one during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_NEXT, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys all of them during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_ALL, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer makes another group active during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_CHANGE_GROUP, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer throws during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_THROW, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys the switch during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_SWITCH, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys the switch and throws during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_SWITCH_AND_THROW, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch of which an observer destroys the notifier the event is from during an event" )
        try
        {
            for ( UInt32 actor=0; actor<CSwitchTestSetup::ObserverCount; ++actor )
                CheckObserverSwitch( SWITCHACTION_DESTROY_SOURCE, actor );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An observer switch whose active group was emptied and filled again passes events on" )
        try
        {
            CSwitchTestSetup setup( SWITCHACTION_NONE, 0 );
            for ( UInt32 i=0; i<CSwitchTestSetup::ObserverCount; ++i )
                setup.observerSwitch->RemoveObserverFromGroup( "group", *setup.observers[ i ] );
            ASSERT_TRUE( setup.source->Send( DeliveryTestEvent() ) );
            ASSERT_TRUE( 0 == setup.received[ 0 ] );
            setup.observerSwitch->AddObserverToGroup( "group", *setup.observers[ 0 ] );
            ASSERT_TRUE( setup.source->Send( DeliveryTestEvent() ) );
            ASSERT_TRUE( 1 == setup.received[ 0 ] && 0 == setup.received[ 1 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A notifier with a reader/writer lock that is destroyed by its observer: the call ends" )
        try
        {
            // a thread that waits for itself forever cannot be ended, it is left behind then
            CReadWriteLockedDoomThread* doomThread = GUCEF_NEW CReadWriteLockedDoomThread();
            ASSERT_TRUE( doomThread->Activate( GUCEF_NULL, true ) );
            for ( UInt32 i=0; !doomThread->IsDone() && i<5000; ++i )
                MT::ThreadDelay( 1 );
            const bool done = doomThread->IsDone();
            if ( done )
            {
                doomThread->WaitForThreadToFinish( 5000 );
                GUCEF_DELETE doomThread;
            }
            ASSERT_TRUE( done );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTICKETQUEUE_H
#include "gucefCORE_CTicketQueue.h"
#define GUCEF_CORE_CTICKETQUEUE_H
#endif /* GUCEF_CORE_CTICKETQUEUE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestTicketQueue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE        GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define ASSERT_EQUAL(a,b) GUCEF_TESTFW_ASSERT_TRUE( (a) == (b) )

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Ticket filter that accepts the waiters which joined with the key "a" or with an empty key */
class CKeyAOrEmptyTicketFilter : public CORE::CITicketFilter
{
    public:

    CKeyAOrEmptyTicketFilter( void )
        : CORE::CITicketFilter()
    {GUCEF_TRACE;

    }

    virtual ~CKeyAOrEmptyTicketFilter()
    {GUCEF_TRACE;

    }

    virtual bool Accepts( const CORE::CString& key ) const
    {GUCEF_TRACE;

        return ( key == "a" ) || key.IsNULLOrEmpty();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTicketQueueTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CTicketQueue TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CTicketQueue" );

    // Test 1: Join hands out non zero increasing tickets, listed by GetEntries in the order of joining
    GUCEF_TESTFW_TESTCASE( "Test 1: Join tickets and GetEntries" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 1: Join tickets and GetEntries" );
            CORE::CTicketQueue queue;

            CORE::UInt64 t1 = queue.Join( CORE::CString( "key1" ), CORE::CString( "waiter 1" ) );
            CORE::UInt64 t2 = queue.Join( CORE::CString( "key2" ), CORE::CString( "waiter 2" ) );
            CORE::UInt64 t3 = queue.Join( CORE::CString( "key3" ), CORE::CString( "waiter 3" ) );

            ASSERT_TRUE( t1 != 0 );
            ASSERT_TRUE( t2 > t1 );
            ASSERT_TRUE( t3 > t2 );
            ASSERT_EQUAL( 3, queue.GetLength() );

            CORE::CTicketQueue::TEntryVector entries;
            queue.GetEntries( entries );
            ASSERT_EQUAL( 3, entries.size() );
            if ( entries.size() == 3 )
            {
                ASSERT_EQUAL( t1, entries[ 0 ].ticket );
                ASSERT_EQUAL( t2, entries[ 1 ].ticket );
                ASSERT_EQUAL( t3, entries[ 2 ].ticket );
                ASSERT_TRUE( entries[ 0 ].key == "key1" );
                ASSERT_TRUE( entries[ 1 ].key == "key2" );
                ASSERT_TRUE( entries[ 2 ].key == "key3" );
                ASSERT_TRUE( entries[ 0 ].what == "waiter 1" );
                ASSERT_TRUE( entries[ 1 ].what == "waiter 2" );
                ASSERT_TRUE( entries[ 2 ].what == "waiter 3" );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 2: GetPosition reports the place in line, 1 is the head, and 0 for a ticket that is not queued
    GUCEF_TESTFW_TESTCASE( "Test 2: GetPosition" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 2: GetPosition" );
            CORE::CTicketQueue queue;

            CORE::UInt64 t1 = queue.Join();
            CORE::UInt64 t2 = queue.Join();
            CORE::UInt64 t3 = queue.Join();

            CORE::UInt32 position = 0;
            CORE::UInt32 length = 0;
            ASSERT_TRUE( queue.GetPosition( t1, position, length ) );
            ASSERT_EQUAL( 1, position );
            ASSERT_EQUAL( 3, length );

            ASSERT_TRUE( queue.GetPosition( t2, position, length ) );
            ASSERT_EQUAL( 2, position );
            ASSERT_EQUAL( 3, length );

            ASSERT_TRUE( queue.GetPosition( t3, position, length ) );
            ASSERT_EQUAL( 3, position );
            ASSERT_EQUAL( 3, length );

            ASSERT_TRUE( queue.Leave( t1 ) );
            ASSERT_TRUE( queue.GetPosition( t2, position, length ) );
            ASSERT_EQUAL( 1, position );
            ASSERT_EQUAL( 2, length );
            ASSERT_TRUE( queue.GetPosition( t3, position, length ) );
            ASSERT_EQUAL( 2, position );
            ASSERT_EQUAL( 2, length );

            ASSERT_FALSE( queue.GetPosition( t1, position, length ) );
            ASSERT_EQUAL( 0, position );
            ASSERT_EQUAL( 2, length );

            ASSERT_FALSE( queue.GetPosition( 999999, position, length ) );
            ASSERT_EQUAL( 0, position );
            ASSERT_EQUAL( 2, length );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 3: Leave succeeds once for a queued ticket and fails the second time
    GUCEF_TESTFW_TESTCASE( "Test 3: Leave once" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 3: Leave once" );
            CORE::CTicketQueue queue;

            CORE::UInt64 ticket = queue.Join( CORE::CString( "key" ), CORE::CString( "waiter" ) );
            ASSERT_EQUAL( 1, queue.GetLength() );
            ASSERT_TRUE( queue.Leave( ticket ) );
            ASSERT_EQUAL( 0, queue.GetLength() );
            ASSERT_FALSE( queue.Leave( ticket ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 4: A queue of capacity 1 lets the head in first and the next one only after Exit()
    GUCEF_TESTFW_TESTCASE( "Test 4: TryEnter and Exit with capacity 1" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 4: TryEnter and Exit with capacity 1" );
            CORE::CTicketQueue queue( 1 );

            CORE::UInt64 ta = queue.Join( CORE::CString( "A" ) );
            CORE::UInt64 tb = queue.Join( CORE::CString( "B" ) );
            ASSERT_EQUAL( 1, queue.GetCapacity() );

            ASSERT_FALSE( queue.TryEnter( tb ) );
            ASSERT_TRUE( queue.TryEnter( ta ) );
            ASSERT_EQUAL( 1, queue.GetRunning() );
            ASSERT_FALSE( queue.TryEnter( tb ) );

            queue.Exit();
            ASSERT_EQUAL( 0, queue.GetRunning() );
            ASSERT_TRUE( queue.TryEnter( tb ) );
            ASSERT_EQUAL( 0, queue.GetLength() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 5: A queue of capacity 2 keeps a place for the head while the second waiter is let in
    GUCEF_TESTFW_TESTCASE( "Test 5: TryEnter with capacity 2" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 5: TryEnter with capacity 2" );
            CORE::CTicketQueue queue( 2 );

            CORE::UInt64 ta = queue.Join( CORE::CString( "A" ) );
            CORE::UInt64 tb = queue.Join( CORE::CString( "B" ) );
            CORE::UInt64 tc = queue.Join( CORE::CString( "C" ) );

            ASSERT_FALSE( queue.TryEnter( tc ) );
            ASSERT_TRUE( queue.TryEnter( tb ) );
            ASSERT_EQUAL( 1, queue.GetRunning() );
            ASSERT_EQUAL( 2, queue.GetLength() );
            ASSERT_FALSE( queue.TryEnter( tc ) );
            ASSERT_TRUE( queue.TryEnter( ta ) );
            ASSERT_EQUAL( 2, queue.GetRunning() );
            ASSERT_EQUAL( 1, queue.GetLength() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 6: TryEnter( 0 ) lets in a waiter that is not queued only when places are left over
    GUCEF_TESTFW_TESTCASE( "Test 6: TryEnter of ticket 0" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 6: TryEnter of ticket 0" );

            // An empty queue with a free place
            CORE::CTicketQueue emptyQueue( 1 );
            ASSERT_TRUE( emptyQueue.TryEnter( 0 ) );
            ASSERT_EQUAL( 1, emptyQueue.GetRunning() );

            // One place free and one waiter ahead of it
            CORE::CTicketQueue busyQueue( 1 );
            busyQueue.Join( CORE::CString( "A" ) );
            ASSERT_FALSE( busyQueue.TryEnter( 0 ) );
            ASSERT_EQUAL( 0, busyQueue.GetRunning() );
            ASSERT_EQUAL( 1, busyQueue.GetLength() );

            // Two places free and one waiter queued
            CORE::CTicketQueue spareQueue( 2 );
            spareQueue.Join( CORE::CString( "A" ) );
            ASSERT_TRUE( spareQueue.TryEnter( 0 ) );
            ASSERT_EQUAL( 1, spareQueue.GetRunning() );
            ASSERT_EQUAL( 1, spareQueue.GetLength() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 7: TryEnter of a ticket that was never joined or already left fails and changes nothing
    GUCEF_TESTFW_TESTCASE( "Test 7: TryEnter of an unknown ticket" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 7: TryEnter of an unknown ticket" );
            CORE::CTicketQueue queue( 1 );

            ASSERT_FALSE( queue.TryEnter( 999999 ) );
            ASSERT_EQUAL( 0, queue.GetRunning() );
            ASSERT_EQUAL( 0, queue.GetLength() );

            CORE::UInt64 ticket = queue.Join( CORE::CString( "A" ) );
            ASSERT_TRUE( queue.Leave( ticket ) );
            ASSERT_FALSE( queue.TryEnter( ticket ) );
            ASSERT_EQUAL( 0, queue.GetRunning() );
            ASSERT_EQUAL( 0, queue.GetLength() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 8: A capacity of 0 becomes 1, lowering it below the number running lets nobody in, Exit() of nothing running changes nothing
    GUCEF_TESTFW_TESTCASE( "Test 8: SetCapacity and Exit" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 8: SetCapacity and Exit" );

            CORE::CTicketQueue zeroQueue( 0 );
            ASSERT_EQUAL( 1, zeroQueue.GetCapacity() );
            zeroQueue.SetCapacity( 0 );
            ASSERT_EQUAL( 1, zeroQueue.GetCapacity() );

            CORE::CTicketQueue queue( 3 );
            CORE::UInt64 ta = queue.Join( CORE::CString( "A" ) );
            CORE::UInt64 tb = queue.Join( CORE::CString( "B" ) );
            CORE::UInt64 tc = queue.Join( CORE::CString( "C" ) );
            ASSERT_TRUE( queue.TryEnter( ta ) );
            ASSERT_TRUE( queue.TryEnter( tb ) );
            ASSERT_EQUAL( 2, queue.GetRunning() );

            // Lowered to below the number running: the last waiter waits until enough places are free again
            queue.SetCapacity( 1 );
            ASSERT_EQUAL( 1, queue.GetCapacity() );
            ASSERT_FALSE( queue.TryEnter( tc ) );
            queue.Exit();
            ASSERT_EQUAL( 1, queue.GetRunning() );
            ASSERT_FALSE( queue.TryEnter( tc ) );
            queue.Exit();
            ASSERT_EQUAL( 0, queue.GetRunning() );
            ASSERT_TRUE( queue.TryEnter( tc ) );
            ASSERT_EQUAL( 0, queue.GetLength() );

            // Giving back more places than are running
            queue.Exit();
            queue.Exit();
            ASSERT_EQUAL( 0, queue.GetRunning() );

            CORE::CTicketQueue idleQueue;
            idleQueue.Exit();
            ASSERT_EQUAL( 0, idleQueue.GetRunning() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 9: CountAhead counts the waiters that joined earlier, all of them or only those a filter accepts
    GUCEF_TESTFW_TESTCASE( "Test 9: CountAhead with and without a filter" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 9: CountAhead with and without a filter" );
            CORE::CTicketQueue queue;

            CORE::UInt64 t1 = queue.Join( CORE::CString( "a" ), CORE::CString( "one" ) );
            CORE::UInt64 t2 = queue.Join( CORE::CString( "b" ), CORE::CString( "two" ) );
            CORE::UInt64 t3 = queue.Join( CORE::CString::Empty, CORE::CString( "three" ) );
            CORE::UInt64 t4 = queue.Join( CORE::CString( "a" ), CORE::CString( "four" ) );

            CKeyAOrEmptyTicketFilter filter;
            ASSERT_EQUAL( 3, queue.CountAhead( t4 ) );
            ASSERT_EQUAL( 2, queue.CountAhead( t4, &filter ) );
            ASSERT_EQUAL( 3, queue.CountAhead( 0, &filter ) );
            ASSERT_EQUAL( 0, queue.CountAhead( t1 ) );
            ASSERT_EQUAL( 0, queue.CountAhead( t1, &filter ) );
            ASSERT_EQUAL( 1, queue.CountAhead( t2 ) );
            ASSERT_EQUAL( 1, queue.CountAhead( t2, &filter ) );
            ASSERT_EQUAL( 2, queue.CountAhead( t3 ) );
            ASSERT_EQUAL( 1, queue.CountAhead( t3, &filter ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 10: in the fair order owners take turns, and an owner that was served goes behind those that waited
    GUCEF_TESTFW_TESTCASE( "Test 10: fair order takes turns across owners" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 10: fair order takes turns across owners" );
            CORE::CTicketQueue queue( 1 );
            queue.SetOrder( CORE::CTicketQueue::ORDER_FAIR );
            ASSERT_TRUE( CORE::CTicketQueue::ORDER_FAIR == queue.GetOrder() );

            // the chatty owner a joins three times before b and c join once
            CORE::UInt64 a1 = queue.Join( CORE::CString::Empty, CORE::CString( "a1" ), CORE::CString( "a" ), 0 );
            CORE::UInt64 a2 = queue.Join( CORE::CString::Empty, CORE::CString( "a2" ), CORE::CString( "a" ), 0 );
            CORE::UInt64 a3 = queue.Join( CORE::CString::Empty, CORE::CString( "a3" ), CORE::CString( "a" ), 0 );
            CORE::UInt64 b1 = queue.Join( CORE::CString::Empty, CORE::CString( "b1" ), CORE::CString( "b" ), 0 );
            CORE::UInt64 c1 = queue.Join( CORE::CString::Empty, CORE::CString( "c1" ), CORE::CString( "c" ), 0 );

            CORE::CTicketQueue::TEntryVector entries;
            queue.GetEntries( entries );
            ASSERT_EQUAL( 5, entries.size() );
            ASSERT_TRUE( entries[ 0 ].ticket == a1 && entries[ 1 ].ticket == b1 && entries[ 2 ].ticket == c1 &&
                         entries[ 3 ].ticket == a2 && entries[ 4 ].ticket == a3 );

            ASSERT_FALSE( queue.TryEnter( b1 ) );
            ASSERT_TRUE( queue.TryEnter( a1 ) );
            queue.Exit();
            // a was served: b and c are ahead of its next one
            ASSERT_EQUAL( 2, queue.CountAhead( a2 ) );
            ASSERT_TRUE( queue.TryEnter( b1 ) );
            queue.Exit();
            ASSERT_TRUE( queue.TryEnter( c1 ) );
            queue.Exit();
            ASSERT_TRUE( queue.TryEnter( a2 ) );
            queue.Exit();

            // a higher priority goes first, whoever waits
            CORE::UInt64 d1 = queue.Join( CORE::CString::Empty, CORE::CString( "d1" ), CORE::CString( "d" ), 2 );
            CORE::UInt32 position = 0;
            CORE::UInt32 length = 0;
            ASSERT_TRUE( queue.GetPosition( d1, position, length ) );
            ASSERT_EQUAL( 1, position );
            ASSERT_EQUAL( 2, length );
            ASSERT_FALSE( queue.TryEnter( a3 ) );
            ASSERT_TRUE( queue.TryEnter( d1 ) );
            queue.Exit();
            ASSERT_TRUE( queue.TryEnter( a3 ) );
            queue.Exit();
            ASSERT_EQUAL( 0, queue.GetLength() );
            ASSERT_EQUAL( 0, queue.GetRunning() );

            // in the first come order owner and priority change nothing
            CORE::CTicketQueue plain( 1 );
            CORE::UInt64 p1 = plain.Join( CORE::CString::Empty, CORE::CString( "p1" ), CORE::CString( "a" ), 0 );
            CORE::UInt64 p2 = plain.Join( CORE::CString::Empty, CORE::CString( "p2" ), CORE::CString( "b" ), 5 );
            ASSERT_FALSE( plain.TryEnter( p2 ) );
            ASSERT_TRUE( plain.TryEnter( p1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/

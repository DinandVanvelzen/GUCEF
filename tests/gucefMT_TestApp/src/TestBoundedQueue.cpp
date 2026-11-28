/*
 *  gucefMT_TestApp: GUCEF test application for the MT module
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

#ifndef GUCEF_MT_CTBOUNDEDQUEUE_H
#include "gucefMT_CTBoundedQueue.h"
#define GUCEF_MT_CTBOUNDEDQUEUE_H
#endif /* GUCEF_MT_CTBOUNDEDQUEUE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBoundedQueue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** counts how many of it are alive: a queue must not keep a copy of an item that was popped */
struct SCounted
{
    static int alive;
    int value;
    SCounted( void ) : value( 0 ) { ++alive; }
    SCounted( int v ) : value( v ) { ++alive; }
    SCounted( const SCounted& src ) : value( src.value ) { ++alive; }
    SCounted& operator=( const SCounted& src ) { value = src.value; return *this; }
    ~SCounted() { --alive; }
};
int SCounted::alive = 0;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoundedQueueTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING BoundedQueue TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefMT.BoundedQueue" );

    GUCEF_TESTFW_TESTCASE( "BoundedQueue: Items come out in the order that they went in, a full queue and an empty queue say so" )
        try
        {
            MT::CTBoundedQueue< int > queue( 4 );
            ASSERT_TRUE( 4 == queue.GetCapacity() );
            ASSERT_TRUE( 0 == queue.GetCount() );
            int item = -1;
            ASSERT_FALSE( queue.Pop( item ) );
            ASSERT_TRUE( -1 == item );
            ASSERT_TRUE( queue.Push( 10 ) );
            ASSERT_TRUE( queue.Push( 20 ) );
            ASSERT_TRUE( queue.Push( 30 ) );
            ASSERT_TRUE( queue.Push( 40 ) );
            ASSERT_FALSE( queue.Push( 50 ) );
            ASSERT_TRUE( 4 == queue.GetCount() );
            for ( int expected = 10; expected <= 40; expected += 10 )
            {
                ASSERT_TRUE( queue.Pop( item ) );
                ASSERT_TRUE( expected == item );
            }
            ASSERT_FALSE( queue.Pop( item ) );
            ASSERT_TRUE( 0 == queue.GetCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoundedQueue: The queue wraps around its storage many times and keeps the order" )
        try
        {
            MT::CTBoundedQueue< int > queue( 5 );
            int next = 0, expected = 0, item = 0;
            for ( int round = 0; round < 1000; ++round )
            {
                const int pushes = 1 + round % 5;
                for ( int p = 0; p < pushes; ++p )
                    if ( queue.Push( next ) )
                        ++next;
                const int pops = 1 + ( round * 3 ) % 5;
                for ( int p = 0; p < pops && queue.Pop( item ); ++p )
                {
                    ASSERT_TRUE( expected == item );
                    ++expected;
                }
            }
            while ( queue.Pop( item ) )
            {
                ASSERT_TRUE( expected == item );
                ++expected;
            }
            ASSERT_TRUE( next == expected );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoundedQueue: Clear drops what is queued, and a popped item is not kept in the queue" )
        try
        {
            SCounted::alive = 0;
            {
                MT::CTBoundedQueue< SCounted > queue( 8 );
                const int baseline = SCounted::alive;       // the slots
                for ( int i = 0; i < 6; ++i )
                    ASSERT_TRUE( queue.Push( SCounted( i ) ) );
                ASSERT_TRUE( baseline == SCounted::alive );     // pushing copies into slots that exist
                SCounted item;
                ASSERT_TRUE( queue.Pop( item ) );
                ASSERT_TRUE( 0 == item.value );
                queue.Clear();
                ASSERT_TRUE( 0 == queue.GetCount() );
                ASSERT_FALSE( queue.Pop( item ) );
                ASSERT_TRUE( queue.Push( SCounted( 99 ) ) );    // usable after a clear
                ASSERT_TRUE( queue.Pop( item ) );
                ASSERT_TRUE( 99 == item.value );
            }
            ASSERT_TRUE( 0 == SCounted::alive );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoundedQueue: A queue of capacity zero still holds one item" )
        try
        {
            MT::CTBoundedQueue< int > queue( 0 );
            ASSERT_TRUE( 1 == queue.GetCapacity() );
            ASSERT_TRUE( queue.Push( 7 ) );
            ASSERT_FALSE( queue.Push( 8 ) );
            int item = 0;
            ASSERT_TRUE( queue.Pop( item ) );
            ASSERT_TRUE( 7 == item );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

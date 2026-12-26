/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <functional>

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifdef GUCEF_LINUX_BUILD
#include <unistd.h>
#ifndef GUCEF_CORE_CX11EVENTDISPATCHER_H
#include "gucefCORE_CX11EventDispatcher.h"
#define GUCEF_CORE_CX11EVENTDISPATCHER_H
#endif /* GUCEF_CORE_CX11EVENTDISPATCHER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */
#endif /* GUCEF_LINUX_BUILD ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestX11EventDispatcher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

#ifdef GUCEF_LINUX_BUILD

namespace {

::XEvent
MakeMotion( ::Window window, int x, int y, unsigned int state )
{
    ::XEvent event;
    memset( &event, 0, sizeof( event ) );
    event.type = MotionNotify;
    event.xmotion.window = window;
    event.xmotion.x = x;
    event.xmotion.y = y;
    event.xmotion.state = state;
    return event;
}

/** A provider that has the time of the last input from the test and not from the display */
class CTimedStartupIdProvider : public CORE::CX11ActivationTokenProvider
{
    public:

    explicit CTimedStartupIdProvider( const CORE::CString& appName ) : CORE::CX11ActivationTokenProvider( appName ), m_time( 0 ) {}

    UInt32 m_time;

    protected:

    virtual UInt32 GetUserInputTime( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_time; }
};

/** What an observer of a window does when it gets an X11 event */
enum EWindowObserverAction
{
    WINDOWOBSERVERACTION_REMOVE_SELF = 0,
    WINDOWOBSERVERACTION_REMOVE_NEXT,
    WINDOWOBSERVERACTION_REMOVE_ALL,
    WINDOWOBSERVERACTION_DESTROY_SELF,
    WINDOWOBSERVERACTION_DESTROY_NEXT,
    WINDOWOBSERVERACTION_DESTROY_ALL,
    WINDOWOBSERVERACTION_COUNT
};

class CWindowTestObserver;

/** What the observers of a window share. The observers are in the order in which the dispatcher calls them */
class CWindowTestSetup
{
    public:

    enum { ObserverCount = 3 };

    CWindowTestObserver* observers[ ObserverCount ];
    UInt32 received[ ObserverCount ];
    ::Window window;
    EWindowObserverAction action;
    UInt32 actor;
    bool acted;

    CWindowTestSetup( ::Window theWindow, EWindowObserverAction whatToDo, UInt32 whoActs );
    ~CWindowTestSetup();

    void Remove( UInt32 index );
    void Destroy( UInt32 index );

    private:

    CWindowTestSetup( const CWindowTestSetup& src );                /**< not implemented */
    CWindowTestSetup& operator=( const CWindowTestSetup& src );     /**< not implemented */
};

class CWindowTestObserver : public CORE::CObserver
{
    public:

    CWindowTestSetup* setup;
    UInt32 index;

    CWindowTestObserver( void ) : CORE::CObserver(), setup( GUCEF_NULL ), index( 0 ) {}
    virtual ~CWindowTestObserver() {}

    virtual void OnNotify( CORE::CNotifier* sender, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !( CORE::CX11EventDispatcher::X11Event == eventId ) )
            return;
        CWindowTestSetup& theSetup = *setup;
        const UInt32 self = index;
        ++theSetup.received[ self ];
        if ( self != theSetup.actor || theSetup.acted )
            return;
        theSetup.acted = true;
        for ( UInt32 i=0; i<CWindowTestSetup::ObserverCount; ++i )
        {
            const EWindowObserverAction action = theSetup.action;
            if ( WINDOWOBSERVERACTION_REMOVE_ALL == action || ( WINDOWOBSERVERACTION_REMOVE_SELF == action && self == i ) || ( WINDOWOBSERVERACTION_REMOVE_NEXT == action && self + 1 == i ) )
                theSetup.Remove( i );
            if ( WINDOWOBSERVERACTION_DESTROY_ALL == action || ( WINDOWOBSERVERACTION_DESTROY_SELF == action && self == i ) || ( WINDOWOBSERVERACTION_DESTROY_NEXT == action && self + 1 == i ) )
                theSetup.Destroy( i );
        }
    }
};

CWindowTestSetup::CWindowTestSetup( ::Window theWindow, EWindowObserverAction whatToDo, UInt32 whoActs )
    : window( theWindow )
    , action( whatToDo )
    , actor( whoActs )
    , acted( false )
{
    for ( UInt32 i=0; i<ObserverCount; ++i )
        observers[ i ] = GUCEF_NEW CWindowTestObserver();
    std::sort( observers, observers + ObserverCount, std::less< CWindowTestObserver* >() );
    for ( UInt32 i=0; i<ObserverCount; ++i )
    {
        received[ i ] = 0;
        observers[ i ]->setup = this;
        observers[ i ]->index = i;
        CORE::CX11EventDispatcher::Instance()->SubscribeOnBehalfOfWindow( *observers[ i ], window );
    }
}

CWindowTestSetup::~CWindowTestSetup()
{
    for ( UInt32 i=0; i<ObserverCount; ++i )
        Destroy( i );
}

void
CWindowTestSetup::Remove( UInt32 index )
{
    if ( GUCEF_NULL != observers[ index ] )
        CORE::CX11EventDispatcher::Instance()->UnsubscribeOnBehalfOfWindow( *observers[ index ], window );
}

void
CWindowTestSetup::Destroy( UInt32 index )
{
    CWindowTestObserver* observer = observers[ index ];
    observers[ index ] = GUCEF_NULL;
    GUCEF_DELETE observer;
}

}

#endif /* GUCEF_LINUX_BUILD ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformX11EventDispatcherTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefCORE.X11EventDispatcher" );

    #ifdef GUCEF_LINUX_BUILD

    GUCEF_TESTFW_TESTCASE( "X11EventDispatcher: A motion of the pointer is replaced by the next one of the same window with the same buttons and keys held, and by nothing else" )
    try
    {
        ::XEvent first = MakeMotion( 10, 1, 1, 0 );
        ::XEvent second = MakeMotion( 10, 2, 2, 0 );
        ASSERT_TRUE( CORE::CX11EventDispatcher::IsSupersededMotion( first, second ) );

        // another window, or the pointer in a child of it: two different places the pointer is seen
        ::XEvent otherWindow = MakeMotion( 11, 2, 2, 0 );
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( first, otherWindow ) );
        ::XEvent inChild = MakeMotion( 10, 2, 2, 0 );
        inChild.xmotion.subwindow = 99;
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( first, inChild ) );

        // the buttons and keys that are down are part of what a motion tells: a drag is not the same as a move
        ::XEvent dragged = MakeMotion( 10, 2, 2, Button1Mask );
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( first, dragged ) );
        ::XEvent draggedMore = MakeMotion( 10, 3, 3, Button1Mask );
        ASSERT_TRUE( CORE::CX11EventDispatcher::IsSupersededMotion( dragged, draggedMore ) );
        ::XEvent shifted = MakeMotion( 10, 3, 3, Button1Mask | ShiftMask );
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( dragged, shifted ) );

        // a button or a key in between is not a motion, and an event that is not a motion is never replaced
        ::XEvent press = second;
        press.type = ButtonPress;
        press.xbutton.button = Button1;
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( first, press ) );
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( press, second ) );
        ::XEvent key = second;
        key.type = KeyPress;
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( first, key ) );
        ASSERT_FALSE( CORE::CX11EventDispatcher::IsSupersededMotion( key, key ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "X11EventDispatcher: Only the press of a key or a button is an action of the user with a time; releases, motions and the rest are not" )
    try
    {
        ::XEvent event;
        memset( &event, 0, sizeof( event ) );
        event.type = KeyPress;
        event.xkey.time = 123456;
        ASSERT_TRUE( 123456 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
        event.type = ButtonPress;
        event.xbutton.time = 654321;
        ASSERT_TRUE( 654321 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
        event.type = KeyRelease;
        ASSERT_TRUE( 0 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
        event.type = ButtonRelease;
        ASSERT_TRUE( 0 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
        event.type = MotionNotify;
        event.xmotion.time = 99;
        ASSERT_TRUE( 0 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
        event.type = FocusIn;
        ASSERT_TRUE( 0 == CORE::CX11EventDispatcher::GetUserInputTimeOfEvent( event ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "X11EventDispatcher: The startup id is name/pid/n-host_TIME and the server time of the last user input, cleaned up to what the specification allows" )
    try
    {
        ASSERT_TRUE( "testapp/4242/0-workstation_TIME1234567" == CORE::CX11ActivationTokenProvider::MakeStartupId( "testapp", 4242, 0, "workstation", 1234567 ) );
        ASSERT_TRUE( "testapp/4242/17-workstation_TIME4294967295" == CORE::CX11ActivationTokenProvider::MakeStartupId( "testapp", 4242, 17, "workstation", 4294967295U ) );

        // what is not a letter, digit, '.', '_' or '-' cannot be in the name or the host; nothing gives the defaults
        ASSERT_TRUE( "my_game_v2/1/2-lap_top.local_TIME5" == CORE::CX11ActivationTokenProvider::MakeStartupId( "my game/v2", 1, 2, "lap top.local", 5 ) );
        ASSERT_TRUE( "program/1/0-localhost_TIME5" == CORE::CX11ActivationTokenProvider::MakeStartupId( CORE::CString::Empty, 1, 0, CORE::CString::Empty, 5 ) );
        const CORE::CString nasty = CORE::CX11ActivationTokenProvider::MakeStartupId( "a\nb\"c;d", 1, 0, "h$(x)", 5 );
        ASSERT_TRUE( nasty.HasSubstr( "\n" ) < 0 && nasty.HasSubstr( "\"" ) < 0 && nasty.HasSubstr( ";" ) < 0 && nasty.HasSubstr( "$" ) < 0 && nasty.HasSubstr( "(" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "X11EventDispatcher: The provider makes an id with the time of the last user input, a new number each time, and none before there was any input" )
    try
    {
        CTimedStartupIdProvider provider( "testapp" );
        CORE::CString token;
        CORE::TActivationTokenKind kind = CORE::ACTIVATIONTOKEN_XDG_ACTIVATION;

        // nothing was pressed yet
        ASSERT_FALSE( provider.GetActivationToken( token, kind, CORE::ActivationTokenMaxWaitInMs ) );
        ASSERT_TRUE( token.IsNULLOrEmpty() && CORE::ACTIVATIONTOKEN_STARTUP_ID == kind );

        provider.m_time = 987654;
        ASSERT_TRUE( provider.GetActivationToken( token, kind, CORE::ActivationTokenMaxWaitInMs ) );
        ASSERT_TRUE( CORE::ACTIVATIONTOKEN_STARTUP_ID == kind );
        char hostName[ 256 ];
        hostName[ 0 ] = '\0';
        ::gethostname( hostName, sizeof( hostName ) - 1 );
        hostName[ sizeof( hostName ) - 1 ] = '\0';
        ASSERT_TRUE( CORE::CX11ActivationTokenProvider::MakeStartupId( "testapp", (UInt32) ::getpid(), 0, hostName, 987654 ) == token );
        ASSERT_TRUE( token.HasSubstr( "_TIME987654" ) > 0 );

        provider.m_time = 987700;
        ASSERT_TRUE( provider.GetActivationToken( token, kind, 0 ) );
        ASSERT_TRUE( CORE::CX11ActivationTokenProvider::MakeStartupId( "testapp", (UInt32) ::getpid(), 1, hostName, 987700 ) == token );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "X11EventDispatcher: An observer of a window that takes out or destroys observers of the window while it gets an event of it" )
    GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == ::getenv( "DISPLAY" ), "DISPLAY is not set, events of a window need an X server" );
    try
    {
        ::Display* display = CORE::CX11EventDispatcher::Instance()->GetDisplay();
        ASSERT_TRUE( GUCEF_NULL != display );
        ::Window window = ::XCreateSimpleWindow( display, DefaultRootWindow( display ), 0, 0, 10, 10, 0, 0, 0 );
        for ( UInt32 action=0; action<WINDOWOBSERVERACTION_COUNT; ++action )
        {
            for ( UInt32 actor=0; actor<CWindowTestSetup::ObserverCount; ++actor )
            {
                CWindowTestSetup setup( window, (EWindowObserverAction) action, actor );

                ::XEvent event;
                memset( &event, 0, sizeof( event ) );
                event.type = ClientMessage;
                event.xclient.window = window;
                event.xclient.message_type = XInternAtom( display, "GUCEF_TEST_MESSAGE", False );
                event.xclient.format = 32;
                ASSERT_TRUE( 0 != ::XSendEvent( display, window, False, 0, &event ) );
                CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();

                const bool forAll = WINDOWOBSERVERACTION_REMOVE_ALL == action || WINDOWOBSERVERACTION_DESTROY_ALL == action;
                const bool forNext = WINDOWOBSERVERACTION_REMOVE_NEXT == action || WINDOWOBSERVERACTION_DESTROY_NEXT == action;
                for ( UInt32 i=0; i<CWindowTestSetup::ObserverCount; ++i )
                {
                    const bool expected = i <= actor || !( forAll || ( forNext && actor + 1 == i ) );
                    ASSERT_TRUE( ( expected ? 1u : 0u ) == setup.received[ i ] );
                }
            }
        }
        ::XDestroyWindow( display, window );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_LINUX_BUILD ? */
}

/*-------------------------------------------------------------------------*/

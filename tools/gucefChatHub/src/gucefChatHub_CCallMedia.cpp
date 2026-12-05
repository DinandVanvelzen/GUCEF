/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#include <algorithm>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefChatHub_CCallMedia.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* MediaThreadPoolName = "gucefChatHub.Media";
static const UInt32 MediaCycleInMs = 5;
static const UInt32 MediaStartTimeoutInMs = 10000;
static const UInt32 MediaCommandTimeoutInMs = 5000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Something the media thread is asked to do; lives on the stack of the thread that asks */
struct SMediaCommand
{
    CBotCall* call;
    const CORE::CString* offerSdp;      /**< NULL: end the call */
    CORE::CString* answerSdp;
    CORE::CString* error;
    bool ok;
    MT::CTAtomic< bool > done;

    SMediaCommand( void ) : call( GUCEF_NULL ), offerSdp( GUCEF_NULL ), answerSdp( GUCEF_NULL ), error( GUCEF_NULL ), ok( false ), done( false ) {}
};

/*-------------------------------------------------------------------------*/

enum EMediaState
{
    MEDIASTATE_STARTING = 0 ,
    MEDIASTATE_WORKING      ,
    MEDIASTATE_ENDED
};

/*-------------------------------------------------------------------------*/

class CCallMediaTask;

struct CCallMedia::SImpl
{
    const COMCORE::COpenSslTlsProvider& provider;
    UInt16 port;
    CORE::CString announcedAddress;
    CORE::CString openError;
    MT::CMutex lock;                                /**< the commands, and the media thread while it carries them out */
    std::deque< SMediaCommand* > commands;
    WEB::CWebRtcEndpoint* endpoint;                 /**< media thread */
    std::vector< CBotCall* > calls;                 /**< media thread */
    MT::CTAtomic< UInt32 > state;
    MT::CTAtomic< UInt32 > sessions;
    CORE::CTSharedPtr< CCallMediaTask, MT::CMutex > task;

    SImpl( const COMCORE::COpenSslTlsProvider& tlsProvider )
        : provider( tlsProvider ), port( 0 ), announcedAddress(), openError(), lock(), commands(), endpoint( GUCEF_NULL ), calls()
        , state( MEDIASTATE_STARTING ), sessions( 0 ), task()
    {}

    /** Media thread, under the lock */
    void Carry( SMediaCommand& command )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != command.offerSdp )
        {
            const UInt32 sessionId = endpoint->AcceptOffer( *command.offerSdp, command.call, *command.answerSdp, *command.error, command.call->Speaks() );
            if ( 0 != sessionId )
            {
                command.call->OnMediaStarted( *endpoint, sessionId );
                calls.push_back( command.call );
                command.ok = true;
            }
        }
        else
        {
            std::vector< CBotCall* >::iterator i = std::find( calls.begin(), calls.end(), command.call );
            if ( i != calls.end() )
            {
                endpoint->CloseSession( command.call->GetSessionId() );
                calls.erase( i );
            }
            command.ok = true;
        }
        sessions.Store( endpoint->GetSessionCount() );
    }

    /** Hands a command to the media thread and waits until it is carried out. False when it was not */
    bool Ask( SMediaCommand& command )
    {GUCEF_TRACE;

        {
            MT::CScopeMutex scope( lock );
            if ( MEDIASTATE_WORKING != state.Load() )
                return false;
            commands.push_back( &command );
        }
        UInt32 waitedInMs = 0;
        while ( !command.done.Load() )
        {
            if ( MEDIASTATE_WORKING != state.Load() || waitedInMs >= MediaCommandTimeoutInMs )
            {
                // under the lock the command is either still waiting or done with
                MT::CScopeMutex scope( lock );
                std::deque< SMediaCommand* >::iterator i = std::find( commands.begin(), commands.end(), &command );
                if ( i != commands.end() )
                {
                    commands.erase( i );
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The call media thread does not respond" );
                    return false;
                }
                break;
            }
            MT::ThreadDelay( 1 );
            ++waitedInMs;
        }
        return command.ok;
    }
};

/*-------------------------------------------------------------------------*/

class CCallMediaTask : public CORE::CTaskConsumer
{
    public:

    explicit CCallMediaTask( CCallMedia::SImpl& impl ) : CORE::CTaskConsumer(), m_impl( impl ) {}

    virtual ~CCallMediaTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "GUCEFChatHub::CCallMediaTask"; }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEFChatHub::CCallMediaTask";
        return classTypeName;
    }

    protected:

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !CORE::CTaskConsumer::OnTaskStart( task ) || GetPulseGenerator().IsNULL() )
        {
            m_impl.openError = "the call media thread did not start";
            m_impl.state.Store( MEDIASTATE_ENDED );
            return false;
        }
        m_impl.endpoint = GUCEF_NEW WEB::CWebRtcEndpoint( m_impl.provider, GetPulseGenerator() );
        if ( !m_impl.endpoint->Open( m_impl.port, m_impl.announcedAddress, m_impl.openError ) )
        {
            GUCEF_DELETE m_impl.endpoint;
            m_impl.endpoint = GUCEF_NULL;
            m_impl.state.Store( MEDIASTATE_ENDED );
            return false;
        }
        GetPulseGenerator()->RequestPeriodicPulses( this, MediaCycleInMs );
        m_impl.state.Store( MEDIASTATE_WORKING );
        return true;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr /* task */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        {
            MT::CScopeMutex scope( m_impl.lock );
            while ( !m_impl.commands.empty() )
            {
                SMediaCommand* command = m_impl.commands.front();
                m_impl.commands.pop_front();
                m_impl.Carry( *command );
                command->done.Store( true );
            }
        }
        // a call is only taken from the list by a command, which this thread carries out
        for ( size_t i=0; i<m_impl.calls.size(); ++i )
            m_impl.calls[ i ]->OnMediaTick( *m_impl.endpoint );
        m_impl.sessions.Store( m_impl.endpoint->GetSessionCount() );
        return false;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr /* task */, bool /* wasForced */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !GetPulseGenerator().IsNULL() )
            GetPulseGenerator()->RequestStopOfPeriodicUpdates( this );
        {
            MT::CScopeMutex scope( m_impl.lock );
            m_impl.calls.clear();
            GUCEF_DELETE m_impl.endpoint;
            m_impl.endpoint = GUCEF_NULL;
            m_impl.sessions.Store( 0 );
        }
        m_impl.state.Store( MEDIASTATE_ENDED );
    }

    private:

    CCallMedia::SImpl& m_impl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCallMedia::CCallMedia( const COMCORE::COpenSslTlsProvider& provider )
    : m_impl( GUCEF_NEW SImpl( provider ) )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CCallMedia::~CCallMedia()
{GUCEF_TRACE;

    Close();
    GUCEF_DELETE m_impl;
}

/*-------------------------------------------------------------------------*/

bool
CCallMedia::Open( UInt16 port, const CORE::CString& announcedAddress, CORE::CString& error )
{GUCEF_TRACE;

    if ( !m_impl->task.IsNULL() )
    {
        error = "the call media is already open";
        return false;
    }
    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( MediaThreadPoolName, true );
    if ( threadPool.IsNULL() )
    {
        error = "there is no thread pool for the call media";
        return false;
    }
    m_impl->port = port;
    m_impl->announcedAddress = announcedAddress;
    m_impl->openError = CORE::CString::Empty;
    m_impl->state.Store( MEDIASTATE_STARTING );
    m_impl->task = CORE::CTSharedPtr< CCallMediaTask, MT::CMutex >( GUCEF_NEW CCallMediaTask( *m_impl ) );
    const bool started = !threadPool->StartTaskWithConsumer( m_impl->task ).HasNoFuture();
    UInt32 waitedInMs = 0;
    while ( started && MEDIASTATE_STARTING == m_impl->state.Load() && waitedInMs < MediaStartTimeoutInMs )
    {
        MT::ThreadDelay( 5 );
        waitedInMs += 5;
    }
    if ( MEDIASTATE_WORKING == m_impl->state.Load() )
        return true;
    error = m_impl->openError.IsNULLOrEmpty() ? CORE::CString( "the call media thread did not start" ) : m_impl->openError;
    Close();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCallMedia::IsOpen( void ) const
{GUCEF_TRACE;

    return MEDIASTATE_WORKING == m_impl->state.Load();
}

/*-------------------------------------------------------------------------*/

void
CCallMedia::Close( void )
{GUCEF_TRACE;

    if ( m_impl->task.IsNULL() )
        return;
    m_impl->task->RequestTaskToStop( true );
    UInt32 waitedInMs = 0;
    while ( MEDIASTATE_ENDED != m_impl->state.Load() && waitedInMs < MediaStartTimeoutInMs )
    {
        MT::ThreadDelay( 5 );
        waitedInMs += 5;
    }
    if ( MEDIASTATE_ENDED != m_impl->state.Load() )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "gucefChatHub: The call media thread did not end" );
    m_impl->task.Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CCallMedia::StartCall( CBotCall* call, const CORE::CString& offerSdp, CORE::CString& answerSdp, CORE::CString& error )
{GUCEF_TRACE;

    SMediaCommand command;
    command.call = call;
    command.offerSdp = &offerSdp;
    command.answerSdp = &answerSdp;
    command.error = &error;
    const bool ok = m_impl->Ask( command );
    if ( !ok && error.IsNULLOrEmpty() )
        error = "calls are not available";
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CCallMedia::EndCall( CBotCall* call )
{GUCEF_TRACE;

    SMediaCommand command;
    command.call = call;
    m_impl->Ask( command );
}

/*-------------------------------------------------------------------------*/

UInt32
CCallMedia::GetSessionCount( void ) const
{GUCEF_TRACE;

    return m_impl->sessions.Load();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

/*
 *  AssetWorkbenchLib: the inbox that runs commands of the automation of the workbench on the main thread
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

#include <exception>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#include "AssetWorkbenchLib_CWorkbenchAutomationInbox.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchAutomationInbox::CommandEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAutomationInbox::CommandEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchAutomationInbox::RegisterEvents( void )
{GUCEF_TRACE;

    CommandEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationInbox::CWorkbenchAutomationInbox( CWorkbenchAutomation& automation, CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CPumpedObserver( pulseGenerator, false )
    , m_automation( automation )
    , m_closeLock()
    , m_closed( false )
    , m_executed( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationInbox::CWorkbenchAutomationInbox( CWorkbenchAutomation& automation )
    : CORE::CPumpedObserver( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false )
    , m_automation( automation )
    , m_closeLock()
    , m_closed( false )
    , m_executed( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationInbox::~CWorkbenchAutomationInbox()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAutomationInbox::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAutomationInbox";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomationInbox::Post( const CWorkbenchAutomationCommand& command )
{GUCEF_TRACE;

    // the mailbox keeps a copy of this copy: that one is armed, so that it cancels its future when it goes without being run
    CWorkbenchAutomationCommand* copy = static_cast< CWorkbenchAutomationCommand* >( command.Clone() );
    if ( GUCEF_NULL == copy )
        return false;
    copy->m_armed = true;
    bool posted = false;
    {
        MT::CScopeMutex lock( m_closeLock );
        if ( !m_closed )
            posted = AddEventToMailbox( GUCEF_NULL, CommandEvent, copy );
    }
    if ( posted )
    {
        copy->m_armed = false;
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAutomationInbox: The inbox is closed: " << command.GetName() << " is cancelled" );
    }
    GUCEF_DELETE copy;
    return posted;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationInbox::Close( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_closeLock );
        if ( m_closed )
            return;
        m_closed = true;
    }
    // the commands that wait go: each cancels its future
    ClearMailbox( false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomationInbox::IsClosed( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_closeLock );
    return m_closed;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAutomationInbox::GetExecutedCount( void ) const
{GUCEF_TRACE;

    return m_executed;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation&
CWorkbenchAutomationInbox::GetAutomation( void )
{GUCEF_TRACE;

    return m_automation;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationInbox::OnPumpedNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CommandEvent != eventId )
        return;
    CWorkbenchAutomationCommand* command = CORE::CICloneable::CloneableAs< CWorkbenchAutomationCommand >( eventData );
    if ( GUCEF_NULL == command )
        return;
    // from here the command ends through Complete() or Cancel(), not through its destruction
    command->m_armed = false;
    Run( *command );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationInbox::Run( CWorkbenchAutomationCommand& command )
{GUCEF_TRACE;

    if ( command.IsCancellationRequested() )
    {
        command.Cancel( "the caller cancelled it" );
        return;
    }
    CWorkbenchAutomationResult result;
    try
    {
        CWorkbenchAutomation::CAuthorScope author( m_automation, command.GetAuthor() );
        command.Execute( m_automation, result );
    }
    catch ( const std::exception& e )
    {
        result.Set( CWorkbenchAutomationResult::STATUS_FAILED, CORE::CString( "The command failed: " ) + e.what() );
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchAutomationInbox: " << command.GetName() << ": " << result.message );
    }
    catch ( ... )
    {
        result.Set( CWorkbenchAutomationResult::STATUS_FAILED, "The command failed" );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchAutomationInbox: " << command.GetName() << ": " << result.message );
    }
    ++m_executed;
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAutomationInbox: " << command.GetName() << " by " << command.GetAuthor() << ": " <<
                     CWorkbenchAutomationResult::GetStatusName( result.status ) );
    command.Complete( result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

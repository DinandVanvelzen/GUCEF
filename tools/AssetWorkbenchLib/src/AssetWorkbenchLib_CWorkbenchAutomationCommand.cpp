/*
 *  AssetWorkbenchLib: a command for the automation of the workbench, run on the main thread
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#include "AssetWorkbenchLib_CRigEditHistory.h"
#define ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITHISTORY_H ? */

#include "AssetWorkbenchLib_CWorkbenchAutomationCommand.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CWorkbenchAutomationCommand::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETWORKBENCH::CWorkbenchAutomationCommand";
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationCommand::CWorkbenchAutomationCommand( const CORE::CString& name )
    : CORE::CICloneable()
    , m_name( name )
    , m_author( CRigEditHistory::UserAuthor )
    , m_completion()
    , m_armed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationCommand::CWorkbenchAutomationCommand( const CWorkbenchAutomationCommand& src )
    : CORE::CICloneable( src )
    , m_name( src.m_name )
    , m_author( src.m_author )
    , m_completion( src.m_completion )
    , m_armed( src.m_armed )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationCommand::~CWorkbenchAutomationCommand()
{GUCEF_TRACE;

    // the first completion wins: after Complete() this changes nothing
    if ( m_armed )
        m_completion.Cancel();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationCommand&
CWorkbenchAutomationCommand::operator=( const CWorkbenchAutomationCommand& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CICloneable::operator=( src );
        m_name = src.m_name;
        m_author = src.m_author;
        m_completion = src.m_completion;
        m_armed = src.m_armed;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchAutomationCommand::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAutomationCommand::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationCommand::SetAuthor( const CORE::CString& author )
{GUCEF_TRACE;

    m_author = author.IsNULLOrEmpty() ? CRigEditHistory::UserAuthor : author;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAutomationCommand::GetAuthor( void ) const
{GUCEF_TRACE;

    return m_author;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchAutomationCommand::GetFuture( void ) const
{GUCEF_TRACE;

    return m_completion.GetFuture();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomationCommand::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    return m_completion.IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationCommand::Complete( const CWorkbenchAutomationResult& result )
{GUCEF_TRACE;

    m_completion.Complete( result.Clone(), true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomationCommand::Cancel( const CORE::CString& reason )
{GUCEF_TRACE;

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAutomationCommand: " << m_name << " is not run: " << reason );
    m_completion.Cancel();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

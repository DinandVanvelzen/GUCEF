/*
 *  AssetConverterLib: a command line for pack projects on the thread of a task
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H
#include "AssetConverterLib_CPackProjectCommandLine.h"
#define ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H ? */

#include "AssetConverterLib_CPackProjectCommandTask.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectCommandTask::TaskType = "PackProjectCommand";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectCommandTask::CPackProjectCommandTask( CPackProjectCommandLine& commandLine )
    : CORE::CTaskConsumer()
    , m_commandLine( &commandLine )
    , m_lock()
    , m_output()
    , m_exitCode( CPackProjectCommandLine::ExitFailures )
    , m_hasEnded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectCommandTask::~CPackProjectCommandTask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectCommandTask::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectCommandTask::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectCommandTask::OnTaskCycle( CORE::CTaskPtr )
{GUCEF_TRACE;

    CORE::CString output;
    Int32 exitCode = CPackProjectCommandLine::ExitFailures;
    try
    {
        exitCode = m_commandLine->Run( output );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectCommandTask: The verb ended with an exception" );
    }
    MT::CScopeMutex lock( m_lock );
    m_output = output;
    m_exitCode = exitCode;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectCommandTask::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_hasEnded = true;
    }
    CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectCommandTask::HasEnded( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hasEnded;
}

/*-------------------------------------------------------------------------*/

Int32
CPackProjectCommandTask::GetResult( CORE::CString& output ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    output = m_output;
    return m_exitCode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

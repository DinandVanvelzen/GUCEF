/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#include "gucefCOM_CMcpStdioClientTransport.h"

#ifndef GUCEF_CORE_CPROCESSPIPE_H
#include "gucefCORE_CProcessPipe.h"
#define GUCEF_CORE_CPROCESSPIPE_H
#endif /* GUCEF_CORE_CPROCESSPIPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpStdioClientTransport::CMcpStdioClientTransport( void )
    : CMcpLineClientTransport()
    , m_process( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpStdioClientTransport::~CMcpStdioClientTransport()
{GUCEF_TRACE;

    Disconnect();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpStdioClientTransport::GetTransportName( void ) const
{GUCEF_TRACE;

    return StdioTransportName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStdioClientTransport::CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( settings.command.IsNULLOrEmpty() )
    {
        problem = "the stdio transport needs a command";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStdioClientTransport::Connect( const CMcpClientSettings& settings, SResponse& response )
{GUCEF_TRACE;

    Disconnect();
    m_process = GUCEF_NEW CORE::CProcess();
    CORE::CProcess::TStringVector arguments;
    for ( size_t i=0; i<settings.commandArguments.size(); ++i )
        arguments.push_back( settings.commandArguments[ i ] );
    if ( !m_process->LaunchWithPipes( settings.command, arguments, true, true, false ) )
    {
        response.outcome = SEND_CONNECT_FAILED;
        response.problem = "the program \"" + settings.command + "\" cannot be started";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStdioClientTransport::IsConnected( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_process && m_process->IsRunning();
}

/*-------------------------------------------------------------------------*/

void
CMcpStdioClientTransport::Disconnect( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_process )
        return;
    // the end of its input is how a server is told to stop; one that does not is ended
    m_process->CloseStdinPipe();
    Int32 exitCode = 0;
    if ( !m_process->WaitForExit( 2000, exitCode ) )
        m_process->Terminate( true, 3000 );
    GUCEF_DELETE m_process;
    m_process = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStdioClientTransport::SendMessageText( const CORE::CString& messageText )
{GUCEF_TRACE;

    CORE::CProcessPipe* pipe = GUCEF_NULL != m_process ? m_process->GetStdinPipe() : GUCEF_NULL;
    if ( GUCEF_NULL == pipe )
        return false;
    const CORE::CString line = messageText + "\n";
    const UInt32 size = line.ByteSize() - 1;
    if ( size != pipe->Write( line.C_String(), 1, size ) )
        return false;
    pipe->Flush();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStdioClientTransport::Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs )
{GUCEF_TRACE;

    CORE::CProcessPipe* pipe = GUCEF_NULL != m_process ? m_process->GetStdoutPipe() : GUCEF_NULL;
    if ( GUCEF_NULL == pipe )
        return false;
    if ( !pipe->WaitForData( waitInMs ) )
        return true;
    char chunk[ 4096 ];
    const UInt32 count = pipe->ReadSome( chunk, sizeof( chunk ) );
    if ( 0 == count )
        return false;
    buffer.Append( chunk, count );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

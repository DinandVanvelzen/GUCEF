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

#include "gucefCOM_CMcpClientTaskData.h"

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

CMcpClientTaskData::CMcpClientTaskData( void )
    : CORE::CICloneable()
    , operation( OPERATION_NONE )
    , client()
    , name()
    , arguments( GUCEF_DATATYPE_OBJECT )
    , done( false )
    , result()
    , tools( GUCEF_DATATYPE_ARRAY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientTaskData::CMcpClientTaskData( const CMcpClientTaskData& src )
    : CORE::CICloneable( src )
    , operation( src.operation )
    , client( src.client )
    , name( src.name )
    , arguments( src.arguments )
    , done( src.done )
    , result( src.result )
    , tools( src.tools )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientTaskData::~CMcpClientTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpClientTaskData&
CMcpClientTaskData::operator=( const CMcpClientTaskData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CICloneable::operator=( src );
        operation = src.operation;
        client = src.client;
        name = src.name;
        arguments = src.arguments;
        done = src.done;
        result = src.result;
        tools = src.tools;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CMcpClientTaskData::Run( void )
{GUCEF_TRACE;

    result.Clear();
    if ( client.IsNULL() )
    {
        result.SetError( MCPCLIENT_ERROR_PROTOCOL, "no client" );
        done = true;
        return;
    }
    switch ( operation )
    {
        case OPERATION_LIST_TOOLS:  client->ListTools( tools, result ); break;
        case OPERATION_CALL_TOOL:   client->CallTool( name, arguments, result ); break;
        case OPERATION_GET_TASK:    client->GetTask( name, result ); break;
        case OPERATION_CANCEL_TASK: client->CancelTask( name, result ); break;
        case OPERATION_NONE:
        default:                    result.SetError( MCPCLIENT_ERROR_PROTOCOL, "no operation" ); break;
    }
    done = true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CMcpClientTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CMcpClientTaskData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CMcpClientTaskData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CMcpClientTaskData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::COM::CMcpClientTaskData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

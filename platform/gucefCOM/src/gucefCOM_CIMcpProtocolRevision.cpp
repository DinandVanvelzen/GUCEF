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

#include "gucefCOM_CIMcpProtocolRevision.h"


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

CIMcpProtocolRevision::CIMcpProtocolRevision( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CIMcpProtocolRevision::~CIMcpProtocolRevision()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CIMcpProtocolRevision::IsEnabledByDefault( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CIMcpProtocolRevision::GetHeaderRules( const CORE::CString& method, CMcpHeaderRules& rules ) const
{GUCEF_TRACE;

    rules = CMcpHeaderRules();
}

/*-------------------------------------------------------------------------*/

bool
CIMcpProtocolRevision::HandleMethod( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIMcpProtocolRevision::FinishResult( CORE::CDataNode& result, const CORE::CDataNode* serverInfo ) const
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CIMcpProtocolRevision::AddCacheHints( CORE::CDataNode& result, UInt32 ttlMs, EMcpCacheScope scope ) const
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CIMcpProtocolRevision::IsClientCapable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIMcpProtocolRevision::PrepareClientRequest( const CORE::CDataNode& meta, CORE::CDataNode& params, bool& routingHeaders ) const
{GUCEF_TRACE;

    routingHeaders = false;
}

/*-------------------------------------------------------------------------*/

bool
CIMcpProtocolRevision::GetClientHandshake( const CORE::CString& clientName, const CORE::CString& clientVersion, CORE::CString& method,
                                           CORE::CDataNode& params, CORE::CString& doneNotification ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

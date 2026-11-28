/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include "gucefPRODMAN_CFleetDefaultAccessPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetDefaultAccessPolicy::DrnSubjectPrefix = "drn:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetDefaultAccessPolicy::CFleetDefaultAccessPolicy( void )
    : CIFleetAccessPolicy()
    , m_lock()
    , m_prefix( DrnSubjectPrefix )
    , m_requiredRole()
    , m_revoked()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetDefaultAccessPolicy::~CFleetDefaultAccessPolicy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFleetDefaultAccessPolicy::SetSubjectPrefix( const CORE::CString& prefix )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_prefix = prefix;
}

/*-------------------------------------------------------------------------*/

void
CFleetDefaultAccessPolicy::SetRequiredRole( const CORE::CString& role )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_requiredRole = role;
}

/*-------------------------------------------------------------------------*/

void
CFleetDefaultAccessPolicy::Revoke( const CORE::CString& machineId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_revoked.insert( machineId );
}

/*-------------------------------------------------------------------------*/

void
CFleetDefaultAccessPolicy::Restore( const CORE::CString& machineId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_revoked.erase( machineId );
}

/*-------------------------------------------------------------------------*/

bool
CFleetDefaultAccessPolicy::GetVerifiedMachineId( const COMCORE::CRpcPrincipal& principal, CORE::CString& machineId ) const
{GUCEF_TRACE;

    if ( !principal.isAuthenticated )
        return false;

    MT::CScopeMutex lock( m_lock );
    const UInt32 prefixLength = m_prefix.Length();
    if ( principal.subject.Length() <= prefixLength || principal.subject.SubstrToIndex( prefixLength, true ) != m_prefix )
        return false;
    machineId = principal.subject.SubstrToIndex( prefixLength, false );
    return !machineId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CFleetDefaultAccessPolicy::IsApprovedMachine( const COMCORE::CRpcPrincipal& principal, const CORE::CString& machineId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_revoked.find( machineId ) != m_revoked.end() )
        return false;
    return m_requiredRole.IsNULLOrEmpty() || principal.HasRole( m_requiredRole );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#include "GUPPatchingService_CPatchingServiceApp.h"
#include "GUPPatchingService_CServiceHealthCheck.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CServiceHealthCheck::CServiceHealthCheck( CPatchingServiceApp& app, TKind kind, const CORE::CString& targetId )
    : CORE::CIServiceHealthCheck()
    , m_app( app )
    , m_kind( kind )
    , m_targetId( targetId )
    , m_name()
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_LIVENESS: m_name = "coordinator"; break;
        case KIND_READINESS: m_name = "recovery"; break;
        case KIND_HUB: m_name = "hub"; break;
        case KIND_TARGET:
        default: m_name = "target:" + targetId; break;
    }
}

/*-------------------------------------------------------------------------*/

CServiceHealthCheck::~CServiceHealthCheck()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CServiceHealthCheck::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

CORE::TServiceHealthState
CServiceHealthCheck::Check( CORE::CString& detail )
{GUCEF_TRACE;

    return m_app.EvaluateHealth( m_kind, m_targetId, detail );
}

/*-------------------------------------------------------------------------*/

CServiceHealthCheck::TKind
CServiceHealthCheck::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CServiceHealthCheck::GetTargetId( void ) const
{GUCEF_TRACE;

    return m_targetId;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

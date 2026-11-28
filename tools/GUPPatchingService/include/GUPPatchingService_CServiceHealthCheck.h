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

#ifndef GUPPATCHINGSERVICE_CSERVICEHEALTHCHECK_H
#define GUPPATCHINGSERVICE_CSERVICEHEALTHCHECK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CISERVICEHEALTHCHECK_H
#include "gucefCORE_CIServiceHealthCheck.h"
#define GUCEF_CORE_CISERVICEHEALTHCHECK_H
#endif /* GUCEF_CORE_CISERVICEHEALTHCHECK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPatchingServiceApp;

/**
 *  One health check of the service for CORE::CServiceHealthRegistry:
 *  - KIND_LIVENESS ("coordinator"): passes while the service runs; registered as the liveness check, so the registry
 *    fails liveness only when its pulse stops (stale) or the service stops;
 *  - KIND_READINESS ("recovery"): fails until the recovery of every target ran at the start, then passes (a warning
 *    while an apply is under way, since the targets stop and start then);
 *  - KIND_TARGET ("target:<id>"): a warning, which keeps the service ready but degraded, while the target is
 *    unavailable (none of its repositories can be mounted, or no source holds a sound release) or failed;
 *  - KIND_HUB ("hub"): with the section Hub enabled, a warning while the link to the fleet hub is not up (not paired,
 *    the hub away or refusing, a hub without fleet support); it never fails, since the targets keep updating by their
 *    own schedules without a hub.
 *  The checks ask the application (CPatchingServiceApp::EvaluateHealth()), which the registry calls on its pulse.
 */
class CServiceHealthCheck : public CORE::CIServiceHealthCheck
{
    public:

    enum EKind
    {
        KIND_LIVENESS = 0   ,
        KIND_READINESS      ,
        KIND_TARGET         ,
        KIND_HUB
    };
    typedef enum EKind TKind;

    CServiceHealthCheck( CPatchingServiceApp& app, TKind kind, const CORE::CString& targetId = CORE::CString::Empty );

    virtual ~CServiceHealthCheck();

    virtual const CORE::CString& GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::TServiceHealthState Check( CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    TKind GetKind( void ) const;

    const CORE::CString& GetTargetId( void ) const;

    private:

    CServiceHealthCheck( const CServiceHealthCheck& src );              /**< not implemented */
    CServiceHealthCheck& operator=( const CServiceHealthCheck& src );   /**< not implemented */

    CPatchingServiceApp& m_app;
    TKind m_kind;
    CORE::CString m_targetId;
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CSERVICEHEALTHCHECK_H ? */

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

#ifndef GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#define GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CRPCPRINCIPAL_H
#include "gucefCOMCORE_CRpcPrincipal.h"
#define GUCEF_COMCORE_CRPCPRINCIPAL_H
#endif /* GUCEF_COMCORE_CRPCPRINCIPAL_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Who may take part in the fleet of a hub. Orders are addressed by verified machine id, so the hub takes a call of a
 *  node only when the principal of its session names a verified machine, that machine is the one the request is about,
 *  and the machine is approved (not revoked). The hub side of the protocol (CFleetHubService for the calls of nodes,
 *  CFleetHubDispatcher for the sessions it pushes commands over) asks this.
 *
 *  Called from RPC handler threads and from the thread that pumps the dispatcher, possibly at the same time: an
 *  implementation is thread safe and answers fast.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIFleetAccessPolicy
{
    public:

    CIFleetAccessPolicy( void );

    virtual ~CIFleetAccessPolicy();

    /** The machine id the principal was verified as; false when it names no verified machine */
    virtual bool GetVerifiedMachineId( const COMCORE::CRpcPrincipal& principal, CORE::CString& machineId ) const = 0;

    /** Whether the verified machine may take part now: approved and not revoked */
    virtual bool IsApprovedMachine( const COMCORE::CRpcPrincipal& principal, const CORE::CString& machineId ) const = 0;

    private:

    CIFleetAccessPolicy( const CIFleetAccessPolicy& src );              /**< not implemented */
    CIFleetAccessPolicy& operator=( const CIFleetAccessPolicy& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H ? */

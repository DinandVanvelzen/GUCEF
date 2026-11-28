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

#ifndef GUCEF_PRODMAN_CFLEETCOMMAND_H
#define GUCEF_PRODMAN_CFLEETCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_FLEETTYPES_H
#include "gucefPRODMAN_FleetTypes.h"
#define GUCEF_PRODMAN_FLEETTYPES_H
#endif /* GUCEF_PRODMAN_FLEETTYPES_H ? */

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
 *  What the fleet coordinator asks the transport to tell one node. A trigger only: it names the release, the node
 *  fetches the signed pointer and manifest itself and verifies them before it acts.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetCommand
{
    public:

    TFleetCommandType type;
    CORE::CString machineId;
    CORE::CString orderId;
    CORE::CString product;
    CORE::CString channel;
    UInt64 sequence;
    CORE::CString manifestSha256;
    UInt64 deadlineUtcMs;               /**< the deadline of the order, milliseconds since 1970-01-01 UTC; 0 for none */
    TFleetOrderKind kind;               /**< what the order is; for a verify or repair the sequence and the digest may be 0 and empty: any installed release */

    CFleetCommand( void );

    CFleetCommand( TFleetCommandType commandType       ,
                   const CORE::CString& commandMachineId ,
                   const CORE::CString& commandOrderId   ,
                   const CORE::CString& commandProduct   ,
                   const CORE::CString& commandChannel   ,
                   UInt64 commandSequence                ,
                   const CORE::CString& commandManifestSha256 ,
                   UInt64 commandDeadlineUtcMs = 0       ,
                   TFleetOrderKind commandKind = FLEETORDERKIND_UPDATE );

    CFleetCommand( const CFleetCommand& src );

    ~CFleetCommand();

    CFleetCommand& operator=( const CFleetCommand& src );

    bool operator==( const CFleetCommand& other ) const;

    bool operator!=( const CFleetCommand& other ) const;

    /** For logs and diagnostics: "prepare <machineId> <orderId> <product>/<channel>#<sequence>", with " (verify)" or " (repair)" for those kinds */
    CORE::CString ToString( void ) const;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CFleetCommand > TFleetCommandVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETCOMMAND_H ? */

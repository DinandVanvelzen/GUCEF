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

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H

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
 *  Where a node stands in one order, as the node itself reports it to the hub: the state, a detail text (the reason
 *  of a refusal or a failure, a note on progress) and the progress of the transfer in bytes.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeOrderStatus
{
    public:

    CORE::CString orderId;
    TFleetNodeState state;              /**< one of the states a node reports: PREPARING up to ROLLED_BACK */
    CORE::CString detail;
    UInt64 bytesDone;
    UInt64 bytesTotal;                  /**< 0 when not known */

    CFleetNodeOrderStatus( void );

    CFleetNodeOrderStatus( const CORE::CString& statusOrderId ,
                           TFleetNodeState statusState        ,
                           const CORE::CString& statusDetail  ,
                           UInt64 statusBytesDone = 0         ,
                           UInt64 statusBytesTotal = 0        );

    CFleetNodeOrderStatus( const CFleetNodeOrderStatus& src );

    ~CFleetNodeOrderStatus();

    CFleetNodeOrderStatus& operator=( const CFleetNodeOrderStatus& src );

    bool operator==( const CFleetNodeOrderStatus& other ) const;

    bool operator!=( const CFleetNodeOrderStatus& other ) const;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CFleetNodeOrderStatus > TFleetNodeOrderStatusVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H ? */

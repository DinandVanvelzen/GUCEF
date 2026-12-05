/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_ENROLLGRANT_H
#define GUCEF_LABLINK_ENROLLGRANT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the hub answers PatchEnrollment (gucef.lab 1.3) with, and what a machine takes from it. The code is a secret:
 *  it is never logged and only leaves the hub in the answer to the approved machine it was made for.
 */
class CEnrollGrant
{
    public:

    static const char* StateEnrolled;           /**< "enrolled": the update service of the machine is paired already; no code */
    static const char* StateCode;               /**< "code": a pairing window is open for this machine only: pair with the code */
    static const char* StateBusy;               /**< "busy": another pairing window is open: ask again after 'seconds' */
    static const char* StateUnavailable;        /**< "unavailable": the hub has no patch endpoint running now: ask again after 'seconds' */

    GUCEF::CORE::CString state;
    GUCEF::CORE::CString code;                  /**< state "code": the one-time code, single use, valid for 'seconds' */
    GUCEF::CORE::CString hubKey;                /**< the static key of the patch endpoint, 64 hex digits: the pairing has to prove it */
    GUCEF::UInt16 pairingPort;
    GUCEF::UInt16 sessionPort;
    GUCEF::UInt32 seconds;                      /**< "code": the life of the code; "busy" and "unavailable": the wait */
    GUCEF::CORE::CString deviceName;            /**< the name the hub has for the machine: the device has to pair under it */

    CEnrollGrant( void )
        : state()
        , code()
        , hubKey()
        , pairingPort( 0 )
        , sessionPort( 0 )
        , seconds( 0 )
        , deviceName()
    {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_ENROLLGRANT_H ? */

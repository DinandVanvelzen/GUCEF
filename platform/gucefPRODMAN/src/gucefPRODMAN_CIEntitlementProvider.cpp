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

#include "gucefPRODMAN_CIEntitlementProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEntitlementProvider::CIEntitlementProvider( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIEntitlementProvider::~CIEntitlementProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CIEntitlementProvider::GetRevision( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const char*
CIEntitlementProvider::EntitlementStateToString( TEntitlementState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case ENTITLEMENT_OWNED:         return "owned";
        case ENTITLEMENT_PURCHASABLE:   return "purchasable";
        case ENTITLEMENT_LOCKED:        return "locked";
    }
    return "locked";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

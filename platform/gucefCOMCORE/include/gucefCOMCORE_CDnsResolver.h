/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_COMCORE_CDNSRESOLVER_H
#define GUCEF_COMCORE_CDNSRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CIPV4ADDRESS_H
#include "gucefCOMCORE_CIPv4Address.h"      
#define GUCEF_COMCORE_CIPV4ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV4ADDRESS_H ? */

#ifndef GUCEF_COMCORE_CIPV6ADDRESS_H
#include "gucefCOMCORE_CIPv6Address.h"      
#define GUCEF_COMCORE_CIPV6ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV6ADDRESS_H ? */

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GUCEF_COMCORE_EXPORT_CPP CDnsResolver
{
    public:

    /**
     *  Finds the IPv4 addresses of a name. No IPv6 addresses are looked up here, see the variant with CIPAddress
     */
    static bool Resolve( const CORE::CString& dns               ,
                         const UInt16 portInHostByteOrder       ,
                         CORE::CString::StringVector& aliases   ,
                         CIPv4Address::TIPv4AddressVector& ipv4 ,
                         CIPv6Address::TIPv6AddressVector& ipv6 );

    /**
     *  Finds the addresses of a name in both families. They are in the order in which the system advises to try them.
     *  The text of an address (without a port) is understood as well and needs no lookup.
     *
     *  @param addresses the result, each with the given port. What it held before is removed
     *  @return whether at least one address was found
     */
    static bool Resolve( const CORE::CString& dns                ,
                         const UInt16 portInHostByteOrder        ,
                         CIPAddress::TIPAddressVector& addresses );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_CDNSRESOLVER_H ? */

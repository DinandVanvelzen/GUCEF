/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_DRNUTILS_CREMOTEADDRESSFILTER_H
#define GUCEF_DRNUTILS_CREMOTEADDRESSFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_COMCORE_CIPIV4NFO_H
#include "gucefCOMCORE_CIPv4Info.h"
#define GUCEF_COMCORE_CIPIV4NFO_H
#endif /* GUCEF_COMCORE_CIPIV4NFO_H ? */

#ifndef GUCEF_DRN_CIDRNBANLIST_H
#include "gucefDRN_CIDRNBanList.h"
#define GUCEF_DRN_CIDRNBANLIST_H
#endif /* GUCEF_DRN_CIDRNBANLIST_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_DRNUTILS_MACROS_H
#include "gucefDRNUTILS_macros.h"
#define GUCEF_DRNUTILS_MACROS_H
#endif /* GUCEF_DRNUTILS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which remote addresses a listener of a remote service host accepts: a list of IPv4 ranges in CIDR notation
 *  ("172.16.1.0/24"; a single address as "10.0.0.5/32"). An empty list accepts every address, which is the default.
 *  As soon as the list has an entry, an address outside it is refused, and so is an address that is not a dotted IPv4
 *  address (an IPv6 peer, an empty host): the filter only ever lets an address through that it can place in a range.
 *  An IPv4 address carried in an IPv6 address (6to4, NAT64, Teredo, IPv4 compatible) does not place it in one: such an
 *  address may count for refusing, never for allowing.
 *
 *  It is a DRN ban list: a node that has it (DRN::CDRNNode::SetBanList()) refuses the channels of an address that is
 *  not allowed before any handshake step, and passes everything else on to the ban list it wraps (the bans of the
 *  device registry), so one object serves both. Thread safe for reads once Set() is done; Set() runs before the node
 *  uses the filter.
 */
class GUCEF_DRNUTILS_PUBLIC_CPP CRemoteAddressFilter : public DRN::CIDRNBanList
{
    public:

    /** @param wrapped the ban list that is asked for everything the filter does not decide itself; not owned, may be NULL */
    explicit CRemoteAddressFilter( const DRN::CIDRNBanList* wrapped = GUCEF_NULL );

    virtual ~CRemoteAddressFilter() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The ranges, replacing the ones there were. Entries are trimmed, empty ones are left out.
     *
     *  @return false when an entry is not a range in CIDR notation: problem names it and the filter is left empty
     */
    bool SetRanges( const CORE::CString::StringVector& ranges, CORE::CString& problem );

    /** Whether the host part of a remote endpoint (no port) is accepted */
    bool Allows( const CORE::CString& address ) const;

    bool IsEmpty( void ) const;

    /** The ranges as text, "every address" for none */
    CORE::CString Describe( void ) const;

    /** How many channels the filter refused */
    UInt64 GetRefusedCount( void ) const;

    virtual bool IsBanned( DRN::TDRNBanKind kind, const CORE::CString& value, DRN::CDRNBanEntry* entry = GUCEF_NULL ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CRemoteAddressFilter( const CRemoteAddressFilter& src );                /**< not implemented */
    CRemoteAddressFilter& operator=( const CRemoteAddressFilter& src );     /**< not implemented */

    const DRN::CIDRNBanList* m_wrapped;
    GUCEF::vector< COMCORE::CIPv4Info > m_ranges;
    CORE::CString::StringVector m_texts;
    mutable MT::CTAtomic< UInt64 > m_refused;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRNUTILS_CREMOTEADDRESSFILTER_H ? */

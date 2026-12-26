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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CIPV4ADDRESS_H
#include "gucefCOMCORE_CIPv4Address.h"
#define GUCEF_COMCORE_CIPV4ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV4ADDRESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRNUTILS_CRemoteAddressFilter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
TrimText( const CORE::CString& text )
{GUCEF_TRACE;

    // the ranges come from command lines and files: blanks around them are not part of them (ASCII, so bytes are walked)
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const char* chars = text.C_String();
    UInt32 start = 0;
    UInt32 end = bytes;
    while ( start < end && ( ' ' == chars[ start ] || '\t' == chars[ start ] || '\r' == chars[ start ] || '\n' == chars[ start ] ) )
        ++start;
    while ( end > start && ( ' ' == chars[ end - 1 ] || '\t' == chars[ end - 1 ] || '\r' == chars[ end - 1 ] || '\n' == chars[ end - 1 ] ) )
        --end;
    return CORE::CString( chars + start, end - start );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRemoteAddressFilter::CRemoteAddressFilter( const DRN::CIDRNBanList* wrapped )
    : DRN::CIDRNBanList()
    , m_wrapped( wrapped )
    , m_ranges()
    , m_texts()
    , m_refused( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRemoteAddressFilter::~CRemoteAddressFilter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRemoteAddressFilter::SetRanges( const CORE::CString::StringVector& ranges, CORE::CString& problem )
{GUCEF_TRACE;

    m_ranges.clear();
    m_texts.clear();
    for ( size_t i=0; i<ranges.size(); ++i )
    {
        const CORE::CString text = TrimText( ranges[ i ] );
        if ( text.IsNULLOrEmpty() )
            continue;
        COMCORE::CIPv4Info range;
        if ( !range.TrySetFromCIDRNotationString( text ) )
        {
            m_ranges.clear();
            m_texts.clear();
            problem = "\"" + text + "\" is not an address range in CIDR notation, such as 172.16.1.0/24";
            return false;
        }
        m_ranges.push_back( range );
        m_texts.push_back( text );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRemoteAddressFilter::Allows( const CORE::CString& address ) const
{GUCEF_TRACE;

    if ( m_ranges.empty() )
        return true;
    // no form of an IPv6 address is let through for an IPv4 address written or carried in it
    if ( address.HasChar( ':', true ) >= 0 )
        return false;
    COMCORE::CIPv4Address ip;
    if ( !ip.SetAddress( address ) )
        return false;
    for ( size_t i=0; i<m_ranges.size(); ++i )
        if ( m_ranges[ i ].Contains( ip ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRemoteAddressFilter::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_ranges.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRemoteAddressFilter::Describe( void ) const
{GUCEF_TRACE;

    if ( m_texts.empty() )
        return "every address";
    CORE::CString text;
    for ( size_t i=0; i<m_texts.size(); ++i )
        text += ( i > 0 ? ", " : "" ) + m_texts[ i ];
    return text;
}

/*-------------------------------------------------------------------------*/

UInt64
CRemoteAddressFilter::GetRefusedCount( void ) const
{GUCEF_TRACE;

    return m_refused.Load();
}

/*-------------------------------------------------------------------------*/

bool
CRemoteAddressFilter::IsBanned( DRN::TDRNBanKind kind, const CORE::CString& value, DRN::CDRNBanEntry* entry ) const
{GUCEF_TRACE;

    if ( DRN::DRN_BAN_ADDRESS == kind && !Allows( value ) )
    {
        ++m_refused;
        if ( GUCEF_NULL != entry )
        {
            *entry = DRN::CDRNBanEntry();
            entry->m_kind = kind;
            entry->m_value = value;
            entry->m_reason = "outside the allowed address ranges (" + Describe() + ")";
        }
        return true;
    }
    return GUCEF_NULL != m_wrapped && m_wrapped->IsBanned( kind, value, entry );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

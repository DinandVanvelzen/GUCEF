/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

#include "gucefDRN_CDRNBanList.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNBanList::ClassTypeName = "GUCEF::DRN::CDRNBanList";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Writes a field of a ban list line: tabs, line breaks and backslashes escaped */
static CORE::CString
EscapeField( const CORE::CString& field )
{GUCEF_TRACE;

    CORE::CString result;
    const char* text = field.C_String();
    UInt32 size = field.ByteSize();
    char single[ 2 ] = { 0, 0 };
    for ( UInt32 i=0; i<size && '\0' != text[ i ]; ++i )
    {
        switch ( text[ i ] )
        {
            case '\\':  result += "\\\\"; break;
            case '\t':  result += "\\t"; break;
            case '\n':  result += "\\n"; break;
            case '\r':  result += "\\r"; break;
            default:
            {
                single[ 0 ] = text[ i ];
                result += single;
                break;
            }
        }
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
UnescapeField( const CORE::CString& field )
{GUCEF_TRACE;

    CORE::CString result;
    const char* text = field.C_String();
    UInt32 size = field.ByteSize();
    char single[ 2 ] = { 0, 0 };
    for ( UInt32 i=0; i<size && '\0' != text[ i ]; ++i )
    {
        if ( '\\' == text[ i ] && i+1 < size && '\0' != text[ i+1 ] )
        {
            ++i;
            switch ( text[ i ] )
            {
                case 't':   single[ 0 ] = '\t'; break;
                case 'n':   single[ 0 ] = '\n'; break;
                case 'r':   single[ 0 ] = '\r'; break;
                default:    single[ 0 ] = text[ i ]; break;
            }
        }
        else
        {
            single[ 0 ] = text[ i ];
        }
        result += single;
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNBanList::CDRNBanList( void )
    : CIDRNBanList()
    , CORE::CIConfigurable()
    , m_entries()
    , m_filePath()
    , m_lock()
{GUCEF_TRACE;

    memset( m_prefixCounts, 0, sizeof( m_prefixCounts ) );
}

/*-------------------------------------------------------------------------*/

CDRNBanList::~CDRNBanList()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBanList::GetUnixTimeNow( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() / 1000;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::MakeValue( TDRNBanKind kind, const CORE::CString& value, CORE::CString& kept )
{GUCEF_TRACE;

    kept = value;
    if ( DRN_BAN_ADDRESS != kind )
        return true;

    UInt8 bytes[ 16 ];
    UInt32 bits = 0;
    COMCORE::CIPAddress address;
    Int32 slash = value.HasChar( '/', true );
    if ( slash >= 0 )
    {
        if ( CDRNEndpoint::ParseAddressPrefix( value, bytes, bits ) )
        {
            kept = CDRNEndpoint::MakeAddressPrefix( bytes, bits );
            return true;
        }
        // other text can have a slash, an address with a number behind it is a prefix
        const CORE::CString length = value.SubstrFromRange( (UInt32) slash + 1, value.Length() );
        for ( UInt32 i=0; i<length.Length(); ++i )
            if ( length[ i ] < '0' || length[ i ] > '9' )
                return true;
        return !address.FromString( value.SubstrToIndex( (UInt32) slash, true ) );
    }
    if ( address.FromString( value ) )
    {
        address.SetPort( 0 );
        address.SetScopeId( 0 );
        kept = address.AddressAsString();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNBanList::MakeKey( TDRNBanKind kind, const CORE::CString& key )
{GUCEF_TRACE;

    return CORE::UInt32ToString( (UInt32) kind ) + " " + key;
}

/*-------------------------------------------------------------------------*/

void
CDRNBanList::CountPrefix( const CDRNBanEntry& entry, Int32 change )
{GUCEF_TRACE;

    UInt8 bytes[ 16 ];
    UInt32 bits = 0;
    if ( DRN_BAN_ADDRESS == entry.m_kind && CDRNEndpoint::ParseAddressPrefix( entry.m_value, bytes, bits ) && bits < 64 )
        m_prefixCounts[ bits - 32 ] += change;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::Store( const CDRNBanEntry& entry )
{GUCEF_TRACE;

    CDRNBanEntry kept( entry );
    if ( !MakeValue( entry.m_kind, entry.m_value, kept.m_value ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNBanList: Not an address or a prefix of 32 to 64 bits of an IPv6 address: " << entry.m_value );
        return false;
    }

    TDRNBanEntryVector& entries = m_entries[ MakeKey( kept.m_kind, DRN_BAN_ADDRESS == kept.m_kind ? CDRNEndpoint::GetAddressKey( kept.m_value ) : kept.m_value ) ];
    for ( UInt32 i=0; i<entries.size(); ++i )
    {
        if ( entries[ i ].m_value == kept.m_value )
        {
            entries[ i ] = kept;
            return true;
        }
    }
    entries.push_back( kept );
    CountPrefix( kept, 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::IsKeyBanned( TDRNBanKind kind, const CORE::CString& key, UInt64 now, CDRNBanEntry* entry ) const
{GUCEF_TRACE;

    TEntryMap::const_iterator found = m_entries.find( MakeKey( kind, key ) );
    if ( found == m_entries.end() )
        return false;
    const TDRNBanEntryVector& entries = (*found).second;
    for ( UInt32 i=0; i<entries.size(); ++i )
    {
        if ( !entries[ i ].IsExpired( now ) )
        {
            if ( GUCEF_NULL != entry )
                *entry = entries[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::IsBanned( TDRNBanKind kind, const CORE::CString& value, CDRNBanEntry* entry ) const
{GUCEF_TRACE;

    if ( value.IsNULLOrEmpty() )
        return false;

    MT::CScopeMutex lock( m_lock );
    const UInt64 now = GetUnixTimeNow();
    if ( DRN_BAN_ADDRESS != kind )
        return IsKeyBanned( kind, value, now, entry );

    if ( IsKeyBanned( kind, CDRNEndpoint::GetAddressKey( value ), now, entry ) )
        return true;

    // the prefixes of the address itself, also where it counts as the IPv4 address it carries
    COMCORE::CIPAddress address;
    if ( value.HasChar( '/', true ) >= 0 || !address.FromString( value ) || !address.IsIPv6() )
        return false;
    UInt8 bytes[ 16 ];
    memcpy( bytes, address.GetIPv6Address().GetBytes(), sizeof( bytes ) );
    if ( IsKeyBanned( kind, CDRNEndpoint::MakeAddressPrefix( bytes, 64 ), now, entry ) )
        return true;
    for ( UInt32 bits=32; bits<64; ++bits )
        if ( 0 != m_prefixCounts[ bits - 32 ] && IsKeyBanned( kind, CDRNEndpoint::MakeAddressPrefix( bytes, bits ), now, entry ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::Ban( TDRNBanKind kind, const CORE::CString& value, UInt64 expiryUnixSeconds, const CORE::CString& reason )
{GUCEF_TRACE;

    CDRNBanEntry entry;
    entry.m_kind = kind;
    entry.m_value = value;
    entry.m_expiryUnixSeconds = expiryUnixSeconds;
    entry.m_reason = reason;
    return Ban( entry );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::Ban( const CDRNBanEntry& entry )
{GUCEF_TRACE;

    if ( DRN_BAN_NONE == entry.m_kind || entry.m_value.IsNULLOrEmpty() )
        return false;

    MT::CScopeMutex lock( m_lock );
    if ( !Store( entry ) )
        return false;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNBanList: Banned " << CDRNBanEntry::BanKindToString( entry.m_kind ) << " \"" << entry.m_value << "\": " << entry.m_reason );
    return SaveIfFileSet();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::Unban( TDRNBanKind kind, const CORE::CString& value )
{GUCEF_TRACE;

    CORE::CString kept;
    if ( !MakeValue( kind, value, kept ) )
        return false;

    UInt8 prefix[ 16 ];
    UInt32 prefixBits = 0;
    const bool isPrefix = DRN_BAN_ADDRESS == kind && CDRNEndpoint::ParseAddressPrefix( kept, prefix, prefixBits );
    const CORE::CString wanted = isPrefix ? CDRNEndpoint::MakeAddressPrefix( prefix, prefixBits ) : kept;

    MT::CScopeMutex lock( m_lock );
    bool removed = false;
    TEntryMap::iterator group = m_entries.begin();
    while ( group != m_entries.end() )
    {
        TDRNBanEntryVector& entries = (*group).second;
        UInt32 i = 0;
        while ( i < entries.size() )
        {
            bool isWithin = entries[ i ].m_kind == kind && entries[ i ].m_value == kept;
            if ( isPrefix && !isWithin && DRN_BAN_ADDRESS == entries[ i ].m_kind )
            {
                UInt8 bytes[ 16 ];
                UInt32 bits = 0;
                COMCORE::CIPAddress address;
                if ( CDRNEndpoint::ParseAddressPrefix( entries[ i ].m_value, bytes, bits ) )
                {
                    isWithin = bits >= prefixBits && CDRNEndpoint::MakeAddressPrefix( bytes, prefixBits ) == wanted;
                }
                else
                if ( address.FromString( entries[ i ].m_value ) && address.IsIPv6() )
                {
                    memcpy( bytes, address.GetIPv6Address().GetBytes(), sizeof( bytes ) );
                    isWithin = CDRNEndpoint::MakeAddressPrefix( bytes, prefixBits ) == wanted;
                }
            }
            if ( isWithin )
            {
                CountPrefix( entries[ i ], -1 );
                entries.erase( entries.begin() + i );
                removed = true;
            }
            else
            {
                ++i;
            }
        }
        if ( entries.empty() )
            m_entries.erase( group++ );
        else
            ++group;
    }
    if ( removed )
        SaveIfFileSet();
    return removed;
}

/*-------------------------------------------------------------------------*/

void
CDRNBanList::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
    memset( m_prefixCounts, 0, sizeof( m_prefixCounts ) );
    SaveIfFileSet();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBanList::GetCount( void ) const
{GUCEF_TRACE;

    TDRNBanEntryVector entries;
    GetEntries( entries );
    return (UInt32) entries.size();
}

/*-------------------------------------------------------------------------*/

void
CDRNBanList::GetEntries( TDRNBanEntryVector& entries ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    UInt64 now = GetUnixTimeNow();
    entries.clear();
    for ( TEntryMap::const_iterator group = m_entries.begin(); group != m_entries.end(); ++group )
        for ( UInt32 i=0; i<(*group).second.size(); ++i )
            if ( !(*group).second[ i ].IsExpired( now ) )
                entries.push_back( (*group).second[ i ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBanList::PurgeExpired( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    UInt64 now = GetUnixTimeNow();
    UInt32 purged = 0;
    TEntryMap::iterator group = m_entries.begin();
    while ( group != m_entries.end() )
    {
        TDRNBanEntryVector& entries = (*group).second;
        UInt32 i = 0;
        while ( i < entries.size() )
        {
            if ( entries[ i ].IsExpired( now ) )
            {
                CountPrefix( entries[ i ], -1 );
                entries.erase( entries.begin() + i );
                ++purged;
            }
            else
            {
                ++i;
            }
        }
        if ( entries.empty() )
            m_entries.erase( group++ );
        else
            ++group;
    }
    if ( purged > 0 )
        SaveIfFileSet();
    return purged;
}

/*-------------------------------------------------------------------------*/

void
CDRNBanList::SetFilePath( const CORE::CString& filePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_filePath = filePath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBanList::GetFilePath( void ) const
{GUCEF_TRACE;

    return m_filePath;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::SaveIfFileSet( void ) const
{GUCEF_TRACE;

    if ( m_filePath.IsNULLOrEmpty() )
        return true;
    return SaveToFile( m_filePath );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::LoadFromFile( const CORE::CString& filePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
    memset( m_prefixCounts, 0, sizeof( m_prefixCounts ) );
    if ( !CORE::FileExists( filePath ) )
        return true;

    CORE::CString content;
    if ( !CORE::LoadTextFileAsString( filePath, content ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBanList: Failed to read " << filePath );
        return false;
    }

    bool allValid = true;
    CORE::CString::StringVector lines = content.ParseElements( '\n', false );
    for ( UInt32 i=0; i<lines.size(); ++i )
    {
        CORE::CString line = lines[ i ].RemoveChar( '\r' );
        if ( line.IsNULLOrEmpty() || '#' == line[ 0 ] )
            continue;

        CORE::CString::StringVector fields = line.ParseElements( '\t', true );
        if ( fields.size() < 3 )
        {
            allValid = false;
            continue;
        }
        CDRNBanEntry entry;
        entry.m_kind = CDRNBanEntry::StringToBanKind( fields[ 0 ] );
        entry.m_expiryUnixSeconds = CORE::StringToUInt64( fields[ 1 ], 0 );
        entry.m_value = UnescapeField( fields[ 2 ] );
        if ( fields.size() > 3 )
            entry.m_reason = UnescapeField( fields[ 3 ] );
        if ( DRN_BAN_NONE == entry.m_kind || entry.m_value.IsNULLOrEmpty() )
        {
            allValid = false;
            continue;
        }
        if ( !Store( entry ) )
            allValid = false;
    }
    if ( !allValid )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNBanList: Skipped lines of " << filePath << " that are not bans" );
    return allValid;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::SaveToFile( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString content = "# DRN ban list: kind, expiry (Unix seconds, 0 = never), value, reason; tab separated\n";
    TDRNBanEntryVector entries;
    GetEntries( entries );
    for ( UInt32 i=0; i<entries.size(); ++i )
    {
        const CDRNBanEntry& entry = entries[ i ];
        content += CDRNBanEntry::BanKindToString( entry.m_kind ) + "\t" + CORE::UInt64ToString( entry.m_expiryUnixSeconds ) + "\t" +
                   EscapeField( entry.m_value ) + "\t" + EscapeField( entry.m_reason ) + "\n";
    }
    if ( !CORE::WriteStringAsTextFile( filePath, content ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBanList: Failed to write " << filePath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    bool totalSuccess = true;
    TDRNBanEntryVector entries;
    GetEntries( entries );
    for ( UInt32 i=0; i<entries.size(); ++i )
    {
        const CDRNBanEntry& entry = entries[ i ];
        CORE::CDataNode* child = cfg.AddChild( "Ban" );
        if ( GUCEF_NULL == child )
        {
            totalSuccess = false;
            continue;
        }
        totalSuccess = child->SetAttribute( "kind", CDRNBanEntry::BanKindToString( entry.m_kind ) ) && totalSuccess;
        totalSuccess = child->SetAttribute( "expiry", entry.m_expiryUnixSeconds ) && totalSuccess;
        totalSuccess = child->SetAttribute( "value", entry.m_value ) && totalSuccess;
        totalSuccess = child->SetAttribute( "reason", entry.m_reason ) && totalSuccess;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBanList::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
    memset( m_prefixCounts, 0, sizeof( m_prefixCounts ) );
    bool allValid = true;
    CORE::CDataNode::const_iterator i = cfg.ConstBegin();
    while ( i != cfg.ConstEnd() )
    {
        const CORE::CDataNode* child = (*i);
        if ( GUCEF_NULL != child && child->GetName() == "Ban" )
        {
            CDRNBanEntry entry;
            entry.m_kind = CDRNBanEntry::StringToBanKind( child->GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) );
            entry.m_expiryUnixSeconds = child->GetAttributeValueOrChildValueByName( "expiry" ).AsUInt64( 0, true );
            entry.m_value = child->GetAttributeValueOrChildValueByName( "value" ).AsString( CORE::CString::Empty, true );
            entry.m_reason = child->GetAttributeValueOrChildValueByName( "reason" ).AsString( CORE::CString::Empty, true );
            if ( DRN_BAN_NONE == entry.m_kind || entry.m_value.IsNULLOrEmpty() || !Store( entry ) )
                allValid = false;
        }
        ++i;
    }
    return allValid;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBanList::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

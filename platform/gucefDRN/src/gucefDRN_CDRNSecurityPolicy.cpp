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
#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#include "gucefDRN_CDRNSecurityPolicy.h"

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

const CORE::CString CDRNSecurityPolicy::ClassTypeName = "GUCEF::DRN::CDRNSecurityPolicy";
const CORE::CString CDRNSecurityPolicy::AnyCipher = "*";

/** Version of the canonical encoding, part of what is hashed */
static const UInt8 PolicyEncodingVersion = 2;

/** The encoding version of a policy with allowPublicItems: version 2 and two bytes after the anomaly thresholds */
static const UInt8 PolicyEncodingVersionPublicItems = 3;

const UInt32 CDRNPolicyLimits::DefaultMaxFragmentGroups;
const UInt32 CDRNPolicyLimits::OldDefaultMaxFragmentGroups;

static const UInt32 DefaultMaxGridKeys = 65536;
static const UInt32 DefaultMaxRelayRealms = 1024;

/** The size of message the proposed limit on messages is made for: one that fills a datagram, with room for the headers */
static const UInt32 BytesPerProposedMessage = 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString::StringSet
LowercaseSet( const CORE::CString::StringSet& names )
{GUCEF_TRACE;

    CORE::CString::StringSet result;
    CORE::CString::StringSet::const_iterator i = names.begin();
    while ( i != names.end() )
    {
        CORE::CString name = (*i).Lowercase().Trim( true ).Trim( false );
        if ( !name.IsNULLOrEmpty() )
            result.insert( name );
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  The cipher settings in one form: the wanted names (with "*") lowercase, each once, in their order; the denied
 *  names lowercase: those of 'denied' and those written "!name" in the list
 */
static void
NormalizeCiphers( const CORE::CString::StringVector& ciphers ,
                  const CORE::CString::StringSet& denied     ,
                  CORE::CString::StringVector& wantedOut     ,
                  CORE::CString::StringSet& deniedOut        )
{GUCEF_TRACE;

    wantedOut.clear();
    deniedOut.clear();
    CORE::CString::StringSet::const_iterator d = denied.begin();
    while ( d != denied.end() )
    {
        CORE::CString name = (*d).Lowercase().Trim( true ).Trim( false );
        if ( !name.IsNULLOrEmpty() )
            deniedOut.insert( name );
        ++d;
    }
    CORE::CString::StringSet listed;
    for ( UInt32 i=0; i<ciphers.size(); ++i )
    {
        CORE::CString name = ciphers[ i ].Lowercase().Trim( true ).Trim( false );
        if ( name.IsNULLOrEmpty() )
            continue;
        if ( '!' == name[ 0 ] )
        {
            name = name.CutChars( 1, true ).Trim( true );
            if ( !name.IsNULLOrEmpty() )
                deniedOut.insert( name );
            continue;
        }
        if ( listed.insert( name ).second )
            wantedOut.push_back( name );
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringSet
ParseNameSet( const CORE::CString& names )
{GUCEF_TRACE;

    CORE::CString::StringVector elements = names.ParseElements( ',', false );
    CORE::CString::StringSet result;
    for ( UInt32 i=0; i<elements.size(); ++i )
    {
        CORE::CString name = elements[ i ].Trim( true ).Trim( false );
        if ( !name.IsNULLOrEmpty() )
            result.insert( name );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
ParseNameList( const CORE::CString& names )
{GUCEF_TRACE;

    CORE::CString::StringVector elements = names.ParseElements( ',', false );
    CORE::CString::StringVector result;
    for ( UInt32 i=0; i<elements.size(); ++i )
    {
        CORE::CString name = elements[ i ].Trim( true ).Trim( false );
        if ( !name.IsNULLOrEmpty() )
            result.push_back( name );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
ContainsIgnoringCase( const CORE::CString::StringSet& names, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString::StringSet::const_iterator i = names.begin();
    while ( i != names.end() )
    {
        if ( (*i).Equals( name, false ) )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** True if every name is one of the allowed ones (ignoring case); an empty allowed set allows any, an empty names set is any */
static bool
IsNameSubset( const CORE::CString::StringSet& names, const CORE::CString::StringSet& allowed, CORE::CString& extra )
{GUCEF_TRACE;

    if ( allowed.empty() )
        return true;
    if ( names.empty() )
    {
        extra = "any";
        return false;
    }
    CORE::CString::StringSet::const_iterator i = names.begin();
    while ( i != names.end() )
    {
        if ( !ContainsIgnoringCase( allowed, *i ) )
        {
            extra = (*i);
            return false;
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsLimitWeaker( UInt32 limit, UInt32 minimum, const char* name, CORE::CString& why )
{GUCEF_TRACE;

    if ( 0 == minimum || ( 0 != limit && limit <= minimum ) )
        return false;
    why = CORE::CString( name ) + " " + ( 0 == limit ? CORE::CString( "has no limit" ) : CORE::UInt32ToString( limit ) ) + ", the minimum is " + CORE::UInt32ToString( minimum );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNPolicyLimits::CDRNPolicyLimits( void )
    : m_maxMessageSize( DRN_MAX_STREAM_PACKET_SIZE )
    , m_maxPreAuthPacketSize( 16 * 1024 )
    , m_maxMessagesPerSecond( 20000 )
    , m_maxBytesPerSecond( 64 * 1024 * 1024 )
    , m_sustainedLimitSeconds( 5 )
    , m_maxPendingHandshakes( 256 )
    , m_maxHandshakesPerAddressPerMinute( 120 )
    , m_maxFragmentGroups( DefaultMaxFragmentGroups )
    , m_maxFragmentBytes( 32 * 1024 * 1024 )
    , m_maxGridKeys( DefaultMaxGridKeys )
    , m_maxRelayRealms( DefaultMaxRelayRealms )
    , m_maxSendBacklogBytes( 64 * 1024 * 1024 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPolicyLimits::GetPeerFragmentGroups( bool peerHasLinkFeatures ) const
{GUCEF_TRACE;

    return DefaultMaxFragmentGroups == m_maxFragmentGroups && !peerHasLinkFeatures ? OldDefaultMaxFragmentGroups : m_maxFragmentGroups;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPolicyLimits::operator==( const CDRNPolicyLimits& other ) const
{GUCEF_TRACE;

    return m_maxMessageSize == other.m_maxMessageSize                                       &&
           m_maxPreAuthPacketSize == other.m_maxPreAuthPacketSize                           &&
           m_maxMessagesPerSecond == other.m_maxMessagesPerSecond                           &&
           m_maxBytesPerSecond == other.m_maxBytesPerSecond                                 &&
           m_sustainedLimitSeconds == other.m_sustainedLimitSeconds                         &&
           m_maxPendingHandshakes == other.m_maxPendingHandshakes                           &&
           m_maxHandshakesPerAddressPerMinute == other.m_maxHandshakesPerAddressPerMinute   &&
           m_maxFragmentGroups == other.m_maxFragmentGroups                                 &&
           m_maxFragmentBytes == other.m_maxFragmentBytes                                   &&
           m_maxGridKeys == other.m_maxGridKeys                                             &&
           m_maxRelayRealms == other.m_maxRelayRealms &&
           m_maxSendBacklogBytes == other.m_maxSendBacklogBytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPolicyLimits::operator!=( const CDRNPolicyLimits& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CDRNAnomalyThresholds::CDRNAnomalyThresholds( void )
    : m_clockDriftPercent( 5 )
    , m_clockWindowMs( 2000 )
    , m_clockSustainMs( 6000 )
    , m_silenceMs( 1000 )
    , m_burstPackets( 16 )
    , m_burstWindowMs( 100 )
    , m_floodPacketsPerSecond( 10000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNAnomalyThresholds::operator==( const CDRNAnomalyThresholds& other ) const
{GUCEF_TRACE;

    return m_clockDriftPercent == other.m_clockDriftPercent         &&
           m_clockWindowMs == other.m_clockWindowMs                 &&
           m_clockSustainMs == other.m_clockSustainMs               &&
           m_silenceMs == other.m_silenceMs                         &&
           m_burstPackets == other.m_burstPackets                   &&
           m_burstWindowMs == other.m_burstWindowMs                 &&
           m_floodPacketsPerSecond == other.m_floodPacketsPerSecond;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAnomalyThresholds::operator!=( const CDRNAnomalyThresholds& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CDRNSecurityPolicy::CDRNSecurityPolicy( void )
    : CORE::CIConfigurable()
    , m_requireEncryption( true )
    , m_requireSignedTokens( false )
    , m_requireTokenPolicyHash( false )
    , m_ciphers()
    , m_allowedChannelTypes()
    , m_relayOnly( false )
    , m_allowedAuthenticators()
    , m_statelessCookies( true )
    , m_allowPublicItems( false )
    , m_publicItemProtection( DRN_PUBLICPROTECTION_MAC )
    , m_limits()
    , m_anomalies()
{GUCEF_TRACE;

    m_ciphers = CDRNCrypto::GetPreferredCiphers();
}

/*-------------------------------------------------------------------------*/

CDRNSecurityPolicy::CDRNSecurityPolicy( const CDRNSecurityPolicy& src )
    : CORE::CIConfigurable( src )
    , m_requireEncryption( src.m_requireEncryption )
    , m_requireSignedTokens( src.m_requireSignedTokens )
    , m_requireTokenPolicyHash( src.m_requireTokenPolicyHash )
    , m_ciphers( src.m_ciphers )
    , m_deniedCiphers( src.m_deniedCiphers )
    , m_allowedChannelTypes( src.m_allowedChannelTypes )
    , m_relayOnly( src.m_relayOnly )
    , m_allowedAuthenticators( src.m_allowedAuthenticators )
    , m_statelessCookies( src.m_statelessCookies )
    , m_allowPublicItems( src.m_allowPublicItems )
    , m_publicItemProtection( src.m_publicItemProtection )
    , m_limits( src.m_limits )
    , m_anomalies( src.m_anomalies )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSecurityPolicy::~CDRNSecurityPolicy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSecurityPolicy&
CDRNSecurityPolicy::operator=( const CDRNSecurityPolicy& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        m_requireEncryption = src.m_requireEncryption;
        m_requireSignedTokens = src.m_requireSignedTokens;
        m_requireTokenPolicyHash = src.m_requireTokenPolicyHash;
        m_ciphers = src.m_ciphers;
        m_deniedCiphers = src.m_deniedCiphers;
        m_allowedChannelTypes = src.m_allowedChannelTypes;
        m_relayOnly = src.m_relayOnly;
        m_allowedAuthenticators = src.m_allowedAuthenticators;
        m_statelessCookies = src.m_statelessCookies;
        m_allowPublicItems = src.m_allowPublicItems;
        m_publicItemProtection = src.m_publicItemProtection;
        m_limits = src.m_limits;
        m_anomalies = src.m_anomalies;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::SetLimitsForReceiveRate( UInt32 bytesPerSecond )
{GUCEF_TRACE;

    if ( 0 == bytesPerSecond )
        return false;

    const CDRNPolicyLimits defaultLimits;
    const CDRNAnomalyThresholds defaultThresholds;

    // a sender stays a tenth below the limits of its peer, and what it repeats counts as well
    const UInt32 bytes = bytesPerSecond < GUCEF_UINT32MAX - bytesPerSecond / 4 ? bytesPerSecond + bytesPerSecond / 4 : GUCEF_UINT32MAX;
    const UInt32 messages = ( bytes - 1 ) / BytesPerProposedMessage + 1;
    m_limits.m_maxBytesPerSecond = bytes;
    m_limits.m_maxMessagesPerSecond = messages > defaultLimits.m_maxMessagesPerSecond ? messages : defaultLimits.m_maxMessagesPerSecond;
    if ( 0 != m_anomalies.m_floodPacketsPerSecond )
        m_anomalies.m_floodPacketsPerSecond = 2 * messages > defaultThresholds.m_floodPacketsPerSecond ? 2 * messages : defaultThresholds.m_floodPacketsPerSecond;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::operator==( const CDRNSecurityPolicy& other ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer a;
    CORE::CDynamicBuffer b;
    GetCanonicalEncoding( a );
    other.GetCanonicalEncoding( b );
    return a.GetDataSize() == b.GetDataSize() &&
           0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::operator!=( const CDRNSecurityPolicy& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsWeakerThan( const CDRNSecurityPolicy& minimum, CORE::CString& why ) const
{GUCEF_TRACE;

    why.Clear();
    if ( minimum.m_requireEncryption && !m_requireEncryption )
    {
        why = "it does not require encryption";
        return true;
    }
    if ( minimum.m_requireSignedTokens && !m_requireSignedTokens )
    {
        why = "it does not require signed tokens";
        return true;
    }
    if ( minimum.m_requireTokenPolicyHash && !m_requireTokenPolicyHash )
    {
        why = "it does not require the policy hash in tokens";
        return true;
    }
    if ( minimum.m_relayOnly && !m_relayOnly )
    {
        why = "it is not relay only";
        return true;
    }
    if ( minimum.m_statelessCookies && !m_statelessCookies )
    {
        why = "it has no stateless cookies";
        return true;
    }
    // ciphers: everything this policy allows by name, the minimum must allow too. An empty list (or "*") in the
    // minimum allows any cipher but its denied ones; an empty list here (plain links) is any cipher
    CORE::CString extra;
    CORE::CString::StringVector wanted;
    CORE::CString::StringSet denied;
    NormalizeCiphers( m_ciphers, m_deniedCiphers, wanted, denied );
    CORE::CString::StringVector minimumWanted;
    CORE::CString::StringSet minimumDenied;
    NormalizeCiphers( minimum.m_ciphers, minimum.m_deniedCiphers, minimumWanted, minimumDenied );
    const bool anyCipher = wanted.empty() || std::find( wanted.begin(), wanted.end(), AnyCipher ) != wanted.end();
    const bool minimumAnyCipher = minimumWanted.empty() || std::find( minimumWanted.begin(), minimumWanted.end(), AnyCipher ) != minimumWanted.end();
    for ( UInt32 i=0; i<wanted.size(); ++i )
    {
        const CORE::CString& cipher = wanted[ i ];
        if ( cipher == AnyCipher || denied.find( cipher ) != denied.end() )
            continue;
        const bool minimumAllows = minimumDenied.find( cipher ) == minimumDenied.end() &&
                                   ( minimumAnyCipher || std::find( minimumWanted.begin(), minimumWanted.end(), cipher ) != minimumWanted.end() );
        if ( !minimumAllows )
        {
            why = "it allows the cipher " + cipher;
            return true;
        }
    }
    if ( anyCipher )
    {
        if ( !minimumAnyCipher )
        {
            why = wanted.empty() ? CORE::CString( "it allows the cipher any" ) : "it allows any cipher (" + AnyCipher + ")";
            return true;
        }
        CORE::CString::StringSet::const_iterator n = minimumDenied.begin();
        while ( n != minimumDenied.end() )
        {
            if ( denied.find( *n ) == denied.end() )
            {
                why = "it allows the cipher " + *n;
                return true;
            }
            ++n;
        }
    }
    if ( !IsNameSubset( m_allowedChannelTypes, minimum.m_allowedChannelTypes, extra ) )
    {
        why = "it allows the channel type " + extra;
        return true;
    }
    if ( !IsNameSubset( m_allowedAuthenticators, minimum.m_allowedAuthenticators, extra ) )
    {
        why = "it allows the authenticator " + extra;
        return true;
    }
    if ( m_allowPublicItems && !minimum.m_allowPublicItems )
    {
        why = "it allows public items";
        return true;
    }
    if ( m_allowPublicItems && DRN_PUBLICPROTECTION_NONE == m_publicItemProtection && DRN_PUBLICPROTECTION_MAC == minimum.m_publicItemProtection )
    {
        why = "public items travel without protection";
        return true;
    }
    const CDRNPolicyLimits& minimumLimits = minimum.m_limits;
    return IsLimitWeaker( m_limits.m_maxMessageSize, minimumLimits.m_maxMessageSize, "maxMessageSize", why ) ||
           IsLimitWeaker( m_limits.m_maxPreAuthPacketSize, minimumLimits.m_maxPreAuthPacketSize, "maxPreAuthPacketSize", why ) ||
           IsLimitWeaker( m_limits.m_maxMessagesPerSecond, minimumLimits.m_maxMessagesPerSecond, "maxMessagesPerSecond", why ) ||
           IsLimitWeaker( m_limits.m_maxBytesPerSecond, minimumLimits.m_maxBytesPerSecond, "maxBytesPerSecond", why ) ||
           IsLimitWeaker( m_limits.m_sustainedLimitSeconds, minimumLimits.m_sustainedLimitSeconds, "sustainedLimitSeconds", why ) ||
           IsLimitWeaker( m_limits.m_maxPendingHandshakes, minimumLimits.m_maxPendingHandshakes, "maxPendingHandshakes", why ) ||
           IsLimitWeaker( m_limits.m_maxHandshakesPerAddressPerMinute, minimumLimits.m_maxHandshakesPerAddressPerMinute, "maxHandshakesPerAddressPerMinute", why ) ||
           IsLimitWeaker( m_limits.m_maxFragmentGroups, minimumLimits.m_maxFragmentGroups, "maxFragmentGroups", why ) ||
           IsLimitWeaker( m_limits.m_maxFragmentBytes, minimumLimits.m_maxFragmentBytes, "maxFragmentBytes", why ) ||
           IsLimitWeaker( m_limits.m_maxGridKeys, minimumLimits.m_maxGridKeys, "maxGridKeys", why ) ||
           IsLimitWeaker( m_limits.m_maxRelayRealms, minimumLimits.m_maxRelayRealms, "maxRelayRealms", why ) ||
           IsLimitWeaker( m_limits.m_maxSendBacklogBytes, minimumLimits.m_maxSendBacklogBytes, "maxSendBacklogBytes", why );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsChannelTypeAllowed( const CORE::CString& channelType ) const
{GUCEF_TRACE;

    return m_allowedChannelTypes.empty() || ContainsIgnoringCase( m_allowedChannelTypes, channelType );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsAuthenticatorAllowed( const CORE::CString& authenticatorType ) const
{GUCEF_TRACE;

    return m_allowedAuthenticators.empty() || ContainsIgnoringCase( m_allowedAuthenticators, authenticatorType );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsEndpointAllowed( const CDRNEndpoint& endpoint ) const
{GUCEF_TRACE;

    if ( m_relayOnly && !endpoint.GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) )
        return false;
    return IsChannelTypeAllowed( endpoint.GetChannelType() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsPacketProtectionAvailable( void ) const
{GUCEF_TRACE;

    return CDRNCrypto::IsKeyAgreementAvailable() && !GetEffectiveCiphers().empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CDRNSecurityPolicy::GetEffectiveCiphers( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector wanted;
    CORE::CString::StringSet denied;
    NormalizeCiphers( m_ciphers, m_deniedCiphers, wanted, denied );

    CORE::CString::StringVector effective;
    CORE::CString::StringSet taken;
    for ( UInt32 i=0; i<wanted.size(); ++i )
    {
        if ( wanted[ i ] != AnyCipher )
        {
            if ( denied.find( wanted[ i ] ) == denied.end() && CDRNCrypto::IsCipherAvailable( wanted[ i ] ) && taken.insert( wanted[ i ] ).second )
                effective.push_back( wanted[ i ] );
            continue;
        }

        // "*": the usable ciphers not named anywhere in the list, at this place
        CORE::CString::StringVector usable = CDRNCrypto::GetUsableCiphers();
        for ( UInt32 n=0; n<usable.size(); ++n )
        {
            const CORE::CString& cipher = usable[ n ];
            if ( denied.find( cipher ) == denied.end() && std::find( wanted.begin(), wanted.end(), cipher ) == wanted.end() && taken.insert( cipher ).second )
                effective.push_back( cipher );
        }
    }
    return effective;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::IsCipherAllowed( const CORE::CString& cipher ) const
{GUCEF_TRACE;

    CORE::CString::StringVector wanted;
    CORE::CString::StringSet denied;
    NormalizeCiphers( m_ciphers, m_deniedCiphers, wanted, denied );
    const CORE::CString name = cipher.Lowercase().Trim( true ).Trim( false );
    if ( name.IsNULLOrEmpty() || name == AnyCipher || denied.find( name ) != denied.end() )
        return false;
    return std::find( wanted.begin(), wanted.end(), name ) != wanted.end() ||
           std::find( wanted.begin(), wanted.end(), AnyCipher ) != wanted.end();
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::CanBeHonoured( CORE::CString& whyNot ) const
{GUCEF_TRACE;

    whyNot.Clear();
    if ( m_requireEncryption && !IsPacketProtectionAvailable() )
    {
        whyNot = "the security policy requires encryption and there is no \"x25519\" key agreement codec or no codec for any of its ciphers";
        return false;
    }
    if ( m_requireSignedTokens && !CDRNCrypto::IsSignatureAvailable() )
    {
        whyNot = "the security policy requires signed tokens and there is no \"ed25519\" signature codec";
        return false;
    }
    if ( m_limits.m_maxFragmentBytes > 0 && m_limits.m_maxMessageSize > m_limits.m_maxFragmentBytes )
    {
        whyNot = "the security policy allows messages larger than the fragment bytes limit";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

TDRNPacketKind
CDRNSecurityPolicy::ResolvePacketKind( TDRNProtectionClass protectionClass, UInt8 lane ) const
{GUCEF_TRACE;

    if ( DRN_PROTECTION_PUBLIC != protectionClass || !m_allowPublicItems )
        return DRN_PACKETKIND_AEAD;
    if ( DRN_PUBLICPROTECTION_NONE == m_publicItemProtection && DRN_LANE_UNRELIABLE == lane )
        return DRN_PACKETKIND_PLAIN;
    return DRN_PACKETKIND_MAC;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNSecurityPolicy::ProtectionClassToString( TDRNProtectionClass protectionClass )
{GUCEF_TRACE;

    return DRN_PROTECTION_PUBLIC == protectionClass ? "public" : "confidential";
}

/*-------------------------------------------------------------------------*/

TDRNProtectionClass
CDRNSecurityPolicy::StringToProtectionClass( const CORE::CString& text, TDRNProtectionClass defaultClass )
{GUCEF_TRACE;

    CORE::CString lowered = text.Lowercase().Trim( true ).Trim( false );
    if ( lowered == "public" )
        return DRN_PROTECTION_PUBLIC;
    if ( lowered == "confidential" )
        return DRN_PROTECTION_CONFIDENTIAL;
    return defaultClass;
}

/*-------------------------------------------------------------------------*/

void
CDRNSecurityPolicy::GetCanonicalEncoding( CORE::CDynamicBuffer& encoding ) const
{GUCEF_TRACE;

    encoding.SetDataSize( 0 );
    CDRNWireWriter writer( encoding );
    writer.WriteString( "DRNSecurityPolicy" );
    writer.WriteUInt8( m_allowPublicItems ? PolicyEncodingVersionPublicItems : PolicyEncodingVersion );
    writer.WriteUInt8( m_requireEncryption ? 1 : 0 );
    writer.WriteUInt8( m_requireSignedTokens ? 1 : 0 );
    writer.WriteUInt8( m_requireTokenPolicyHash ? 1 : 0 );
    writer.WriteUInt8( m_relayOnly ? 1 : 0 );
    writer.WriteUInt8( m_statelessCookies ? 1 : 0 );

    // the cipher order is a preference and counts ("*" as written), the sets are written sorted
    CORE::CString::StringVector cipherNames;
    CORE::CString::StringSet deniedNames;
    NormalizeCiphers( m_ciphers, m_deniedCiphers, cipherNames, deniedNames );
    writer.WriteVarUInt32( (UInt32) cipherNames.size() );
    for ( UInt32 i=0; i<cipherNames.size(); ++i )
        writer.WriteString( cipherNames[ i ] );

    CORE::CString::StringSet channelTypes = LowercaseSet( m_allowedChannelTypes );
    writer.WriteVarUInt32( (UInt32) channelTypes.size() );
    CORE::CString::StringSet::const_iterator i = channelTypes.begin();
    while ( i != channelTypes.end() )
    {
        writer.WriteString( *i );
        ++i;
    }

    CORE::CString::StringSet authenticators = LowercaseSet( m_allowedAuthenticators );
    writer.WriteVarUInt32( (UInt32) authenticators.size() );
    i = authenticators.begin();
    while ( i != authenticators.end() )
    {
        writer.WriteString( *i );
        ++i;
    }

    writer.WriteVarUInt32( m_limits.m_maxMessageSize );
    writer.WriteVarUInt32( m_limits.m_maxPreAuthPacketSize );
    writer.WriteVarUInt32( m_limits.m_maxMessagesPerSecond );
    writer.WriteVarUInt32( m_limits.m_maxBytesPerSecond );
    writer.WriteVarUInt32( m_limits.m_sustainedLimitSeconds );
    writer.WriteVarUInt32( m_limits.m_maxPendingHandshakes );
    writer.WriteVarUInt32( m_limits.m_maxHandshakesPerAddressPerMinute );
    writer.WriteVarUInt32( m_limits.GetPeerFragmentGroups( false ) );
    writer.WriteVarUInt32( m_limits.m_maxFragmentBytes );

    writer.WriteVarUInt32( m_anomalies.m_clockDriftPercent );
    writer.WriteVarUInt32( m_anomalies.m_clockWindowMs );
    writer.WriteVarUInt32( m_anomalies.m_clockSustainMs );
    writer.WriteVarUInt32( m_anomalies.m_silenceMs );
    writer.WriteVarUInt32( m_anomalies.m_burstPackets );
    writer.WriteVarUInt32( m_anomalies.m_burstWindowMs );
    writer.WriteVarUInt32( m_anomalies.m_floodPacketsPerSecond );

    // version 3: public items. Without them the encoding (and every hash and token made of it) is that of version 2
    if ( m_allowPublicItems )
    {
        writer.WriteUInt8( 1 );
        writer.WriteUInt8( (UInt8) m_publicItemProtection );
    }

    // denied ciphers, after the public items; without them the encoding is that of the versions before
    if ( !deniedNames.empty() )
    {
        writer.WriteUInt8( 2 );
        writer.WriteVarUInt32( (UInt32) deniedNames.size() );
        CORE::CString::StringSet::const_iterator d = deniedNames.begin();
        while ( d != deniedNames.end() )
        {
            writer.WriteString( *d );
            ++d;
        }
    }

    // the limits of grids and relays, after the denied ciphers; with their defaults the encoding is that of the versions before.
    // maxSendBacklogBytes is left out: it is the memory a node gives its own links, and nothing the other end agrees to
    if ( DefaultMaxGridKeys != m_limits.m_maxGridKeys || DefaultMaxRelayRealms != m_limits.m_maxRelayRealms )
    {
        writer.WriteUInt8( 3 );
        writer.WriteVarUInt32( m_limits.m_maxGridKeys );
        writer.WriteVarUInt32( m_limits.m_maxRelayRealms );
    }

    // above, this number stands for the default: chosen, it is another policy
    if ( CDRNPolicyLimits::OldDefaultMaxFragmentGroups == m_limits.m_maxFragmentGroups )
    {
        writer.WriteUInt8( 4 );
        writer.WriteVarUInt32( m_limits.m_maxFragmentGroups );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSecurityPolicy::GetPolicyHash( UInt8* hash ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoding;
    GetCanonicalEncoding( encoding );
    CDRNCrypto::Sha256( encoding.GetConstBufferPtr(), encoding.GetDataSize(), hash );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNSecurityPolicy::GetPolicyHashString( void ) const
{GUCEF_TRACE;

    static const char hexDigits[] = "0123456789abcdef";
    UInt8 hash[ PolicyHashSize ];
    GetPolicyHash( hash );
    char text[ PolicyHashSize * 2 + 1 ];
    for ( UInt32 i=0; i<PolicyHashSize; ++i )
    {
        text[ i*2 ] = hexDigits[ hash[ i ] >> 4 ];
        text[ i*2 + 1 ] = hexDigits[ hash[ i ] & 0x0F ];
    }
    text[ PolicyHashSize * 2 ] = '\0';
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "requireEncryption", m_requireEncryption ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "requireSignedTokens", m_requireSignedTokens ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "requireTokenPolicyHash", m_requireTokenPolicyHash ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ciphers", CORE::CString::Empty.Combine( m_ciphers, ',' ) ) && totalSuccess;
    if ( !m_deniedCiphers.empty() )
        totalSuccess = cfg.SetAttribute( "deniedCiphers", CORE::CString::Empty.Combine( m_deniedCiphers, ',' ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "allowedChannelTypes", CORE::CString::Empty.Combine( m_allowedChannelTypes, ',' ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayOnly", m_relayOnly ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "allowedAuthenticators", CORE::CString::Empty.Combine( m_allowedAuthenticators, ',' ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "statelessCookies", m_statelessCookies ) && totalSuccess;
    if ( m_allowPublicItems )
        totalSuccess = cfg.SetAttribute( "allowPublicItems", m_allowPublicItems ) && totalSuccess;
    if ( DRN_PUBLICPROTECTION_MAC != m_publicItemProtection )
        totalSuccess = cfg.SetAttribute( "publicItemProtection", "none" ) && totalSuccess;

    CORE::CDataNode* limitsNode = cfg.FindOrAddChild( "Limits" );
    if ( GUCEF_NULL == limitsNode )
        return false;
    totalSuccess = limitsNode->SetAttribute( "maxMessageSize", m_limits.m_maxMessageSize ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxPreAuthPacketSize", m_limits.m_maxPreAuthPacketSize ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxMessagesPerSecond", m_limits.m_maxMessagesPerSecond ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxBytesPerSecond", m_limits.m_maxBytesPerSecond ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "sustainedLimitSeconds", m_limits.m_sustainedLimitSeconds ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxPendingHandshakes", m_limits.m_maxPendingHandshakes ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxHandshakesPerAddressPerMinute", m_limits.m_maxHandshakesPerAddressPerMinute ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxFragmentGroups", m_limits.m_maxFragmentGroups ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxFragmentBytes", m_limits.m_maxFragmentBytes ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxGridKeys", m_limits.m_maxGridKeys ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxRelayRealms", m_limits.m_maxRelayRealms ) && totalSuccess;
    totalSuccess = limitsNode->SetAttribute( "maxSendBacklogBytes", m_limits.m_maxSendBacklogBytes ) && totalSuccess;

    CORE::CDataNode* anomaliesNode = cfg.FindOrAddChild( "Anomalies" );
    if ( GUCEF_NULL == anomaliesNode )
        return false;
    totalSuccess = anomaliesNode->SetAttribute( "clockDriftPercent", m_anomalies.m_clockDriftPercent ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "clockWindowMs", m_anomalies.m_clockWindowMs ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "clockSustainMs", m_anomalies.m_clockSustainMs ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "silenceMs", m_anomalies.m_silenceMs ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "burstPackets", m_anomalies.m_burstPackets ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "burstWindowMs", m_anomalies.m_burstWindowMs ) && totalSuccess;
    totalSuccess = anomaliesNode->SetAttribute( "floodPacketsPerSecond", m_anomalies.m_floodPacketsPerSecond ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSecurityPolicy::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_requireEncryption = cfg.GetAttributeValueOrChildValueByName( "requireEncryption" ).AsBool( m_requireEncryption, true );
    m_requireSignedTokens = cfg.GetAttributeValueOrChildValueByName( "requireSignedTokens" ).AsBool( m_requireSignedTokens, true );
    m_requireTokenPolicyHash = cfg.GetAttributeValueOrChildValueByName( "requireTokenPolicyHash" ).AsBool( m_requireTokenPolicyHash, true );
    const CORE::CVariant& cipherValue = cfg.GetAttributeValueOrChildValueByName( "ciphers" );
    if ( cipherValue.IsInitialized() )
    {
        // "!name" in the list denies the cipher; the list replaces the ciphers and the denied ones
        CORE::CString::StringVector names = ParseNameList( cipherValue.AsString( CORE::CString::Empty, true ) );
        m_ciphers.clear();
        m_deniedCiphers.clear();
        for ( UInt32 i=0; i<names.size(); ++i )
        {
            if ( '!' == names[ i ][ 0 ] )
            {
                CORE::CString denied = names[ i ].CutChars( 1, true ).Trim( true );
                if ( !denied.IsNULLOrEmpty() )
                    m_deniedCiphers.insert( denied );
            }
            else
                m_ciphers.push_back( names[ i ] );
        }
    }
    const CORE::CVariant& deniedValue = cfg.GetAttributeValueOrChildValueByName( "deniedCiphers" );
    if ( deniedValue.IsInitialized() )
    {
        CORE::CString::StringSet denied = ParseNameSet( deniedValue.AsString( CORE::CString::Empty, true ) );
        m_deniedCiphers.insert( denied.begin(), denied.end() );
    }
    const CORE::CVariant& channelTypesValue = cfg.GetAttributeValueOrChildValueByName( "allowedChannelTypes" );
    if ( channelTypesValue.IsInitialized() )
        m_allowedChannelTypes = ParseNameSet( channelTypesValue.AsString( CORE::CString::Empty, true ) );
    m_relayOnly = cfg.GetAttributeValueOrChildValueByName( "relayOnly" ).AsBool( m_relayOnly, true );
    const CORE::CVariant& authenticatorsValue = cfg.GetAttributeValueOrChildValueByName( "allowedAuthenticators" );
    if ( authenticatorsValue.IsInitialized() )
        m_allowedAuthenticators = ParseNameSet( authenticatorsValue.AsString( CORE::CString::Empty, true ) );
    m_statelessCookies = cfg.GetAttributeValueOrChildValueByName( "statelessCookies" ).AsBool( m_statelessCookies, true );
    m_allowPublicItems = cfg.GetAttributeValueOrChildValueByName( "allowPublicItems" ).AsBool( m_allowPublicItems, true );
    CORE::CString publicProtection = cfg.GetAttributeValueOrChildValueByName( "publicItemProtection" ).AsString( DRN_PUBLICPROTECTION_MAC == m_publicItemProtection ? "mac" : "none", true ).Lowercase();
    m_publicItemProtection = publicProtection == "none" ? DRN_PUBLICPROTECTION_NONE : DRN_PUBLICPROTECTION_MAC;

    const CORE::CDataNode* limitsNode = cfg.FindChild( "Limits" );
    if ( GUCEF_NULL != limitsNode )
    {
        m_limits.m_maxMessageSize = limitsNode->GetAttributeValueOrChildValueByName( "maxMessageSize" ).AsUInt32( m_limits.m_maxMessageSize, true );
        m_limits.m_maxPreAuthPacketSize = limitsNode->GetAttributeValueOrChildValueByName( "maxPreAuthPacketSize" ).AsUInt32( m_limits.m_maxPreAuthPacketSize, true );
        m_limits.m_maxMessagesPerSecond = limitsNode->GetAttributeValueOrChildValueByName( "maxMessagesPerSecond" ).AsUInt32( m_limits.m_maxMessagesPerSecond, true );
        m_limits.m_maxBytesPerSecond = limitsNode->GetAttributeValueOrChildValueByName( "maxBytesPerSecond" ).AsUInt32( m_limits.m_maxBytesPerSecond, true );
        m_limits.m_sustainedLimitSeconds = limitsNode->GetAttributeValueOrChildValueByName( "sustainedLimitSeconds" ).AsUInt32( m_limits.m_sustainedLimitSeconds, true );
        m_limits.m_maxPendingHandshakes = limitsNode->GetAttributeValueOrChildValueByName( "maxPendingHandshakes" ).AsUInt32( m_limits.m_maxPendingHandshakes, true );
        m_limits.m_maxHandshakesPerAddressPerMinute = limitsNode->GetAttributeValueOrChildValueByName( "maxHandshakesPerAddressPerMinute" ).AsUInt32( m_limits.m_maxHandshakesPerAddressPerMinute, true );
        m_limits.m_maxFragmentGroups = limitsNode->GetAttributeValueOrChildValueByName( "maxFragmentGroups" ).AsUInt32( m_limits.m_maxFragmentGroups, true );
        m_limits.m_maxFragmentBytes = limitsNode->GetAttributeValueOrChildValueByName( "maxFragmentBytes" ).AsUInt32( m_limits.m_maxFragmentBytes, true );
        m_limits.m_maxGridKeys = limitsNode->GetAttributeValueOrChildValueByName( "maxGridKeys" ).AsUInt32( m_limits.m_maxGridKeys, true );
        m_limits.m_maxRelayRealms = limitsNode->GetAttributeValueOrChildValueByName( "maxRelayRealms" ).AsUInt32( m_limits.m_maxRelayRealms, true );
        m_limits.m_maxSendBacklogBytes = limitsNode->GetAttributeValueOrChildValueByName( "maxSendBacklogBytes" ).AsUInt32( m_limits.m_maxSendBacklogBytes, true );
    }

    const CORE::CDataNode* anomaliesNode = cfg.FindChild( "Anomalies" );
    if ( GUCEF_NULL != anomaliesNode )
    {
        m_anomalies.m_clockDriftPercent = anomaliesNode->GetAttributeValueOrChildValueByName( "clockDriftPercent" ).AsUInt32( m_anomalies.m_clockDriftPercent, true );
        m_anomalies.m_clockWindowMs = anomaliesNode->GetAttributeValueOrChildValueByName( "clockWindowMs" ).AsUInt32( m_anomalies.m_clockWindowMs, true );
        m_anomalies.m_clockSustainMs = anomaliesNode->GetAttributeValueOrChildValueByName( "clockSustainMs" ).AsUInt32( m_anomalies.m_clockSustainMs, true );
        m_anomalies.m_silenceMs = anomaliesNode->GetAttributeValueOrChildValueByName( "silenceMs" ).AsUInt32( m_anomalies.m_silenceMs, true );
        m_anomalies.m_burstPackets = anomaliesNode->GetAttributeValueOrChildValueByName( "burstPackets" ).AsUInt32( m_anomalies.m_burstPackets, true );
        m_anomalies.m_burstWindowMs = anomaliesNode->GetAttributeValueOrChildValueByName( "burstWindowMs" ).AsUInt32( m_anomalies.m_burstWindowMs, true );
        m_anomalies.m_floodPacketsPerSecond = anomaliesNode->GetAttributeValueOrChildValueByName( "floodPacketsPerSecond" ).AsUInt32( m_anomalies.m_floodPacketsPerSecond, true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNSecurityPolicy::GetClassTypeName( void ) const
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

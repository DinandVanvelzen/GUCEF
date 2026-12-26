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

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#define GUCEF_DRN_CDRNSECURITYPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a peer may cost a node: the limits of a CDRNSecurityPolicy. 0 means "no limit" unless noted otherwise.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPolicyLimits
{
    public:

    /** Enough for messages of 8 KB on a path of 100 Mbit and a round trip of 200 ms. An empty one takes less than 1 KB */
    static const UInt32 DefaultMaxFragmentGroups = 512;

    /** The default of nodes with a minor version before DRN_PROTOCOL_MINOR_LINK_FEATURES. The policy hash is the same with both defaults */
    static const UInt32 OldDefaultMaxFragmentGroups = 64;

    UInt32 m_maxMessageSize;                      /**< largest message sent or received, default 16 MB */
    UInt32 m_maxPreAuthPacketSize;                /**< largest packet a stream channel takes before the link is operational, default 16 KB */
    UInt32 m_maxMessagesPerSecond;                /**< received per peer, default 20000 */
    UInt32 m_maxBytesPerSecond;                   /**< received per peer, default 64 MB */
    UInt32 m_sustainedLimitSeconds;               /**< a peer over a receive limit in this many consecutive seconds is closed, default 5 */
    UInt32 m_maxPendingHandshakes;                /**< accepted links still in their handshake, per node, default 256 */
    UInt32 m_maxHandshakesPerAddressPerMinute;    /**< accepted channels per remote address per minute, default 120 */
    UInt32 m_maxFragmentGroups;                   /**< messages being joined from fragments at once, per link, default DefaultMaxFragmentGroups. A peer that speaks an older minor of the protocol than DRN_PROTOCOL_MINOR_LINK_FEATURES has 64 in place of the default */
    UInt32 m_maxFragmentBytes;                    /**< total size of the messages being joined, per link, default 32 MB */
    UInt32 m_maxGridKeys;                         /**< keys of a data grid taken from another member, per grid, default 65536 */
    UInt32 m_maxRelayRealms;                      /**< realms the relay service of the node keeps at once, default 1024 */
    UInt32 m_maxSendBacklogBytes;                 /**< a link of this node with more than this waiting to go out or to be acknowledged closes, default 64 MB, 0 = no limit. Not in the policy hash: the nodes can differ. See CDRNLinkSettings::maxSendBacklogBytes */

    CDRNPolicyLimits( void );

    /**
     *  Messages in fragments that a peer with the same policy hash takes at once
     *  @param peerHasLinkFeatures both sides speak DRN_PROTOCOL_MINOR_LINK_FEATURES
     */
    UInt32 GetPeerFragmentGroups( bool peerHasLinkFeatures ) const;

    bool operator==( const CDRNPolicyLimits& other ) const;
    bool operator!=( const CDRNPolicyLimits& other ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  When a link reports a peer's behaviour as an anomaly. DRN reports, the game decides. 0 switches a check off.
 */
class GUCEF_DRN_EXPORT_CPP CDRNAnomalyThresholds
{
    public:

    UInt32 m_clockDriftPercent;           /**< the peer's clock running this much faster or slower than ours, default 5 */
    UInt32 m_clockWindowMs;               /**< the drift is measured per window of this length, default 2000 */
    UInt32 m_clockSustainMs;              /**< ... and reported once it lasted this long, default 6000 */
    UInt32 m_silenceMs;                   /**< nothing from the peer for this long ... default 1000 */
    UInt32 m_burstPackets;                /**< ... followed by this many packets ... default 16 */
    UInt32 m_burstWindowMs;               /**< ... within this time is a burst after silence (a lag switch), default 100 */
    UInt32 m_floodPacketsPerSecond;       /**< more packets than this in one second is a flood, default 10000 */

    CDRNAnomalyThresholds( void );

    bool operator==( const CDRNAnomalyThresholds& other ) const;
    bool operator!=( const CDRNAnomalyThresholds& other ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  The security a game demands of its network traffic, section "DRNSecurityPolicy" of a config.
 *
 *  Set by the game, in code or in the game's config, in CDRNNodeSettings (links: limits, channel types,
 *  authenticators, encryption) and CDRNSessionSettings (the session: relay only, encryption, who may join over what).
 *  It is never a player setting. Every node of a game uses the same policy: GetPolicyHash() identifies it and the
 *  handshake refuses a peer whose policy hash differs.
 *
 *  requireEncryption is true by default: links are encrypted (handshake 2, CDRNPacketProtection) and a node without
 *  key agreement ("x25519") or any of the ciphers refuses to start (CanBeHonoured()). With requireEncryption false
 *  links are still encrypted when both sides can; an empty cipher list makes them plain.
 *
 *  Ciphers: 'ciphers' names the ciphers links may use, most wanted first. "*" in it stands for every other cipher
 *  packet protection can use (CDRNCrypto::GetUsableCiphers(), in the order of their codecs' priority), at that place
 *  in the order. 'deniedCiphers' is applied after that: a denied cipher is never used, whether named or through "*".
 *  In a config both are attribute "ciphers" (a denied one as "!name") and "deniedCiphers". Whatever the names, only
 *  ciphers whose codec packet protection can use are offered (CDRNCrypto::CipherCapabilities). The accepting side
 *  of a link takes the first of its ciphers that the other side offers; both have the same policy (the policy hash),
 *  so they differ only in the codecs "*" finds on each.
 */
class GUCEF_DRN_EXPORT_CPP CDRNSecurityPolicy : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    /** Size of the policy hash, SHA-256 */
    static const UInt32 PolicyHashSize = 32;

    bool m_requireEncryption;                     /**< every packet protected, default true; see the class description */
    bool m_requireSignedTokens;                   /**< token authenticators take only tokens signed by the issuer (ed25519), default false */
    bool m_requireTokenPolicyHash;                /**< tokens must carry the hash of this policy (a token with another hash is always refused), default false */
    CORE::CString::StringVector m_ciphers;        /**< the ciphers acceptable for packet protection, most wanted first; "*" for any other usable one */
    CORE::CString::StringSet m_deniedCiphers;     /**< ciphers never used, also not through "*" */
    CORE::CString::StringSet m_allowedChannelTypes;   /**< channel types links may use, empty = all */
    bool m_relayOnly;                             /**< members' own addresses are never revealed: only relay endpoints are passed on */
    CORE::CString::StringSet m_allowedAuthenticators; /**< authenticator types links may use, empty = all */
    bool m_statelessCookies;                      /**< a UDP listener answers an unknown address with a cookie before it keeps any state, default true */
    bool m_allowPublicItems;                      /**< items and RPC methods may be PUBLIC; without it everything is sealed and MAC / PLAIN packets are refused, default false */
    TDRNPublicItemProtection m_publicItemProtection;  /**< how PUBLIC messages travel when allowPublicItems, default DRN_PUBLICPROTECTION_MAC */
    CDRNPolicyLimits m_limits;
    CDRNAnomalyThresholds m_anomalies;

    CDRNSecurityPolicy( void );
    CDRNSecurityPolicy( const CDRNSecurityPolicy& src );
    virtual ~CDRNSecurityPolicy();
    CDRNSecurityPolicy& operator=( const CDRNSecurityPolicy& src );

    /**
     *  Proposes the receive limits for links on which a peer sends up to this many bytes per second, for example
     *  bulk transfers over a fast line: sets limits.maxBytesPerSecond to it and a quarter more (a sender stays a tenth
     *  below the limits of its peer), limits.maxMessagesPerSecond to what that is in messages the size of a datagram (at least the default), and the flood threshold, unless it is off, to
     *  twice that (at least the default). The result depends on the rate only.
     *
     *  This changes the policy and with it its hash: every node of the application has to hold the same policy, so
     *  call it with the same rate wherever the policy is made, whatever machinery a node uses. Nothing calls it by
     *  itself.
     *  @return false for a rate of 0, which would take the limits away: nothing changes then
     */
    bool SetLimitsForReceiveRate( UInt32 bytesPerSecond );

    bool operator==( const CDRNSecurityPolicy& other ) const;
    bool operator!=( const CDRNSecurityPolicy& other ) const;

    /**
     *  Whether this policy is weaker than a minimum: it does not require what the minimum requires (encryption,
     *  signed tokens, token policy hashes, relay only, stateless cookies), allows a cipher, channel type or
     *  authenticator the minimum does not (an empty set allows any), or has a limit above the minimum's (0 is no
     *  limit; a limit of 0 in the minimum is none). The anomaly thresholds are reports, not protection: not compared.
     *  @param why receives what is weaker
     */
    bool IsWeakerThan( const CDRNSecurityPolicy& minimum, CORE::CString& why ) const;

    /** True if links may use the channel type */
    bool IsChannelTypeAllowed( const CORE::CString& channelType ) const;

    /** True if links may use the authenticator type */
    bool IsAuthenticatorAllowed( const CORE::CString& authenticatorType ) const;

    /** True if the endpoint may be used and passed on under this policy (its channel type, relay only) */
    bool IsEndpointAllowed( const CDRNEndpoint& endpoint ) const;

    /**
     *  Whether this node can live up to the policy. False, with the reason, when the policy requires something DRN
     *  does not have, for example encryption while there is no packet protection.
     */
    bool CanBeHonoured( CORE::CString& whyNot ) const;

    /**
     *  The packet kind the messages of an item of this protection class use on a lane of a protected link:
     *  CONFIDENTIAL (or allowPublicItems false) AEAD; PUBLIC MAC, or PLAIN on lane 3 with publicItemProtection none
     */
    TDRNPacketKind ResolvePacketKind( TDRNProtectionClass protectionClass, UInt8 lane ) const;

    static const char* ProtectionClassToString( TDRNProtectionClass protectionClass );
    static TDRNProtectionClass StringToProtectionClass( const CORE::CString& text, TDRNProtectionClass defaultClass );

    /** Whether DRN can protect packets with one of the ciphers: key agreement and a cipher codec are there */
    bool IsPacketProtectionAvailable( void ) const;

    /** "*" in the cipher list: any other cipher packet protection can use */
    static const CORE::CString AnyCipher;

    /**
     *  The ciphers links offer and accept, most wanted first, lowercase, each once: the named ones and those "*"
     *  stands for, without the denied ones, of those packet protection has a codec for
     */
    CORE::CString::StringVector GetEffectiveCiphers( void ) const;

    /** Whether the policy allows the cipher by name: named or covered by "*", and not denied. Codecs are not looked at */
    bool IsCipherAllowed( const CORE::CString& cipher ) const;

    /**
     *  The canonical encoding the policy hash is taken over: every field in a fixed order, names lowercased, the
     *  sets sorted. Two policies with the same meaning have the same encoding.
     */
    void GetCanonicalEncoding( CORE::CDynamicBuffer& encoding ) const;

    /** SHA-256 over the canonical encoding, hash must hold PolicyHashSize bytes */
    void GetPolicyHash( UInt8* hash ) const;

    /** The policy hash as 64 lowercase hex characters */
    CORE::CString GetPolicyHashString( void ) const;

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

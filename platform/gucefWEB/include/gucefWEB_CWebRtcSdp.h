/*
 *  gucefWEB: GUCEF module providing WEB application functionality
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_WEB_CWEBRTCSDP_H
#define GUCEF_WEB_CWEBRTCSDP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_WEB_MACROS_H
#include "gucefWEB_macros.h"
#define GUCEF_WEB_MACROS_H
#endif /* GUCEF_WEB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One media section (m=) of a session description, with the attributes WebRTC audio needs */
struct GUCEF_WEB_PUBLIC_CPP SWebRtcSdpMedia
{
    CORE::CString kind;                 /**< audio, video, application */
    UInt16 port;
    CORE::CString protocol;             /**< UDP/TLS/RTP/SAVPF */
    GUCEF::vector< UInt8 > payloadTypes;
    CORE::CString mid;
    CORE::CString direction;            /**< sendrecv, sendonly, recvonly, inactive; sendrecv when not stated */
    CORE::CString iceUfrag;
    CORE::CString icePwd;
    CORE::CString fingerprintAlgorithm; /**< sha-256 */
    CORE::CString fingerprint;
    CORE::CString setup;                /**< actpass, active, passive */
    bool rtcpMux;
    Int32 opusPayloadType;              /**< -1 when the section does not offer Opus */
    Int32 opusChannels;

    SWebRtcSdpMedia( void );
};

/** A session description as far as an endpoint for audio needs it */
struct GUCEF_WEB_PUBLIC_CPP SWebRtcSdp
{
    CORE::CString iceUfrag;             /**< session level, used by sections that have none of their own */
    CORE::CString icePwd;
    CORE::CString fingerprintAlgorithm;
    CORE::CString fingerprint;
    CORE::CString setup;
    bool iceLite;
    GUCEF::vector< SWebRtcSdpMedia > media;

    SWebRtcSdp( void );

    /** The credentials and fingerprint of a section: its own attributes, else those of the session */
    CORE::CString EffectiveUfrag( const SWebRtcSdpMedia& m ) const;
    CORE::CString EffectivePwd( const SWebRtcSdpMedia& m ) const;
    CORE::CString EffectiveFingerprint( const SWebRtcSdpMedia& m ) const;
    CORE::CString EffectiveFingerprintAlgorithm( const SWebRtcSdpMedia& m ) const;
    CORE::CString EffectiveSetup( const SWebRtcSdpMedia& m ) const;
};

/** What the local side puts in an answer */
struct GUCEF_WEB_PUBLIC_CPP SWebRtcAnswerSettings
{
    CORE::CString iceUfrag;
    CORE::CString icePwd;
    CORE::CString fingerprint;          /**< of the local certificate, SHA-256, "AB:CD:..." */
    CORE::CString address;              /**< IPv4 the peer reaches us at: the one host candidate */
    UInt16 port;
    CORE::CString setup;                /**< active: the local side starts the DTLS handshake */
    UInt64 sessionId;
    UInt32 sendSsrc;                    /**< 0: the local side sends no audio; else the RTP SSRC it sends with */
    CORE::CString cname;                /**< with sendSsrc: the canonical name of the source */
    CORE::CString streamId;             /**< with sendSsrc: the media stream id (a=msid) */
    CORE::CString trackId;              /**< with sendSsrc: the track id (a=msid) */

    SWebRtcAnswerSettings( void );
};

/**
 *  Reading and writing the session descriptions (RFC 8866 with the WebRTC attributes of RFC 8839 and 8842) of an
 *  ICE lite audio endpoint: it accepts the first audio section that offers Opus and rejects the rest (video, data).
 *  The direction of the answer follows from the offer and from whether the local side sends (sendSsrc): sendrecv,
 *  recvonly, sendonly or inactive. A sending answer names its media stream (a=msid) and source (a=ssrc), without
 *  which a browser has no stream to play.
 */
class GUCEF_WEB_PUBLIC_CPP CWebRtcSdp
{
    public:

    /** @return false when the text has no usable structure; unknown lines are skipped */
    static bool Parse( const CORE::CString& text, SWebRtcSdp& sdp );

    /**
     *  Builds the answer to an offer. @param audioIndex receives the index of the accepted section.
     *  @return false when the offer has no audio section with Opus
     */
    static bool BuildAnswer( const SWebRtcSdp& offer, const SWebRtcAnswerSettings& local, CORE::CString& answer, UInt32& audioIndex );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CWEBRTCSDP_H ? */

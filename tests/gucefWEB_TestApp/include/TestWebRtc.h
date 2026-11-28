/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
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

#ifndef GUCEF_WEB_TESTAPP_TESTWEBRTC_H
#define GUCEF_WEB_TESTAPP_TESTWEBRTC_H

/**
 *  Tests the WebRTC audio receiver:
 *  - the primitives against published vectors (AES-128, HMAC-SHA1, CRC-32)
 *  - STUN connectivity checks (a request built by an independent implementation)
 *  - SDP offer parsing and the answer
 *  - SRTP: protection, tampering, replay, rollover of the sequence number
 *  - the DTLS-SRTP handshake between two endpoints, and a refused fingerprint
 *  - a call over UDP: a simulated browser sends the connectivity checks, does the handshake and sends Opus packets
 *  The DTLS tests need OpenSSL 3 and are reported as skipped without it.
 */
void
PerformWebRtcTests( void );

#endif /* GUCEF_WEB_TESTAPP_TESTWEBRTC_H ? */

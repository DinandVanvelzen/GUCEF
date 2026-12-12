/*
 *  devicecontrolpluginRUSSOUND: Device control backend for Russound CAM6.6 multi-zone controllers (RNET)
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

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_MACROS_H
#include "devicecontrolpluginRUSSOUND_macros.h"
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_MACROS_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace RUSSOUND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef std::vector< UInt8 > TRnetBytes;

/** One RNET message with its body unescaped; ids are zero based as on the wire */
class GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_EXPORT_CPP CRnetFrame
{
    public:

    UInt8 targetController;
    UInt8 targetZone;
    UInt8 targetKeypad;
    UInt8 sourceController;
    UInt8 sourceZone;
    UInt8 sourceKeypad;
    UInt8 messageType;
    TRnetBytes body;

    CRnetFrame( void );
};

/** What a zone status message of the controller says; only the fields of 'kind' are set */
class GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_EXPORT_CPP CRnetZoneUpdate
{
    public:

    enum EKind
    {
        KIND_NONE = 0   ,
        KIND_ZONE_INFO  ,       /**< power, source, volume, bass, treble, loudness and balance */
        KIND_POWER      ,
        KIND_SOURCE     ,
        KIND_VOLUME     ,
        KIND_PARAMETER          /**< one user parameter: see the PARAMETER_ ids */
    };

    static const UInt8 PARAMETER_BASS = 0;
    static const UInt8 PARAMETER_TREBLE = 1;
    static const UInt8 PARAMETER_LOUDNESS = 2;
    static const UInt8 PARAMETER_BALANCE = 3;

    EKind kind;
    UInt8 controller;           /**< 0 based */
    UInt8 zone;                 /**< 0 based */
    bool power;
    UInt8 source;               /**< 0 based */
    UInt8 volume;               /**< 0..50 */
    UInt8 bass;                 /**< 0..20, 10 is flat */
    UInt8 treble;               /**< 0..20, 10 is flat */
    bool loudness;
    UInt8 balance;              /**< 0..20, 10 is center */
    UInt8 parameterId;
    UInt8 parameterValue;

    CRnetZoneUpdate( void );
};

/**
 *  The RNET serial protocol of Russound controllers (CAM6.6, CAV6.6, CAA66, CAS44, ...), as it goes over the serial
 *  port or a transparent serial-to-TCP bridge. Facts about the protocol, as given by the Russound document "RNET
 *  Protocol & Specifications, RS-232 Communication v1.00.01" and as implemented by the open source RNET-Pi proxy
 *  (zachcheatham/rnet-pi), which agree:
 *
 *  - 19200 baud, 8 data bits, no parity, 1 stop bit, no flow control
 *  - a message is 0xF0, target controller, target zone, target keypad, source controller, source zone, source keypad,
 *    message type, the body, the checksum and 0xF7. Controller and zone ids are zero based; target keypad 0x7F
 *    addresses the controller itself. 0x70 is the keypad id advised for external control: a controller does not ask
 *    for handshakes of a sender that uses it
 *  - message types: 0x00 set data, 0x01 request data, 0x02 handshake, 0x05 event
 *  - a body byte above 0x7F goes as 0xF1 followed by its bitwise inverse, so 0xF0, 0xF1 and 0xF7 occur in a message
 *    only as framing and escape
 *  - the checksum is the sum of all bytes before it (as sent, escapes included, the 0xF0 too) plus the count of
 *    those bytes, AND 0x7F
 *  - the volume is 0x00..0x32 (0..50) on the wire, displayed on the controller as 0..100 in steps of 2
 *  - bass, treble and balance are 0x00..0x14 (0..20) with 0x0A as flat or center
 *  - an event body is: target path length and path, source path length and path, 16 bit little endian event id,
 *    timestamp and data, one priority byte. Power is event 0xDC (timestamp 0/1, data zone), volume event 0xDE
 *    (timestamp volume, data zone), source select event 0xC1 (data source, the zone as source zone id), all with
 *    target path 0x02 0x00 (power, volume) or 0x00 0x00 (source) and priority 1
 *  - a request for the info of a zone is a request data message with target path 0x02 0x00 <zone> 0x07 and an empty
 *    source path; a request for one value uses 0x06 power, 0x02 source or 0x01 volume as last path byte; a user
 *    parameter has the path 0x02 0x00 <zone> 0x00 <parameter>
 *  - the controller answers, and tells a change made at a keypad, with a set data message: target path length and
 *    path (empty), the source path 0x02 0x00 <zone> <what>, packet number, packet count and data length (16 bit
 *    little endian) and the data. The zone info data is power, source, volume, bass, treble, loudness, balance
 *  - the protocol has no mute state; the only mute is a keypad event that toggles it
 *
 *  Everything here is free of I/O, so it is tested on its own.
 */
class GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_EXPORT_CPP CRnetProtocol
{
    public:

    static const UInt8 StartByte = 0xF0;
    static const UInt8 EndByte = 0xF7;
    static const UInt8 InvertByte = 0xF1;

    static const UInt8 MessageSetData = 0x00;
    static const UInt8 MessageRequestData = 0x01;
    static const UInt8 MessageHandshake = 0x02;
    static const UInt8 MessageEvent = 0x05;

    static const UInt8 KeypadController = 0x7F;     /**< target keypad id of the controller itself */
    static const UInt8 KeypadExternal = 0x70;       /**< source keypad id of external control */

    static const UInt8 MaxVolume = 50;
    static const UInt8 MaxTone = 20;
    static const size_t MaxFrameBytes = 256;

    /** (sum of the bytes + their count) AND 0x7F */
    static UInt8 Checksum( const UInt8* data, size_t size );

    /** The whole message as sent: header, escaped body, checksum and end byte */
    static void BuildFrame( const CRnetFrame& frame, TRnetBytes& wire );

    /** Message from external control to a controller, ready to be filled in */
    static CRnetFrame NewFrame( UInt8 controller, UInt8 messageType );

    static void BuildSetPower( UInt8 controller, UInt8 zone, bool on, TRnetBytes& wire );

    /** @param volume 0..50 */
    static void BuildSetVolume( UInt8 controller, UInt8 zone, UInt8 volume, TRnetBytes& wire );

    static void BuildSetSource( UInt8 controller, UInt8 zone, UInt8 source, TRnetBytes& wire );

    /** Asks for power, source, volume, bass, treble, loudness and balance of the zone */
    static void BuildRequestZoneInfo( UInt8 controller, UInt8 zone, TRnetBytes& wire );

    /** Whether a message of the controller is a zone status, and what it says. False for anything else, or a malformed one */
    static bool InterpretZoneData( const CRnetFrame& frame, CRnetZoneUpdate& update );
};

/*-------------------------------------------------------------------------*/

/** Cuts the bytes of a stream into messages: skips what is between messages, drops what is damaged */
class GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_EXPORT_CPP CRnetFrameParser
{
    public:

    CRnetFrameParser( void );

    /** Takes bytes as they arrive; appends the messages that completed with a valid checksum to 'frames' */
    void Feed( const void* data, size_t size, std::vector< CRnetFrame >& frames );

    void Reset( void );

    /** Messages dropped: bad checksum, truncated by a new start byte, too long, too short or a bad escape */
    UInt32 GetMalformedCount( void ) const;

    /** Bytes skipped outside of messages */
    UInt32 GetSkippedByteCount( void ) const;

    private:

    bool Finish( std::vector< CRnetFrame >& frames );

    TRnetBytes m_raw;
    bool m_inFrame;
    UInt32 m_malformed;
    UInt32 m_skipped;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RUSSOUND */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H ? */

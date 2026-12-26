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

#ifndef GUCEF_DRN_CDRNMESSAGEREPEATER_H
#define GUCEF_DRN_CDRNMESSAGEREPEATER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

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
 *  Repeats small unreliable messages in the packets that follow, so that a lost one costs a send interval and not a round
 *  trip, and drops the copies at the other side. The sending half of a link has one for what it sends, the receiving half
 *  one for what arrives. Only between nodes that both announced DRN_FEATURE_REPEAT.
 *
 *  A copy travels as the payload of the message DRN_LINK_REPEAT:
 *
 *      varint packetSequence, u8 index, u8 lane, u8 class, varint opcode, bytes
 *
 *  packetSequence is the packet that carried the message first, and index its number among the repeated messages of it.
 *
 *  This form sends no copies: every message goes out once.
 */
class GUCEF_DRN_EXPORT_CPP CDRNMessageRepeater
{
    public:

    /** A larger payload is not repeated */
    static const UInt32 DefaultMaxPayload = 128;

    CDRNMessageRepeater( void );

    ~CDRNMessageRepeater();

    /**
     *  @param copies in how many later packets a message is repeated, 0 = none
     *  @param maxPayload the largest payload that is repeated
     */
    void Reset( UInt32 copies, UInt32 maxPayload );

    // sending

    /**
     *  A message that may be repeated left for the first time; it is copied
     *  @param packetSequence of the packet it left in
     */
    void OnSent( UInt32 packetSequence, const CDRNMessageView& message );

    /**
     *  Writes the payload of the next DRN_LINK_REPEAT for the packet that is being built, the newest message first
     *  @param packetSequence of that packet: a message is not repeated in its own packet and at most once per packet
     *  @return false when nothing that fits is left for it: nothing was written
     */
    bool WriteNext( UInt32 packetSequence, UInt32 maxBytes, CDRNWireWriter& writer );

    // receiving

    /** A packet arrived: its messages are known, copies of them are dropped */
    void OnPacketReceived( UInt32 packetSequence );

    /**
     *  Reads the payload of a DRN_LINK_REPEAT
     *  @param isNew false: it is a copy of a message that was delivered
     *  @param message its payload points into the memory of the reader
     *  @return false for anything that is not well-formed
     */
    bool Read( CDRNWireReader& reader, bool& isNew, CDRNMessageView& message );

    private:

    /** What is known of a packet of the peer, by its sequence */
    class CKnownPacket
    {
        public:
        UInt32 sequence;
        bool received;
        UInt32 repeatedBits;            /**< by index: a copy was delivered */

        CKnownPacket( void );
    };

    static const UInt32 KnownPacketCount = 256;
    static const UInt32 MaxMessagesPerPacket = 32;

    CDRNMessageRepeater( const CDRNMessageRepeater& src );
    CDRNMessageRepeater& operator=( const CDRNMessageRepeater& src );

    CKnownPacket& GetKnownPacket( UInt32 sequence );

    UInt32 m_copies;
    UInt32 m_maxPayload;
    CKnownPacket m_known[ KnownPacketCount ];
    UInt32 m_newest;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMESSAGEREPEATER_H ? */

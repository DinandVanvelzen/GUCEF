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

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#define GUCEF_DRN_CDRNACKRANGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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
 *  Which packets arrived: at most MaxRanges ranges of sequences, the newest first, as the message DRN_LINK_ACK_RANGES
 *  carries them. The same class describes the deltas of a grid that arrived.
 *
 *  On the wire:
 *
 *      varint newest, varint ackDelayUs, varint plainReceived, varint count (1..32), ( varint gap, varint length )*
 *
 *  gap is the number of sequences missing between a range and the newer one before it: 0 for the first range, which
 *  starts at newest, and at least 1 for the others. length is the number of sequences in the range, at least 1.
 *
 *  Sequences wrap at 2^32 and 0 is never sent, so that a run over the wrap makes two ranges. An object covers less than
 *  MaxSpan sequences. It has a fixed size and never allocates.
 */
class GUCEF_DRN_EXPORT_CPP CDRNAckRanges
{
    public:

    static const UInt32 MaxRanges = 32;

    /** From the newest to the oldest sequence of an object, including both */
    static const UInt32 MaxSpan = 65536;

    /** Sequences that arrived without one missing: newest, newest - 1, ... newest - ( length - 1 ) */
    class GUCEF_DRN_EXPORT_CPP CRange
    {
        public:
        UInt32 newest;
        UInt32 length;

        CRange( void );
        CRange( UInt32 newestSequence, UInt32 rangeLength );
        UInt32 GetOldest( void ) const;
    };

    CDRNAckRanges( void );

    void Clear( void );

    bool IsEmpty( void ) const;

    /**
     *  Notes the arrival of one sequence, in any order; keeps the newest MaxRanges ranges
     *  @return false when it was noted before, or is older than what the object can hold
     */
    bool Insert( UInt32 sequence );

    /**
     *  Adds a range older than all there are, with at least one sequence missing in between
     *  @return false when it does not fit or has the sequence 0 in it, the object is unchanged then
     */
    bool AddOlderRange( UInt32 newest, UInt32 length );

    /**
     *  What the header of a packet acknowledges (CDRNPacketHeader): the only acknowledgement of nodes without
     *  DRN_FEATURE_ACK_RANGES. Replaces what is there; empty for ackSequence 0
     */
    void SetFromHeader( UInt32 ackSequence, UInt32 ackBits );

    /** The header fields for what the object holds: the newest sequence and the 32 before it */
    void GetForHeader( UInt32& ackSequence, UInt32& ackBits ) const;

    /** True when the header fields of a packet do not say everything the object holds */
    bool ExceedsHeader( void ) const;

    bool Contains( UInt32 sequence ) const;

    /** The newest sequence, 0 when empty */
    UInt32 GetNewest( void ) const;

    UInt32 GetRangeCount( void ) const;

    /** @param index below GetRangeCount(), 0 is the newest range */
    const CRange& GetRange( UInt32 index ) const;

    /** Microseconds the newest packet waited at the receiver before this acknowledgement left */
    void SetAckDelay( UInt32 ackDelayUs );
    UInt32 GetAckDelay( void ) const;

    /** How many packets of kind DRN_PACKETKIND_PLAIN arrived in all: they acknowledge nothing and are counted only */
    void SetPlainReceived( UInt32 plainReceived );
    UInt32 GetPlainReceived( void ) const;

    /** @return false when empty: nothing is written */
    bool Write( CDRNWireWriter& writer ) const;

    /** @return false for anything that is not well-formed: the object is empty then */
    bool Read( CDRNWireReader& reader );

    /** The bytes Write() takes */
    UInt32 GetEncodedSize( void ) const;

    private:

    CRange m_ranges[ MaxRanges ];
    UInt32 m_rangeCount;
    UInt32 m_ackDelayUs;
    UInt32 m_plainReceived;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

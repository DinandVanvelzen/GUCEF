/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H
#include "FuzzDRNAckRangesTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

void
CheckRanges( const DRN::CDRNAckRanges& ranges )
{
    if ( ranges.GetRangeCount() > DRN::CDRNAckRanges::MaxRanges )
        CFuzzDRNReport::Fail( "ackranges: more ranges than there is room for" );
    if ( ranges.IsEmpty() )
        return;
    for ( UInt32 i=0; i<ranges.GetRangeCount(); ++i )
    {
        const DRN::CDRNAckRanges::CRange& range = ranges.GetRange( i );
        if ( 0 == range.length || range.length > DRN::CDRNAckRanges::MaxSpan )
            CFuzzDRNReport::Fail( "ackranges: a range of an impossible length" );
        if ( !ranges.Contains( range.newest ) || !ranges.Contains( range.GetOldest() ) )
            CFuzzDRNReport::Fail( "ackranges: a range is not contained" );
        if ( i > 0 && (Int32) ( ranges.GetRange( i-1 ).GetOldest() - range.newest ) < 2 )
            CFuzzDRNReport::Fail( "ackranges: ranges out of order or touching" );
    }
    if ( ranges.GetNewest() - ranges.GetRange( ranges.GetRangeCount()-1 ).GetOldest() >= DRN::CDRNAckRanges::MaxSpan )
        CFuzzDRNReport::Fail( "ackranges: the ranges span more than the maximum" );
}

/*-------------------------------------------------------------------------*/

void
CheckRoundTrip( const DRN::CDRNAckRanges& ranges )
{
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    if ( !ranges.Write( writer ) )
    {
        if ( !ranges.IsEmpty() )
            CFuzzDRNReport::Fail( "ackranges: ranges cannot be written" );
        return;
    }
    if ( writer.GetOffset() != ranges.GetEncodedSize() )
        CFuzzDRNReport::Fail( "ackranges: the encoded size is wrong" );
    DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
    DRN::CDRNAckRanges again;
    if ( !again.Read( reader ) || again.GetRangeCount() != ranges.GetRangeCount() || again.GetNewest() != ranges.GetNewest() )
        CFuzzDRNReport::Fail( "ackranges: what was written does not read back" );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CFuzzDRNAckRangesTarget::CFuzzDRNAckRangesTarget( void )
    : CFuzzDRNTarget( "ackranges", "acknowledgement ranges as received, and noting the sequences that arrive" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNAckRangesTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNInput input( data, size );
    UInt32 encodedSize = 0;
    const UInt8* encoded = input.ReadBlock( encodedSize );

    DRN::CDRNWireReader reader( encoded, encodedSize );
    DRN::CDRNAckRanges ranges;
    if ( ranges.Read( reader ) )
    {
        CheckRanges( ranges );
        CheckRoundTrip( ranges );
    }
    else
    if ( !ranges.IsEmpty() )
    {
        CFuzzDRNReport::Fail( "ackranges: refused data left ranges behind" );
    }

    // what the receiver of packets does with their sequences
    UInt32 sequence = ranges.GetNewest();
    for ( UInt32 i=0; i<256 && !input.IsAtEnd(); ++i )
    {
        UInt8 operation = input.ReadByte();
        if ( 0 == ( operation & 3 ) )
        {
            sequence += (UInt32) (Int32) (signed char) input.ReadByte();
            ranges.Insert( sequence );
            if ( 0 != sequence && ranges.GetNewest() == sequence && !ranges.Contains( sequence ) )
                CFuzzDRNReport::Fail( "ackranges: the newest sequence is not contained" );
        }
        else
        if ( 1 == ( operation & 3 ) )
        {
            sequence = input.ReadUInt32();
            ranges.Insert( sequence );
        }
        else
        if ( 2 == ( operation & 3 ) )
        {
            UInt32 newest = input.ReadUInt32();
            ranges.AddOlderRange( newest, input.ReadUInt32() );
        }
        else
        {
            UInt32 ackSequence = input.ReadUInt32();
            ranges.SetFromHeader( ackSequence, input.ReadUInt32() );
        }
        CheckRanges( ranges );
    }
    CheckRoundTrip( ranges );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNAckRangesTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    DRN::CDRNAckRanges ranges;
    static const UInt32 sequences[] = { 1, 2, 3, 7, 9, 10, 100, 101, 40000 };
    for ( UInt32 i=0; i<sizeof( sequences )/sizeof( sequences[ 0 ] ); ++i )
        ranges.Insert( sequences[ i ] );
    ranges.SetAckDelay( 500 );
    ranges.SetPlainReceived( 3 );
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    ranges.Write( writer );
    CFuzzDRNOutput output;
    output.WriteBlock( buffer.GetConstBufferPtr(), writer.GetOffset() );
    output.WriteByte( 0 ); output.WriteByte( 1 );
    output.WriteByte( 3 ); output.WriteUInt32( 1000 ); output.WriteUInt32( 0xF0F0 );
    output.WriteByte( 2 ); output.WriteUInt32( 900 ); output.WriteUInt32( 20 );
    seeds.Add( "ranges", output );
}

}; /* namespace DRNFUZZ */

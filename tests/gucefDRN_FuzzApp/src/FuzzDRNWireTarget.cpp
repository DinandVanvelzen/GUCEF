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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H
#include "FuzzDRNWireTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

static const UInt32 WireOperationCount = 15;

/*-------------------------------------------------------------------------*/

CFuzzDRNWireTarget::CFuzzDRNWireTarget( void )
    : CFuzzDRNTarget( "wire", "the reader of the fields all messages are made of" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWireTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNInput input( data, size );
    UInt32 operationCount = input.ReadByte();
    UInt32 operationsSize = 0;
    UInt8 operations[ 256 ];
    for ( UInt32 i=0; i<operationCount; ++i )
        operations[ operationsSize++ ] = input.ReadByte();
    UInt32 bodySize = 0;
    const UInt8* body = input.ReadRest( bodySize );

    DRN::CDRNWireReader reader( body, bodySize );
    for ( UInt32 i=0; i<operationsSize; ++i )
    {
        UInt32 before = reader.GetPosition();
        bool hadFailed = reader.HasFailed();
        bool ok = true;
        UInt8 u8 = 0; UInt16 u16 = 0; UInt32 u32 = 0; UInt64 u64 = 0; Float32 f32 = 0; Float64 f64 = 0; bool flag = false; Int32 i32 = 0; Int64 i64 = 0;
        const UInt8* block = GUCEF_NULL;
        switch ( operations[ i ] % WireOperationCount )
        {
            case 0: ok = reader.ReadUInt8( u8 ); break;
            case 1: ok = reader.ReadUInt16( u16 ); break;
            case 2: ok = reader.ReadUInt32( u32 ); break;
            case 3: ok = reader.ReadUInt64( u64 ); break;
            case 4: ok = reader.ReadFloat32( f32 ); break;
            case 5: ok = reader.ReadFloat64( f64 ); break;
            case 6: ok = reader.ReadBool( flag ); break;
            case 7: ok = reader.ReadVarUInt32( u32 ); break;
            case 8: ok = reader.ReadVarUInt64( u64 ); break;
            case 9: ok = reader.ReadVarInt32( i32 ); break;
            case 10: ok = reader.ReadVarInt64( i64 ); break;
            case 11: ok = reader.SkipBytes( operations[ i ] ); break;
            case 12:
            {
                ok = reader.ReadSizedBytes( block, u32 );
                if ( ok && u32 > 0 && ( block < body || block + u32 > body + bodySize ) )
                    CFuzzDRNReport::Fail( "wire: a sized block lies outside the data" );
                break;
            }
            case 13:
            {
                CORE::CDynamicBuffer copy;
                ok = reader.ReadSizedBytes( copy );
                if ( copy.GetDataSize() > bodySize )
                    CFuzzDRNReport::Fail( "wire: a copied block is larger than the data" );
                break;
            }
            default:
            {
                CORE::CString text;
                ok = reader.ReadString( text );
                if ( ok && text.ByteSize() > bodySize + 1 )
                    CFuzzDRNReport::Fail( "wire: a string is longer than the data" );
                break;
            }
        }
        if ( reader.GetPosition() > bodySize || reader.GetPosition() < before )
            CFuzzDRNReport::Fail( "wire: the position left the data" );
        if ( reader.GetRemaining() != bodySize - reader.GetPosition() && !reader.HasFailed() )
            CFuzzDRNReport::Fail( "wire: the remaining size is wrong" );
        if ( !ok && !reader.HasFailed() )
            CFuzzDRNReport::Fail( "wire: a read failed without the reader saying so" );
        if ( hadFailed && ok && operations[ i ] % WireOperationCount != 11 )
            CFuzzDRNReport::Fail( "wire: a read succeeded after a failed one" );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNWireTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteUInt8( 1 );
    writer.WriteVarUInt32( 300 );
    writer.WriteVarUInt64( GUCEF_UINT64MAX );
    writer.WriteString( "text" );
    writer.WriteSizedBytes( "0123456789", 10 );
    writer.WriteVarInt32( -5 );

    static const UInt8 operations[] = { 0, 7, 8, 14, 12, 9 };
    CFuzzDRNOutput output;
    output.WriteByte( (UInt8) sizeof( operations ) );
    output.WriteRest( operations, sizeof( operations ) );
    output.WriteRest( buffer.GetConstBufferPtr(), writer.GetOffset() );
    seeds.Add( "fields", output );
}

}; /* namespace DRNFUZZ */

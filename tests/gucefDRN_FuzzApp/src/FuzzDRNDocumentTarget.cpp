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

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#include "gucefCORE_CVariantBinarySerializer.h"
#define GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CVARIANTBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_CDATANODEBINARYSERIALIZER_H
#include "gucefCORE_CDataNodeBinarySerializer.h"
#define GUCEF_CORE_CDATANODEBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CDATANODEBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_COMCORE_CRPCFRAMECODEC_H
#include "gucefCOMCORE_CRpcFrameCodec.h"
#define GUCEF_COMCORE_CRPCFRAMECODEC_H
#endif /* GUCEF_COMCORE_CRPCFRAMECODEC_H ? */

#ifndef GUCEF_COMCORE_CRPCMESSAGECODEC_H
#include "gucefCOMCORE_CRpcMessageCodec.h"
#define GUCEF_COMCORE_CRPCMESSAGECODEC_H
#endif /* GUCEF_COMCORE_CRPCMESSAGECODEC_H ? */

#ifndef GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H
#include "gucefCOMCORE_CRpcBuiltInContracts.h"
#define GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H
#endif /* GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H ? */

#ifndef GUCEF_COMCORE_CRPCSTATUS_H
#include "gucefCOMCORE_CRpcStatus.h"
#define GUCEF_COMCORE_CRPCSTATUS_H
#endif /* GUCEF_COMCORE_CRPCSTATUS_H ? */

#ifndef GUCEF_COMCORE_CRPCREQUESTID_H
#include "gucefCOMCORE_CRpcRequestId.h"
#define GUCEF_COMCORE_CRPCREQUESTID_H
#endif /* GUCEF_COMCORE_CRPCREQUESTID_H ? */

#ifndef GUCEF_COMCORE_CRPCCONTRACT_H
#include "gucefCOMCORE_CRpcContract.h"
#define GUCEF_COMCORE_CRPCCONTRACT_H
#endif /* GUCEF_COMCORE_CRPCCONTRACT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H
#include "FuzzDRNDocumentTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

static const UInt32 DocumentKindCount = 7;

// far more than a thread has the stack for, were every level taken
static const UInt32 MaxNesting = 32768;

/*-------------------------------------------------------------------------*/

CFuzzDRNDocumentTarget::CFuzzDRNDocumentTarget( void )
    : CFuzzDRNTarget( "documents", "binary variants and documents, RPC frames and RPC messages" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( 0 == size )
        return;
    CFuzzDRNGuard::Begin();
    switch ( data[ 0 ] % DocumentKindCount )
    {
        case 0: RunVariant( data+1, size-1 ); break;
        case 1: RunNode( data+1, size-1, false ); break;
        case 2: RunNode( data+1, size-1, true ); break;
        case 3: RunGridVariants( data+1, size-1 ); break;
        case 4: RunFrame( data+1, size-1 ); break;
        case 5: RunMessage( data+1, size-1 ); break;
        default: RunNesting( data+1, size-1 ); break;
    }
    CFuzzDRNGuard::End( GetName() );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunVariant( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer source;
    source.CopyFrom( size, data );
    CORE::CVariant value;
    UInt32 bytesRead = 0;
    if ( CORE::CVariantBinarySerializer::Deserialize( value, 0, source, false, bytesRead ) && bytesRead > size )
        CFuzzDRNReport::Fail( "documents: a variant went past its data" );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunNode( const UInt8* data, UInt32 size, bool isContainer )
{GUCEF_TRACE;

    CORE::CDynamicBuffer source;
    source.CopyFrom( size, data );
    CORE::CDataNodeBinarySerializerOptions options;
    CORE::CDataNode node;
    UInt32 bytesRead = 0;
    bool taken = isContainer ? CORE::CDataNodeBinaryContainerSerializer::Deserialize( options, false, node, 0, source, bytesRead )
                             : CORE::CDataNodeBinarySerializer::Deserialize( options, false, node, 0, source, bytesRead );
    if ( !taken )
        return;
    if ( bytesRead > size )
        CFuzzDRNReport::Fail( "documents: a document went past its data" );

    CORE::CDynamicBuffer written;
    UInt32 bytesWritten = 0;
    if ( !CORE::CDataNodeBinarySerializer::Serialize( options, node, 0, written, bytesWritten ) )
        CFuzzDRNReport::Fail( "documents: a document that was taken cannot be written" );
    CORE::CDataNode again;
    UInt32 readAgain = 0;
    if ( !CORE::CDataNodeBinarySerializer::Deserialize( options, false, again, 0, written, readAgain ) )
        CFuzzDRNReport::Fail( "documents: a written document is refused" );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunGridVariants( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( data, size );
    for ( UInt32 n=0; n<256 && reader.GetRemaining() > 0; ++n )
    {
        CORE::CVariant value;
        bool isRemoved = false;
        // a value given as the text of its type can take more than the text
        if ( !DRN::CDRNVariantCodec::Read( reader, value, &isRemoved ) )
            return;
        if ( reader.GetPosition() > size || value.ByteSize() > size + 64 )
            CFuzzDRNReport::Fail( "documents: a grid value is larger than its data" );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunFrame( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    COMCORE::SRpcFrameHeader header;
    if ( !COMCORE::CRpcFrameCodec::ParseHeader( data, size, header ) )
        return;
    if ( header.bodyOffset > size )
        CFuzzDRNReport::Fail( "documents: a frame body starts behind the frame" );

    const UInt8* body = data + header.bodyOffset;
    UInt32 bodySize = size - header.bodyOffset;
    {
        CORE::CBinaryWireReader reader( body, bodySize );
        COMCORE::SRpcHello hello;
        COMCORE::CRpcFrameCodec::ReadHello( reader, hello );
    }
    {
        CORE::CBinaryWireReader reader( body, bodySize );
        COMCORE::SRpcHelloAck ack;
        COMCORE::CRpcFrameCodec::ReadHelloAck( reader, ack );
    }
    {
        CORE::CBinaryWireReader reader( body, bodySize );
        COMCORE::CRpcStatus status;
        // the codes of a status have names: one that was taken is one of them
        if ( COMCORE::CRpcFrameCodec::ReadStatus( reader, status ) )
            status.ToString();
    }
    {
        CORE::CBinaryWireReader reader( body, bodySize );
        COMCORE::CRpcRequestId id;
        COMCORE::CRpcFrameCodec::ReadRequestId( reader, id );
    }
    {
        CORE::CBinaryWireReader reader( body, bodySize );
        COMCORE::CRpcMetadata metadata;
        COMCORE::CRpcMetadataInternTable table;
        CORE::CString error;
        for ( UInt32 n=0; n<8 && reader.GetRemaining() > 0 && COMCORE::CRpcFrameCodec::ReadMetadata( reader, metadata, table, error ); ++n ) {}
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunMessage( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( 0 == size )
        return;
    COMCORE::CRpcContractPtr contract = COMCORE::CRpcBuiltInContracts::GetRpcContract();
    const COMCORE::CRpcTypeDescriptor& type = contract->GetTypeAt( data[ 0 ] % contract->GetTypeCount() );
    COMCORE::CRpcMessage message( contract, &type );
    COMCORE::CRpcStatus status;
    COMCORE::CRpcMessageCodec::Decode( message, data+1, size-1, 0, false, status );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::RunNesting( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( size < 2 )
        return;
    UInt32 levels = ( (UInt32) data[ 0 ] | ( (UInt32) data[ 1 ] << 8 ) ) % MaxNesting;

    // a node with one child is what comes before the child, followed by the child
    CORE::CDataNodeBinarySerializerOptions options;
    CORE::CDataNode leaf( "n" );
    CORE::CDataNode parent( "n" );
    parent.AddChild( leaf );
    CORE::CDynamicBuffer leafBytes;
    CORE::CDynamicBuffer parentBytes;
    UInt32 leafSize = 0;
    UInt32 parentSize = 0;
    if ( !CORE::CDataNodeBinarySerializer::Serialize( options, leaf, 0, leafBytes, leafSize ) ||
         !CORE::CDataNodeBinarySerializer::Serialize( options, parent, 0, parentBytes, parentSize ) || parentSize <= leafSize )
        CFuzzDRNReport::Fail( "documents: a node with a child cannot be written" );

    UInt32 prefixSize = parentSize - leafSize;
    CORE::CDynamicBuffer document( levels * prefixSize + leafSize, true );
    for ( UInt32 i=0; i<levels; ++i )
        document.CopyFrom( i * prefixSize, prefixSize, parentBytes.GetConstBufferPtr() );
    document.CopyFrom( levels * prefixSize, leafSize, leafBytes.GetConstBufferPtr() );
    document.SetDataSize( levels * prefixSize + leafSize );

    RunNode( static_cast< const UInt8* >( document.GetConstBufferPtr() ), document.GetDataSize(), false );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNDocumentTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CORE::CDataNode node( "root" );
    node.SetAttribute( "name", CORE::CVariant( "value" ) );
    node.SetAttribute( "number", CORE::CVariant( (UInt32) 42 ) );
    CORE::CDataNode child( "child" );
    child.SetAttribute( "time", CORE::CVariant( (Float64) 1.5 ) );
    node.AddChild( child );
    node.AddChild( child );

    CORE::CDataNodeBinarySerializerOptions options;
    for ( UInt32 kind=1; kind<=2; ++kind )
    {
        CORE::CDynamicBuffer buffer;
        UInt32 bytesWritten = 0;
        bool ok = 1 == kind ? CORE::CDataNodeBinarySerializer::Serialize( options, node, 0, buffer, bytesWritten )
                            : CORE::CDataNodeBinaryContainerSerializer::Serialize( options, node, 0, buffer, bytesWritten );
        if ( !ok )
            continue;
        CFuzzDRNOutput output;
        output.WriteByte( (UInt8) kind );
        output.WriteRest( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
        seeds.Add( CORE::CString( "document" ) + CORE::UInt32ToString( kind ), output );
    }

    static const UInt16 nestings[] = { 10, 300 };
    for ( UInt32 i=0; i<2; ++i )
    {
        CFuzzDRNOutput output;
        output.WriteByte( 6 );
        output.WriteUInt16( nestings[ i ] );
        seeds.Add( "nesting" + CORE::UInt32ToString( nestings[ i ] ), output );
    }

    CORE::CDynamicBuffer variant;
    UInt32 bytesWritten = 0;
    if ( CORE::CVariantBinarySerializer::Serialize( CORE::CVariant( "a text" ), 0, variant, bytesWritten ) )
    {
        CFuzzDRNOutput output;
        output.WriteByte( 0 );
        output.WriteRest( variant.GetConstBufferPtr(), variant.GetDataSize() );
        seeds.Add( "variant", output );
    }

    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( "text" ) );
        DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (UInt32) 9 ) );
        DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (Float32) 1.5f ) );
        DRN::CDRNVariantCodec::WriteRemoved( writer );
        CFuzzDRNOutput output;
        output.WriteByte( 3 );
        output.WriteRest( buffer.GetConstBufferPtr(), writer.GetOffset() );
        seeds.Add( "gridvalues", output );
    }

    {
        CORE::CDynamicBuffer buffer;
        CORE::CBinaryWireWriter writer( buffer );
        COMCORE::CRpcFrameCodec::WriteHeader( writer, GUCEF_RPC_FRAME_HELLO, 0, 0, false, 0 );
        COMCORE::SRpcHello hello;
        hello.nodeName = "node";
        COMCORE::CRpcFrameCodec::WriteHello( writer, hello );
        CFuzzDRNOutput output;
        output.WriteByte( 4 );
        output.WriteRest( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
        seeds.Add( "frame", output );
    }

    COMCORE::CRpcContractPtr contract = COMCORE::CRpcBuiltInContracts::GetRpcContract();
    for ( UInt32 i=0; i<contract->GetTypeCount(); ++i )
    {
        COMCORE::CRpcMessage message( contract, &contract->GetTypeAt( i ) );
        for ( UInt32 field=1; field<8; ++field )
        {
            message.SetString( field, "name" );
            message.SetUInt32( field, 3 );
            message.SetBool( field, true );
        }
        CORE::CDynamicBuffer buffer;
        CORE::CBinaryWireWriter writer( buffer );
        if ( !COMCORE::CRpcMessageCodec::Encode( message, writer ) || 0 == buffer.GetDataSize() )
            continue;
        CFuzzDRNOutput output;
        output.WriteByte( 5 );
        output.WriteByte( (UInt8) i );
        output.WriteRest( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
        seeds.Add( "message" + CORE::UInt32ToString( i ), output );
    }
}

}; /* namespace DRNFUZZ */

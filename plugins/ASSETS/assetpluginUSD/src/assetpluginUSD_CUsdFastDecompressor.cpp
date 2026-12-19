/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginUSD_CUsdFastDecompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUsdFastDecompressor::BlockCodecName = "lz4-block";

/*-------------------------------------------------------------------------*/

static CORE::CCodecRegistry::TICodecPtr
FindBlockCodec( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, CUsdFastDecompressor::BlockCodecName, codecs ) && !codecs.empty() )
        return codecs.front();
    return CORE::CCodecRegistry::TICodecPtr();
}

/*-------------------------------------------------------------------------*/

bool
CUsdFastDecompressor::IsCodecAvailable( void )
{GUCEF_TRACE;

    return !FindBlockCodec().IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CUsdFastDecompressor::GetBlockDecodedSize( const UInt8* block, UInt64 size, UInt64 maxSize, UInt64& decodedSize )
{GUCEF_TRACE;

    // a block is at least the token of its last sequence
    if ( 0 == size )
        return false;
    UInt64 at = 0;
    UInt64 total = 0;
    while ( at < size )
    {
        // the token: the length of the literals in the high nibble, the length of the match in the low nibble
        const UInt8 token = block[ at++ ];
        UInt64 literals = token >> 4;
        if ( 15 == literals )
        {
            UInt8 more = 255;
            while ( 255 == more )
            {
                if ( at >= size )
                    return false;
                more = block[ at++ ];
                literals += more;
            }
        }
        if ( literals > size - at )
            return false;
        at += literals;
        total += literals;
        if ( total > maxSize )
            return false;
        if ( at == size )
            break;      // the last sequence holds literals only
        if ( size - at < 2 )
            return false;
        const UInt32 offset = (UInt32) block[ at ] | ( (UInt32) block[ at + 1 ] << 8 );
        at += 2;
        if ( 0 == offset || offset > total )
            return false;
        UInt64 match = token & 15;
        if ( 15 == match )
        {
            UInt8 more = 255;
            while ( 255 == more )
            {
                if ( at >= size )
                    return false;
                more = block[ at++ ];
                match += more;
            }
        }
        total += match + 4;
        if ( total > maxSize )
            return false;
    }
    decodedSize = total;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
DecodeBlock( const UInt8* block, UInt64 size, UInt64 maxSize, GUCEF::vector< UInt8 >& out, bool& codecMissing, CORE::CString& error )
{GUCEF_TRACE;

    UInt64 decodedSize = 0;
    if ( !CUsdFastDecompressor::GetBlockDecodedSize( block, size, maxSize, decodedSize ) )
    {
        error = "A compressed block is malformed or decodes to more than " + CORE::UInt64ToString( maxSize ) + " bytes";
        return false;
    }
    if ( 0 == decodedSize )
        return true;
    CORE::CCodecRegistry::TICodecPtr codec = FindBlockCodec();
    if ( codec.IsNULL() )
    {
        codecMissing = true;
        error = "The data is compressed with LZ4 and no \"lz4-block\" codec is loaded (the plugin codecspluginLZ4 provides it)";
        return false;
    }
    CORE::CDynamicBuffer source;
    source.CopyFrom( (UInt32) size, block );
    CORE::CDynamicBuffer decoded;
    CORE::CDynamicBufferAccess sourceAccess( &source, false );
    CORE::CDynamicBufferAccess decodedAccess( &decoded, false );
    CORE::CValueList params;
    params.Set( "decodedSize", CORE::CVariant( (UInt64) decodedSize ) );
    if ( !codec->Decode( sourceAccess, decodedAccess, params ) || decoded.GetDataSize() != decodedSize )
    {
        error = "The lz4-block codec does not decode a compressed block: " + codec->GetLastErrorMessage();
        return false;
    }
    const UInt8* bytes = static_cast< const UInt8* >( decoded.GetConstBufferPtr() );
    out.insert( out.end(), bytes, bytes + decoded.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdFastDecompressor::Decompress( const UInt8* data            ,
                                  UInt64 size                  ,
                                  UInt64 expectedSize          ,
                                  UInt64 maxSize               ,
                                  GUCEF::vector< UInt8 >& out  ,
                                  bool& codecMissing           ,
                                  CORE::CString& error         )
{GUCEF_TRACE;

    codecMissing = false;
    out.clear();
    if ( GUCEF_NULL == data || size < 1 || size > 0x7FFFFFFFULL )
    {
        error = "The compressed data is empty or larger than 2 GiB";
        return false;
    }
    if ( 0 != expectedSize && expectedSize > maxSize )
    {
        error = "The data decodes to " + CORE::UInt64ToString( expectedSize ) + " bytes, more than the limit of " + CORE::UInt64ToString( maxSize );
        return false;
    }
    const UInt32 chunkCount = data[ 0 ];
    if ( 0 == chunkCount )
    {
        if ( !DecodeBlock( data + 1, size - 1, maxSize, out, codecMissing, error ) )
            return false;
    }
    else
    {
        UInt64 at = 1;
        for ( UInt32 c=0; c<chunkCount; ++c )
        {
            if ( size - at < 4 )
            {
                error = "A compressed chunk header is cut off";
                return false;
            }
            const UInt32 chunkSize = (UInt32) data[ at ] | ( (UInt32) data[ at + 1 ] << 8 ) | ( (UInt32) data[ at + 2 ] << 16 ) | ( (UInt32) data[ at + 3 ] << 24 );
            at += 4;
            if ( chunkSize > size - at )
            {
                error = "A compressed chunk is larger than the data";
                return false;
            }
            if ( !DecodeBlock( data + at, chunkSize, maxSize - out.size(), out, codecMissing, error ) )
                return false;
            at += chunkSize;
        }
    }
    if ( 0 != expectedSize && out.size() != expectedSize )
    {
        error = "The data decodes to " + CORE::UInt64ToString( (UInt64) out.size() ) + " bytes instead of " + CORE::UInt64ToString( expectedSize );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

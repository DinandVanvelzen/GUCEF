/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestUsdZipWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
ZipCrc32( const UInt8* data, size_t size )
{GUCEF_TRACE;

    UInt32 crc = 0xFFFFFFFFu;
    for ( size_t i=0; i<size; ++i )
    {
        crc ^= data[ i ];
        for ( UInt32 bit=0; bit<8; ++bit )
            crc = ( crc >> 1 ) ^ ( 0xEDB88320u & (UInt32) ( -(Int32) ( crc & 1 ) ) );
    }
    return ~crc;
}

/*-------------------------------------------------------------------------*/

void
BuildStoredZip( const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< TByteVector >& contents, bool align, TByteVector& out )
{GUCEF_TRACE;

    out.clear();
    GUCEF::vector< UInt32 > offsets;
    GUCEF::vector< UInt32 > crcs;
    for ( size_t i=0; i<names.size(); ++i )
    {
        const TByteVector& data = contents[ i ];
        const UInt32 nameLength = (UInt32) strlen( names[ i ].C_String() );
        const UInt32 crc = ZipCrc32( data.empty() ? GUCEF_NULL : &data[ 0 ], data.size() );
        offsets.push_back( (UInt32) out.size() );
        crcs.push_back( crc );

        // the extra field pads the data to a multiple of 64 bytes: its header (id 0x1986, size) takes 4 bytes
        UInt32 extraLength = 0;
        if ( align )
        {
            const UInt32 dataStart = (UInt32) out.size() + 30 + nameLength;
            extraLength = ( 64 - dataStart % 64 ) % 64;
            if ( extraLength > 0 && extraLength < 4 )
                extraLength += 64;
        }

        AppendU32( out, 0x04034b50 );
        AppendU16( out, 20 );
        AppendU16( out, 0 );
        AppendU16( out, 0 );                    // stored
        AppendU16( out, 0 );
        AppendU16( out, 0x21 );                 // 1980-01-01
        AppendU32( out, crc );
        AppendU32( out, (UInt32) data.size() );
        AppendU32( out, (UInt32) data.size() );
        AppendU16( out, (UInt16) nameLength );
        AppendU16( out, (UInt16) extraLength );
        AppendBytes( out, names[ i ].C_String(), nameLength );
        if ( extraLength > 0 )
        {
            AppendU16( out, 0x1986 );
            AppendU16( out, (UInt16) ( extraLength - 4 ) );
            for ( UInt32 p=4; p<extraLength; ++p )
                AppendU8( out, 0 );
        }
        AppendBytes( out, data.empty() ? GUCEF_NULL : &data[ 0 ], data.size() );
    }

    const UInt32 directoryStart = (UInt32) out.size();
    for ( size_t i=0; i<names.size(); ++i )
    {
        const TByteVector& data = contents[ i ];
        const UInt32 nameLength = (UInt32) strlen( names[ i ].C_String() );
        AppendU32( out, 0x02014b50 );
        AppendU16( out, 20 );
        AppendU16( out, 20 );
        AppendU16( out, 0 );
        AppendU16( out, 0 );
        AppendU16( out, 0 );
        AppendU16( out, 0x21 );
        AppendU32( out, crcs[ i ] );
        AppendU32( out, (UInt32) data.size() );
        AppendU32( out, (UInt32) data.size() );
        AppendU16( out, (UInt16) nameLength );
        AppendU16( out, 0 );
        AppendU16( out, 0 );
        AppendU16( out, 0 );
        AppendU16( out, 0 );
        AppendU32( out, 0 );
        AppendU32( out, offsets[ i ] );
        AppendBytes( out, names[ i ].C_String(), nameLength );
    }
    const UInt32 directorySize = (UInt32) out.size() - directoryStart;

    AppendU32( out, 0x06054b50 );
    AppendU16( out, 0 );
    AppendU16( out, 0 );
    AppendU16( out, (UInt16) names.size() );
    AppendU16( out, (UInt16) names.size() );
    AppendU32( out, directorySize );
    AppendU32( out, directoryStart );
    AppendU16( out, 0 );
}

/*-------------------------------------------------------------------------*/

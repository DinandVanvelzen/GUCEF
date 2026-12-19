/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include "gucefANIMATION_CChunkListIo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CChunkListIo::WriteFloats( CORE::CBinaryWireWriter& writer, const TFloat32Vector& values )
{GUCEF_TRACE;
    writer.WriteFixed32( static_cast< UInt32 >( values.size() ) );
    for ( size_t i=0; i<values.size(); ++i )
        writer.WriteFloat32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CChunkListIo::WriteUInt16s( CORE::CBinaryWireWriter& writer, const TUInt16Vector& values )
{GUCEF_TRACE;
    writer.WriteFixed32( static_cast< UInt32 >( values.size() ) );
    for ( size_t i=0; i<values.size(); ++i )
    {
        writer.WriteUInt8( static_cast< UInt8 >( values[ i ] & 0xFF ) );
        writer.WriteUInt8( static_cast< UInt8 >( values[ i ] >> 8 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CChunkListIo::WriteUInt32s( CORE::CBinaryWireWriter& writer, const TUInt32Vector& values )
{GUCEF_TRACE;
    writer.WriteFixed32( static_cast< UInt32 >( values.size() ) );
    for ( size_t i=0; i<values.size(); ++i )
        writer.WriteFixed32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CChunkListIo::WriteStrings( CORE::CBinaryWireWriter& writer, const CORE::CString::StringVector& values )
{GUCEF_TRACE;
    writer.WriteFixed32( static_cast< UInt32 >( values.size() ) );
    for ( size_t i=0; i<values.size(); ++i )
        writer.WriteString( values[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CChunkListIo::ReadFloats( CORE::CBinaryWireReader& reader, TFloat32Vector& values )
{GUCEF_TRACE;
    UInt32 count = 0;
    if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 4 )
        return false;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        if ( !reader.ReadFloat32( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChunkListIo::ReadUInt16s( CORE::CBinaryWireReader& reader, TUInt16Vector& values )
{GUCEF_TRACE;
    UInt32 count = 0;
    if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 2 )
        return false;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt8 low = 0;
        UInt8 high = 0;
        if ( !reader.ReadUInt8( low ) || !reader.ReadUInt8( high ) )
            return false;
        values[ i ] = static_cast< UInt16 >( low | ( high << 8 ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChunkListIo::ReadUInt32s( CORE::CBinaryWireReader& reader, TUInt32Vector& values )
{GUCEF_TRACE;
    UInt32 count = 0;
    if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() / 4 )
        return false;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        if ( !reader.ReadFixed32( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChunkListIo::ReadStrings( CORE::CBinaryWireReader& reader, CORE::CString::StringVector& values )
{GUCEF_TRACE;
    UInt32 count = 0;
    if ( !reader.ReadFixed32( count ) || count > reader.GetRemaining() )
        return false;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        if ( !reader.ReadString( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#include "gucefCORE_CVariantBinarySerializer.h"
#define GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CVARIANTBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_CTIMESTAMP_H
#include "gucefCORE_CTimestamp.h"
#define GUCEF_CORE_CTIMESTAMP_H
#endif /* GUCEF_CORE_CTIMESTAMP_H ? */

#ifndef GUCEF_CORE_CGEOLOCATION_H
#include "gucefCORE_CGeoLocation.h"
#define GUCEF_CORE_CGEOLOCATION_H
#endif /* GUCEF_CORE_CGEOLOCATION_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefCORE_CVariantStream.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVariantStream::CVariantStream( void )
    : m_buffer( GUCEF_NEW CDynamicBuffer() )
    , m_writePosition( 0 )
    , m_readPosition( 0 )
    , m_allowMemoryAddresses( true )
    , m_isValid( true )
    , m_failedReadPosition( GUCEF_UINT32MAX )
    , m_failedReadDataSize( GUCEF_UINT32MAX )
{GUCEF_TRACE;

    // a value at a time: geometric growth keeps a long stream at amortized constant time per value
    m_buffer->SetGrowthStrategy( CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

CVariantStream::CVariantStream( UInt32 initialBufferSize )
    : m_buffer( GUCEF_NEW CDynamicBuffer( initialBufferSize, true ) )
    , m_writePosition( 0 )
    , m_readPosition( 0 )
    , m_allowMemoryAddresses( true )
    , m_isValid( true )
    , m_failedReadPosition( GUCEF_UINT32MAX )
    , m_failedReadDataSize( GUCEF_UINT32MAX )
{GUCEF_TRACE;

    m_buffer->SetGrowthStrategy( CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

CVariantStream::CVariantStream( const CVariantStream& src )
    : m_buffer( GUCEF_NULL != src.m_buffer ? GUCEF_NEW CDynamicBuffer( *src.m_buffer ) : GUCEF_NULL )
    , m_writePosition( src.m_writePosition )
    , m_readPosition( src.m_readPosition )
    , m_allowMemoryAddresses( src.m_allowMemoryAddresses )
    , m_isValid( src.m_isValid )
    , m_failedReadPosition( src.m_failedReadPosition )
    , m_failedReadDataSize( src.m_failedReadDataSize )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_buffer )
        m_buffer->SetGrowthStrategy( CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED

CVariantStream::CVariantStream( CVariantStream&& src ) GUCEF_NOEXCEPT
    : m_buffer( src.m_buffer )
    , m_writePosition( src.m_writePosition )
    , m_readPosition( src.m_readPosition )
    , m_allowMemoryAddresses( src.m_allowMemoryAddresses )
    , m_isValid( src.m_isValid )
    , m_failedReadPosition( src.m_failedReadPosition )
    , m_failedReadDataSize( src.m_failedReadDataSize )
{GUCEF_TRACE;

    src.m_buffer = GUCEF_NULL;
    src.m_writePosition = 0;
    src.m_readPosition = 0;
    src.m_isValid = true;
    src.m_failedReadPosition = GUCEF_UINT32MAX;
    src.m_failedReadDataSize = GUCEF_UINT32MAX;
}

#endif

/*-------------------------------------------------------------------------*/

CVariantStream::~CVariantStream()
{GUCEF_TRACE;

    GUCEF_DELETE m_buffer;
    m_buffer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator=( const CVariantStream& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        if ( GUCEF_NULL != src.m_buffer )
        {
            EnsureBuffer() = *src.m_buffer;
            m_buffer->SetGrowthStrategy( CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
        }
        else if ( GUCEF_NULL != m_buffer )
        {
            m_buffer->Clear();
        }
        m_writePosition = src.m_writePosition;
        m_readPosition = src.m_readPosition;
        m_allowMemoryAddresses = m_allowMemoryAddresses && src.m_allowMemoryAddresses;
        m_isValid = src.m_isValid;
        m_failedReadPosition = src.m_failedReadPosition;
        m_failedReadDataSize = src.m_failedReadDataSize;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED

CVariantStream&
CVariantStream::operator=( CVariantStream&& src ) GUCEF_NOEXCEPT
{GUCEF_TRACE;

    if ( this != &src )
    {
        GUCEF_DELETE m_buffer;
        m_buffer = src.m_buffer;
        src.m_buffer = GUCEF_NULL;

        m_writePosition = src.m_writePosition;
        m_readPosition = src.m_readPosition;
        m_allowMemoryAddresses = m_allowMemoryAddresses && src.m_allowMemoryAddresses;
        m_isValid = src.m_isValid;
        m_failedReadPosition = src.m_failedReadPosition;
        m_failedReadDataSize = src.m_failedReadDataSize;

        src.m_writePosition = 0;
        src.m_readPosition = 0;
        src.m_isValid = true;
        src.m_failedReadPosition = GUCEF_UINT32MAX;
        src.m_failedReadDataSize = GUCEF_UINT32MAX;
    }
    return *this;
}

#endif

/*-------------------------------------------------------------------------*/

CDynamicBuffer&
CVariantStream::EnsureBuffer( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_buffer )
    {
        m_buffer = GUCEF_NEW CDynamicBuffer();
        m_buffer->SetGrowthStrategy( CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    }
    return *m_buffer;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( bool data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Int8 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( UInt8 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Int16 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( UInt16 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Int32 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( UInt32 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Int64 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( UInt64 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Float32 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( Float64 data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const char* data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CAsciiString& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CUtf8String& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CUtf16String& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CUtf32String& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const std::string& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const std::wstring& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const std::stringstream& data )
{GUCEF_TRACE;

    std::string str = data.str();
    CVariant var;
    var.LinkTo( str );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CDateTime& data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CTimestamp& data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CGeoLocation& data )
{GUCEF_TRACE;

    // Serialize as ISO 6709 string representation
    CString isoStr = data.ToISO6709String();
    CVariant var;
    var.LinkTo( isoStr );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CVariant& data )
{GUCEF_TRACE;

    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( data, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( const CDynamicBuffer& data )
{GUCEF_TRACE;

    CVariant var;
    var.LinkTo( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( void* data )
{GUCEF_TRACE;

    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator<<( TDefaultFuncPtr data )
{GUCEF_TRACE;


    CVariant var( data );
    UInt32 bytesWritten = 0;
    if ( CVariantBinarySerializer::Serialize( var, m_writePosition, EnsureBuffer(), bytesWritten ) )
    {
        m_writePosition += bytesWritten;
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( bool& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsBool();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Int8& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsInt8();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( UInt8& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUInt8();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Int16& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsInt16();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( UInt16& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUInt16();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Int32& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsInt32();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( UInt32& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUInt32();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Int64& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsInt64();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( UInt64& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUInt64();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Float32& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsFloat32();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( Float64& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsFloat64();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CAsciiString& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsAsciiString();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CUtf8String& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUtf8String();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CUtf16String& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUtf16String();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CUtf32String& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsUtf32String();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( std::string& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsString().STL_String();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( std::wstring& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = ToWString( var.AsString() );
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CDateTime& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsDateTime();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CTimestamp& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsTimestamp();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CGeoLocation& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data.FromISO6709String( var.AsString().STL_String() );
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CVariant& data )
{GUCEF_TRACE;

    if ( ReadVariant( data, false ) )
    {
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( CDynamicBuffer& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data = var.AsBuffer();
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CVariantStream&
CVariantStream::operator>>( std::stringstream& data )
{GUCEF_TRACE;

    CVariant var;
    if ( ReadVariant( var, true ) )
    {
        data.str( var.AsString().STL_String() );
    }
    else
    {
        m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_buffer )
        m_buffer->Clear();
    m_writePosition = 0;
    m_readPosition = 0;
    m_isValid = true;
    m_failedReadPosition = GUCEF_UINT32MAX;
    m_failedReadDataSize = GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::ReadVariant( CVariant& var, bool linkWherePossible )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_buffer )
    {
        m_isValid = false;
        return false;
    }

    // The end of the data is the normal end of reading: nothing to deserialize and nothing to report
    const UInt32 dataSize = m_buffer->GetDataSize();
    if ( m_readPosition >= dataSize )
    {
        m_isValid = false;
        return false;
    }

    // A value that could not be read (the serializer reported why) cannot be read again until data is added or the
    // stream is reset: it is not deserialized and reported again at every read
    if ( m_readPosition == m_failedReadPosition && dataSize == m_failedReadDataSize )
    {
        m_isValid = false;
        return false;
    }

    UInt32 bytesRead = 0;
    if ( CVariantBinarySerializer::Deserialize( var, m_readPosition, *m_buffer, linkWherePossible, bytesRead, m_allowMemoryAddresses ) )
    {
        m_readPosition += bytesRead;
        return true;
    }
    m_failedReadPosition = m_readPosition;
    m_failedReadDataSize = dataSize;
    m_isValid = false;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CVariantStream::GetDataSize( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_buffer ? m_buffer->GetDataSize() : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CVariantStream::GetWritePosition( void ) const
{GUCEF_TRACE;

    return m_writePosition;
}

/*-------------------------------------------------------------------------*/

UInt32
CVariantStream::GetReadPosition( void ) const
{GUCEF_TRACE;

    return m_readPosition;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::SetReadPosition( UInt32 position )
{GUCEF_TRACE;

    m_readPosition = position;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::ResetReadPosition( void )
{GUCEF_TRACE;

    m_readPosition = 0;
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::HasUnreadData( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_buffer && m_readPosition < m_buffer->GetDataSize();
}

/*-------------------------------------------------------------------------*/

UInt32
CVariantStream::GetUnreadDataSize( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_buffer )
        return 0;
    UInt32 dataSize = m_buffer->GetDataSize();
    if ( m_readPosition < dataSize )
        return dataSize - m_readPosition;
    return 0;
}

/*-------------------------------------------------------------------------*/

const CDynamicBuffer&
CVariantStream::GetBuffer( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_buffer )
        return *m_buffer;
    static const CDynamicBuffer emptyBuffer;
    return emptyBuffer;
}

/*-------------------------------------------------------------------------*/

CDynamicBuffer&
CVariantStream::GetBuffer( void )
{GUCEF_TRACE;

    m_allowMemoryAddresses = false;
    return EnsureBuffer();
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::IsValid( void ) const
{GUCEF_TRACE;

    return m_isValid;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::ResetValidState( void )
{GUCEF_TRACE;

    m_isValid = true;
    m_failedReadPosition = GUCEF_UINT32MAX;
    m_failedReadDataSize = GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

CString
CVariantStream::ToString( void ) const
{GUCEF_TRACE;

    CString result;
    if ( GUCEF_NULL == m_buffer )
        return result;

    UInt32 readPos = m_readPosition;
    UInt32 dataSize = m_buffer->GetDataSize();
    
    while ( readPos < dataSize )
    {
        CVariant var;
        UInt32 bytesRead = 0;
        if ( CVariantBinarySerializer::Deserialize( var, readPos, *m_buffer, true, bytesRead, m_allowMemoryAddresses ) )
        {
            readPos += bytesRead;
            result += var.AsString();
        }
        else
        {
            break;
        }
    }
    
    return result;
}

/*-------------------------------------------------------------------------*/

UInt32
CVariantStream::WriteAsStringTo( CDynamicBuffer& destBuffer ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_buffer )
        return 0;

    UInt32 initialSize = destBuffer.GetDataSize();
    UInt32 readPos = m_readPosition;
    UInt32 dataSize = m_buffer->GetDataSize();
    
    while ( readPos < dataSize )
    {
        CVariant var;
        UInt32 bytesRead = 0;
        if ( CVariantBinarySerializer::Deserialize( var, readPos, *m_buffer, true, bytesRead, m_allowMemoryAddresses ) )
        {
            readPos += bytesRead;
            CString varStr = var.AsString();
            if ( !varStr.IsNULLOrEmpty() )
            {
                destBuffer.Append( varStr.C_String(), ( varStr.ByteSize() > 0 ? varStr.ByteSize() - 1 : 0 ) );
            }
        }
        else
        {
            break;
        }
    }
    
    return destBuffer.GetDataSize() - initialSize;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::WriteSegmentEnd( void )
{GUCEF_TRACE;

    // Write a VOID type marker to delineate segment end
    CVariant voidMarker;
    voidMarker.SetVoidType();
    *this << voidMarker;
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::ReadNextSegment( CVariantStream& outSegment )
{GUCEF_TRACE;

    outSegment.Clear();
    
    if ( !HasUnreadData() )
        return false;
    
    UInt32 dataSize = m_buffer->GetDataSize();
    bool foundData = false;
    
    while ( m_readPosition < dataSize )
    {
        CVariant var;
        if ( ReadVariant( var, true ) )
        {
            // Check if this is the segment end marker
            if ( var.IsVoid() )
            {
                // Segment complete, stop reading
                return foundData;
            }
            
            // Add to output segment
            outSegment << var;
            foundData = true;
        }
        else
        {
            m_isValid = false;
            break;
        }
    }
    
    // Reached end of stream without VOID marker - still return data if we have any
    return foundData;
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::ReadNextSegmentAsString( CString& outString )
{GUCEF_TRACE;

    outString.Clear();
    
    if ( !HasUnreadData() )
        return false;
    
    UInt32 dataSize = m_buffer->GetDataSize();
    bool foundData = false;
    
    while ( m_readPosition < dataSize )
    {
        CVariant var;
        if ( ReadVariant( var, true ) )
        {
            // Check if this is the segment end marker
            if ( var.IsVoid() )
            {
                // Segment complete, stop reading
                return foundData;
            }
            
            // Append string representation
            outString += var.AsString();
            foundData = true;
        }
        else
        {
            m_isValid = false;
            break;
        }
    }
    
    // Reached end of stream without VOID marker - still return data if we have any
    return foundData;
}

/*-------------------------------------------------------------------------*/

bool
CVariantStream::HasNextSegment( void ) const
{GUCEF_TRACE;

    // Check if there's any unread data that isn't just a VOID marker
    if ( !HasUnreadData() )
        return false;
    
    UInt32 tempReadPos = m_readPosition;
    UInt32 dataSize = m_buffer->GetDataSize();
    
    while ( tempReadPos < dataSize )
    {
        CVariant var;
        UInt32 bytesRead = 0;
        
        if ( CVariantBinarySerializer::Deserialize( var, tempReadPos, *m_buffer, true, bytesRead, m_allowMemoryAddresses ) )
        {
            // Found non-VOID data, there is a segment
            if ( !var.IsVoid() )
                return true;
            
            tempReadPos += bytesRead;
        }
        else
        {
            break;
        }
    }
    
    return false;
}

/*-------------------------------------------------------------------------*/

void
CVariantStream::Swap( CVariantStream& other )
{GUCEF_TRACE;

    // Swap the buffer pointers directly - no copies needed
    CDynamicBuffer* tempBuffer = m_buffer;
    m_buffer = other.m_buffer;
    other.m_buffer = tempBuffer;
    
    UInt32 tempWritePos = m_writePosition;
    m_writePosition = other.m_writePosition;
    other.m_writePosition = tempWritePos;
    
    UInt32 tempReadPos = m_readPosition;
    m_readPosition = other.m_readPosition;
    other.m_readPosition = tempReadPos;
    
    bool tempAllowMemoryAddresses = m_allowMemoryAddresses;
    m_allowMemoryAddresses = other.m_allowMemoryAddresses;
    other.m_allowMemoryAddresses = tempAllowMemoryAddresses;

    bool tempValid = m_isValid;
    m_isValid = other.m_isValid;
    other.m_isValid = tempValid;

    UInt32 tempFailedReadPosition = m_failedReadPosition;
    m_failedReadPosition = other.m_failedReadPosition;
    other.m_failedReadPosition = tempFailedReadPosition;

    UInt32 tempFailedReadDataSize = m_failedReadDataSize;
    m_failedReadDataSize = other.m_failedReadDataSize;
    other.m_failedReadDataSize = tempFailedReadDataSize;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

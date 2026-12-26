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

#ifndef GUCEF_CORE_CVARIANTSTREAM_H
#define GUCEF_CORE_CVARIANTSTREAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <sstream>
#include <string>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_SFINAE_H
#include "gucef_SFINAE.h"
#define GUCEF_SFINAE_H
#endif /* GUCEF_SFINAE_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDynamicBuffer;
class CGeoLocation;
class CVariant;
class CTimestamp;
class CDateTime;
typedef void (*TDefaultFuncPtr) ();

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A stream class that wraps CDynamicBuffer and provides stream-like << and >> operators
 *  for writing and reading variant data. Each value written is stored as a CVariant using
 *  the CVariantBinarySerializer format, preserving type information without string conversion.
 *  
 *  This class is designed for high-performance logging scenarios where per-thread streams
 *  can accumulate log data without costly string conversions during the logging operation itself.
 */
class GUCEF_CORE_PUBLIC_CPP CVariantStream
{
    public:

    typedef CTBasicSharedPtr< CVariantStream, MT::CMutex > CVariantStreamPtr;
    typedef CTSharedPtr< CVariantStream, MT::CMutex >      CVariantStreamTypedPtr;

    CVariantStream( void );

    explicit CVariantStream( UInt32 initialBufferSize );

    CVariantStream( const CVariantStream& src );

    #ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED
    CVariantStream( CVariantStream&& src ) GUCEF_NOEXCEPT;
    #endif

    ~CVariantStream();

    CVariantStream& operator=( const CVariantStream& src );

    #ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED
    CVariantStream& operator=( CVariantStream&& src ) GUCEF_NOEXCEPT;
    #endif

    /**
     *  Stream insertion operators for writing variant data
     *  Each value is serialized as a CVariant, preserving type information
     */
    CVariantStream& operator<<( bool data );
    CVariantStream& operator<<( Int8 data );
    CVariantStream& operator<<( UInt8 data );
    CVariantStream& operator<<( Int16 data );
    CVariantStream& operator<<( UInt16 data );
    CVariantStream& operator<<( Int32 data );
    CVariantStream& operator<<( UInt32 data );
    CVariantStream& operator<<( Int64 data );
    CVariantStream& operator<<( UInt64 data );
    CVariantStream& operator<<( Float32 data );

    /**
     *  The types long and unsigned long are not always the same type as one of the fixed width integers:
     *  for example size_t is an unsigned long on 32 bit WebAssembly, which is a different type than UInt32.
     *  Without these two the call would be ambiguous between all the integer overloads.
     */
    template < typename T >
    typename ::GUCEF::EnableIf< ::GUCEF::TypesAreExactlySame< T, long >::value &&
                               !::GUCEF::TypesAreExactlySame< long, Int32 >::value &&
                               !::GUCEF::TypesAreExactlySame< long, Int64 >::value, CVariantStream& >::type
    operator<<( T data )
    {
        if ( sizeof( long ) > 4 )
            return operator<<( static_cast< Int64 >( data ) );
        return operator<<( static_cast< Int32 >( data ) );
    }

    template < typename T >
    typename ::GUCEF::EnableIf< ::GUCEF::TypesAreExactlySame< T, unsigned long >::value &&
                               !::GUCEF::TypesAreExactlySame< unsigned long, UInt32 >::value &&
                               !::GUCEF::TypesAreExactlySame< unsigned long, UInt64 >::value, CVariantStream& >::type
    operator<<( T data )
    {
        if ( sizeof( unsigned long ) > 4 )
            return operator<<( static_cast< UInt64 >( data ) );
        return operator<<( static_cast< UInt32 >( data ) );
    }
    CVariantStream& operator<<( Float64 data );
    CVariantStream& operator<<( const char* data );
    CVariantStream& operator<<( const CAsciiString& data );
    CVariantStream& operator<<( const CUtf8String& data );
    CVariantStream& operator<<( const CUtf16String& data );
    CVariantStream& operator<<( const CUtf32String& data );
    CVariantStream& operator<<( const std::string& data );
    CVariantStream& operator<<( const std::wstring& data );
    CVariantStream& operator<<( const CDateTime& data );
    CVariantStream& operator<<( const CTimestamp& data );
    CVariantStream& operator<<( const CGeoLocation& data );
    CVariantStream& operator<<( const CVariant& data );
    CVariantStream& operator<<( const CDynamicBuffer& data );
    CVariantStream& operator<<( void* data );
    CVariantStream& operator<<( TDefaultFuncPtr data );
    CVariantStream& operator<<( const std::stringstream& data );

    /**
     *  Stream extraction operators for reading variant data
     *  Each value is deserialized from a CVariant, with automatic type conversion if needed
     */
    CVariantStream& operator>>( bool& data );
    CVariantStream& operator>>( Int8& data );
    CVariantStream& operator>>( UInt8& data );
    CVariantStream& operator>>( Int16& data );
    CVariantStream& operator>>( UInt16& data );
    CVariantStream& operator>>( Int32& data );
    CVariantStream& operator>>( UInt32& data );
    CVariantStream& operator>>( Int64& data );
    CVariantStream& operator>>( UInt64& data );
    CVariantStream& operator>>( Float32& data );
    CVariantStream& operator>>( Float64& data );
    CVariantStream& operator>>( CAsciiString& data );
    CVariantStream& operator>>( CUtf8String& data );
    CVariantStream& operator>>( CUtf16String& data );
    CVariantStream& operator>>( CUtf32String& data );
    CVariantStream& operator>>( std::string& data );
    CVariantStream& operator>>( std::wstring& data );
    CVariantStream& operator>>( CDateTime& data );
    CVariantStream& operator>>( CTimestamp& data );
    CVariantStream& operator>>( CGeoLocation& data );
    CVariantStream& operator>>( CVariant& data );
    CVariantStream& operator>>( CDynamicBuffer& data );
    CVariantStream& operator>>( std::stringstream& data );

    /**
     *  Clears all data from the stream and resets the read/write positions
     */
    void Clear( void );

    /**
     *  Returns the total number of bytes written to the stream
     */
    UInt32 GetDataSize( void ) const;

    /**
     *  Returns the current write position
     */
    UInt32 GetWritePosition( void ) const;

    /**
     *  Returns the current read position
     */
    UInt32 GetReadPosition( void ) const;

    /**
     *  Sets the read position for subsequent extraction operations
     */
    void SetReadPosition( UInt32 position );

    /**
     *  Resets the read position to the beginning of the stream
     */
    void ResetReadPosition( void );

    /**
     *  Returns whether there is more data available to read
     */
    bool HasUnreadData( void ) const;

    /**
     *  Returns the number of bytes remaining to be read
     */
    UInt32 GetUnreadDataSize( void ) const;

    /**
     *  Returns direct access to the underlying buffer (read-only)
     */
    const CDynamicBuffer& GetBuffer( void ) const;

    /**
     *  Returns direct access to the underlying buffer, which can then hold bytes from anywhere: from this call on the
     *  stream refuses to read addresses in memory. They can be read from a stream only when all of it was written with
     *  the operators. Clear() does not change that, the reference can still be in use
     */
    CDynamicBuffer& GetBuffer( void );

    /**
     *  Returns whether the stream is in a valid state: no operation failed since the stream was made, cleared or its
     *  valid state was reset. A read at the end of the data fails as well: reading until this says false is the normal
     *  way to read a stream to its end
     */
    bool IsValid( void ) const;

    /**
     *  Resets the valid state (useful after handling an error); a value that could not be read is tried again
     */
    void ResetValidState( void );

    /**
     *  Converts the stream contents to a string representation.
     *  For logging and debugging purposes.
     *  Not efficient for large data or performance-critical paths.
     */
    CString ToString( void ) const;

    /**
     *  Writes the string representation of the stream contents directly to the destination buffer.
     *  More efficient than ToString() when you already have a buffer to write to.
     *  Returns the number of bytes written.
     */
    UInt32 WriteAsStringTo( CDynamicBuffer& destBuffer ) const;

    /**
     *  Writes a VOID marker (GUCEF_DATATYPE_VOID) to delineate the end of current segment.
     *  Used for separating logical entries within the stream (e.g., log entries).
     */
    void WriteSegmentEnd( void );

    /**
     *  Reads all variants from current read position up to (and consuming) the next VOID marker.
     *  The segment data is copied to outSegment. Returns false if no more segments available.
     */
    bool ReadNextSegment( CVariantStream& outSegment );

    /**
     *  Convenience method: reads the next segment and converts it to a string.
     *  Returns false if no more segments available.
     */
    bool ReadNextSegmentAsString( CString& outString );

    /**
     *  Returns true if there is at least one more segment to read (data before next VOID or EOF).
     */
    bool HasNextSegment( void ) const;

    /**
     *  Swaps the contents of this stream with another.
     *  Useful for double-buffering scenarios.
     */
    void Swap( CVariantStream& other );

    private:

    /**
     *  Returns the underlying buffer, allocating it on demand (e.g. after a move).
     */
    CDynamicBuffer& EnsureBuffer( void );

    /**
     *  Reads the value at the read position. False at the end of the data (the normal end of reading, not logged)
     *  and for a value that cannot be read (logged by the serializer once: the same value is not read again until
     *  data is added, the stream is reset or ResetValidState() is called). Either makes the stream invalid.
     */
    bool ReadVariant( CVariant& var, bool linkWherePossible );

    CDynamicBuffer* m_buffer;
    UInt32 m_writePosition;
    UInt32 m_readPosition;
    bool m_allowMemoryAddresses;    /**< whether nothing but the operators wrote to the buffer */
    bool m_isValid;
    UInt32 m_failedReadPosition;    /**< where the last read failed on a value that was there, GUCEF_UINT32MAX for none */
    UInt32 m_failedReadDataSize;    /**< the data size at that failed read: data added since makes the value worth another read */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CVariantStream::CVariantStreamPtr        CVariantStreamPtr;
typedef CVariantStream::CVariantStreamTypedPtr   CVariantStreamTypedPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CVARIANTSTREAM_H ? */

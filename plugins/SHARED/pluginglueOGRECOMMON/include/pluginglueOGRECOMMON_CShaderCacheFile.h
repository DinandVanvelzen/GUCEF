/*
 *  pluginglueOGRECOMMON: Header only adapters between GUCEF and the Ogre 1.x and Ogre-Next APIs, compiled into the plugins that use them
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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H
#define GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CXXHASH64_H
#include "gucefCORE_CXxHash64.h"
#define GUCEF_CORE_CXXHASH64_H
#endif /* GUCEF_CORE_CXXHASH64_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A file with programs that an Ogre library has compiled, with a header of its own around the data of the library: a magic,
 *  a format version, an identity (version of the library, render system, device and driver), the size of the data and
 *  a checksum of it. The Ogre libraries read their data without checks: only a payload whose header and checksum are
 *  as expected is given to them.
 */
class CShaderCacheFile
{
    public:

    /** The first 8 bytes of every file */
    static const CORE::CString& GetFileMagic( void )
    {GUCEF_TRACE;

        static const CORE::CString magic( "GUCEFSHC" );
        return magic;
    }

    /** The version of the header layout */
    static UInt32 GetFileFormatVersion( void )
    {GUCEF_TRACE;

        return 1;
    }

    /** Makes the content of a cache file: header and payload */
    static bool Encode( const CORE::CString& identity, const void* payload, UInt32 payloadSize, CORE::CDynamicBuffer& file )
    {GUCEF_TRACE;

        file.Clear();
        const UInt32 identitySize = identity.ByteSize() - 1;
        file.Append( GetFileMagic().C_String(), GetFileMagic().ByteSize() - 1 );
        AppendLittleEndian( file, GetFileFormatVersion(), 4 );
        AppendLittleEndian( file, identitySize, 4 );
        file.Append( identity.C_String(), identitySize );
        AppendLittleEndian( file, payloadSize, 8 );
        AppendLittleEndian( file, CORE::CXxHash64::Hash( payload, payloadSize ), 8 );
        if ( payloadSize > 0 )
            file.Append( payload, payloadSize );
        return true;
    }

    /**
     *  Checks the content of a cache file against the identity that is expected.
     *  @param payloadOffset the offset of the payload in the file, set when the file is accepted
     *  @param payloadSize the size of the payload, set when the file is accepted
     *  @param rejectReason what is wrong with the file, set when it is rejected
     */
    static bool Decode( const CORE::CDynamicBuffer& file, const CORE::CString& identity, UInt32& payloadOffset, UInt32& payloadSize, CORE::CString& rejectReason )
    {GUCEF_TRACE;

        const UInt32 magicSize = GetFileMagic().ByteSize() - 1;
        if ( file.GetDataSize() < magicSize || 0 != memcmp( file.AsConstTypePtr< char >(), GetFileMagic().C_String(), magicSize ) )
        {
            rejectReason = "the file is not a shader cache of this library";
            return false;
        }

        UInt32 offset = magicSize;
        UInt64 version = 0;
        UInt64 identitySize = 0;
        if ( !ReadLittleEndian( file, offset, 4, version ) || !ReadLittleEndian( file, offset, 4, identitySize ) )
        {
            rejectReason = "the header is cut short";
            return false;
        }
        if ( version != GetFileFormatVersion() )
        {
            rejectReason = "the format version is " + CORE::ToString( (UInt32) version ) + ", this library reads " + CORE::ToString( GetFileFormatVersion() );
            return false;
        }
        if ( identitySize > file.GetDataSize() || (UInt64) offset + identitySize > file.GetDataSize() )
        {
            rejectReason = "the header is cut short";
            return false;
        }

        const CORE::CString storedIdentity( file.AsConstTypePtr< char >( offset ), (UInt32) identitySize, (UInt32) identitySize, true );
        offset += (UInt32) identitySize;
        if ( storedIdentity != identity )
        {
            rejectReason = "the cache was written for " + storedIdentity + ", this is " + identity;
            return false;
        }

        UInt64 size = 0;
        UInt64 checksum = 0;
        if ( !ReadLittleEndian( file, offset, 8, size ) || !ReadLittleEndian( file, offset, 8, checksum ) )
        {
            rejectReason = "the header is cut short";
            return false;
        }
        if ( (UInt64) offset + size != file.GetDataSize() )
        {
            rejectReason = "the size of the payload is " + CORE::ToString( (UInt32) size ) + " bytes but the file holds " + CORE::ToString( file.GetDataSize() - offset );
            return false;
        }
        const void* payload = size > 0 ? file.AsConstTypePtr< char >( offset ) : GUCEF_NULL;
        if ( CORE::CXxHash64::Hash( payload, size ) != checksum )
        {
            rejectReason = "the checksum of the payload does not match";
            return false;
        }

        payloadOffset = offset;
        payloadSize = (UInt32) size;
        return true;
    }

    /** Reads a file and checks it; the file is deleted when it is rejected */
    static bool Read( const CORE::CString& path, const CORE::CString& identity, CORE::CDynamicBuffer& file, UInt32& payloadOffset, UInt32& payloadSize )
    {GUCEF_TRACE;

        if ( !CORE::FileExists( path ) )
            return false;

        CORE::CString reason;
        if ( !file.LoadContentFromFile( path ) )
            reason = "the file cannot be read";
        else
        if ( Decode( file, identity, payloadOffset, payloadSize, reason ) )
            return true;

        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CShaderCacheFile: Rejected " << path << ": " << reason << ". The file is deleted and the cache starts empty" );
        CORE::DeleteFile( path );
        return false;
    }

    /** Writes a file, with the folders of its path */
    static bool Write( const CORE::CString& path, const CORE::CString& identity, const CORE::CDynamicBuffer& payload )
    {GUCEF_TRACE;

        CORE::CDynamicBuffer file;
        if ( !Encode( identity, payload.GetDataSize() > 0 ? payload.AsConstTypePtr< char >() : GUCEF_NULL, payload.GetDataSize(), file ) )
            return false;

        if ( !CORE::CreatePathDirectories( path ) || !file.WriteContentToFile( path, 0, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CShaderCacheFile: Failed to write " << path );
            return false;
        }
        return true;
    }

    /** Makes a name safe as a part of a file name */
    static CORE::CString FileNamePart( const CORE::CString& name )
    {GUCEF_TRACE;

        CORE::CString result;
        for ( UInt32 i=0; i<name.ByteSize()-1; ++i )
        {
            const char c = name.C_String()[ i ];
            const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' );
            result += plain ? c : '_';
        }
        return result.Lowercase();
    }

    private:

    /** Appends a value in little endian byte order, so the files are the same on every platform */
    static void AppendLittleEndian( CORE::CDynamicBuffer& buffer, UInt64 value, UInt32 byteCount )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<byteCount; ++i )
        {
            const UInt8 byte = (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF );
            buffer.Append( &byte, 1 );
        }
    }

    static bool ReadLittleEndian( const CORE::CDynamicBuffer& buffer, UInt32& offset, UInt32 byteCount, UInt64& value )
    {GUCEF_TRACE;

        if ( (UInt64) offset + byteCount > buffer.GetDataSize() )
            return false;

        const UInt8* bytes = buffer.AsConstTypePtr< UInt8 >( offset );
        value = 0;
        for ( UInt32 i=0; i<byteCount; ++i )
            value |= ( (UInt64) bytes[ i ] ) << ( 8 * i );
        offset += byteCount;
        return true;
    }

    CShaderCacheFile( void );   /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H ? */

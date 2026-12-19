/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <string.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreGpuProgramManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlms.h"
#include "OgreHlmsDiskCache.h"
#include "OgreDataStream.h"
#include "OgreException.h"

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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#include "pluginglueOGRENEXT_COgreNextShaderCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextShaderCache::FileMagic = "GUCEFSHC";
const UInt32 COgreNextShaderCache::FileFormatVersion = 1;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Appends a value in little endian byte order, so the files are the same on every platform */
void
AppendLittleEndian( CORE::CDynamicBuffer& buffer, UInt64 value, UInt32 byteCount )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const UInt8 byte = (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF );
        buffer.Append( &byte, 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
ReadLittleEndian( const CORE::CDynamicBuffer& buffer, UInt32& offset, UInt32 byteCount, UInt64& value )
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

/*-------------------------------------------------------------------------*/

/** Makes a name safe as a part of a file name */
CORE::CString
FileNamePart( const CORE::CString& name )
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextShaderCache::COgreNextShaderCache( const CORE::CString& folder )
    : m_folder( folder )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextShaderCache::~COgreNextShaderCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextShaderCache::GetFolder( void ) const
{GUCEF_TRACE;

    return m_folder;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextShaderCache::GetIdentity( Ogre::RenderSystem& renderSystem )
{GUCEF_TRACE;

    CORE::CString identity = "ogrenext=" + CORE::ToString( (UInt32) OGRE_NEXT_VERSION );
    identity += "|renderSystem=" + CORE::CString( renderSystem.getName().c_str() );

    const Ogre::RenderSystemCapabilities* caps = renderSystem.getCapabilities();
    if ( GUCEF_NULL != caps )
    {
        identity += "|device=" + CORE::CString( caps->getDeviceName().c_str() );
        identity += "|driver=" + CORE::CString( caps->getDriverVersion().toString().c_str() );
    }
    return identity;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::EncodeFile( const CORE::CString& identity, const void* payload, UInt32 payloadSize, CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    file.Clear();
    const UInt32 identitySize = identity.ByteSize() - 1;
    file.Append( FileMagic.C_String(), FileMagic.ByteSize() - 1 );
    AppendLittleEndian( file, FileFormatVersion, 4 );
    AppendLittleEndian( file, identitySize, 4 );
    file.Append( identity.C_String(), identitySize );
    AppendLittleEndian( file, payloadSize, 8 );
    AppendLittleEndian( file, CORE::CXxHash64::Hash( payload, payloadSize ), 8 );
    if ( payloadSize > 0 )
        file.Append( payload, payloadSize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::DecodeFile( const CORE::CDynamicBuffer& file ,
                                  const CORE::CString& identity    ,
                                  UInt32& payloadOffset            ,
                                  UInt32& payloadSize              ,
                                  CORE::CString& rejectReason      )
{GUCEF_TRACE;

    const UInt32 magicSize = FileMagic.ByteSize() - 1;
    if ( file.GetDataSize() < magicSize || 0 != memcmp( file.AsConstTypePtr< char >(), FileMagic.C_String(), magicSize ) )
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
    if ( version != FileFormatVersion )
    {
        rejectReason = "the format version is " + CORE::ToString( (UInt32) version ) + ", this library reads " + CORE::ToString( FileFormatVersion );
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

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::ReadCacheFile( const CORE::CString& path          ,
                                     const CORE::CString& identity      ,
                                     CORE::CDynamicBuffer& file         ,
                                     UInt32& payloadOffset              ,
                                     UInt32& payloadSize                ) const
{GUCEF_TRACE;

    if ( !CORE::FileExists( path ) )
        return false;

    CORE::CString reason;
    if ( !file.LoadContentFromFile( path ) )
        reason = "the file cannot be read";
    else
    if ( DecodeFile( file, identity, payloadOffset, payloadSize, reason ) )
        return true;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: Rejected " << path << ": " << reason << ". The file is deleted and the cache starts empty" );
    CORE::DeleteFile( path );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::WriteCacheFile( const CORE::CString& path          ,
                                      const CORE::CString& identity      ,
                                      const CORE::CDynamicBuffer& payload ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer file;
    if ( !EncodeFile( identity, payload.GetDataSize() > 0 ? payload.AsConstTypePtr< char >() : GUCEF_NULL, payload.GetDataSize(), file ) )
        return false;

    if ( !CORE::CreatePathDirectories( path ) || !file.WriteContentToFile( path, 0, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: Failed to write " << path );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextShaderCache::GetMicrocodeFilePath( Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    const CORE::CString renderer = FileNamePart( COgreNextRootSetup::GetRendererName( renderSystem.getName().c_str() ) );
    return CORE::CombinePath( m_folder, "microcode-" + renderer + ".cache" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextShaderCache::GetHlmsFilePath( Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    const CORE::CString renderer = FileNamePart( COgreNextRootSetup::GetRendererName( renderSystem.getName().c_str() ) );
    return CORE::CombinePath( m_folder, "hlms-" + FileNamePart( hlms.getTypeNameStr().c_str() ) + "-" + renderer + ".cache" );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::LoadMicrocodeCache( Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::GpuProgramManager::getSingletonPtr() )
        return false;

    CORE::CDynamicBuffer file;
    UInt32 offset = 0;
    UInt32 size = 0;
    if ( !ReadCacheFile( GetMicrocodeFilePath( renderSystem ), GetIdentity( renderSystem ), file, offset, size ) )
        return false;

    // OgreNext reads the payload without checks, which is why only a payload that passed the checks of the header gets here
    CORE::CDynamicBuffer payload( file.AsConstTypePtr< char >( offset ), size );
    CORE::CDynamicBufferAccess access( payload );
    Ogre::DataStreamPtr stream( OGRE_NEW OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "microcode", true ) );
    Ogre::GpuProgramManager::getSingleton().loadMicrocodeCache( stream );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::SaveMicrocodeCache( Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::GpuProgramManager::getSingletonPtr() || !Ogre::GpuProgramManager::getSingleton().isCacheDirty() )
        return false;

    CORE::CDynamicBuffer payload;
    CORE::CDynamicBufferAccess access( payload );
    Ogre::DataStreamPtr stream( OGRE_NEW OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "microcode" ) );
    Ogre::GpuProgramManager::getSingleton().saveMicrocodeCache( stream );
    stream->close();
    return WriteCacheFile( GetMicrocodeFilePath( renderSystem ), GetIdentity( renderSystem ), payload );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::LoadHlmsCache( Ogre::Root& root, Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer file;
    UInt32 offset = 0;
    UInt32 size = 0;
    if ( !ReadCacheFile( GetHlmsFilePath( hlms, renderSystem ), GetIdentity( renderSystem ), file, offset, size ) )
        return false;

    // OgreNext checks its own format version, the HLMS type, the shader profile and the template checksum when it applies the cache
    try
    {
        CORE::CDynamicBuffer payload( file.AsConstTypePtr< char >( offset ), size );
        CORE::CDynamicBufferAccess access( payload );
        Ogre::DataStreamPtr stream( OGRE_NEW OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "hlms", true ) );
        Ogre::HlmsDiskCache diskCache( root.getHlmsManager() );
        diskCache.loadFrom( stream );
        diskCache.applyTo( &hlms );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: The disk cache of the HLMS " << hlms.getTypeNameStr() << " cannot be used: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::SaveHlmsCache( Ogre::Root& root, Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    try
    {
        CORE::CDynamicBuffer payload;
        CORE::CDynamicBufferAccess access( payload );
        {
            Ogre::DataStreamPtr stream( OGRE_NEW OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "hlms" ) );
            Ogre::HlmsDiskCache diskCache( root.getHlmsManager() );
            diskCache.copyFrom( &hlms );
            diskCache.saveTo( stream );
            stream->close();
        }
        return WriteCacheFile( GetHlmsFilePath( hlms, renderSystem ), GetIdentity( renderSystem ), payload );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: The disk cache of the HLMS " << hlms.getTypeNameStr() << " cannot be saved: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextShaderCache::LoadAll( Ogre::Root& root )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = root.getRenderSystem();
    if ( m_folder.IsNULLOrEmpty() || GUCEF_NULL == renderSystem )
        return 0;

    COgreNextRenderContextScope contextScope;

    UInt32 accepted = 0;
    try
    {
        if ( GUCEF_NULL != Ogre::GpuProgramManager::getSingletonPtr() )
            Ogre::GpuProgramManager::getSingleton().setSaveMicrocodesToCache( true );
        if ( LoadMicrocodeCache( *renderSystem ) )
            ++accepted;

        for ( Ogre::uint32 type = Ogre::HLMS_LOW_LEVEL + 1; type < Ogre::HLMS_MAX; ++type )
        {
            Ogre::Hlms* hlms = root.getHlmsManager()->getHlms( (Ogre::HlmsTypes) type );
            if ( GUCEF_NULL != hlms && LoadHlmsCache( root, *hlms, *renderSystem ) )
                ++accepted;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: Failed to load the shader caches: " << e.getFullDescription() );
    }
    return accepted;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextShaderCache::SaveAll( Ogre::Root& root )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = root.getRenderSystem();
    if ( m_folder.IsNULLOrEmpty() || GUCEF_NULL == renderSystem )
        return 0;

    COgreNextRenderContextScope contextScope;

    UInt32 written = 0;
    try
    {
        if ( SaveMicrocodeCache( *renderSystem ) )
            ++written;

        for ( Ogre::uint32 type = Ogre::HLMS_LOW_LEVEL + 1; type < Ogre::HLMS_MAX; ++type )
        {
            Ogre::Hlms* hlms = root.getHlmsManager()->getHlms( (Ogre::HlmsTypes) type );
            if ( GUCEF_NULL != hlms && SaveHlmsCache( root, *hlms, *renderSystem ) )
                ++written;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextShaderCache: Failed to save the shader caches: " << e.getFullDescription() );
    }
    return written;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H
#include "pluginglueOGRECOMMON_CShaderCacheFile.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CSHADERCACHEFILE_H ? */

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

    return OGRENEXTCOMMON::CShaderCacheFile::Encode( identity, payload, payloadSize, file );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::DecodeFile( const CORE::CDynamicBuffer& file ,
                                  const CORE::CString& identity    ,
                                  UInt32& payloadOffset            ,
                                  UInt32& payloadSize              ,
                                  CORE::CString& rejectReason      )
{GUCEF_TRACE;

    return OGRENEXTCOMMON::CShaderCacheFile::Decode( file, identity, payloadOffset, payloadSize, rejectReason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextShaderCache::GetMicrocodeFilePath( Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    const CORE::CString renderer = OGRENEXTCOMMON::CShaderCacheFile::FileNamePart( COgreNextRootSetup::GetRendererName( renderSystem.getName().c_str() ) );
    return CORE::CombinePath( m_folder, "microcode-" + renderer + ".cache" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextShaderCache::GetHlmsFilePath( Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    const CORE::CString renderer = OGRENEXTCOMMON::CShaderCacheFile::FileNamePart( COgreNextRootSetup::GetRendererName( renderSystem.getName().c_str() ) );
    return CORE::CombinePath( m_folder, "hlms-" + OGRENEXTCOMMON::CShaderCacheFile::FileNamePart( hlms.getTypeNameStr().c_str() ) + "-" + renderer + ".cache" );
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
    if ( !OGRENEXTCOMMON::CShaderCacheFile::Read( GetMicrocodeFilePath( renderSystem ), GetIdentity( renderSystem ), file, offset, size ) )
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
    return OGRENEXTCOMMON::CShaderCacheFile::Write( GetMicrocodeFilePath( renderSystem ), GetIdentity( renderSystem ), payload );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextShaderCache::LoadHlmsCache( Ogre::Root& root, Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer file;
    UInt32 offset = 0;
    UInt32 size = 0;
    if ( !OGRENEXTCOMMON::CShaderCacheFile::Read( GetHlmsFilePath( hlms, renderSystem ), GetIdentity( renderSystem ), file, offset, size ) )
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
        return OGRENEXTCOMMON::CShaderCacheFile::Write( GetHlmsFilePath( hlms, renderSystem ), GetIdentity( renderSystem ), payload );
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

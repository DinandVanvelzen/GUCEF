/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreDataStream.h"
#include "OgreString.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CVfsArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The path with '/' as separator and no separator at the start or the end */
static Ogre::String
NormalizePath( const Ogre::String& path )
{GUCEF_TRACE;

    Ogre::String result = path;
    for ( size_t i=0; i<result.size(); ++i )
        if ( '\\' == result[ i ] )
            result[ i ] = '/';
    while ( !result.empty() && '/' == result[ 0 ] )
        result.erase( 0, 1 );
    while ( !result.empty() && '/' == result[ result.size()-1 ] )
        result.erase( result.size()-1, 1 );
    return result;
}

/*-------------------------------------------------------------------------*/

CVfsArchive::CVfsArchive( const Ogre::String& name     ,
                          const Ogre::String& archType ,
                          GUCEF::VFS::CVFS& vfs        )
    : Ogre::Archive( name, archType )
    , m_vfs( vfs )
    , m_root( NormalizePath( name ) )
{GUCEF_TRACE;

    mReadOnly = true;
}

/*-------------------------------------------------------------------------*/

CVfsArchive::~CVfsArchive()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CVfsArchive::isCaseSensitive( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CVfsArchive::load( void )
{GUCEF_TRACE;

    // nothing is read ahead: every query asks the VFS
}

/*-------------------------------------------------------------------------*/

void
CVfsArchive::unload( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Ogre::String
CVfsArchive::GetVfsPath( const Ogre::String& name ) const
{GUCEF_TRACE;

    return m_root + "/" + NormalizePath( name );
}

/*-------------------------------------------------------------------------*/

Ogre::String
CVfsArchive::RelativeToRoot( const Ogre::String& name ) const
{GUCEF_TRACE;

    const Ogre::String normalized = NormalizePath( name );
    const Ogre::String prefix = m_root + "/";
    if ( 0 == normalized.compare( 0, prefix.size(), prefix ) )
        return normalized.substr( prefix.size() );
    return Ogre::String();
}

/*-------------------------------------------------------------------------*/

Ogre::DataStreamPtr
CVfsArchive::open( const Ogre::String& filename, bool readOnly )
{GUCEF_TRACE;

    GUCEF::CORE::CDynamicBuffer buffer;
    if ( !m_vfs.LoadFile( buffer, GUCEF::CORE::CString( GetVfsPath( filename ).c_str() ), "rb" ) )
        return Ogre::DataStreamPtr();

    const size_t size = (size_t) buffer.GetDataSize();
    Ogre::MemoryDataStream* stream = OGRE_NEW Ogre::MemoryDataStream( filename, size, true, true );
    if ( size > 0 )
        memcpy( stream->getPtr(), buffer.GetConstBufferPtr(), size );
    return Ogre::DataStreamPtr( stream );
}

/*-------------------------------------------------------------------------*/

void
CVfsArchive::GetNames( bool recursive, bool dirs, Ogre::StringVector& names ) const
{GUCEF_TRACE;

    GUCEF::VFS::CVFS::TStringVector found;
    const GUCEF::CORE::CString location = GUCEF::CORE::CString( ( m_root + "/" ).c_str() );
    if ( dirs )
        m_vfs.GetDirList( found, location, recursive, true, GUCEF::CORE::CString::Empty, GUCEF_UINT32MAX );
    else
        m_vfs.GetFileList( found, location, recursive, true, GUCEF::CORE::CString::Empty, GUCEF_UINT32MAX );

    for ( size_t i=0; i<found.size(); ++i )
    {
        const Ogre::String relative = RelativeToRoot( found[ i ].C_String() );
        if ( !relative.empty() )
            names.push_back( relative );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::StringVectorPtr
CVfsArchive::list( bool recursive, bool dirs )
{GUCEF_TRACE;

    Ogre::StringVectorPtr result( OGRE_NEW_T( Ogre::StringVector, Ogre::MEMCATEGORY_GENERAL )(), Ogre::SPFM_DELETE_T );
    GetNames( recursive, dirs, *result );
    return result;
}

/*-------------------------------------------------------------------------*/

Ogre::FileInfoListPtr
CVfsArchive::listFileInfo( bool recursive, bool dirs )
{GUCEF_TRACE;

    Ogre::StringVector names;
    GetNames( recursive, dirs, names );

    Ogre::FileInfoListPtr result( OGRE_NEW_T( Ogre::FileInfoList, Ogre::MEMCATEGORY_GENERAL )(), Ogre::SPFM_DELETE_T );
    for ( size_t i=0; i<names.size(); ++i )
    {
        Ogre::FileInfo info;
        info.archive = this;
        info.filename = names[ i ];
        Ogre::StringUtil::splitFilename( names[ i ], info.basename, info.path );
        info.compressedSize = 0;
        info.uncompressedSize = 0;
        if ( !dirs )
        {
            const size_t size = (size_t) m_vfs.GetFileSize( GUCEF::CORE::CString( GetVfsPath( names[ i ] ).c_str() ) );
            info.compressedSize = size;
            info.uncompressedSize = size;
        }
        result->push_back( info );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

Ogre::StringVectorPtr
CVfsArchive::find( const Ogre::String& pattern, bool recursive, bool dirs )
{GUCEF_TRACE;

    Ogre::StringVector names;
    GetNames( recursive, dirs, names );

    // a pattern with a directory in it is matched against the whole name, any other against the name of the file
    const bool matchWholeName = Ogre::String::npos != pattern.find( '/' );
    Ogre::StringVectorPtr result( OGRE_NEW_T( Ogre::StringVector, Ogre::MEMCATEGORY_GENERAL )(), Ogre::SPFM_DELETE_T );
    for ( size_t i=0; i<names.size(); ++i )
    {
        Ogre::String base, path;
        Ogre::StringUtil::splitFilename( names[ i ], base, path );
        if ( Ogre::StringUtil::match( matchWholeName ? names[ i ] : base, pattern, true ) )
            result->push_back( names[ i ] );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CVfsArchive::exists( const Ogre::String& filename )
{GUCEF_TRACE;

    return m_vfs.FileExists( GUCEF::CORE::CString( GetVfsPath( filename ).c_str() ) );
}

/*-------------------------------------------------------------------------*/

time_t
CVfsArchive::getModifiedTime( const Ogre::String& filename )
{GUCEF_TRACE;

    const GUCEF::CORE::CDateTime time = m_vfs.GetFileModificationTime( GUCEF::CORE::CString( GetVfsPath( filename ).c_str() ) );
    return (time_t) time.ToWallClockSecondsSinceUnixEpoch();
}

/*-------------------------------------------------------------------------*/

Ogre::FileInfoListPtr
CVfsArchive::findFileInfo( const Ogre::String& pattern, bool recursive, bool dirs )
{GUCEF_TRACE;

    Ogre::StringVectorPtr names = find( pattern, recursive, dirs );
    Ogre::FileInfoListPtr result( OGRE_NEW_T( Ogre::FileInfoList, Ogre::MEMCATEGORY_GENERAL )(), Ogre::SPFM_DELETE_T );
    for ( size_t i=0; i<names->size(); ++i )
    {
        Ogre::FileInfo info;
        info.archive = this;
        info.filename = (*names)[ i ];
        Ogre::StringUtil::splitFilename( (*names)[ i ], info.basename, info.path );
        info.compressedSize = 0;
        info.uncompressedSize = 0;
        if ( !dirs )
        {
            const size_t size = (size_t) m_vfs.GetFileSize( GUCEF::CORE::CString( GetVfsPath( (*names)[ i ] ).c_str() ) );
            info.compressedSize = size;
            info.uncompressedSize = size;
        }
        result->push_back( info );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

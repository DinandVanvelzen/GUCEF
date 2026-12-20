/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVFS_CArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CArchive::CArchive( void )
    : CORE::CObservingNotifier()
    , CORE::CIDirectoryWatcher()
    , CORE::CTDynamicDestructorBase< CVFSHandle >() 
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/
    
CArchive::CArchive( const CArchive& src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/
    
CArchive::~CArchive()
{GUCEF_TRACE;

}
    
/*-------------------------------------------------------------------------*/
    
CArchive&
CArchive::operator=( const CArchive& src )
{GUCEF_TRACE;

    return *this;
}

/*-------------------------------------------------------------------------*/

TBasicVfsResourcePtr 
CArchive::GetFileAs( const CString& file                     ,
                     const CORE::CResourceMetaData& metaData ,
                     const char* mode                        ,
                     const UInt32 memLoadSize                ,
                     const bool overwrite                    )
{GUCEF_TRACE;

    return TBasicVfsResourcePtr();
}

/*-------------------------------------------------------------------------*/

bool 
CArchive::AddDirToWatch( const CString& dirToWatch       ,
                         const CDirWatchOptions& options ,
                         bool tryToCreatePathIfNotExists )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::RemoveDirToWatch( const CString& dirToWatch )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::RemoveAllWatches( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CArchive::GetAllWatchedDirs( CString::StringSet& dirs ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CArchive::IsDirectoryWatchingSupported( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/
 
bool
CArchive::IsHealthy( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::IsConnected( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::SetFileMetaData( const CString& filePath                 ,
                           const CORE::CResourceMetaData& metaData )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::MoveFileAtomically( const CString& oldFilePath ,
                              const CString& newFilePath ,
                              const bool overwrite       )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::StoreAsFileAtomically( const CString& filePath          ,
                                 const CORE::CDynamicBuffer& data ,
                                 const bool overwrite             )
{GUCEF_TRACE;

    if ( filePath.IsNULLOrEmpty() )
        return false;
    if ( !overwrite && FileExists( filePath ) )
        return false;

    // a temporary sibling of the file, so that the move is within the one archive; named so that two writers do not meet
    CString tempPath = filePath + ".tmp";
    UInt8 randomBytes[ 4 ];
    if ( CORE::CRandom::GetRandomBytes( randomBytes, sizeof( randomBytes ) ) )
        tempPath += CORE::Base16Encode( randomBytes, sizeof( randomBytes ) ).Lowercase();

    if ( !StoreAsFile( tempPath, data, 0, true ) )
    {
        // a part of the temporary may have been written
        DeleteFile( tempPath );
        return false;
    }
    if ( !MoveFileAtomically( tempPath, filePath, overwrite ) )
    {
        DeleteFile( tempPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::Refresh( CORE::CString& failureReason )
{GUCEF_TRACE;

    return REFRESH_FAILED != RefreshWithResult( failureReason );
}

/*-------------------------------------------------------------------------*/

TRefreshResult
CArchive::RefreshWithResult( CORE::CString& failureReason )
{GUCEF_TRACE;

    failureReason.Clear();
    return REFRESH_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::GetNativePath( const CString& archivePath ,
                         CString& nativePath        ) const
{GUCEF_TRACE;

    nativePath.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

CVfsDigest
CArchive::GetFileDigest( const CString& file ) const
{GUCEF_TRACE;

    return CVfsDigest( CVfsDigest::ALGORITHM_UNKNOWN, GetFileHash( file ) );
}

/*-------------------------------------------------------------------------*/

bool
CArchive::LoadArchive( const CArchiveSettings& settings ,
                       TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    return LoadArchive( settings.GetArchiveName(), vfsResource, settings.GetWriteableRequested() );
}

/*-------------------------------------------------------------------------*/

bool
CArchive::CanLoadFromResource( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CIRemoteArchive*
CArchive::GetRemoteArchiveInterface( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool 
CArchive::TryResolveSpecialDir( CORE::TSpecialDirs dir, CString& resolvedPath ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::CreateDir( const CString& dirPath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::DeleteDir( const CString& dirPath, bool deleteContents )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::MoveDir( const CString& oldDirPath, const CString& newDirPath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::DeleteLink( const CString& linkPath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CArchive::GetRawArchiveEntries( TArchiveEntryInfoVector& outEntries ) const
{GUCEF_TRACE;

    outEntries.clear();
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

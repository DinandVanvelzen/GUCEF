/*
 *  vfspluginCFB: Generic GUCEF VFS plugin for Microsoft Compound File Binary containers
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <string.h>

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "vfspluginCFB_CCfbArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace CFB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const VFS::CString CCfbArchive::CfbArchiveTypeName = "cfb";

/** A storage that is still to be listed, with its path from the root of the archive and relative to the start of the listing */
struct SPendingStorage
{
    UInt32 storageIndex;
    VFS::CString path;
    VFS::CString relativePath;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CCfbArchive::CCfbArchive( void )
    : CArchive()
    , m_archiveName()
    , m_archivePath()
    , m_loadError()
    , m_document()
    , m_containerResource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCfbArchive::~CCfbArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::LoadArchive( const VFS::CString& archiveName ,
                          const VFS::CString& archivePath ,
                          CORE::IOAccessPtr containerAccess )
{GUCEF_TRACE;

    if ( containerAccess.IsNULL() )
        return false;

    UnloadArchive();

    TCfbDocumentPtr document( GUCEF_NEW CCfbDocument() );
    CORE::CString error;
    if ( !document->Load( containerAccess, error ) )
    {
        m_loadError = error;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CfbArchive: Failed to load compound file \"" << archiveName << "\": " << error );
        return false;
    }

    m_document = document;
    m_archiveName = archiveName;
    m_archivePath = archivePath;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CfbArchive: Loaded compound file \"" << m_archiveName << "\" version "
        << m_document->GetMajorVersion() << "." << m_document->GetMinorVersion() << " with " << m_document->GetEntryCount() << " directory entries" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    // This is a read only format
    if ( settings.GetWriteableRequested() )
        return false;

    CORE::IOAccessPtr container( GUCEF_NEW CORE::CFileAccess( settings.GetActualArchivePath(), "rb" ) );
    if ( !container->Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CfbArchive: Failed to open compound file: " << settings.GetActualArchivePath() );
        return false;
    }
    return LoadArchive( settings.GetArchiveName(), settings.GetArchivePath(), container );
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::LoadArchive( const VFS::CString& archiveName       ,
                          VFS::TBasicVfsResourcePtr vfsResource ,
                          const bool writeableRequest           )
{GUCEF_TRACE;

    if ( writeableRequest || vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
        return false;

    if ( !LoadArchive( archiveName, vfsResource->GetFilePath(), vfsResource->GetAccess() ) )
        return false;

    // The resource owns the access object and perhaps more, so keep it for as long as we use the container
    m_containerResource = vfsResource;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::UnloadArchive( void )
{GUCEF_TRACE;

    // Open streams keep the document alive on their own
    m_document.Unlink();
    m_containerResource.Unlink();
    m_loadError.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::FindStream( const VFS::CString& path, UInt32& entryIndex ) const
{GUCEF_TRACE;

    if ( m_document.IsNULL() )
        return false;
    return m_document->FindEntry( path, entryIndex ) && m_document->GetEntry( entryIndex ).IsStream();
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CCfbArchive::OpenEntry( UInt32 entryIndex, const VFS::UInt32 memLoadSize, VFS::CVFSHandle::TDynamicBufferPtr& memoryBuffer ) const
{GUCEF_TRACE;

    const CCfbEntry& entry = m_document->GetEntry( entryIndex );
    if ( !entry.IsStream() )
        return CORE::IOAccessPtr();

    if ( entry.size <= memLoadSize )
    {
        VFS::CVFSHandle::TDynamicBufferPtr buffer( GUCEF_NEW CORE::CDynamicBuffer( (VFS::UInt32) entry.size + 1, true ) );
        buffer->SetDataSize( (VFS::UInt32) entry.size );
        if ( entry.size > 0 && entry.size != m_document->ReadStream( entryIndex, 0, buffer->GetBufferPtr(), entry.size ) )
            return CORE::IOAccessPtr();

        // the buffer is handed over as a constant one, which makes the access read only
        memoryBuffer = buffer;
        return CORE::DynamicBufferAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( static_cast< const CORE::CDynamicBuffer& >( *buffer ) ) );
    }
    return CORE::IOAccessPtr( GUCEF_NEW CCfbStreamAccess( m_document, entryIndex ) );
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CCfbArchive::GetFile( const VFS::CString& file      ,
                      const char* mode              ,
                      const VFS::UInt32 memLoadSize ,
                      const bool overwrite          )
{GUCEF_TRACE;

    // read only
    if ( GUCEF_NULL == mode || *mode != 'r' || GUCEF_NULL != strchr( mode, '+' ) )
        return VFS::TBasicVfsResourcePtr();

    UInt32 entryIndex = 0;
    if ( !FindStream( file, entryIndex ) )
        return VFS::TBasicVfsResourcePtr();

    VFS::CVFSHandle::TDynamicBufferPtr memoryBuffer;
    CORE::IOAccessPtr access = OpenEntry( entryIndex, memLoadSize, memoryBuffer );
    if ( access.IsNULL() )
        return VFS::TBasicVfsResourcePtr();

    CORE::CString filePath = m_archivePath;
    CORE::AppendToPath( filePath, file );
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, m_document->GetEntry( entryIndex ).name, filePath, memoryBuffer ), this );
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::StoreAsFile( const CORE::CString& filepath    ,
                          const CORE::CDynamicBuffer& data ,
                          const CORE::UInt64 offset        ,
                          const bool overwrite             )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CCfbArchive::AppendListing( TStringVector& outputList                    ,
                            UInt32 startIndex                            ,
                            const VFS::CString& mountLocation            ,
                            bool wantDirs                                ,
                            bool recursive                               ,
                            bool includePathInName                       ,
                            const CORE::CString::StringSet& nameFilters  ,
                            UInt32 maxListEntries                        ) const
{GUCEF_TRACE;

    // The storages still to be listed with their path from the root of the archive and relative to the start.
    // A walk with a stack of its own keeps deep trees from using the call stack.
    typedef SPendingStorage SPending;
    GUCEF::vector< SPending > pending;
    SPending first;
    first.storageIndex = startIndex;
    first.path = m_document->GetEntryPath( startIndex );
    pending.push_back( first );

    while ( !pending.empty() )
    {
        const SPending current = pending.back();
        pending.pop_back();

        GUCEF::vector< SPending > subStorages;
        const CCfbEntry& storage = m_document->GetEntry( current.storageIndex );
        for ( GUCEF::vector< UInt32 >::const_iterator c = storage.children.begin(); c != storage.children.end(); ++c )
        {
            const CCfbEntry& entry = m_document->GetEntry( *c );
            const VFS::CString path = current.path.IsNULLOrEmpty() ? entry.name : current.path + "/" + entry.name;
            const VFS::CString relativePath = current.relativePath.IsNULLOrEmpty() ? entry.name : current.relativePath + "/" + entry.name;

            if ( entry.IsStorage() == wantDirs && VFS::CVFS::FilterValidation( entry.name, nameFilters ) )
            {
                if ( outputList.size() >= maxListEntries )
                    return;

                VFS::CString listed = entry.name;
                if ( includePathInName )
                    listed = CORE::CombinePath( mountLocation, path ).ReplaceChar( '\\', '/' );
                else
                if ( wantDirs )
                    listed = relativePath;
                if ( wantDirs )
                    listed += '/';
                outputList.push_back( listed );
            }

            if ( recursive && entry.IsStorage() )
            {
                SPending sub;
                sub.storageIndex = *c;
                sub.path = path;
                sub.relativePath = relativePath;
                subStorages.push_back( sub );
            }
        }

        // the sub storages are listed in the order of their names
        for ( GUCEF::vector< SPending >::reverse_iterator r = subStorages.rbegin(); r != subStorages.rend(); ++r )
            pending.push_back( *r );
    }
}

/*-------------------------------------------------------------------------*/

void
CCfbArchive::GetFileList( TStringVector& outputList                   ,
                          const CORE::CString& mountLocation          ,
                          const CORE::CString& archiveLocation        ,
                          bool recursive                              ,
                          bool includePathInFilename                  ,
                          const CORE::CString::StringSet& nameFilters ,
                          UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    UInt32 storageIndex = 0;
    if ( m_document.IsNULL() || !m_document->FindEntry( archiveLocation, storageIndex ) || !m_document->GetEntry( storageIndex ).IsStorage() )
        return;
    AppendListing( outputList, storageIndex, mountLocation, false, recursive, includePathInFilename, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

void
CCfbArchive::GetDirList( TStringVector& outputList                   ,
                         const CORE::CString& mountLocation          ,
                         const CORE::CString& archiveLocation        ,
                         bool recursive                              ,
                         bool includeParentDirInName                 ,
                         const CORE::CString::StringSet& nameFilters ,
                         UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    UInt32 storageIndex = 0;
    if ( m_document.IsNULL() || !m_document->FindEntry( archiveLocation, storageIndex ) || !m_document->GetEntry( storageIndex ).IsStorage() )
        return;
    AppendListing( outputList, storageIndex, mountLocation, true, recursive, includeParentDirInName, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::MoveFile( const VFS::CString& oldFilePath ,
                       const VFS::CString& newFilePath ,
                       const bool overwrite            )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::GetFileMetaData( const VFS::CString& filePath      ,
                              CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();

    UInt32 entryIndex = 0;
    if ( m_document.IsNULL() || !m_document->FindEntry( filePath, entryIndex ) )
        return false;
    const CCfbEntry& entry = m_document->GetEntry( entryIndex );

    metaData.resourceExists = true;
    metaData.name = entry.name;
    metaData.hasName = true;
    metaData.modifiedDateTime = entry.modifiedTime;
    metaData.hasModifiedDateTime = true;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;
    if ( entry.IsStream() )
    {
        metaData.resourceSizeInBytes = entry.size;
        metaData.hasResourceSizeInBytes = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    return FindStream( filePath, entryIndex );
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    return !m_document.IsNULL() && m_document->FindEntry( dirPath, entryIndex ) && m_document->GetEntry( entryIndex ).IsStorage();
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CCfbArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( FindStream( filePath, entryIndex ) )
        return m_document->GetEntry( entryIndex ).size;
    return 0;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CCfbArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindStream( file, entryIndex ) )
        return VFS::CString::Empty;

    VFS::CVFSHandle::TDynamicBufferPtr memoryBuffer;
    CORE::IOAccessPtr access = OpenEntry( entryIndex, 0, memoryBuffer );
    if ( access.IsNULL() )
        return VFS::CString::Empty;

    VFS::UInt8 digest[ 16 ];
    if ( 0 != CORE::md5fromfile( access->CStyleAccess(), digest ) )
    {
        return CORE::MD5ToString( digest );
    }
    return VFS::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CDateTime
CCfbArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !m_document.IsNULL() && m_document->FindEntry( filePath, entryIndex ) )
        return m_document->GetEntry( entryIndex ).modifiedTime;
    return CORE::CDateTime();
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CCfbArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CCfbArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CCfbArchive::GetType( void ) const
{GUCEF_TRACE;

    return CfbArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CCfbArchive::GetLoadError( void ) const
{GUCEF_TRACE;

    return m_loadError;
}

/*-------------------------------------------------------------------------*/

const TCfbDocumentPtr&
CCfbArchive::GetDocument( void ) const
{GUCEF_TRACE;

    return m_document;
}

/*-------------------------------------------------------------------------*/

void
CCfbArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != objectToBeDestroyed )
    {
        objectToBeDestroyed->GetAccess().Unlink();
        GUCEF_DELETE objectToBeDestroyed;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

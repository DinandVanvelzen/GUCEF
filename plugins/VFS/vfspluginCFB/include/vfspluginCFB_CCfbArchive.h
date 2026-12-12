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

#ifndef GUCEF_VFSPLUGIN_CFB_CCFBARCHIVE_H
#define GUCEF_VFSPLUGIN_CFB_CCFBARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFSPLUGIN_CFB_CCFBSTREAMACCESS_H
#include "vfspluginCFB_CCfbStreamAccess.h"
#define GUCEF_VFSPLUGIN_CFB_CCFBSTREAMACCESS_H
#endif /* GUCEF_VFSPLUGIN_CFB_CCFBSTREAMACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_CFB_MACROS_H
#include "vfspluginCFB_macros.h"
#define GUCEF_VFSPLUGIN_CFB_MACROS_H
#endif /* GUCEF_VFSPLUGIN_CFB_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Read only archive for Microsoft Compound File Binary containers ([MS-CFB] versions 3 and 4), the format of
 *  the legacy Office documents, MSI installers and 3ds Max scene files. Storages are directories and streams
 *  are files; the root storage is the root of the archive.
 *
 *  The container is accessed through an IO access object, so it can come from a file or from a resource inside
 *  another archive. Nothing is extracted: streams are served from the sectors of the container. Stream
 *  data below the cutoff of the mini stream is served from the mini stream.
 *
 *  Names: stream and storage names are UTF-16 in the container and are served as UTF-8. Control characters are
 *  kept (the "\x05SummaryInformation" stream of the property sets has one). The path separators '/' and '\' can occur
 *  in a name: they are served as "%2F" and "%5C". Lookups ignore case, as compound files do; listings return
 *  the names as stored.
 */
class CCfbArchive : public VFS::CArchive
{
    public:

    static const VFS::CString CfbArchiveTypeName;

    CCfbArchive( void );

    virtual ~CCfbArchive();

    virtual VFS::TBasicVfsResourcePtr GetFile( const VFS::CString& file          ,
                                               const char* mode = "rb"           ,
                                               const VFS::UInt32 memLoadSize = 0 ,
                                               const bool overwrite = false      ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StoreAsFile( const CORE::CString& filepath    ,
                              const CORE::CDynamicBuffer& data ,
                              const CORE::UInt64 offset        ,
                              const bool overwrite             ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetFileList( TStringVector& outputList                                                    ,
                              const CORE::CString& mountLocation                                           ,
                              const CORE::CString& archiveLocation                                         ,
                              bool recursive = false                                                       ,
                              bool includePathInFilename = false                                           ,
                              const CORE::CString::StringSet& nameFilters = CORE::CString::EmptyStringSet  ,
                              UInt32 maxListEntries = GUCEF_UINT32MAX                                      ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDirList( TStringVector& outputList                                                    ,
                             const CORE::CString& mountLocation                                           ,
                             const CORE::CString& archiveLocation                                         ,
                             bool recursive = false                                                       ,
                             bool includeParentDirInName = false                                          ,
                             const CORE::CString::StringSet& nameFilters = CORE::CString::EmptyStringSet  ,
                             UInt32 maxListEntries = GUCEF_UINT32MAX                                      ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DeleteFile( const VFS::CString& filePath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MoveFile( const VFS::CString& oldFilePath ,
                           const VFS::CString& newFilePath ,
                           const bool overwrite            ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetFileMetaData( const VFS::CString& filePath      ,
                                  CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirExists( const VFS::CString& dirPath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual VFS::UInt64 GetFileSize( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual VFS::CString GetFileHash( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CDateTime GetFileModificationTime( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetArchiveName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Loads the container from the file the settings point to */
    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    /** Loads the container from an already opened resource, for example a file inside another archive */
    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE;

    /** Loads the container from an IO access object. The access stays in use until the archive is unloaded */
    bool LoadArchive( const VFS::CString& archiveName ,
                      const VFS::CString& archivePath ,
                      CORE::IOAccessPtr containerAccess );

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Why the last load failed, empty if it did not */
    const VFS::CString& GetLoadError( void ) const;

    /** The loaded container structure, null if unloaded */
    const TCfbDocumentPtr& GetDocument( void ) const;

    private:

    CCfbArchive( const CCfbArchive& src );
    CCfbArchive& operator=( const CCfbArchive& src );

    /**
     *  Opens a stream. A stream of up to memLoadSize bytes is read into memory: the buffer is given
     *  back, to be kept for as long as the read only access to it is used, which is the job of the file handle.
     */
    CORE::IOAccessPtr OpenEntry( UInt32 entryIndex, const VFS::UInt32 memLoadSize, VFS::CVFSHandle::TDynamicBufferPtr& memoryBuffer ) const;

    bool FindStream( const VFS::CString& path, UInt32& entryIndex ) const;

    void AppendListing( TStringVector& outputList                    ,
                        UInt32 startIndex                            ,
                        const VFS::CString& mountLocation            ,
                        bool wantDirs                                ,
                        bool recursive                               ,
                        bool includePathInName                       ,
                        const CORE::CString::StringSet& nameFilters  ,
                        UInt32 maxListEntries                        ) const;

    private:

    VFS::CString m_archiveName;
    VFS::CString m_archivePath;
    VFS::CString m_loadError;
    TCfbDocumentPtr m_document;
    VFS::TBasicVfsResourcePtr m_containerResource;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_CFB_CCFBARCHIVE_H ? */

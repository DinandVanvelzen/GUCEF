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

#ifndef GUCEF_VFS_CFILESYSTEMARCHIVE_H
#define GUCEF_VFS_CFILESYSTEMARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H
#include "gucefCORE_CFileSystemDirectoryWatcher.h"
#define GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H
#endif /* GUCEF_CORE_CFILESYSTEMDIRECTORYWATCHER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GUCEF_VFS_PUBLIC_CPP CFileSystemArchive : public CArchive
{
    public:
    
    CFileSystemArchive( void );
    
    CFileSystemArchive( const CString& archiveName ,
                        const CString& rootDir     ,
                        const bool writeable       );
    
    virtual ~CFileSystemArchive();
    
    virtual TBasicVfsResourcePtr GetFile( const CString& file          ,
                                          const char* mode = "rb"      ,
                                          const UInt32 memLoadSize = 0 ,
                                          const bool overwrite = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TBasicVfsResourcePtr GetFileAs( const CString& file                     ,
                                            const CORE::CResourceMetaData& metaData ,
                                            const char* mode = "wb"                 ,
                                            const UInt32 memLoadSize = 0            ,
                                            const bool overwrite = false            ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StoreAsFile( const CORE::CString& filepath    ,
                              const CORE::CDynamicBuffer& data ,
                              const CORE::UInt64 offset        ,
                              const bool overwrite             ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetFileList( TStringVector& outputList                                       ,
                              const CString& mountLocation                                    , 
                              const CString& archiveLocation                                  ,
                              bool recursive = false                                          ,
                              bool includePathInFilename = false                              ,
                              const CString::StringSet& nameFilters = CString::EmptyStringSet ,
                              UInt32 maxListEntries = GUCEF_UINT32MAX                         ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDirList( TStringVector& outputList                                       ,
                             const CString& mountLocation                                    ,  
                             const CString& archiveLocation                                  ,
                             bool recursive = false                                          ,
                             bool includeParentDirInName = false                             ,
                             const CString::StringSet& nameFilters = CString::EmptyStringSet ,
                             UInt32 maxListEntries = GUCEF_UINT32MAX                         ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual bool DeleteFile( const CString& filePath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MoveFile( const CString& oldFilePath ,
                           const CString& newFilePath ,
                           const bool overwrite       ) GUCEF_VIRTUAL_OVERRIDE;

    /** CORE::MoveFileAtomically: a rename within the file system, never a copy */
    virtual bool MoveFileAtomically( const CString& oldFilePath ,
                                     const CString& newFilePath ,
                                     const bool overwrite       ) GUCEF_VIRTUAL_OVERRIDE;

    /** CORE::WriteFileAtomically: the data and the directory entry are synced to storage before it returns; without overwrite the rename never replaces a file another writer made */
    virtual bool StoreAsFileAtomically( const CString& filePath          ,
                                        const CORE::CDynamicBuffer& data ,
                                        const bool overwrite             ) GUCEF_VIRTUAL_OVERRIDE;

    /** The root directory of the archive with the path appended */
    virtual bool GetNativePath( const CString& archivePath ,
                                CString& nativePath        ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual bool FileExists( const CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirExists( const CString& dirPath ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual UInt64 GetFileSize( const CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetFileMetaData( const CString& filePath                 ,
                                  const CORE::CResourceMetaData& metaData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetFileMetaData( const CString& filePath           ,
                                  CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual CString GetFileHash( const CString& file ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The MD5 of the content, 32 lower case hexadecimal characters; empty for a file that is not there */
    virtual CVfsDigest GetFileDigest( const CString& file ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual CORE::CDateTime GetFileModificationTime( const CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual const CString& GetArchiveName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;
    
    virtual bool LoadArchive( const CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CString& archiveName  ,
                              TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest      ) GUCEF_VIRTUAL_OVERRIDE;
    
    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;
    
    virtual void DestroyObject( CVFSHandle* sharedPointer ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDirectoryWatchingSupported( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AddDirToWatch( const CString& dirToWatch       ,
                                const CDirWatchOptions& options ,
                                bool tryToCreatePathIfNotExists ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveDirToWatch( const CString& dirToWatch ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveAllWatches( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetAllWatchedDirs( CString::StringSet& dirs ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHealthy( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE; 

    /**
     *  member function to allow the archive to resolve special directories
     *  like the user's home directory, the current working directory, etc.
     *  Redirects to O/S filesystem implementation.
     */
    virtual bool TryResolveSpecialDir( CORE::TSpecialDirs dir, CString& resolvedPath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CreateDir( const CString& dirPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DeleteDir( const CString& dirPath, bool deleteContents ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MoveDir( const CString& oldDirPath, const CString& newDirPath ) GUCEF_VIRTUAL_OVERRIDE;

    /** CORE::DeleteLink: the link goes, the target of the link stays */
    virtual bool DeleteLink( const CString& linkPath ) GUCEF_VIRTUAL_OVERRIDE;
    
    const CString& GetRootDir( void ) const;

    protected:

    /**
     *  Event callback member function.
     *
     *  @param notifier the notifier that sent the notification
     *  @param eventid the unique event id for an event
     *  @param eventdata optional notifier defined userdata
     */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
    
    private:

    /** Whether a path of the archive stays in it: no ".." segment takes it out of the root */
    static bool IsWithinArchive( const CString& archivePath );

    private:

    CORE::CString GetVfsPathForFileSystemPath( const CORE::CString& fsPath ) const;

    void OnDirectoryWatcherEvent( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventid  ,
                                  CORE::CICloneable* eventdata );
    
    void GetListFromRoot( const CORE::CString& actualFsDir            , 
                          const CString& vfsMountLocation             , 
                          const CString& vfsArchiveLocation           ,
                          bool recursive                              , 
                          bool includePathInFilename                  , 
                          const CORE::CString::StringSet& nameFilters , 
                          TStringVector& outputList                   , 
                          bool addFiles                               ,
                          bool addDirs                                ,
                          UInt32 maxListEntries                       ,
                          const CString& relativeDir                  ) const;
    
    TBasicVfsResourcePtr LoadFromDisk( const CString& file                     ,
                                       const char* mode                        ,
                                       const CORE::CResourceMetaData* metaData ,
                                       const UInt32 memLoadSize = 0            ,
                                       const bool overwrite = false            );

    /**
     *  Takes the files the archive changes out of the memory cache of small files, so the next read loads them from
     *  disk. Handles that are open keep the buffer they have. With asDirectory every file below the path goes
     */
    void ForgetCachedFiles( const CString& fsPath, bool asDirectory ) const;

    private:
    typedef CORE::CTSharedPtr< CORE::CDynamicBuffer, MT::CMutex > TDynamicBufferPtr;

    /** A small file in memory, with the state of the file on disk when it was read */
    struct SCachedFile
    {
        TDynamicBufferPtr buffer;
        UInt64 sizeInBytes;
        CORE::CDateTime modificationTime;
        bool hasModificationTime;
    };
    typedef std::map< CString, SCachedFile > TFileMemCache;

    /**
     *  Whether the cached copy can be handed out again: another handle still uses it and the file on disk has the size
     *  and modification time it had when it was read. The handles release the buffer by reference count, the archive
     *  is not told, so an entry only the cache holds is of a file nobody has open: it is read from disk again
     */
    static bool IsCachedFileCurrent( const CString& fsPath, const SCachedFile& cachedFile );

    /** Takes the entries out of the cache that no open handle uses anymore. The cache lock must be held */
    void ForgetUnusedCachedFiles( void );
    
    mutable MT::CMutex m_diskCacheLock;     /**< guards m_diskCacheList: files are opened and released on any thread */
    TFileMemCache m_diskCacheList;
    CString m_rootDir;
    CString m_archiveName;
    bool m_writable;
    bool m_followSymlinks;                  /**< whether a recursive listing goes into directories that are symbolic links, the archive setting "followSymlinks", off by default */
    CORE::CFileSystemDirectoryWatcher m_fsWatcher;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTFactory< VFS::CArchive, CFileSystemArchive, MT::CMutex > TFileSystemArchiveFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_VFS_CFILESYSTEMARCHIVE_H ? */

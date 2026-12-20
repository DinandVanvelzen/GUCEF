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

#ifndef GUCEF_VFS_CARCHIVE_H
#define GUCEF_VFS_CARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <set>
#include <vector>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_CTBASICSHAREDPTR_H
#include "CTBasicSharedPtr.h"
#define GUCEF_CORE_CTBASICSHAREDPTR_H
#endif /* GUCEF_CORE_CTBASICSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIDIRECTORYWATCHER_H
#include "gucefCORE_CIDirectoryWatcher.h"
#define GUCEF_CORE_CIDIRECTORYWATCHER_H
#endif /* GUCEF_CORE_CIDIRECTORYWATCHER_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"     /* handle for VFS ref counted recources */
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_VFS_ETYPES_H
#include "gucefVFS_ETypes.h"
#define GUCEF_VFS_ETYPES_H
#endif /* GUCEF_VFS_ETYPES_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_VFS_CVFSDIGEST_H
#include "gucefVFS_CVfsDigest.h"
#define GUCEF_VFS_CVFSDIGEST_H
#endif /* GUCEF_VFS_CVFSDIGEST_H ? */

#undef MoveFile

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

class CIRemoteArchive;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Base class abstraction for all types of archives that can be mounted into the VFS
 *  An archive is simply a type of file system container which may or may not support
 *  all the features of the local O/S filesystem and it may or may not be abstracting away
 *  complexity that would normally prevent the "archive" from otherwise being thought of 
 *  and used as a local filesystem.
 *  One possible example is a remote archive like cloud storage.
 *  Another example is a zip archive, another is a ISO disc image.
 */
class GUCEF_VFS_PUBLIC_CPP CArchive : public CORE::CObservingNotifier                    ,
                                      public CORE::CIDirectoryWatcher                    ,
                                      public CORE::CTDynamicDestructorBase< CVFSHandle >
{
    public:
    
    typedef CString::StringVector                               TStringVector;
    typedef CString::StringSet                                  TStringSet;

    /** Raw metadata of an archive entry captured before path normalization */
    struct SArchiveEntryInfo
    {
        CORE::CString rawPath;        /**< entry path as stored in the archive, before normalization */
        CORE::CString normalizedPath; /**< normalized archive-relative path used for GetFile() */
        CORE::CString symlinkTarget;  /**< target path when isSymlink is true */
        CORE::UInt64 size;
        bool isDirectory;
        bool isSymlink;
        bool isRegularFile;
    };
    typedef std::vector< SArchiveEntryInfo >                    TArchiveEntryInfoVector;
    
    CArchive( void );
    
    CArchive( const CArchive& src );
    
    virtual ~CArchive();
    
    CArchive& operator=( const CArchive& src );
    
    virtual TBasicVfsResourcePtr GetFile( const CString& file          ,
                                          const char* mode = "rb"      ,
                                          const UInt32 memLoadSize = 0 ,
                                          const bool overwrite = false ) = 0;

    /**
     *  Default implementation always fails.
     *  Derived classes should override this method to provide the functionality if feasible.
     *  Recommended implementation is to apply the meta-data 'best effort' based on the constraints of the actual underlying storage
     *  and to return true if within the constraints the meta-data was applied successfully.
     *  Aside from the metadata handling the bahaviour of this member function should be the same as GetFile().
     */
    virtual TBasicVfsResourcePtr GetFileAs( const CString& file                     ,
                                            const CORE::CResourceMetaData& metaData ,
                                            const char* mode = "wb"                 ,
                                            const UInt32 memLoadSize = 0            ,
                                            const bool overwrite = false            );

    virtual bool StoreAsFile( const CORE::CString& filepath    ,
                              const CORE::CDynamicBuffer& data ,
                              const CORE::UInt64 offset        ,
                              const bool overwrite             ) = 0;

    virtual void GetFileList( TStringVector& outputList                                       ,
                              const CString& mountLocation                                    , 
                              const CString& archiveLocation                                  ,
                              bool recursive = false                                          ,
                              bool includePathInFilename = false                              ,
                              const CString::StringSet& nameFilters = CString::EmptyStringSet ,
                              UInt32 maxListEntries = GUCEF_UINT32MAX                         ) const = 0;

    virtual void GetDirList( TStringVector& outputList                                       ,
                             const CString& mountLocation                                    , 
                             const CString& archiveLocation                                  ,
                             bool recursive = false                                          ,
                             bool includeParentDirInName = false                             ,
                             const CString::StringSet& nameFilters = CString::EmptyStringSet ,
                             UInt32 maxListEntries = GUCEF_UINT32MAX                         ) const = 0;
    
    virtual bool DeleteFile( const CString& filePath ) = 0;
    
    virtual bool MoveFile( const CString& oldFilePath ,
                           const CString& newFilePath ,
                           const bool overwrite       ) = 0;

    /**
     *  Moves a file within the archive in one atomic step or not at all: never a copy and a delete, so a failure leaves
     *  the target as it was and a reader of the target sees the old file or the new one, whole.
     *  Default implementation always fails: an archive that cannot rename atomically does not offer it.
     */
    virtual bool MoveFileAtomically( const CString& oldFilePath ,
                                     const CString& newFilePath ,
                                     const bool overwrite       );

    /**
     *  Stores the content of a file as a whole or not at all: a reader of the path sees the old content or the new,
     *  never a part of it, and a failure leaves the old file as it was. The new content is on storage before this
     *  returns where the archive has storage to put it on.
     *  Default implementation: writes a temporary sibling of the file with StoreAsFile() and moves it over the file
     *  with MoveFileAtomically(); an archive that does not offer MoveFileAtomically() fails (and the temporary is removed).
     *  With overwrite false an existing file makes it fail, also one that another writer makes at the same time where the
     *  move of the archive refuses to replace (as MoveFileAtomically() of a file system archive does).
     */
    virtual bool StoreAsFileAtomically( const CString& filePath                 ,
                                        const CORE::CDynamicBuffer& data        ,
                                        const bool overwrite                    );

    /**
     *  Brings the archive up to date with what it is a view of, for an archive whose content can change behind it (a
     *  release repository that published a newer release): what it serves is re-indexed. The default has nothing to
     *  re-index: it succeeds without doing anything. Archives that do override it, and may block the calling thread
     *  for the network round trips the check needs.
     *  @param failureReason    when it returns false: why the archive is not up to date; otherwise empty
     *  @return whether the archive serves the current state of its source after the call
     *  The default is true unless RefreshWithResult() says REFRESH_FAILED.
     */
    virtual bool Refresh( CORE::CString& failureReason );

    /**
     *  The form of Refresh() that tells what happened: an archive that is no view of a source that changes says
     *  REFRESH_UNSUPPORTED (the default), one that is up to date REFRESH_UNCHANGED, one that took on a newer state of its
     *  source REFRESH_CHANGED, one that could not tell or could not switch REFRESH_FAILED, with the reason.
     *  An archive type that follows a source overrides this one; Refresh() maps it to a bool (everything but a failure
     *  is a success). An archive that only overrides Refresh() is still asked through Refresh() by the bool form of the VFS.
     *  @param failureReason    why the archive is not up to date for REFRESH_FAILED; otherwise empty
     */
    virtual TRefreshResult RefreshWithResult( CORE::CString& failureReason );

    /**
     *  Why the latest LoadArchive() that returned false failed, as far as the archive knows it (a signature that does not
     *  verify, a source that does not answer): the VFS adds it to the reason of a refused mount. Empty by default and
     *  after a load that worked.
     */
    virtual CORE::CString GetLastLoadFailureReason( void ) const;

    /**
     *  The path in the native file system of a path in the archive, for an archive that is a directory of the native file
     *  system (the path need not exist: it is where it would be). Lets a caller ask the operating system about what
     *  backs the archive, such as the free space or the volume. The default fails: most archives have no such path.
     */
    virtual bool GetNativePath( const CString& archivePath ,
                                CString& nativePath        ) const;

    virtual bool FileExists( const CString& filePath ) const = 0;

    virtual bool DirExists( const CString& dirPath ) const = 0;
    
    virtual UInt64 GetFileSize( const CString& filePath ) const = 0;

    /**
     *  Default implementation always fails.
     *  Derived classes should override this method to provide the functionality if feasible.
     *  Recommended implementation is to apply the meta-data 'best effort' based on the constraints of the actual underlying storage
     *  and to return true if within the constraints the meta-data was applied successfully.
     */
    virtual bool SetFileMetaData( const CString& filePath                 ,
                                  const CORE::CResourceMetaData& metaData );

    virtual bool GetFileMetaData( const CString& filePath           ,
                                  CORE::CResourceMetaData& metaData ) const = 0;
    
    virtual CString GetFileHash( const CString& file ) const = 0;

    /**
     *  The digest of the content of a file with the name of the algorithm that made it, which GetFileHash() does not give.
     *  The default returns the value of GetFileHash() with ALGORITHM_UNKNOWN (an unknown digest never matches another and
     *  is not verified against content), so no archive has to change to compile; an archive that knows its algorithm overrides it.
     *  An empty digest is returned when the file is not there or no digest is known. A remote archive does not read
     *  the content to answer: it gives the digest its share knows, or none.
     */
    virtual CVfsDigest GetFileDigest( const CString& file ) const;
    
    virtual CORE::CDateTime GetFileModificationTime( const CString& filePath ) const = 0;
    
    virtual const CString& GetArchiveName( void ) const = 0;
    
    virtual bool IsWriteable( void ) const = 0;
    
    virtual bool LoadArchive( const CArchiveSettings& settings ) = 0;

    virtual bool LoadArchive( const CString& archiveName       ,
                              TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest      ) = 0;

    /**
     *  Loads the archive from an already opened resource with the settings that a mount by path would have had:
     *  the archive type, the mount path, the recursion flags for sub archives and the archive specific settings.
     *  The default implementation ignores the settings and calls the resource form above, so an archive that does
     *  not need the settings needs no change.
     */
    virtual bool LoadArchive( const CArchiveSettings& settings ,
                              TBasicVfsResourcePtr vfsResource );

    /**
     *  Whether the archive type can load an archive from an already opened resource (a stream), which is how an archive
     *  inside another archive is loaded. The default says yes, and a local archive type answers yes wherever that is feasible:
     *  the resource can be a file of the native file system or a member of another mounted archive, which the archive never
     *  needs to tell apart. Only a type for which a stream makes no sense, such as one that works from a path or a remote
     *  location, overrides it with false, so that the VFS can tell "cannot be opened here" from "damaged".
     */
    virtual bool CanLoadFromResource( void ) const;
                              
    virtual bool UnloadArchive( void ) = 0;
    
    virtual const CString& GetType( void ) const = 0;

    virtual bool IsDirectoryWatchingSupported( void ) const;

    /**
     *  Configures the archive to emit DirectoryWatcher events if the given condition occurs
     * 
     *  Note that it not a mandatory feature for archives to support dir waitching and the default implementation
     *  will always return false to the request.
     */
    virtual bool AddDirToWatch( const CString& dirToWatch       ,
                                const CDirWatchOptions& options ,
                                bool tryToCreatePathIfNotExists ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveDirToWatch( const CString& dirToWatch ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveAllWatches( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Note that it not a mandatory feature for archives to support dir waitching and the default implementation
     *  will always return false to the request.
     */
    virtual bool GetAllWatchedDirs( CString::StringSet& dirs ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHealthy( void ) const;

    virtual bool IsConnected( void ) const;

    /**
     *  Optional member function to allow the archive to resolve special directories
     *  like the user's home directory, the current working directory, etc.
     *  The default implementation always fails.
     */
    virtual bool TryResolveSpecialDir( CORE::TSpecialDirs dir, CString& resolvedPath ) const;

    /**
     *  Optional directory operations, with paths in the archive like the other operations.
     *  The default implementations fail: an archive that cannot change its directories need not implement them.
     *  CreateDir() makes the parent directories too; MoveDir() moves a directory with its contents within the archive.
     */
    virtual bool CreateDir( const CString& dirPath );

    virtual bool DeleteDir( const CString& dirPath, bool deleteContents );

    virtual bool MoveDir( const CString& oldDirPath, const CString& newDirPath );

    /**
     *  Optional: removes a symbolic link and only the link, which also is the way to remove a link to a directory
     *  without anything of what it points to being touched. False when the path is not a link. The default fails: an
     *  archive that has no links does not offer it.
     */
    virtual bool DeleteLink( const CString& linkPath );

    /**
     *  Returns the raw archive entry listing captured during LoadArchive(), including entry paths
     *  prior to normalization, entry kinds and symbolic link targets. Callers can validate untrusted
     *  archives with this metadata before reading or extracting entries.
     *  Default implementation returns false when the archive type does not expose raw entries.
     */
    virtual bool GetRawArchiveEntries( TArchiveEntryInfoVector& outEntries ) const;

    /**
     *  The interface of an archive of a remote or slow place (state of what it holds locally, digest hints, offline files, whole
     *  file fetches, statistics), or nothing for an archive that has none, which is what the default gives. It costs a local
     *  archive nothing and needs no run time type information. The VFS asks it of the archives it consults, and treats a
     *  mount whose archive has it as a remote mount.
     */
    virtual CIRemoteArchive* GetRemoteArchiveInterface( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_VFS_CARCHIVE_H ? */

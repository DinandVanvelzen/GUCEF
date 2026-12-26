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

#ifndef GUCEF_VFS_CVFS_H
#define GUCEF_VFS_CVFS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CREADWRITELOCK_H
#include "gucefMT_CReadWriteLock.h"
#define GUCEF_MT_CREADWRITELOCK_H
#endif /* GUCEF_MT_CREADWRITELOCK_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"     /* TSpecialDirSet */
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIDIRECTORYWATCHER_H
#include "gucefCORE_CIDirectoryWatcher.h"
#define GUCEF_CORE_CIDIRECTORYWATCHER_H
#endif /* GUCEF_CORE_CIDIRECTORYWATCHER_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_VFS_CIARCHIVEWRITER_H
#include "gucefVFS_CIArchiveWriter.h"
#define GUCEF_VFS_CIARCHIVEWRITER_H
#endif /* GUCEF_VFS_CIARCHIVEWRITER_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_VFS_CFILESYSTEMARCHIVE_H
#include "gucefVFS_CFileSystemArchive.h"
#define GUCEF_VFS_CFILESYSTEMARCHIVE_H
#endif /* GUCEF_VFS_CFILESYSTEMARCHIVE_H ? */

#ifndef GUCEF_VFS_ASYNCVFSTASKDATA_H
#include "gucefVFS_AsyncVfsTaskData.h"
#define GUCEF_VFS_ASYNCVFSTASKDATA_H
#endif /* GUCEF_VFS_ASYNCVFSTASKDATA_H ? */

#ifndef GUCEF_VFS_CIREMOTEARCHIVE_H
#include "gucefVFS_CIRemoteArchive.h"
#define GUCEF_VFS_CIREMOTEARCHIVE_H
#endif /* GUCEF_VFS_CIREMOTEARCHIVE_H ? */

#ifndef GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#include "gucefVFS_CRemoteArchiveEvents.h"
#define GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#endif /* GUCEF_VFS_CREMOTEARCHIVEEVENTS_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVEHOST_H
#include "gucefVFS_CVfsSubArchiveHost.h"
#define GUCEF_VFS_CVFSSUBARCHIVEHOST_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVEHOST_H ? */

#ifndef GUCEF_VFS_CVFSLASTRESULTS_H
#include "gucefVFS_CVfsLastResults.h"
#define GUCEF_VFS_CVFSLASTRESULTS_H
#endif /* GUCEF_VFS_CVFSLASTRESULTS_H ? */

#ifndef GUCEF_VFS_CVFSASYNCRESULT_H
#include "gucefVFS_CVfsAsyncResult.h"
#define GUCEF_VFS_CVFSASYNCRESULT_H
#endif /* GUCEF_VFS_CVFSASYNCRESULT_H ? */

#ifndef GUCEF_VFS_CVFSASYNCCALLGATE_H
#include "gucefVFS_CVfsAsyncCallGate.h"
#define GUCEF_VFS_CVFSASYNCCALLGATE_H
#endif /* GUCEF_VFS_CVFSASYNCCALLGATE_H ? */

#ifndef GUCEF_MT_CSCOPERWLOCK_H
#include "gucefMT_CScopeRwLock.h"
#define GUCEF_MT_CSCOPERWLOCK_H
#endif /* GUCEF_MT_CSCOPERWLOCK_H ? */

#undef CopyFile
#undef MoveFile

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

class CVfsAsyncVfsCall;

/**
 *  Virtual File System (VFS)
 *
 *  A VFS allows you to present a "file system" to the rest of the application which is a simplified abstracted view of reality
 *  If you use say compressed files or disk images etc etc you dont want the complexity of dealing with those formats to be exposed
 *  to the rest of your application. The VFS hides this complexity through IArchive's that can be mounted and for which different
 *  plugins can add support for various formats.
 *  The VFS can also be used to make your application use cloud storage without all its specific complexity as if it is a local filesystem
 *  As such using the VFS would be recommended for any application that uses a fair amount of "files"
 */
class GUCEF_VFS_PUBLIC_CPP CVFS : public CORE::CTSGNotifier          ,
                                  public CORE::CGloballyConfigurable ,
                                  public CORE::CIDirectoryWatcher    
                                  
{
    public:
    
    typedef CORE::CTAbstractFactory< CString, CArchive, MT::CMutex >    TAbstractArchiveFactory;
    typedef TAbstractArchiveFactory::TProductPtr                        TArchivePtr;
    typedef TAbstractArchiveFactory::TFactory                           TArchiveFactory;
    typedef CORE::CTAbstractFactory< CString, CIArchiveWriter, MT::CMutex > TAbstractArchiveWriterFactory;
    typedef TAbstractArchiveWriterFactory::TProductPtr                  TArchiveWriterPtr;
    typedef TAbstractArchiveWriterFactory::TFactory                     TArchiveWriterFactory;
    typedef CArchive::TStringVector                                     TStringVector;
    typedef CArchive::TStringSet                                        TStringSet;
    
    static const CORE::CString FileSystemArchiveTypeName;
    static const CORE::CString DefaultASyncOpsThreadPoolName;

    static const CORE::CEvent AsyncVfsOperationCompletedEvent;
    static const CORE::CEvent ArchiveMountedEvent;
    static const CORE::CEvent ArchiveUnmountedEvent;
    static const CORE::CEvent DelayedArchiveMountingCompletedEvent;
    static const CORE::CEvent VfsInitializationCompletedEvent;

    typedef CORE::TCloneableString      TArchiveMountedEventData; 
    typedef CORE::TCloneableString      TArchiveUnmountedEventData;

    /**
     *  Adds a filesystem root to the VFS 
     */
    bool AddRoot( const CString& rootdir                                 ,
                  const CString& archiveName                             ,
                  const bool writeable = false                           ,
                  const bool autoMountArchives = false                   ,
                  const CString& mountPoint = CString::Empty             ,
                  const CString& archiveType = FileSystemArchiveTypeName );

    /**
     *  Adds an alias for an exisiting mount point
     *  An alias provides a secondary path to the same mount point
     */
    bool AddMountAlias( const CString& mountPath      ,
                        const CString& mountPathAlias );

    /**
     *  Adds an alias for an exisiting mount point
     *  An alias provides a secondary path to the same mount point
     */
    bool AddMountAliases( const CString& mountPath                   ,
                          const CString::StringSet& mountPathAliases );

    bool MountArchive( const CString& archiveName  ,
                       const CString& archivePath  ,
                       const bool writeableRequest );
                  
    bool MountArchive( const CString& archiveName  ,
                       const CString& archivePath  ,
                       const CString& mountPoint   ,
                       const bool writeableRequest );
    
    bool MountArchive( const CString& archiveName                               ,
                       const CString& archivePath                               ,
                       const CString& archiveType                               ,
                       const CString& mountPoint                                ,
                       const bool writeableRequest                              ,
                       const bool autoMountSubArchives                          ,
                       const CString& actualNonVfsPathOverride = CString::Empty );

    bool MountArchive( const CArchiveSettings& settings );

    /**
     *  Same as MountArchive() except delays the archive mounting until after a global config 
     *  loading event notification is received
     */
    bool DelayMountArchive( const CArchiveSettings& settings );

    /**
     *  Async attempts to mount an archive with the provided settings.
     *  This is especially useful in cases where the setup phase of a given archive type might take a while
     *
     *  @param settings         settings that are to be used for determining which archive to attempt to mount and how
     *  @param requestorData    optional user defined data to pass along for the async request to be provided back in the response
     *  @param asyncRequestId   optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult MountArchiveAsync( const CArchiveSettings& settings                           ,
                                           CORE::CICloneable* requestorData = GUCEF_NULL              ,
                                           const CORE::CString& asyncRequestId = CORE::CString::Empty );
    
    /**
     *  Mounts an archive of the given type that is read from an already opened resource instead of a path.
     *  This allows archives inside other archives, archives in memory, archives behind file descriptors etc.
     *  Note that the archive type has to support loading from a resource, not all do.
     */
    bool MountArchive( const CString& archiveName           ,
                       TBasicVfsResourcePtr archiveResource ,
                       const CString& archiveType           ,
                       const CString& mountPoint            ,
                       const bool writeableRequest          );

    /**
     *  Convenience variant of the resource based MountArchive() for when only an IO access object is at hand.
     *  The IO access object is wrapped into a resource named after the archive.
     */
    bool MountArchive( const CString& archiveName           ,
                       CORE::IOAccessPtr archiveAccess      ,
                       const CString& archiveType           ,
                       const CString& mountPoint            ,
                       const bool writeableRequest          );

    /**
     *  Mounts an archive from an already opened resource with all the settings of a mount by path (archive type,
     *  mount path, recursion flags for sub archives, parent archive name, archive specific settings).
     *  This is how an archive mounts the archives that it contains, so that the recursion flags and the settings
     *  reach them. The archive type has to support loading from a resource.
     */
    bool MountArchive( const CArchiveSettings& settings     ,
                       TBasicVfsResourcePtr archiveResource );

    /**
     *  Makes the settings for mounting an archive that is an entry of another archive: named and mounted at the path
     *  of the entry below the mount path of the parent, read only, with the parent as parent archive and the
     *  recursion flags of the parent.
     */
    static CArchiveSettings MakeSubArchiveSettings( const CArchiveSettings& parentSettings ,
                                                    const CString& entryPath               ,
                                                    const CString& archiveType             );
    
    bool UnmountArchiveByName( const CString& archiveName );

    /**
     *  Seals a path prefix: from now on only archives of the given type can be mounted at the prefix or below it,
     *  and no archive, alias or root of another type can be mounted at, above or below it. An archive that is mounted
     *  from a resource (a nested archive of an archive that is mounted below the prefix) may be of another type, since
     *  resources can only be had from what is mounted already. The prefix is compared with the case folded and
     *  the separators and repeated separators normalised, so that variants of the prefix are sealed too.
     *  An application that has no sealed prefixes has the behaviour that the VFS always had.
     *  Fails if something of another type is mounted there already. An archive of the given type that is mounted above
     *  the prefix stays and serves it: the application chose it before it sealed. Once sealed, no archive of any type
     *  can be mounted above the prefix.
     */
    bool SealPrefix( const CString& prefix, const CString& allowedArchiveType );

    /** whether the prefix, in its normalised form, is sealed */
    bool IsPrefixSealed( const CString& prefix ) const;

    bool UnsealPrefix( const CString& prefix );

    void UnmountAllArchives( void );

    /**
     *  Gets the VFS ready to go: the asynchronous calls that are under way are waited for and no new one starts, then every
     *  archive is unmounted, the ones that were opened as folders first and the one inside a pack before the pack.
     *  Whoever unloads the plugins that made archive types has to call this first: an archive that is still mounted when the code
     *  of its type is gone cannot be unloaded any more. The destructor calls it too, a second call has nothing left to do.
     */
    void PrepareForShutdown( void );
                  
    void RegisterArchiveFactory( const CString& archiveType      ,
                                 TArchiveFactory& archiveFactory );
    
    void UnregisterArchiveFactory( const CString& archiveType );

    void UnregisterAllArchiveFactories( void );

    void GetListOfSupportedArchiveTypes( TAbstractArchiveFactory::TKeySet& outList ) const;

    /**
     *  The file extensions (without a dot, e.g. "zip", "tar.gz") of the files an archive type opens, as its plugin
     *  declares them. Types that are not files (a file system directory, a cloud bucket) declare none
     */
    void SetArchiveTypeFileExtensions( const CString& archiveType, const CString::StringSet& fileExtensions );

    /** The file extensions of all archive types whose factory is registered now, lowercase */
    void GetArchiveFileExtensions( CString::StringSet& fileExtensions ) const;

    /**
     *  The archive type that opens a file, by its extension: a registered type that declared the extension (the one that
     *  declared it first when several did), else a registered type named like the extension
     */
    bool TryGetArchiveTypeForFile( const CString& filePath, CString& archiveType ) const;

    /**
     *  Makes an archive of the given type without mounting it, for archives that are built from other archives
     *  (a CD image archive that reads the file system of its data track through the ISO 9660 archive, for example).
     *  The caller loads it with LoadArchive() and unloads it when done. NULL when no factory handles the type
     */
    TArchivePtr CreateArchive( const CString& archiveType );

    /**
     *  Registers a factory for writers which create archives of the given type, typically done by plugins
     */
    void RegisterArchiveWriterFactory( const CString& archiveType            ,
                                       TArchiveWriterFactory& writerFactory );

    void UnregisterArchiveWriterFactory( const CString& archiveType );

    void GetListOfSupportedArchiveWriterTypes( TAbstractArchiveWriterFactory::TKeySet& outList ) const;

    /**
     *  Creates a writer for creating a new archive of the given type
     *  @return the writer or a NULL pointer if no writer is registered for the given type
     */
    TArchiveWriterPtr CreateArchiveWriter( const CString& archiveType ) const;
    
    TBasicVfsResourcePtr GetFile( const CORE::CString& file    ,
                                  const char* mode = "rb"      ,
                                  const bool overwrite = false );

    TBasicVfsResourcePtr GetFileAs( const CORE::CString& file               ,
                                    const CORE::CResourceMetaData& metaData ,
                                    const char* mode = "wb"                 ,
                                    const bool overwrite = false            );

    /**
     *  Loads the entire file at the given location into memory if possible
     */
    bool LoadFile( CORE::CDynamicBuffer& destinationBuffer ,
                   const CORE::CString& file               ,
                   const char* mode = "rb"                 );

    /**
     *  Loads the entire file at the given location and converts it using the
     *  given codec if possible. If no DataNode codec is named the file extension will be 
     *  used to determine the DataNode codec to use
     */
    bool LoadFile( CORE::CDataNode& destination                           ,
                   const CORE::CString& file                              ,
                   const CORE::CString& codecToUse = CORE::CString::Empty );
                                  
    /**
     *  Attempts to store the provided data as file content
     *  This is a syncronous blocking call and it returns when the operation is 
     *  completed or failed.
     */
    bool StoreAsFile( const CORE::CString& filepath       ,
                      const CORE::CDynamicBuffer& data    ,
                      const CORE::UInt64 bufferOffset = 0 ,
                      const bool overwrite = false        );

    /**
     *  Attempts to store the provided data as file content
     *  This is a syncronous blocking call and it returns when the operation is 
     *  completed or failed.
     */
    bool StoreAsFile( const CORE::CString& filepath                          ,
                      const CORE::CDataNode& data                            ,
                      const CORE::CString& codecToUse = CORE::CString::Empty ,
                      const bool overwrite = false                           );

    /**
     *  Attempts to store the provided data as file content
     *  This is a asynchronous non-blocking call and it returns right after 
     *  attempting to queue the storage task.
     *  Due to this being an async operation you must subscribe to the appropriate events
     *  in order to know if the operation eventually failed or succeeded.
     *
     *  @param asyncRequestId   optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult StoreAsFileAsync( const CORE::CString& filepath                              ,
                                          const CORE::CDynamicBuffer& data                           ,
                                          const CORE::UInt64 offset = 0                              ,
                                          const bool overwrite = false                               ,
                                          CORE::CICloneable* requestorData = GUCEF_NULL              ,
                                          const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Copies a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *  Note that meta-data is explicitly not copied, only the file content
     *  use CopyFile() if you care about the meta-data
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param copyFilepath       destination path for the file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists    
     */
    bool CopyFileContent( const CORE::CString& originalFilepath ,
                          const CORE::CString& copyFilepath     ,
                          const bool overwrite = false          );

    /**
     *  Async copies file content from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *  See CopyFileContent()
     *
     *  @param originalFilepath       path to the original file to be copied
     *  @param copyFilepath           destination path for the file copy
     *  @param overwrite              whether to overwrite any existing file at the target path if one exists    
     *  @param asyncRequestId         optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult CopyFileContentAsync( const CORE::CString& originalFilepath                      ,
                                              const CORE::CString& copyFilepath                          ,
                                              const bool overwrite = false                               ,
                                              const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Copies a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *  Note that meta-data is explicitly copied as well to the extent feasible using the underlying backends
     *  use CopyFileContent() if you only care about the file content as it would incur less overhead
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param copyFilepath       destination path for the file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists    
     */
    bool CopyFile( const CORE::CString& originalFilepath ,
                   const CORE::CString& copyFilepath     ,
                   const bool overwrite = false          );

    /**
     *  Async copies a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *  See CopyFile()
     *
     *  @param originalFilepath       path to the original file to be copied
     *  @param copyFilepath           destination path for the file copy
     *  @param overwrite              whether to overwrite any existing file at the target path if one exists    
     *  @param asyncRequestId         optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult CopyFileAsync( const CORE::CString& originalFilepath                      ,
                                       const CORE::CString& copyFilepath                          ,
                                       const bool overwrite = false                               ,
                                       const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Encodes a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     */
    bool EncodeFile( const CORE::CString& originalFilepath ,
                     const CORE::CString& encodedFilepath  ,
                     const bool overwrite                  ,
                     const CORE::CString& codecFamily      ,
                     const CORE::CString& encodeCodec      );

    /**
     *  Async encodes a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     *  @param asyncRequestId     optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult EncodeFileAsync( const CORE::CString& originalFilepath                      ,
                                         const CORE::CString& encodedFilepath                       ,
                                         const bool overwrite                                       ,
                                         const CORE::CString& codecFamily                           ,
                                         const CORE::CString& encodeCodec                           ,
                                         const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Encodes a file from the buffer given if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param data               Buffer with the data to be encoded and stored as a file
     *  @param bufferOffset       Offset into the buffer from where to start
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     */
    bool EncodeAsFile( const CORE::CDynamicBuffer& data     ,
                       const CORE::UInt64 bufferOffset      ,
                       const CORE::CString& encodedFilepath ,
                       const bool overwrite                 ,
                       const CORE::CString& codecFamily     ,
                       const CORE::CString& encodeCodec     );

    /**
     *  Async encodes a file from the buffer given if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param data               Buffer with the data to be encoded and stored as a file
     *  @param bufferOffset       Offset into the buffer from where to start
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     *  @param asyncRequestId     optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult EncodeAsFileAsync( const CORE::CDynamicBuffer& data                           ,
                                           const CORE::UInt64 bufferOffset                            ,
                                           const CORE::CString& encodedFilepath                       ,
                                           const bool overwrite                                       ,
                                           const CORE::CString& codecFamily                           ,
                                           const CORE::CString& encodeCodec                           ,
                                           const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Encodes data sourced outside the VFS and stored it as a file in the VFS if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param externalData       Access to data sourced outside the VFS which is to be encoded and stored as a file
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     */
    bool EncodeAsFile( CORE::CIOAccess& externalData        ,
                       const CORE::CString& encodedFilepath ,
                       const bool overwrite                 ,
                       const CORE::CString& codecFamily     ,
                       const CORE::CString& encodeCodec     );

    /**
     *  Async encodes data sourced outside the VFS and stored it as a file in the VFS if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param externalData       Access to data sourced outside the VFS which is to be encoded and stored as a file
     *  @param encodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     *  @param asyncRequestId     optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult EncodeAsFileAsync( CORE::CIOAccess& externalData                              ,
                                           const CORE::CString& encodedFilepath                       ,
                                           const bool overwrite                                       ,
                                           const CORE::CString& codecFamily                           ,
                                           const CORE::CString& encodeCodec                           ,
                                           const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Decodes a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param decodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param decodeCodec        which named codec to use when decoding the file
     */
    bool DecodeFile( const CORE::CString& originalFilepath ,
                     const CORE::CString& decodedFilepath  ,
                     const bool overwrite                  ,
                     const CORE::CString& codecFamily      ,
                     const CORE::CString& decodeCodec      );

    /**
     *  Async decodes a file from one vfs path to another if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param originalFilepath   path to the original file to be copied
     *  @param decodedFilepath    destination path for the encoded file copy
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param decodeCodec        which named codec to use when decoding the file
     *  @param asyncRequestId     optional: user defined identifier for the async request to be provided back in the response
     */
    CORE::CFutureResult DecodeFileAsync( const CORE::CString& originalFilepath                      ,
                                         const CORE::CString& decodedFilepath                       ,
                                         const bool overwrite                                       ,
                                         const CORE::CString& codecFamily                           ,
                                         const CORE::CString& decodeCodec                           ,
                                         const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Encodes a file from the buffer given if possible
     *  the target file must be located in a writable target mounted archive
     *
     *  @param outputData         Buffer to be filled with the data to be decoded from the file
     *  @param bufferOffset       Offset into the outputData buffer from where to start writing
     *  @param encodedFilePath    Path for the encoded file we wish to decode
     *  @param overwrite          whether to overwrite any existing file at the target path if one exists
     *  @param codecFamily        which codec family to reference when looking for the named codec
     *  @param encodeCodec        which named codec to use when encoding the file
     */
    bool DecodeAsFile( CORE::CDynamicBuffer& outputData     ,
                       const CORE::UInt64 bufferOffset      ,
                       const CORE::CString& encodedFilePath ,
                       const CORE::CString& codecFamily     ,
                       const CORE::CString& decodeCodec     );

    /**
     *  Checks if the given 'filePathToCheck' points to a resource that is a sub path of the given 'dirPath'
     *  Note that this does not actually check if the file resource exists on the storage medium nor does it
     *  validate the existance of the dir. It merely applies VFS path formatting rules for comparison reasons.
     */
    bool IsFilePathSubOfDirPath( const CORE::CString& dirPath         ,
                                 const CORE::CString& filePathToCheck ) const;

    /**
     *  Checks if the given 'dirPathToCheck' points to a directory that is a sub path of the given 'dirPath'
     *  Note that this does not actually check if the file resource exists on the storage medium nor does it
     *  validate the existance of the dir. It merely applies VFS path formatting rules for comparison reasons.
     */
    bool IsDirPathSubOfDirPath( const CORE::CString& dirPath        ,
                                const CORE::CString& dirPathToCheck ) const;

    bool DeleteFile( const CString& filePath ,
                     bool okIfItDoesNotExist );

    bool MoveFile( const CString& oldFilePath ,
                   const CString& newFilePath ,
                   const bool overwrite       );

    /**
     *  Moves a file in one atomic step or not at all, through an archive that holds both paths and can rename
     *  atomically (CArchive::MoveFileAtomically, a file system mount). Unlike MoveFile there is no copy and delete
     *  across archives or when the archive refuses: a failure leaves the target as it was, so a replace of a file that
     *  readers use never rewrites it in place. False when no such archive holds both paths or the rename is refused.
     */
    bool MoveFileAtomically( const CString& oldFilePath ,
                             const CString& newFilePath ,
                             const bool overwrite       );

    /**
     *  Stores the content of a file as a whole or not at all, through the first writeable archive that takes it (as
     *  StoreAsFile does): a reader of the path sees the old content or the new, never a part of it, a failure leaves the
     *  old file, and where the archive has storage the data and the directory entry are on it when this returns. A file
     *  system archive writes a temporary file beside the target, syncs it and renames it over the target; another type of
     *  archive writes a temporary sibling and moves it with MoveFileAtomically(), and fails when it cannot do that.
     *  With overwrite false an existing file makes it fail, also one that another writer makes at the same time: of writers
     *  that race for one new name through a file system archive exactly one succeeds.
     */
    bool StoreAsFileAtomically( const CORE::CString& filepath       ,
                                const CORE::CDynamicBuffer& data    ,
                                const bool overwrite = true         );

    /**
     *  Asks the archive of the mount with the given name to bring itself up to date with its source (CArchive::Refresh()),
     *  for an archive that is a view of something that changes, such as a release repository. An archive without such
     *  a source succeeds without doing anything. Blocks the calling thread for as long as the archive needs.
     *  @param failureReason    when it returns false: why; otherwise empty
     *  @return false when no archive has the name or the archive could not bring itself up to date
     */
    bool RefreshArchive( const CString& archiveName ,
                         CString& failureReason     );

    /**
     *  As RefreshArchive(), telling what happened (CArchive::RefreshWithResult()): REFRESH_UNSUPPORTED for an archive that
     *  follows no source (a caller can stop asking), REFRESH_UNCHANGED when it was current, REFRESH_CHANGED when it serves
     *  a newer state now, REFRESH_FAILED, with the reason, when no archive has the name or it could not be brought up to date.
     *  The bool form maps everything but REFRESH_FAILED to true.
     */
    TRefreshResult RefreshArchiveWithResult( const CString& archiveName ,
                                             CString& failureReason     );

    /**
     *  The path in the native file system that a path of the VFS is at, for a path that a file system archive serves
     *  (the path need not exist: it is where it would be). For a path to write to the mount has to be writeable.
     *  False when no mount that serves the path is a directory of the native file system.
     */
    bool GetNativePath( const CString& vfsPath ,
                        CString& nativePath    ,
                        bool forWriting        ) const;

    /**
     *  The free space of the storage that a VFS path is on, as CORE::GetFreeStorageSpace() gives it for the native path
     *  (the path need not exist). False when the path is not served by a file system archive or the system does not tell.
     */
    bool GetFreeStorageSpace( const CString& vfsPath ,
                              UInt64& freeBytes      ,
                              bool forWriting = true ) const;

    /**
     *  The identifier of the storage volume that a VFS path is on (CORE::GetStorageVolumeIdOfPath()): equal for the paths
     *  on one volume. False when the path is not served by a file system archive or the system does not tell.
     */
    bool GetStorageVolumeId( const CString& vfsPath ,
                             CString& volumeId      ,
                             bool forWriting = true ) const;

    /**
     *  Why the latest MountArchive() or AddRoot() that was refused was refused: the seal of a prefix, an archive type
     *  without a factory, a path that does not resolve, an archive that could not load. Empty when the latest mount
     *  succeeded or none was tried. When mounts run on several threads this is the latest of any of them: a caller that
     *  must know the reason of its own mount calls MountArchive() with a reason to fill.
     */
    CString GetLastMountFailureReason( void ) const;

    /**
     *  What the archive type said when it failed to load in the latest refused mount, empty when the mount was refused for
     *  another reason or the archive type gave none. The same rules as GetLastMountFailureReason() apply.
     */
    CString GetLastMountFailureDetail( void ) const;

    /**
     *  The mounts that are loading their archive right now. An archive is loaded outside of the lock of the VFS (a
     *  remote archive can take long) and is published under the lock once it has loaded; until then it is not mounted
     *  and not found by anything: this tells there is one on its way.
     */
    UInt32 GetPendingMountCount( void ) const;

    CORE::CFutureResult MoveFileAsync( const CString& oldFilePath                                 ,
                                       const CString& newFilePath                                 ,
                                       const bool overwrite                                       ,
                                       const CORE::CString& asyncRequestId = CORE::CString::Empty );

    /**
     *  Makes a directory, and the directories above it, in the first writeable mount that covers the path and whose
     *  archive can make directories. False when none could
     */
    bool CreateDir( const CString& dirPath );

    /** Deletes a directory in the first writeable mount that has it; without deleteContents only an empty one */
    bool DeleteDir( const CString& dirPath, bool deleteContents );

    /** Moves a directory with its contents; both paths must be in one writeable mount, there is no copy between archives */
    bool MoveDir( const CString& oldDirPath, const CString& newDirPath );

    /**
     *  Removes a symbolic link, also one to a directory, in the first writeable mount that has it: the link goes and what it
     *  points to is not touched. False when the path is no link, or no writeable mount has it.
     */
    bool DeleteLink( const CString& linkPath );

    /** Whether a writeable mount covers the path */
    bool IsWriteable( const CString& path ) const;

    /**
     *  A special directory (home, downloads, ...) as a path of the VFS.
     *  Not implemented: always false. TryResolveSpecialDir() gives the path of the file system underneath instead
     */
    bool TryResolveSpecialDirToVfsPath( CORE::TSpecialDirs specialDir, CString& vfsPath ) const;

    /** The special directories TryResolveSpecialDirToVfsPath() can resolve. Not implemented: none */
    bool ListAvailableSpecialDirs( CORE::TSpecialDirSet& specialDirs ) const;

    virtual bool GetFileList( TStringVector& outputList                       ,
                              const CString& location                         ,
                              bool recursive = false                          ,
                              bool includePathInFilename = false              ,
                              const VFS::CString& nameFilter = CString::Empty ,
                              UInt32 maxListEntries = GUCEF_UINT32MAX         ) const;

    virtual bool GetFileList( TStringVector& outputList                                            ,
                              const CString& location                                              ,
                              bool recursive = false                                               ,
                              bool includePathInFilename = false                                   ,
                              const VFS::CString::StringSet& nameFilters = CString::EmptyStringSet ,
                              UInt32 maxListEntries = GUCEF_UINT32MAX                              ) const;

    virtual bool GetDirList( TStringVector& outputList                  ,
                             const CString& location                    ,
                             bool recursive = false                     ,
                             bool includeParentDirInName = false        ,
                             const CString& nameFilter = CString::Empty ,
                             UInt32 maxListEntries = GUCEF_UINT32MAX    ) const;

    virtual bool GetDirList( TStringVector& outputList                                       ,
                             const CString& location                                         ,
                             bool recursive = false                                          ,
                             bool includeParentDirInName = false                             ,
                             const CString::StringSet& nameFilters = CString::EmptyStringSet ,
                             UInt32 maxListEntries = GUCEF_UINT32MAX                         ) const;

    void GetFileList( CORE::CDataNode& outputDataTree                    ,
                      const CORE::CString& location                      ,               
                      bool recursive = false                             ,
                      const CORE::CString& filter = CORE::CString::Empty ,
                      const bool addHash = false                         ,
                      UInt32 maxListEntries = GUCEF_UINT32MAX            ) const;
                  
    /**
     *  Checks if the item pointed at is a mounted archive
     */
    bool IsMountedArchive( const CString& location ) const;

    /**
     *  The archive that is mounted under the given archive name (the name it was mounted with, which is also what
     *  UnmountArchiveByName() takes), a NULL pointer when there is none. The first one when several share a name.
     */
    TArchivePtr GetMountedArchive( const CString& archiveName ) const;

    /**
     *  Mounts the data files of a module (a library or plugin with a data dir, see GUCEF_deploy_data_files in the
     *  CMake utils), read only, at the name of the module. They are in $MODULEDIR$/../data/<module>, on the web at
     *  /data/<module>, where the build puts them; a web build run by node (the real file system, no preloaded files)
     *  finds them next to the folder it runs in, $CURWORKDIR$/../data/<module>.
     *  An archive that is mounted already and has a folder with the name of the module at that place, such as the pack
     *  of an application at the root, holds the data files: they are used and nothing else is mounted.
     *
     *  @return true when they are mounted, also when they already were
     */
    bool MountModuleData( const CString& moduleName );

    bool IsDelayedArchiveMountingCompleted( void ) const;

    /**
     *  Obtains a snapshot-in-time evaluation of the initialization completeness of the 
     *  persistence backends used. Given the abstractions one cannot assume that merely accessing the
     *  VFS equals full initialization. There may be dependencies at play which need to be satisfied async.
     */
    bool IsInitialized( void ) const;

    /**
     *  Explicitly triggers the mounting of any archives that were deferred to a later init stage
     *  and marks delayed archive mounting as complete. This is the programmatic equivalent of
     *  what happens when a global config finishes loading. Call this when you configure the VFS
     *  directly (e.g. in unit tests or applications that do not load a global config) to unblock
     *  components that wait for the VfsInitializationCompletedEvent before operating.
     */
    void MountAllDelayMountedArchives( void );

    /**
     *  Obtains a snapshot-in-time evaluation of the current health of the archives
     *  mounted into the VFS plus the overall VFS health.
     */
    bool IsHealthy( void ) const;

    /**
     *  Obtains a snapshot-in-time evaluation of the current connectivity of the archives
     *  mounted into the VFS. This mainly comes into play for various forms of networked
     *  storage.
     */
    bool IsConnected( void ) const;
    
    /**
     *  Searches for archives mounted at the "location"
     *  directory and below (if recursive is true) and filters the results.
     *  The list has the mount paths; that of the root is "/". The filter is held against the last folder of a mount path.
     */
    void GetMountedArchiveList( const CString& location ,
                                const CString& filter   ,
                                const bool recursive    ,
                                TStringSet& outputList  ) const;
    
    bool DirExists( const CString& dirPath ) const; 
    
    bool FileExists( const CString& filePath ) const;
        
    // @deprecated: use GetFileMetaData()
    UInt64 GetFileSize( const CString& filePath ) const;
    
    CORE::CString GetFileHash( const CString& filename ) const;

    /**
     *  The digest of a file, from the first mount that has the file, with the name of the algorithm that made it (GetFileHash() does not name it).
     *  False when the file is not there or the archive knows no digest of it; the digest is then empty.
     */
    bool GetFileDigest( const CString& filename, CVfsDigest& digest ) const;

    /**
     *  The result of the latest call of the calling thread that consulted a remote archive (one whose archive has a
     *  CIRemoteArchive), with the reason in it: the answers of the calls above say only yes or no. The calls DirExists(),
     *  FileExists(), GetDirList(), GetFile(), GetFileHash(), GetFileDigest(), GetFileList(), GetFileMetaData(), GetFileModificationTime() and
     *  GetFileSize() clear it when they start and record it when a remote mount failed them. A success when the latest call went well or none was made.
     *
     *  These calls do not go on to the mounts below a remote mount that answered "not here yet"
     *  (FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE) or "cannot be reached" (FILESYSTEMACCESS_REMOTE_CONNECTION_PENDING): the file
     *  of another mount with the same path would be the wrong answer. A mount of a local archive never stops them.
     */
    void GetLastResult( CVfsCallResult& result ) const;

    /** Makes the remote mounts forget what they know in memory of a path (a file, or a directory and its listing): the next call asks the remote place */
    void InvalidateRemoteMetadata( const CString& vfsPath );

    /** Makes every remote mount forget what it knows in memory */
    void InvalidateRemoteMetadata( void );

    /** Gives the remote mounts that cover the path a digest the application knows of a file (see CIRemoteArchive::NoteFileDigest()); false when no remote mount covers it */
    bool NoteFileDigest( const CString& vfsPath, const CVfsDigest& digest, const CString& revision = CString::Empty );

    /** Makes the remote mounts that cover the path forget the digests the application noted of their files (see CIRemoteArchive::ForgetFileDigests()); false when no remote mount covers it */
    bool ForgetFileDigests( const CString& vfsPath );

    /** What the cache of a remote mount holds of the file; false when no remote mount holds anything of it */
    bool GetFileCacheState( const CString& vfsPath, CVfsCacheState& state ) const;

    /** Keeps the file offline (true) or lets it go (false) in the cache of the remote mount that holds it; false when none does */
    bool SetFilePinned( const CString& vfsPath, bool pinned );

    /**
     *  Fetches the whole file from the first remote mount that has it into its cache, on the calling thread (see CIRemoteArchive::FetchFile()).
     *  An archive that is not a remote one answers FILESYSTEMACCESS_NOT_SUPPORTED: whoever asks decides what that means for a local file.
     */
    CVfsCallResult FetchFile( const CString& vfsPath, const CVfsFetchRequest& options, CVfsFetchProgress& progress );

    /**
     *  Fetches the listings of a directory (and of those below it when asked, at most 'maxDirectories') into the metadata of the first remote mount
     *  that has it, on the calling thread (see CIRemoteArchive::FetchDirectory()). An archive that is not a remote one answers
     *  FILESYSTEMACCESS_NOT_SUPPORTED.
     */
    CVfsCallResult FetchDirectory( const CString& vfsPath, bool recursive, UInt32 maxDirectories, CVfsFetchProgress& progress );

    /**
     *  The first mount that covers the path: its archive (a shared pointer, which keeps the archive alive) and the path inside it.
     *  False when no mount covers the path. The VFS lock is not held when this returns.
     */
    bool ResolveMount( const CString& vfsPath, TArchivePtr& archive, CString& remainder ) const;

    /*
     *  Asynchronous calls
     *
     *  Each is a task of the pool of the remote operations that runs the synchronous call on a thread of that pool (never
     *  on the thread that asks) with the rule "wait" for a miss, and each returns the future of that task together with
     *  a CVfsAsyncResult that the task fills in before the future ends (the pattern of the DRN namespace client): read the result
     *  once the future is ready. A future without a task (HasNoFuture()) means the call was not queued; the result then says
     *  FILESYSTEMACCESS_QUEUEING_FAILED.
     *
     *  Every call is looked at for cancellation between its steps, through CFutureResult::RequestCancellation(); the fetches
     *  also through CVfsFetchProgress::cancel. A call that is cancelled before a thread takes it never runs and its result
     *  stays FILESYSTEMACCESS_CANCELLED; a call that has run to its end keeps its result. The VFS does not raise
     *  AsyncVfsOperationCompletedEvent for these calls: the future is their contract.
     *
     *  The VFS lock is not held while an archive call waits: a mount or an unmount on another thread does not wait for the
     *  slowest remote call. That holds for the archives that are remote (they have a CIRemoteArchive); the call of any other
     *  archive is made under the lock, as the synchronous calls do, because the unload of such an archive may free what a call
     *  in progress uses. A mount that is removed while a call is under way is not called any more; the call is then
     *  answered by the mounts that are left.
     *
     *  The results are those of the synchronous call of the same name on the same mounts, including the mounts below a
     *  remote mount that answers "not here yet" (they are not asked). When the VFS is destroyed the calls under way are
     *  asked to stop and waited for, and the calls still queued do not run.
     */

    /** GetFileMetaData(): 'exists', 'metaData' and, for a remote file, the digest the remote place gave */
    CORE::CFutureResult GetFileMetaDataAsync( const CString& file, CVfsAsyncResultPtr& result );

    /** GetFileList(): 'names' */
    CORE::CFutureResult GetFileListAsync( const CString& location             ,
                                          bool recursive                      ,
                                          bool includePathInFilename          ,
                                          const CString::StringSet& nameFilters ,
                                          UInt32 maxListEntries               ,
                                          CVfsAsyncResultPtr& result          );

    /** GetDirList(): 'names' */
    CORE::CFutureResult GetDirListAsync( const CString& location             ,
                                         bool recursive                      ,
                                         bool includePathInFilename          ,
                                         const CString::StringSet& nameFilters ,
                                         UInt32 maxListEntries               ,
                                         CVfsAsyncResultPtr& result          );

    /** GetFile() for reading: 'resource', which can be read on any thread */
    CORE::CFutureResult GetFileAsync( const CString& file, CVfsAsyncResultPtr& result );

    /**
     *  Opens the file for reading and reads 'length' bytes from 'offset' (fewer when the file ends first, none when the offset is at
     *  or past the end): 'data'. A length above GetMaxAsyncReadBytes() is not read: FILESYSTEMACCESS_TOO_LONG. A read that
     *  gets fewer bytes than the file has left fails with the reason and gives the bytes that did come.
     */
    CORE::CFutureResult ReadFileRangeAsync( const CString& file, UInt64 offset, UInt32 length, CVfsAsyncResultPtr& result );

    /**
     *  FetchFile() of the whole file: 'bytesDone'. A NULL 'progress' is replaced by one, which the caller then holds; its
     *  cancel flag stops the fetch between block runs. One progress for one call at a time.
     */
    CORE::CFutureResult FetchFileAsync( const CString& file, const CVfsFetchRequest& request, CVfsFetchProgressPtr& progress, CVfsAsyncResultPtr& result );

    /**
     *  Fetches the listings of the directories of the request and then its files, at most 'maxParallelFiles' of them at once
     *  (the other files go to threads of the same pool when it has them; the call itself works through the list as well, so it
     *  needs no more than the thread it is on). Ends with FILESYSTEMACCESS_SUCCESS, FILESYSTEMACCESS_PARTIAL_SUCCESS when some
     *  of them failed, the result of the failure when all did, or FILESYSTEMACCESS_CANCELLED. A NULL 'progress' is replaced as above.
     */
    CORE::CFutureResult PrefetchAsync( const CVfsFetchRequest& request, CVfsFetchProgressPtr& progress, CVfsAsyncResultPtr& result );

    /** Names the pool of the remote operations (default CVfsFetchScheduler::DefaultThreadPoolName). The background fetches of the remote archives are moved to it as well */
    void SetRemoteOpsThreadPool( const CString& threadPoolName );

    CString GetRemoteOpsThreadPool( void ) const;

    /** The most bytes ReadFileRangeAsync() reads in one call (default 64 MiB) */
    void SetMaxAsyncReadBytes( UInt32 maxBytes );

    UInt32 GetMaxAsyncReadBytes( void ) const;

    /** The statistics of the first remote mount that covers the path; false when there is none */
    bool GetRemoteStatistics( const CString& vfsPath, CVfsRemoteStatistics& statistics ) const;

    /*
     *  Opening an archive file as a folder in place. While open, the file "a/b.zip" stays a file and the folder "a/b.zip/"
     *  holds the content of the archive; both are listed, the file once and the folder as the twin of it. The calls work for
     *  files of local mounts and, through the CIRemoteArchive of the mount, for files of remote ones.
     */

    /** Whether the file is a plain file, an archive that can be opened or an archive that is open. Never mounts anything */
    CVfsCallResult GetSubArchiveState( const CString& filePath, CORE::TSubArchiveState& state ) const;

    /**
     *  Opens the archive file as a folder, or adds a lease to it when it is open already (see CVfsSubArchiveHost::Open()).
     *  'folderPath' is the folder on success. The calling thread does the work and waits. A thread whose rule for a miss does not
     *  let it wait (CVfsThreadPolicy) mounts nothing: a pack that is open as its file is now gets the lease at once, else the
     *  answer is NOT_YET_AVAILABLE and with MISSACTION_FAIL_AND_FETCH the open, lease included, runs on the pool, followed by
     *  an arrival or failure event of the folder.
     */
    CVfsCallResult OpenSubArchive( const CString& filePath, const CString& leaseOwner, const CString& expectedRevision, CString& folderPath );

    /** Removes the lease of the owner; the archive closes when it is idle for a while or its place is needed */
    CVfsCallResult CloseSubArchive( const CString& filePath, const CString& leaseOwner );

    /** OpenSubArchive() as a task of the pool of the remote operations: 'folderPath' of the result */
    CORE::CFutureResult OpenSubArchiveAsync( const CString& filePath, const CString& leaseOwner, const CString& expectedRevision, CVfsAsyncResultPtr& result );

    /*
     *  Opening on demand: a path that passes through a file an archive type claims ("a/b.zip/c.txt", "a/b.zip/", at any depth)
     *  is a path like any other. The calls that read open the archives on the way when they are not open: FileExists(),
     *  DirExists(), the metadata, size, time, digest and hash of a file, GetFile() and GetFileAs() for reading, the listing
     *  of a directory at or below "a/b.zip/" and the asynchronous forms. "a/b.zip" without a separator at the end is the file
     *  and opens nothing, a listing of a folder above it does not look into it, the sub archive state is answered without
     *  opening and nothing that writes, deletes or moves opens. No lease is taken (CVfsSubArchiveHost::OpenOnDemand()). A
     *  thread whose rule for a miss does not let it wait (CVfsThreadPolicy) is answered NOT_YET_AVAILABLE; with
     *  MISSACTION_FAIL_AND_FETCH the archive is opened on the pool of the remote operations and an arrival or failure event of
     *  CRemoteArchiveEvents follows. Remote archives open their own.
     */

    /**
     *  Opens the archives the path passes through, as a call that reads it would, ahead of that call, and counts them for
     *  'onBehalfOf' against the limit per owner. FILESYSTEMACCESS_NOT_SUPPORTED when nothing is opened on demand
     */
    CVfsCallResult OpenSubArchivesOnPath( const CString& path, const CString& onBehalfOf );

    /** Stops counting archives for the party */
    void ReleaseSubArchivesOnPath( const CString& onBehalfOf );

    /** CloseSubArchive() as a task of the pool of the remote operations: the closing of a remote archive waits for the remote place, which a thread that must not wait cannot do */
    CORE::CFutureResult CloseSubArchiveAsync( const CString& filePath, const CString& leaseOwner, CVfsAsyncResultPtr& result );

    /** The revision of a file as the sub archive calls use it (size and modification time); false when the file is not there */
    bool GetSubArchiveRevision( const CString& filePath, CString& revision ) const;

    /** The settings and the housekeeping of the sub archives */
    CVfsSubArchiveHost& GetSubArchiveHost( void );

    CORE::CDateTime GetFileModificationTime( const CString& filename ) const;

    bool GetFileMetaData( const CString& filename           ,
                          CORE::CResourceMetaData& metaData ) const; 

    bool SetFileMetaData( const CString& filename           ,
                          CORE::CResourceMetaData& metaData );

    bool GetActualFilePath( const CString& file ,
                            CString& path       ) const;

    bool GetVfsPathForAbsolutePath( const CString& absolutePath ,
                                    CString& relativePath       ) const;

    bool GetVfsPathForSpecialPath( const CString& absolutePath ,
                                    CString& relativePath       ) const;

    /**
     *  Attempts to resolve a special dir for the filesystem underlying the various archives.
     *  This is useful for example when you want to get the path to the temp dir for the filesystem
     *  that the VFS is using.
     *  You can pass a hintNamespacePath to give the VFS a hint as to where to start looking for the special dir wrt eligible archives
     *  If the hintNamespacePath is empty the VFS will consider all archives for the special dir
     */
    bool TryResolveSpecialDir( CORE::TSpecialDirs dir                                        , 
                               CString& resolvedPath                                         ,
                               const CORE::CString& hintNamespacePath = CORE::CString::Empty ) const;

    bool TryGetVfsPathForFileSystemPath( const CORE::CString& fsPath ,
                                         CString& resolvedPath       );

    bool TryGetVfsPathForFileSystemPath( const CORE::CString& fsPath ,
                                         CString& resolvedPath       ,
                                         bool autoMountRoots         );

    void SetMemloadSize( UInt32 bytesize );
    
    UInt32 GetMemloadSize( void ) const;

    virtual bool AddDirToWatch( const CString& dirToWatch              ,
                                const CDirWatchOptions& options        ,
                                bool tryToCreatePathIfNotExists = true ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveDirToWatch( const CString& dirToWatch ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RemoveAllWatches( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetAllWatchedDirs( CString::StringSet& dirs ) const GUCEF_VIRTUAL_OVERRIDE;
    
    /**
     *      Attempts to store the given tree in the file
     *      given according to the method of the codec metadata
     *
     *      @param tree the data tree you wish to store
     *      @return wheter storing the tree was successfull
     */
    virtual bool SaveConfig( CORE::CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;
                                
    /**
     *      Attempts to load data from the given file to the 
     *      root node given. The root data will be replaced 
     *      and any children the node may already have will be deleted.
     *
     *      @param treeroot pointer to the node that is to act as root of the data tree
     *      @return whether building the tree from the given file was successfull.
     */                                    
    virtual bool LoadConfig( const CORE::CDataNode& treeroot ) GUCEF_VIRTUAL_OVERRIDE;                                             

    /**
     *  Utility function to mount all file system roots available to the application into the VFS
     *  This is useful for example when you want to make sure that all file system roots are available
     *  to the VFS for use in the application
     *  Note that the VFS setting "autoMountFsRoots" if true will already utilize this functionality
     *  when the settings are loaded. If false you can still trigger this functionality manually via this function
     *  If no "overrideMountRoot" is provided the VFS will use the setting "autoMountVfsRoot" as the root to mount
     */
    bool MountFileSystemRoots( const CORE::CString& overrideMountRoot = CORE::CString::Empty ,
                               bool vfsVolumesAreWriteableIfPossible = true                  );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    
    /**
     *  For consistency this utility function is provided to check whether a given filename matches 
     *  the provided filter
     */
    static bool FilterValidation( const CString& filename , 
                                  const CString& filter   );

    /**
     *  For consistency this utility function is provided to check whether a given filename matches 
     *  one of the provided filters
     */
    static bool FilterValidation( const CString& filename           , 
                                  const CString::StringSet& filters );

    static void RegisterEvents( void );
    
    protected:

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus ReadOnlyLock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus ReadOnlyUnlock( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPumpedNotify( CORE::CNotifier* notifier                 ,
                                 const CORE::CEvent& eventid               ,
                                 CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CVfsGlobal;
    friend class CVfsAsyncVfsCall;
    friend class CVfsSubArchiveHost;
    friend class CVfsFileSystemAccess;

    CVFS( void );

    virtual ~CVFS();
    
    private:

    class GUCEF_VFS_PRIVATE_CPP MountEntry : public CORE::CTSharedObjCreator< MountEntry, MT::CMutex >    // shared by the threads that read the VFS at once
    {
        public:

        MountEntry( void );

        CORE::CString abspath;       /**< the absolute path to the archive, variables and relative paths are resolved */
        CORE::CString path;          /**< the original path as configured, variables are left unresolved */
        bool writeable;              /**< whether everything under this mount entry is writeable or read-only regardless of what the archive itself supports */
        TArchivePtr archive;         /**< the archive that is mounted */
        CORE::CString archiveType;   /**< the type of the archive that is mounted. must match one of the supported registered archive factories */
        CORE::CString mountPath;     /**< the path in the VFS where the archive is mounted */
        CORE::CString::StringSet mountPathAliases; /**< aliases for the mount path */
        CORE::CString parentArchiveName;    /**< the archive that mounted this one as a sub archive, empty for none */
    };
    typedef MountEntry::TSharedPtrType TMountEntryPtr;

    class GUCEF_VFS_PRIVATE_CPP ConstMountLink : public CORE::CTSharedObjCreator< ConstMountLink, MT::CNoLock >
    {
        public:
        
        ConstMountLink( const TMountEntryPtr& srcMountEntry );

        const TMountEntryPtr mountEntry;
        CString remainder;

        private:
        ConstMountLink( void );
    };
    typedef ConstMountLink::TSharedPtrType TConstMountLinkPtr;
    
    typedef std::vector< TMountEntryPtr, gucef_allocator< TMountEntryPtr > >         TMountVector;
    typedef std::vector< TConstMountLinkPtr, gucef_allocator< TConstMountLinkPtr > > TConstMountLinkVector;
    typedef CORE::CTSharedPtr< CORE::CDynamicBuffer, MT::CMutex >                    TDynamicBufferPtr;
    typedef std::vector< CArchiveSettings, gucef_allocator< CArchiveSettings > >     TArchiveSettingsVector;
    typedef std::vector< CORE::CDataNode, gucef_allocator< CORE::CDataNode > >       TDataNodeVector;
    typedef std::map< VFS::CArchive*, TMountEntryPtr >                               TArchivePtrToMountEntryMap;
    typedef GUCEF::map< CString, CString::StringSet >                                TArchiveTypeExtensionsMap;

    typedef CORE::CTEventHandlerFunctor< CVFS >          TEventCallback;

    /**
     *  The scope of one call of an archive in a loop over mount links, for the synchronous and the asynchronous calls alike: the loop
     *  runs on links from SnapshotMounts() and holds no lock. With 'lockPerCall' the scope takes the reader lock, finds out whether
     *  the mount is still there and lets go of the lock again when the archive is remote (the call is then made without it, a mount
     *  or an unmount does not wait for a remote place) or the mount is gone. Without it the caller holds the lock and the scope does nothing.
     */
    class GUCEF_VFS_PRIVATE_CPP CArchiveCallScope
    {
        public:

        CArchiveCallScope( const CVFS& vfs, const CArchive& archive, bool lockPerCall );
        ~CArchiveCallScope();

        /** False when the mount of the archive was removed since the links were taken: the archive is not to be called */
        bool IsMounted( void ) const;

        private:

        CArchiveCallScope( const CArchiveCallScope& src );                  /**< not implemented */
        CArchiveCallScope& operator=( const CArchiveCallScope& src );       /**< not implemented */

        MT::CScopeReaderLock* m_lock;
        bool m_mounted;
    };
    
    CVFS( const CVFS& src );                /**< not implemented, must be unique */
    CVFS& operator=( const CVFS& src );     /**< not implemented, must be unique */

    void GetEligableMounts( const CString& location                ,
                            bool mustBeWritable                    ,
                            TConstMountLinkVector& mountLinkVector ) const;

    /** The links of the mounts that cover the path, taken under the lock: usable after it is let go */
    void SnapshotMounts( const CString& path, bool mustBeWritable, TConstMountLinkVector& mountLinks ) const;

    /*
     *  The loops over the mount links of the read calls, shared by the synchronous and the asynchronous calls (no lock held,
     *  the calls of the archives take it as CArchiveCallScope says)
     */
    TBasicVfsResourcePtr OpenFromMounts( const TConstMountLinkVector& mountLinks ,
                                         const CString& filepath                ,
                                         const CString& file                    ,
                                         const char* mode                       ,
                                         bool overwrite                         ,
                                         bool lockPerCall                       ) const;

    bool GetFileMetaDataFromMounts( const TConstMountLinkVector& mountLinks ,
                                    CORE::CResourceMetaData& metaData       ,
                                    bool lockPerCall                        ,
                                    CVfsDigest* digest                      ) const;

    bool ListFromMounts( const TConstMountLinkVector& mountLinks ,
                         TStringVector& outputList               ,
                         bool directories                        ,
                         bool recursive                          ,
                         bool includePathInFilename              ,
                         const CString::StringSet& nameFilters   ,
                         UInt32 maxListEntries                   ,
                         bool lockPerCall                        ) const;

    CVfsCallResult FetchFromMounts( const TConstMountLinkVector& mountLinks ,
                                    const CString& vfsPath                  ,
                                    const CVfsFetchRequest& options         ,
                                    CVfsFetchProgress& progress             ,
                                    bool lockPerCall                        ) const;

    CVfsCallResult FetchDirectoryFromMounts( const TConstMountLinkVector& mountLinks ,
                                             const CString& vfsPath                  ,
                                             bool recursive                          ,
                                             UInt32 maxDirectories                   ,
                                             CVfsFetchProgress& progress             ,
                                             bool lockPerCall                        ) const;

    /** Queues an asynchronous call on the pool of the remote operations; takes over the call */
    CORE::CFutureResult QueueAsyncCall( CVfsAsyncVfsCall* call, CVfsAsyncResultPtr result );
    
    void RegisterEventHandlers( void );

    void OnGlobalConfigLoadFinished( CORE::CNotifier* notifier                 ,
                                     const CORE::CEvent& eventid               ,
                                     CORE::CICloneable* eventdata = GUCEF_NULL );

    VFS::CString ConformVfsDirPath( const VFS::CString& originalDirPath ) const;

    /** the form in which sealed prefixes and mount paths are compared: no outer separators, one separator between segments, case folded */
    static VFS::CString MakeSealKey( const VFS::CString& path );

    /** records why a mount was refused, or clears the reason when there is none */
    void SetMountFailureReason( const CString& reason );

    /** records why a mount was refused and what the archive type said when it failed to load */
    void SetMountFailureReason( const CString& reason, const CString& detail );

    /** The first mount that has the file, as the sub archive host needs it; without 'askRemoteArchives' the search ends at a remote mount, which is only named */
    void ResolveSubArchiveHolder( const CString& filePath, CVfsSubArchiveHost::CHolder& holder, TArchivePtr& archive, bool askRemoteArchives = true ) const;

    /* the lookups that open nothing on demand, for the sub archive host and for the calls that write */
    bool FileExistsAsMounted( const CString& file ) const;
    bool DirExistsAsMounted( const CString& dirPath ) const;
    bool GetFileMetaDataAsMounted( const CString& file, CORE::CResourceMetaData& metaData ) const;
    TBasicVfsResourcePtr GetFileAsMounted( const CString& file ) const;

    bool FileExistsInMounts( const CString& filePath ) const;
    bool DirExistsInMounts( const CString& dirPath, bool contentNamed ) const;

    /* the calls that read, with the opening of archives on the way */
    bool GetFileMetaDataWithDemand( const CString& filePath, CORE::CResourceMetaData& metaData, CVfsDigest* digest ) const;
    TBasicVfsResourcePtr OpenWithDemand( const CString& filePath, const CString& file, const char* mode, bool overwrite ) const;
    bool ListWithDemand( const CString& location, TStringVector& outputList, bool directories, bool recursive,
                         bool includePathInFilename, const CString::StringSet& nameFilters, UInt32 maxListEntries ) const;

    /**
     *  Opens the archives the path passes through. 'passedPath' is conformed; every name of it that a separator follows is passed
     *  through. False when that failed, with the reason as the last result; true also when there was nothing to do. 'pin' holds
     *  the innermost pack
     */
    bool OpenBeforeFileCall( const CString& passedPath, CVfsSubArchivePin& pin ) const;

    /** OpenBeforeFileCall() after a lookup found nothing: true when it is worth repeating, as packs were mounted since 'serialBefore' */
    bool OpenOnTheWay( const CString& passedPath, UInt32 serialBefore, CVfsSubArchivePin& pin ) const;

    /** The walk along the names of the path; without 'mayWait' the rule of the calling thread for a miss applies */
    CVfsCallResult WalkSubArchivePath( const CString& path, const CString& onBehalfOf, bool isListing, bool mayWait, CVfsSubArchivePin& pin ) const;

    CVfsCallResult QueueOnDemandOpen( const CString& path, bool isListing, bool fetch );

    /** An explicit open for a thread that must not wait: answered NOT_YET_AVAILABLE, with 'fetch' the open runs on the pool and an event of the folder follows */
    CVfsCallResult QueueSubArchiveOpen( const CString& path, const CString& leaseOwner, const CString& expectedRevision, bool fetch );

    /** Raises the event of an explicit open that ran on the pool for a thread that did not wait */
    void NoteQueuedOpenEnded( const CString& path, const CString& leaseOwner, const CVfsCallResult& result );

    /** Has a pool task mount a changed pack again, for the sub archive host; false when it could not be queued */
    bool QueueSubArchiveRemount( const CString& filePath );

    /** The work of that pool task, with the event of the folder of the pack after it */
    void RemountSubArchive( const CString& filePath );

    /** Raises the event of an on demand open that ran on the pool */
    void NoteOnDemandOpenEnded( const CString& path, bool isListing, const CVfsCallResult& result );

    /** A resource of a file of a pack gets an access that holds the pack; false when the pack is being closed */
    bool HoldPackOfResource( const TArchivePtr& archive, TBasicVfsResourcePtr& resource ) const;

    bool HoldsVfsLock( void ) const;

    /** Whether an archive type claims files of the name; allocates nothing once the claimed endings are listed */
    bool NamesAnArchive( const char* name, UInt32 bytes ) const;

    /** Whether something is mounted at the folder given by the first 'bytes' bytes of the path */
    bool IsMountPathOf( const CString& path, UInt32 bytes ) const;

    static bool PassesThroughDottedName( const CString& conformedPath );

    static bool NamesContent( const CString& path );

    static bool IsReadOnlyMode( const char* mode, bool overwrite );

    static void LeaveContentUnnamedOnRemotes( const TConstMountLinkVector& mountLinks );

    /** The archive that is mounted with the name; NULL when there is none */
    TArchivePtr GetArchiveByMountName( const CString& archiveName ) const;

    /** whether a mount at the path, or an alias of it, is allowed by the sealed prefixes */
    bool IsMountAllowed( const VFS::CString& mountPath, const VFS::CString& archiveType, bool fromResource ) const;

    VFS::CString ConformVfsFilePath( const VFS::CString& originalFilePath ) const;

    void OnArchiveDirectoryWatcherEvent( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventid  ,
                                         CORE::CICloneable* eventdata );

    /** Passes an event of a remote archive on with the mount path in front */
    void OnArchiveRemoteEvent( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventid  ,
                               CORE::CICloneable* eventdata );

    /**
     *  Records what a remote archive made of the call that just failed or went well and tells whether the loop over the mounts has to stop
     *  there: it does when the archive answered that the data is not here yet or that it cannot be reached
     */
    bool NoteRemoteOutcome( const CArchive* archive, bool callSucceeded ) const;

    bool LoadVfsSystemConfig( const CORE::CDataNode& cfg );

    void OnSomeShutdownEvent( CORE::CNotifier* notifier                 ,
                              const CORE::CEvent& eventid               ,
                              CORE::CICloneable* eventdata = GUCEF_NULL );
    
    private:    
    
    TMountVector m_mountList;
    UInt32 m_maxmemloadsize;
    CString m_asyncOpsThreadpool;
    UInt32 m_asyncOpsMinWorkerThreads;
    TAbstractArchiveFactory m_abstractArchiveFactory;
    TAbstractArchiveWriterFactory m_abstractArchiveWriterFactory;
    TFileSystemArchiveFactory m_fileSystemArchiveFactory;
    TArchiveSettingsVector m_delayMountedArchiveSettings;
    TDataNodeVector m_configuredArchives;                   /**< the archive entries of the config as they were, which SaveConfig() writes back */
    TArchivePtrToMountEntryMap m_archivePtrToMountEntryLookup;
    bool m_delayedArchiveMountingIsComplete;
    CString m_vfsRootForVolumes;
    bool m_vfsVolumesAreWriteableIfPossible;
    bool m_autoMountFsVolumes;
    TArchiveTypeExtensionsMap m_archiveTypeExtensions;
    CString::StringVector m_archiveTypeExtensionsOrder;     /**< the types in the order their extensions were declared */
    CString m_blockCacheFolder;                             /**< the "BlockCache" section of the config as it was, which SaveConfig() writes back; empty when there is none */
    UInt64 m_blockCacheMaxBytes;
    UInt32 m_blockCacheBlockBytes;
    UInt32 m_blockCacheMaxOpenFiles;
    mutable CVfsLastResults m_lastResults;
    CVfsAsyncCallGatePtr m_asyncGate;                       /**< the door of the asynchronous calls on pool threads: shut when the VFS goes */
    mutable MT::CMutex m_asyncSettingsLock;
    CString m_remoteOpsThreadPool;
    UInt32 m_maxAsyncReadBytes;
    MT::CReadWriteLock m_rwdataLock;
    mutable MT::CMutex m_sealedLock;                  /**< guards the sealed prefixes and nothing else, so it never waits for another lock */
    mutable MT::CMutex m_mountFailureLock;            /**< guards the reason of the latest refused mount and nothing else */
    CString m_lastMountFailureReason;
    CString m_lastMountFailureDetail;
    CVfsSubArchiveHost* m_subArchiveHost;             /**< opens files as folders; owned, unmounts its archives before the others */
    MT::CTAtomic< UInt32 > m_pendingMountCount;       /**< the mounts that are loading their archive, outside of m_rwdataLock */
    CORE::CString::StringMap m_sealedPrefixes;        /**< sealed prefix key to the archive type that may be mounted there */
    MT::CTAtomic< UInt32 > m_archiveTypesGeneration;  /**< changes with the archive types and their extensions */
    mutable MT::CMutex m_archiveNamesLock;            /**< guards the claimed endings */
    mutable CString::StringVector m_archiveNames;     /**< the endings of file names an archive type claims, lower case */
    mutable UInt32 m_archiveNamesGeneration;
    MT::CMutex m_pendingDemandLock;
    CString::StringSet m_pendingDemandOpens;          /**< the on demand opens that wait for or run on the pool */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_VFS_CVFS_H ? */

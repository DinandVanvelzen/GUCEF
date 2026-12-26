/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#include "vfspluginGUPPACK_CGupPackLayeredArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSET_H
#include "gucefGUPPACK_CGupPackSet.h"
#define GUCEF_GUPPACK_CGUPPACKSET_H
#endif /* GUCEF_GUPPACK_CGUPPACKSET_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#include "gucefGUPPACK_CGupPackDirectoryTree.h"
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/** the guppack library, which holds the format and everything that does not need the VFS */
namespace PACKLIB = ::GUCEF::GUPPACK;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Read only VFS archive for guppack packs (docs/GuppackFormatSpecification.md). A thin adapter: the format, the
 *  reading, the chain of patch packs and the tree of directories are the guppack library (gucefGUPPACK), this class
 *  turns its results into the answers of the VFS archive interface and reads the settings of a mount.
 *
 *  The pack is read through an IO access object, so it can come from a file or from a resource inside another
 *  archive, including another guppack. Entries are served as streams that decode the blocks they need.
 *
 *  Sub archives: when the mount settings ask for it, every entry that is marked as an archive is mounted as an
 *  archive of its own, below the mount path of the pack, recursively up to the nesting depth limit. The archive
 *  specific settings of a mount are
 *    blockCacheBytes   byte budget of the cache of decoded blocks
 *    verifyBlocks      "always" verifies the block id of every block that is fetched
 *    guppack.patches   the patch packs of the base (files in the directory of the pack, in the order of the chain)
 *    guppack.layers    the delta packs that are laid over the pack, as one tree (see CGupPackLayeredArchive): a file name each,
 *                      comma separated, in the order of the versions; a mount has patch packs or layers, not both
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackArchive : public VFS::CArchive
{
    public:

    static const VFS::CString GupPackArchiveTypeName;

    CGupPackArchive( void );

    virtual ~CGupPackArchive() GUCEF_VIRTUAL_OVERRIDE;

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

    /** SHA-256 of the content of the entry */
    virtual VFS::CVfsDigest GetFileDigest( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CDateTime GetFileModificationTime( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetArchiveName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE;

    /** Loads the pack from a resource and, as a mount by path would, mounts the archives that it holds if the settings ask for it */
    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ,
                              VFS::TBasicVfsResourcePtr vfsResource ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE;

    /** why the last load failed: the reason of the library, or of the chain of layers */
    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** the shared reader of the mounted pack, NULL when nothing is mounted */
    PACKLIB::TGupPackReaderPtr GetReader( void ) const;

    UInt32 GetEntryCount( void ) const;

    private:

    CGupPackArchive( const CGupPackArchive& src );
    CGupPackArchive& operator=( const CGupPackArchive& src );

    /** gives a loader the options of a mount: the cache and verification settings and the policy; false with the reason when the settings are not valid */
    static bool ConfigureLoader( PACKLIB::CGupPackLoader& loader       ,
                                 const VFS::CString& archiveName       ,
                                 const VFS::CArchiveSettings* settings ,
                                 CORE::CString& error                  );
    bool LoadFromAccess( const VFS::CString& archiveName               ,
                         const VFS::CString& archivePath               ,
                         CORE::IOAccessPtr access                      ,
                         const VFS::CArchiveSettings* settings         );
    void MountSubArchives( const VFS::CArchiveSettings& settings );

    private:

    VFS::CString m_archiveName;
    VFS::CString m_archivePath;
    VFS::TBasicVfsResourcePtr m_resource;
    PACKLIB::CGupPackSet m_set;
    PACKLIB::CGupPackDirectoryTree m_tree;
    CGupPackLayeredArchive* m_layered;      /**< the mount with delta packs laid over the pack: the archive that serves it, NULL for a pack of its own */
    CORE::CString m_loadFailure;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H ? */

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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#include "gucefGUPPACK_CGupPackLayerChain.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H ? */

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
 *  Read only VFS archive that shows a pack with an ordered chain of delta packs laid over it as ONE tree, the way the
 *  layers of a container image show as one file system: the caller never sees the layers. A thin adapter over
 *  PACKLIB::CGupPackLayerChain, which holds the rules of the chain (see there): every layer applies to the version below
 *  it, a deletion of a layer is a whiteout, directories merge, a file is read from the layer that holds its last version
 *  and its blocks from the layer that holds each block.
 *
 *  The mount is the pack: type "guppack", with the archive specific setting
 *    guppack.layers    the file names of the delta packs, comma separated, in the order of the versions that they make
 *  (the archive type "guppacklayers" is the same archive for a mount that always has layers). The names are files in the
 *  directory of the base pack, never paths, and they are listed and not looked for: a directory can hold delta packs of
 *  other installations and of versions that were folded away, so a rule that picks files by their name would make a
 *  chain that nobody wrote down; with the list the chain is the one that the installation says it is, and what is wrong
 *  with it (a layer out of order, missing, of another pack, or for other content than the layer below) is refused
 *  with the reason: CVFS::GetLastMountFailureReason(). Every delta pack is accepted under the policy of the application for
 *  the mount path, as the base pack is. Nothing of a chain that is not valid is mounted.
 *  The other settings of the guppack mount (blockCacheBytes, verifyBlocks) apply to the base pack.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackLayeredArchive : public VFS::CArchive
{
    public:

    static const VFS::CString GupPackLayeredArchiveTypeName;

    CGupPackLayeredArchive( void );

    virtual ~CGupPackLayeredArchive() GUCEF_VIRTUAL_OVERRIDE;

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

    /** SHA-256 of the content of the file, read through the layers */
    virtual VFS::CVfsDigest GetFileDigest( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CDateTime GetFileModificationTime( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetArchiveName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ,
                              VFS::TBasicVfsResourcePtr vfsResource ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE;

    /** why the last load failed: the reason of the library for the base pack, a layer or the chain */
    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** the chain that is mounted, for tests and tools; empty when nothing is */
    const PACKLIB::CGupPackLayerChain& GetChain( void ) const;

    /** the layers of a mount setting: the names that are not allowed (a path, a reference to a directory) are refused */
    static bool ParseLayerNames( const CORE::CString& setting, CORE::CString::StringVector& names, CORE::CString& error );

    private:

    CGupPackLayeredArchive( const CGupPackLayeredArchive& src );
    CGupPackLayeredArchive& operator=( const CGupPackLayeredArchive& src );

    bool FindFile( const VFS::CString& path, UInt32& index ) const;

    private:

    VFS::CString m_archiveName;
    VFS::CString m_archivePath;
    PACKLIB::CGupPackLayerChain m_chain;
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

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H ? */

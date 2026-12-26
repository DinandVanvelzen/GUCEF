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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H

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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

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

namespace PACKLIB = ::GUCEF::GUPPACK;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Read only VFS archive of the type "guppackdelta": a delta pack (spec section 14) shown for inspection. The delta is
 *  read, verified and, where it is protected, opened by the library (CGupPackDeltaReader) under the policy that the
 *  application has for the mount path, exactly as a pack is: a delta that is not accepted is not mounted, and the
 *  reason is that of the library (CVFS::GetLastMountFailureReason()).
 *
 *  What the archive shows:
 *    the files that the delta adds or changes   as files at their path, with the size that they have in the result
 *    .deleted/                                   the paths that the delta deletes (the whiteouts): files with the size
 *                                                that they had in the base, and directories. They have no content
 *    .attributes/                                the files whose content is the same and whose attributes change
 *    .guppackdelta/info.txt                      the header: the pack, the generations, the kind and digest of the
 *                                                base and the result, the features, the chunking, the counts and sizes
 *    .guppackdelta/entries.txt                   one line per instruction, separated by tabs: operation, kind, path,
 *                                                size in the base, size in the result, carried blocks, referenced blocks
 *  The folders ".deleted", ".attributes" and ".guppackdelta" are reserved: a delta that has instructions below a
 *  path that starts with one of them is not mounted.
 *
 *  Reading a file: the delta holds blocks, not files. A file whose blocks are all carried by the delta (an added file,
 *  or a changed file that has nothing in common with its base) is read as it is. A file that refers to blocks of the
 *  base can be read when the mount setting "guppackdelta.base" names the pack that the delta applies to (a pack file
 *  that the policy of the mount path accepts): the content is then put together from the blocks of both. The base is
 *  checked against the binding of the delta, and a base that is not the one the delta applies to refuses the mount.
 *  Without the base such a file is refused with a reason, GetLastReadRefusalReason(). The deleted files, the attribute
 *  changes and the carried blocks as such are never given as content.
 *
 *  The archive type is "guppackdelta" with the file extension "guppackdelta"; a mount names it explicitly or the VFS
 *  chooses it by the extension.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackDeltaArchive : public VFS::CArchive
{
    public:

    static const VFS::CString GupPackDeltaArchiveTypeName;

    CGupPackDeltaArchive( void );
    virtual ~CGupPackDeltaArchive() GUCEF_VIRTUAL_OVERRIDE;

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

    /** SHA-256 of the content of an added or changed file, when the delta holds it */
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

    /** why the last load failed: the reason of the library, or the check of the base */
    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** why the last file that was asked for could not be read, empty when it could */
    CORE::CString GetLastReadRefusalReason( void ) const;

    /** the delta pack that is mounted, a NULL pointer when nothing is */
    PACKLIB::TGupPackDeltaReaderPtr GetDeltaReader( void ) const;

    /** the base pack that the mount settings supplied, a NULL pointer when there is none */
    PACKLIB::TGupPackReaderPtr GetBaseReader( void ) const;

    private:

    CGupPackDeltaArchive( const CGupPackDeltaArchive& src );
    CGupPackDeltaArchive& operator=( const CGupPackDeltaArchive& src );

    /** what a path of the archive is */
    struct SNode
    {
        enum EKind
        {
            KIND_CONTENT = 0,       /**< an added or changed file */
            KIND_DELETED,           /**< a deleted file */
            KIND_ATTRIBUTES,        /**< a file with other attributes */
            KIND_TEXT               /**< a text that the archive makes */
        };
        EKind kind;
        UInt32 entryIndex;          /**< the instruction, or the number of the text */
    };

    typedef GUCEF::map< CORE::CString, SNode >  TNodeMap;

    bool LoadFromAccess( const VFS::CString& archiveName               ,
                         const VFS::CString& archivePath               ,
                         CORE::IOAccessPtr access                      ,
                         const VFS::CArchiveSettings* settings         );
    bool LoadBase( const CORE::CString& basePath, const PACKLIB::CGupPackTrustPolicy* policy );
    bool BuildTree( void );
    bool FindNode( const VFS::CString& path, SNode& node ) const;
    CORE::CString MakeInfoText( void ) const;
    CORE::CString MakeEntriesText( void ) const;
    bool GetNodeSize( const SNode& node, UInt64& size ) const;

    private:

    VFS::CString m_archiveName;
    VFS::CString m_archivePath;
    VFS::TBasicVfsResourcePtr m_resource;
    PACKLIB::TGupPackDeltaReaderPtr m_delta;
    PACKLIB::TGupPackReaderPtr m_base;
    PACKLIB::CGupPackDirectoryTree m_tree;
    TNodeMap m_nodes;
    CORE::CString m_info;
    CORE::CString m_entries;
    CORE::CString m_loadFailure;
    mutable CORE::CString m_readRefusal;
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

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H ? */

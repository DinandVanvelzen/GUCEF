/*
 *  AssetConverterLib: a pack while it is converted: its source, its files and its index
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

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#include "gucefVFS_CVfsSubArchiveLease.h"
#define GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVELEASE_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETIMPORTER_H
#include "AssetConverterLib_CIAssetImporter.h"
#define ASSETCONVERTERLIB_CIASSETIMPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETIMPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A pack while it is converted. Open() makes the source of the manifest readable: a VFS folder is used as it is, an
 *  archive (zip, .unitypackage, ...) is mounted read-only for as long as the context is open, and Close() or the
 *  destructor unmounts it. It lists the files of the source that pass the include and exclude globs, as paths
 *  relative to the root of the source: the paths in the pack.
 *
 *  The files inside the archive files of the source (of a folder, or inside an archive file that is the source) are files of
 *  the pack as well, named by the twin folder of their archive file ("a/b.zip/c.glb", archives inside archives too). Such
 *  a path is a path of the VFS like any other:
 *  the VFS opens the archives it passes through on demand and closes them again when they are idle or it needs room, and
 *  the context takes no lease on them. Their files become files of the pack when they are asked for by path with
 *  AddRequestedFile(), and for every archive of the source with ExpandArchives(), for work on all files of the pack.
 *
 *  The index resolves cross-references of the pack: named indexes ("guid", "uid", "objectPath", ...) of keys to paths
 *  in the pack. The importers fill it in IndexPack(), once per pack, before the imports, which only read it. Index
 *  access is guarded, so an importer that fills it later does no harm.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetPackContext
{
    public:

    /** An archive file of the source whose files are not among those of the pack, and why */
    class ASSETCONVERTERLIB_PUBLIC_CPP CArchiveProblem
    {
        public:

        CORE::CString assetPath;    /**< the path in the pack of the archive file */
        CORE::CString message;
        bool limitReached;          /**< no further archive may be open: the files of the pack are not complete */

        CArchiveProblem( void );
    };
    typedef GUCEF::vector< CArchiveProblem > TArchiveProblemVector;
    typedef GUCEF::vector< TAssetImporterPtr > TImporterVector;

    static const UInt32 MaxArchiveDepth;   /**< how many archive files inside each other ExpandArchives() opens */

    CAssetPackContext( void );

    ~CAssetPackContext();

    bool Open( const CAssetPackManifest& manifest );

    void Close( void );

    bool IsOpen( void ) const;

    const CAssetPackManifest& GetManifest( void ) const;

    /** The VFS folder that is the root of the source */
    const CORE::CString& GetSourceRoot( void ) const;

    /** Whether Open() mounted an archive */
    bool IsArchiveMounted( void ) const;

    /** The paths in the pack of its files, sorted */
    const CORE::CString::StringVector& GetFiles( void ) const;

    bool HasFile( const CORE::CString& assetPath ) const;

    /**
     *  Whether the files inside an archive file of this name are files of the folder that holds it: the archive types of
     *  content that is delivered packed (zip, 7z, rar, unitypackage, mhpkg)
     */
    static bool IsContentArchive( const CORE::CString& path );

    /**
     *  Adds the files inside the archive files of the source (a folder or an archive file) to the files of the pack, archives inside
     *  archives too. An archive file that one of the importers takes as a whole (CIAssetImporter::ConsumesArchive()), one
     *  that the exclude globs name and one no archive type of the VFS claims stay files only. What cannot be opened is
     *  told by GetArchiveProblems(). Only before the imports.
     */
    void ExpandArchives( const TImporterVector& importers );

    /** Whether ExpandArchives() was done */
    bool AreArchivesExpanded( void ) const;

    /**
     *  Makes the file at a path in the pack that was asked for by name a file of the pack: the archive files the path passes
     *  through are opened, and the file is a source when the VFS has it, whether a listing named it or not. The other files of
     *  those archives become files of the pack as well, for the importers that look things up beside the asset. False with
     *  the reason when the file is not there. Only before the imports.
     */
    bool AddRequestedFile( const CORE::CString& assetPath, CORE::CString& problem );

    const TArchiveProblemVector& GetArchiveProblems( void ) const;

    /** The VFS paths of the files below a folder, those inside the archive files that are open for the pack included */
    void ListSourceFiles( const CORE::CString& vfsFolder, CORE::CString::StringVector& vfsPaths ) const;

    /** The VFS path of a path in the pack */
    CORE::CString ToVfsPath( const CORE::CString& assetPath ) const;

    /** The path in the pack of a VFS path; false when it is not in the source */
    bool ToAssetPath( const CORE::CString& vfsPath, CORE::CString& assetPath ) const;

    void SetIndexEntry( const CORE::CString& indexName, const CORE::CString& key, const CORE::CString& assetPath );

    bool TryResolve( const CORE::CString& indexName, const CORE::CString& key, CORE::CString& assetPath ) const;

    UInt32 GetIndexSize( const CORE::CString& indexName ) const;

    /**
     *  The VFS paths of the files of the pack that have a file name, case ignored and without a folder, in the order
     *  of GetFiles(). The map of names is made once, on the first call, and shared by every importer and thread.
     */
    bool FindFilesByName( const CORE::CString& fileName, CORE::CString::StringVector& vfsPaths ) const;

    private:

    CAssetPackContext( const CAssetPackContext& src );              /**< not implemented: it owns a mount */
    CAssetPackContext& operator=( const CAssetPackContext& src );   /**< not implemented: it owns a mount */

    typedef GUCEF::map< CORE::CString, CORE::CString > TKeyMap;
    typedef GUCEF::map< CORE::CString, TKeyMap > TIndexMap;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TNameMap;

    /** Lists the content of the archive file and adds what is in it; the archive files among that are given in 'nested' */
    bool AddArchiveFiles( const CORE::CString& archivePath, CORE::CString::StringVector& nested );

    bool AddFile( const CORE::CString& assetPath );

    void FilesChanged( void );

    CAssetPackManifest m_manifest;
    CORE::CString m_sourceRoot;
    CORE::CString::StringVector m_archiveFiles;     /**< the archive files of the source, included or not */
    CORE::CString::StringSet m_listedArchives;      /**< the archive files whose files were added */
    CORE::CString::StringSet m_archiveMembers;      /**< every file found inside an archive file, included or not */
    GUCEF::map< CORE::CString, CORE::CString::StringVector > m_nestedArchives;   /**< the archive files directly inside each listed one */
    TArchiveProblemVector m_archiveProblems;
    bool m_archivesExpanded;
    CORE::CString m_mountName;
    CORE::CString::StringVector m_files;
    CORE::CString::StringSet m_fileSet;
    TIndexMap m_index;
    mutable TNameMap m_nameIndex;
    mutable bool m_nameIndexBuilt;
    MT::CMutex m_indexLock;
    bool m_open;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

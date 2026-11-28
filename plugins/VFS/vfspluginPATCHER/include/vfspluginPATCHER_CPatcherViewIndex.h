/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#include "vfspluginPATCHER_macros.h"
#define GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file tree of a verified release, in a form that stays small for the design limit of 1,000,000 files: one fixed size
 *  record per file (sizes, SHA-256 as 32 bytes, encoding, executable bit, component) in a vector sorted by path, and the
 *  paths in one pool of bytes. A file is found by binary search; a directory is not stored: it is every prefix of the
 *  paths that ends at a '/', and its listing is made when it is asked for, from the sorted records, with one binary search
 *  per subdirectory.
 *
 *  Paths are relative, '/' separated and ordered byte for byte, as PATCHER::CReleaseDocumentRules::ComparePaths orders
 *  them. The reserved documents of the view (the manifest, the pointer and the summary under ".release/") are records of
 *  the index too, marked by their source.
 *
 *  Built once (AddFile() then Finish()) and then only read: const use from several threads at once is safe.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewIndex
{
    public:

    enum TEncoding
    {
        ENCODING_IDENTITY = 0   ,
        ENCODING_ZLIB
    };

    /** Where the bytes of a record come from */
    enum TSource
    {
        SOURCE_BLOB = 0             ,   /**< a blob of the repository */
        SOURCE_MANIFEST_DOCUMENT    ,   /**< the verified manifest */
        SOURCE_POINTER_DOCUMENT     ,   /**< the verified channel pointer */
        SOURCE_SUMMARY_DOCUMENT         /**< the summary the view made of the release */
    };

    static const UInt8 FlagExecutable = 1;

    /** The record of a file */
    struct GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP SEntry
    {
        UInt64 size;                    /**< of the content */
        UInt64 storedSize;              /**< of the blob as stored */
        UInt32 pathOffset;              /**< in the path pool */
        UInt16 pathLength;              /**< bytes; a path of a manifest has at most 1024 */
        UInt16 component;               /**< index of the name of the component */
        UInt8 sha256[ 32 ];             /**< of the content */
        UInt8 encoding;                 /**< TEncoding */
        UInt8 source;                   /**< TSource */
        UInt8 flags;                    /**< FlagExecutable */
        UInt8 unused;

        SEntry( void );
    };

    /** An entry directly in a directory */
    struct GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP SChild
    {
        CORE::CString name;
        bool isDirectory;
        const SEntry* entry;            /**< the record of a file, GUCEF_NULL for a directory */

        SChild( void );
    };
    typedef GUCEF::vector< SChild > TChildVector;

    /** The directory of the documents of the view: ".release" */
    static const char* ReservedDirectory;
    static const char* ManifestDocumentPath;    /**< ".release/manifest.json" */
    static const char* PointerDocumentPath;     /**< ".release/pointer.json" */
    static const char* SummaryDocumentPath;     /**< ".release/release.json" */

    CPatcherViewIndex( void );
    ~CPatcherViewIndex();

    void Clear( void );

    /** Room for the records and the bytes of the paths, so that the build does not grow them in steps */
    void Reserve( UInt32 fileCount, UInt64 pathBytes );

    /** The index of the name of a component, the same for the same name */
    UInt16 AddComponent( const CORE::CString& name );

    /** Adds a file; false for a path that is empty or longer than a record holds, or a digest that is not 64 hex digits */
    bool AddFile( const CORE::CString& path       ,
                  UInt64 size                     ,
                  UInt64 storedSize               ,
                  const CORE::CString& sha256Hex  ,
                  TEncoding encoding              ,
                  bool executable                 ,
                  UInt16 component                ,
                  TSource source                  );

    /** Sorts the records; false, with the path in 'why', when a path is there twice or is a file and a directory of another file */
    bool Finish( CORE::CString& why );

    /** The records, files of the release and documents of the view */
    UInt32 GetEntryCount( void ) const;

    /** The record of the file at the path, GUCEF_NULL when there is no such file */
    const SEntry* FindFile( const CORE::CString& path ) const;

    /** Whether the path is a directory: the root, or a prefix of a path that ends at a '/' */
    bool IsDirectory( const CORE::CString& path ) const;

    /** The entries directly in the directory, in path order; false when it is no directory */
    bool ListDirectory( const CORE::CString& dirPath, TChildVector& children ) const;

    CORE::CString GetPath( const SEntry& entry ) const;

    /** The SHA-256 of the content as 64 lower case hex digits */
    static CORE::CString GetSha256Hex( const SEntry& entry );

    const CORE::CString& GetComponentName( const SEntry& entry ) const;

    /** What the records, the paths and the component names take in memory */
    UInt64 GetMemoryBytes( void ) const;

    private:

    CPatcherViewIndex( const CPatcherViewIndex& src );              /**< not implemented */
    CPatcherViewIndex& operator=( const CPatcherViewIndex& src );   /**< not implemented */

    /** The first record whose path is not before the key */
    UInt32 LowerBound( const char* key, UInt32 keyLength ) const;
    const char* GetPathBytes( const SEntry& entry ) const;

    typedef GUCEF::vector< SEntry > TEntryVector;

    TEntryVector m_entries;
    CORE::CDynamicBuffer m_pathPool;
    CORE::CString::StringVector m_components;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H ? */

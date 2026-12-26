/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#define GUCEF_ASSETSTORE_CASSETFILEFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATATABLEQUERY_H
#include "gucefCORE_CDataTableQuery.h"
#define GUCEF_CORE_CDATATABLEQUERY_H
#endif /* GUCEF_CORE_CDATATABLEQUERY_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which files of the catalogue (table asset_files) a search takes: the packs and assets to look in, a directory, name
 *  patterns, extensions, bounds of the size, roles and digests. All that are set must hold; within a set any value does.
 *
 *  The name patterns follow VFS::CVFS::FilterValidation(): the parts between the '*' of a pattern are found in this order,
 *  case sensitive and not anchored to the start or the end. They apply to the name of a file (the last segment of its
 *  path) or, with patternsOnPath, to the whole path relative to the root of the pack. Extensions are those of the name,
 *  after its last '.', without regard to case. The directory is a path relative to the root of the pack; the files below
 *  it at any depth pass.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetFileFilter
{
    public:

    static const UInt32 MaxPatterns;                 /**< patterns of a filter */
    static const UInt32 MaxPatternBytes;             /**< bytes of a pattern */
    static const UInt32 MaxValues;                   /**< extensions, roles and digests each */
    static const UInt32 MaxValueBytes;               /**< bytes of an extension, a role or a digest */
    static const UInt32 MaxDirectoryBytes;

    CORE::CString::StringSet m_packIds;              /**< only the files of these packs, when m_limitToPacks */
    bool m_limitToPacks;
    CORE::CString::StringSet m_assetIds;             /**< only the files of these assets, when m_limitToAssets */
    bool m_limitToAssets;
    CORE::CString m_directory;
    CORE::CString::StringSet m_namePatterns;
    bool m_patternsOnPath;
    CORE::CString::StringSet m_extensions;           /**< with or without the '.' */
    Int64 m_minSizeBytes;                            /**< -1 is not set */
    Int64 m_maxSizeBytes;                            /**< -1 is not set */
    CORE::CString::StringSet m_roles;
    CORE::CString::StringSet m_digests;              /**< SHA-256 in hexadecimal */

    CAssetFileFilter( void );
    ~CAssetFileFilter();

    /** Whether the sizes and numbers of what the filter holds are within the bounds; the message says which is not */
    bool Validate( CORE::CString& message ) const;

    /** Whether the filter can match no file at all */
    bool MatchesNothing( void ) const;

    /** The predicates a database can apply: size, role, digest and directory. Packs and assets are the business of the scan */
    void AddPredicates( CORE::CDataTableQuery& query ) const;

    /** Whether the path passes the directory, the patterns and the extensions */
    bool MatchesPath( const CORE::CString& path ) const;

    /** The last segment of a path */
    static void GetFileName( const CORE::CString& path, CORE::CString& name );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETFILEFILTER_H ? */

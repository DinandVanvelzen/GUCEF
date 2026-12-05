/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#include "gucefGUPPACK_CGupPackRootVersion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SCatalogItem
{
    CORE::CString path;
    bool directory;
    UInt64 size;
};

bool
CatalogItemLess( const SCatalogItem& a, const SCatalogItem& b )
{
    return CGupPackRootVersion::ComparePaths( a.path, b.path ) < 0;
}

}


/*-------------------------------------------------------------------------*/


int
CGupPackRootVersion::ComparePaths( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    const UInt32 sizeA = CGupPackFormat::ByteLength( a );
    const UInt32 sizeB = CGupPackFormat::ByteLength( b );
    const UInt32 common = sizeA < sizeB ? sizeA : sizeB;
    const int result = common > 0 ? memcmp( a.C_String(), b.C_String(), common ) : 0;
    if ( result != 0 )
        return result;
    return sizeA == sizeB ? 0 : ( sizeA < sizeB ? -1 : 1 );
}


/*-------------------------------------------------------------------------*/


bool
CGupPackRootVersion::ComputeCatalogDigest( const IGupPackRootSource::TEntryVector& entries ,
                                           const CGupPackContentDigester& digester         ,
                                           UInt8* digest32                                 ,
                                           CORE::CString& error                            )
{GUCEF_TRACE;

    // the directories that hold something are not items of their own
    GUCEF::set< CORE::CString > parents;
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        const CORE::CString& path = entries[ i ].GetPath();
        const UInt32 size = CGupPackFormat::ByteLength( path );
        for ( UInt32 c = 0; c < size; ++c )
            if ( path.C_String()[ c ] == '/' )
                parents.insert( CORE::CString( path.C_String(), c ) );
    }

    GUCEF::vector< SCatalogItem > items;
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        SCatalogItem item;
        item.path = entries[ i ].GetPath();
        item.directory = entries[ i ].GetDirectory();
        item.size = entries[ i ].GetSize();
        if ( item.directory && parents.find( item.path ) != parents.end() )
            continue;
        items.push_back( item );
    }
    std::sort( items.begin(), items.end(), CatalogItemLess );
    for ( size_t i = 1; i < items.size(); ++i )
    {
        if ( 0 == ComparePaths( items[ i - 1 ].path, items[ i ].path ) )
        {
            error = "The root has two entries with the path " + items[ i ].path;
            return false;
        }
    }

    CORE::CSha256 sha;
    static const char label[ 17 ] = { 'G','U','P','P','A','C','K','1','/','c','a','t','a','l','o','g','\0' };
    sha.Update( label, 17 );
    UInt8 number[ 8 ];
    CGupPackFormat::WriteU32( number, (UInt32) items.size() );
    sha.Update( number, 4 );
    for ( size_t i = 0; i < items.size(); ++i )
    {
        const UInt8 kind = items[ i ].directory ? 1 : 0;
        sha.Update( &kind, 1 );
        const UInt32 pathSize = CGupPackFormat::ByteLength( items[ i ].path );
        CGupPackFormat::WriteU32( number, pathSize );
        sha.Update( number, 4 );
        sha.Update( items[ i ].path.C_String(), pathSize );
        CGupPackFormat::WriteU64( number, items[ i ].directory ? 0 : items[ i ].size );
        sha.Update( number, 8 );
        UInt8 contentDigest[ 32 ];
        memset( contentDigest, 0, sizeof( contentDigest ) );
        if ( !items[ i ].directory && !digester.Get( items[ i ].path, contentDigest ) )
        {
            error = "The content digest of a file is not known: " + items[ i ].path;
            return false;
        }
        sha.Update( contentDigest, 32 );
    }
    sha.Final( digest32 );
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackRootVersion::Resolve( IGupPackRootSource& root                              ,
                              const IGupPackRootSource::TEntryVector& entries       ,
                              CGupPackContentDigester& digester                     ,
                              const CGupPackVersionId& fallback                     ,
                              CGupPackVersionId& id                                 ,
                              CORE::CString& error                                  )
{GUCEF_TRACE;

    TGupPackReaderPtr reader = root.GetPackReader();
    if ( !reader.IsNULL() )
    {
        const CGupPackIndex& index = reader->GetIndex();
        UInt8 rootDigest[ 32 ];
        if ( index.GetRootDigest( rootDigest ) )
        {
            id.SetPackId( index.GetHeader().packId );
            id.SetTitleId( index.GetHeader().titleId );
            id.SetGeneration( index.GetHeader().generation );
            id.SetKind( GUPPACK_VERSION_SIGNED_ROOT );
            id.SetDigest( rootDigest );
            return true;
        }
    }

    // anything else is identified by what it holds
    GUCEF::vector< CORE::CString > files;
    for ( size_t i = 0; i < entries.size(); ++i )
        if ( !entries[ i ].GetDirectory() )
            files.push_back( entries[ i ].GetPath() );
    if ( !digester.Compute( files ) )
    {
        error = digester.GetErrorMessage();
        return false;
    }
    UInt8 digest[ 32 ];
    if ( !ComputeCatalogDigest( entries, digester, digest, error ) )
        return false;

    if ( !reader.IsNULL() )
    {
        id.SetPackId( reader->GetIndex().GetHeader().packId );
        id.SetTitleId( reader->GetIndex().GetHeader().titleId );
        id.SetGeneration( reader->GetIndex().GetHeader().generation );
    }
    else
    {
        id.SetPackId( fallback.GetPackId() );
        id.SetTitleId( fallback.GetTitleId() );
        id.SetGeneration( fallback.GetGeneration() );
    }
    id.SetKind( GUPPACK_VERSION_CONTENT_CATALOG );
    id.SetDigest( digest );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

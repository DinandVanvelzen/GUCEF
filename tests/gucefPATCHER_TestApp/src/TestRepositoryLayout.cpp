/*
 *  gucefPATCHER_TestApp: GUCEF test application for the PATCHER module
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "TestPatcherUtils.h"
#include "TestRepositoryLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

/*-------------------------------------------------------------------------*/

void
PerformRepositoryLayoutTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RepositoryLayout" );

    const CORE::CString digest = Sha256Hex( "content of a file" );

    GUCEF_TESTFW_TESTCASE( "the paths of the documents" )
    try
    {
        ASSERT_TRUE( CRepositoryLayout::GetCataloguePath() == "catalogue.json" );
        ASSERT_TRUE( CRepositoryLayout::GetSignaturePath( "catalogue.json" ) == "catalogue.json.sig" );

        CORE::CString path;
        ASSERT_TRUE( CRepositoryLayout::GetPointerPath( "game.one", "live", path ) );
        ASSERT_TRUE( path == "game.one/channels/live.json" );
        ASSERT_TRUE( CRepositoryLayout::GetSignaturePath( path ) == "game.one/channels/live.json.sig" );

        CORE::CString name;
        ASSERT_TRUE( CRepositoryLayout::GetManifestName( 42, digest, name ) );
        ASSERT_TRUE( name == "42-" + digest + ".json" );
        ASSERT_TRUE( CRepositoryLayout::GetManifestPath( "game.one", name, path ) );
        ASSERT_TRUE( path == "game.one/manifests/42-" + digest + ".json" );

        ASSERT_TRUE( CRepositoryLayout::GetTorrentPath( "game.one", 42, path ) );
        ASSERT_TRUE( path == "game.one/torrents/42.torrent" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "names that are no identifiers, sequences of zero and bad digests make no path" )
    try
    {
        CORE::CString path = "stale";
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "", "live", path ) );
        ASSERT_TRUE( path.IsNULLOrEmpty() );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "game", "", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "../game", "live", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "game", "live/../x", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "ga me", "live", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "game", "live:stream", path ) );

        CORE::CString name;
        ASSERT_FALSE( CRepositoryLayout::GetManifestName( 0, digest, name ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestName( 1, "ABC", name ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestName( 1, digest.Uppercase(), name ) );

        // a manifest name from a pointer is one file in the manifests directory
        ASSERT_FALSE( CRepositoryLayout::GetManifestPath( "game", "../other/1-x.json", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestPath( "game", "sub/1-x.json", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestPath( "game", "/etc/passwd", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestPath( "game", "", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetManifestPath( "..", "1-x.json", path ) );

        ASSERT_FALSE( CRepositoryLayout::GetTorrentPath( "game", 0, path ) );
        ASSERT_FALSE( CRepositoryLayout::GetTorrentPath( "../game", 1, path ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "an identifier made of dots only is no identifier, one with dots in it is" )
    try
    {
        ASSERT_FALSE( CReleaseDocumentRules::IsIdentifier( "." ) );
        ASSERT_FALSE( CReleaseDocumentRules::IsIdentifier( ".." ) );
        ASSERT_FALSE( CReleaseDocumentRules::IsIdentifier( "..." ) );
        ASSERT_TRUE( CReleaseDocumentRules::IsIdentifier( "game.one" ) );
        ASSERT_TRUE( CReleaseDocumentRules::IsIdentifier( ".hidden" ) );
        ASSERT_TRUE( CReleaseDocumentRules::IsIdentifier( "a.." ) );
        ASSERT_TRUE( CReleaseDocumentRules::IsIdentifier( "1.2.3" ) );

        CORE::CString path;
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "..", "live", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "game", "..", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( ".", "live", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetTorrentPath( "..", 1, path ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "blob paths are named by digest and encoding, and read back" )
    try
    {
        CORE::CString path, back, encoding;
        ASSERT_TRUE( CRepositoryLayout::GetBlobPath( digest, "identity", path ) );
        ASSERT_TRUE( path == "blobs/" + digest.SubstrToIndex( 2, true ) + "/" + digest );
        ASSERT_TRUE( CRepositoryLayout::ParseBlobPath( path, back, encoding ) );
        ASSERT_TRUE( back == digest && encoding == "identity" );

        ASSERT_TRUE( CRepositoryLayout::GetBlobPath( digest, "zlib", path ) );
        ASSERT_TRUE( path == "blobs/" + digest.SubstrToIndex( 2, true ) + "/" + digest + ".z" );
        ASSERT_TRUE( CRepositoryLayout::ParseBlobPath( path, back, encoding ) );
        ASSERT_TRUE( back == digest && encoding == "zlib" );

        ASSERT_TRUE( CRepositoryLayout::GetBlobTreePath( digest, path ) );
        ASSERT_TRUE( path == "blobs/" + digest.SubstrToIndex( 2, true ) + "/" + digest + ".tree" );
        // a tree file is no blob
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( path, back, encoding ) );

        ASSERT_TRUE( CRepositoryLayout::GetBlobsDirectory() == "blobs" );

        // an encoding that is none, and a digest that is none
        ASSERT_FALSE( CRepositoryLayout::GetBlobPath( digest, "gzip", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetBlobPath( digest, "", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetBlobPath( "short", "identity", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetBlobPath( digest.Uppercase(), "identity", path ) );
        ASSERT_FALSE( CRepositoryLayout::GetBlobTreePath( "zz", path ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "paths that are not blob paths are not read as blob paths" )
    try
    {
        CORE::CString back, encoding;
        const CORE::CString shard = digest.SubstrToIndex( 2, true );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "", back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs", back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/", back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "other/" + shard + "/" + digest, back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "/blobs/" + shard + "/" + digest, back, encoding ) );
        // the first two digits must be those of the digest
        const CORE::CString wrongShard = shard == "00" ? "01" : "00";
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/" + wrongShard + "/" + digest, back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/" + shard + "/" + digest + "x", back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/" + shard + "/" + digest + ".z.z", back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/" + shard + "/" + digest.SubstrToIndex( 63, true ), back, encoding ) );
        ASSERT_FALSE( CRepositoryLayout::ParseBlobPath( "blobs/" + shard + "/" + digest.Uppercase(), back, encoding ) );
        ASSERT_TRUE( back.IsNULLOrEmpty() && encoding.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

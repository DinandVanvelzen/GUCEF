/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the files of a release repository are (design section 5.1). Every path is relative to the root of the
 *  repository and uses '/' as separator, whatever the platform: they are names in a repository and in the VFS, not
 *  paths of the file system of this machine. The publisher, the release view of the VFS plugin and the update engine
 *  all use this class so that they agree.
 *
 *    catalogue.json(.sig)                            the catalogue of products
 *    <product>/channels/<channel>.json(.sig)         the pointer of a channel: written last by a publisher
 *    <product>/manifests/<manifestName>(.sig)        an immutable manifest, <sequence>-<sha256 of its bytes>.json
 *    blobs/<first two hex digits>/<sha256>[.z]       an immutable blob named by the SHA-256 of the decoded content,
 *                                                    '.z' when the stored form is zlib encoded
 *    blobs/<first two hex digits>/<sha256>.tree      optional: the leaf hashes of the blob
 *    <product>/torrents/<sequence>.torrent           optional
 *    keys/<keyId>.rotate.json(.sig)                  the statement of a key that introduces another key (CKeyStatement)
 *    keys/<keyId>.revoke.json(.sig)                  the statement that revokes a key, signed by another key
 *
 *  The directories "blobs" and "keys" are the repository's own: no product has either name.
 *
 *  Functions that take names return false for a name that is no valid identifier or digest, so a path that leaves
 *  this layout cannot be made.
 */
class GUCEF_PATCHER_EXPORT_CPP CRepositoryLayout
{
    public:

    /** The suffix of the file that holds the signature of a document */
    static const CORE::CString SignatureSuffix;

    /** The path of the catalogue */
    static CORE::CString GetCataloguePath( void );

    /** The path of the signature file of a signed document, given the path of the document */
    static CORE::CString GetSignaturePath( const CORE::CString& documentPath );

    /** The path of the pointer of a channel of a product */
    static bool GetPointerPath( const CORE::CString& product, const CORE::CString& channel, CORE::CString& path );

    /** The name of the manifest of a release: <sequence>-<sha256 of the manifest bytes>.json */
    static bool GetManifestName( UInt64 sequence, const CORE::CString& manifestSha256, CORE::CString& manifestName );

    /** The path of a manifest, given the name that a pointer holds. The name must be a safe relative path without directories */
    static bool GetManifestPath( const CORE::CString& product, const CORE::CString& manifestName, CORE::CString& path );

    /**
     *  The path of a blob
     *
     *  @param contentSha256Hex  the SHA-256 of the decoded content, 64 lower case hex digits
     *  @param encoding          "identity" or "zlib"
     */
    static bool GetBlobPath( const CORE::CString& contentSha256Hex, const CORE::CString& encoding, CORE::CString& path );

    /** The path of the file with the leaf hashes of a blob */
    static bool GetBlobTreePath( const CORE::CString& contentSha256Hex, CORE::CString& path );

    /** The path of the torrent of a release */
    static bool GetTorrentPath( const CORE::CString& product, UInt64 sequence, CORE::CString& path );

    /** The directory in which the blobs are */
    static CORE::CString GetBlobsDirectory( void );

    /** The directory in which the key statements are */
    static CORE::CString GetKeysDirectory( void );

    /** Whether the name is one of the directories of the repository itself and so no product */
    static bool IsReservedTopLevelName( const CORE::CString& name );

    /**
     *  The path of the key statement about a key: the statement by which the key introduces another one (action
     *  "rotate", the key is the signer) or the one that revokes it (action "revoke", the key is the revoked one)
     */
    static bool GetKeyStatementPath( const CORE::CString& keyId, const CORE::CString& action, CORE::CString& path );

    /**
     *  Reads a blob path back: the digest and the encoding. False when the path is not one of a blob in this layout
     */
    static bool ParseBlobPath( const CORE::CString& path, CORE::CString& contentSha256Hex, CORE::CString& encoding );

    private:

    CRepositoryLayout( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

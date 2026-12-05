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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#include "gucefPATCHER_CRepositoryLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CRepositoryLayout::SignatureSuffix = ".sig";

/*-------------------------------------------------------------------------*/

static const char* const BlobsDirectory = "blobs";
static const char* const KeysDirectory = "keys";
static const char* const ZlibSuffix = ".z";
static const char* const TreeSuffix = ".tree";

/*-------------------------------------------------------------------------*/

/**
 *  The number of BYTES of the text, without the null terminator. CString::Length() counts code points, which is fewer
 *  than the bytes for any text that is not pure ASCII: only the byte count is right for strncmp, strcmp and offsets
 *  into C_String().
 */
static UInt32
ByteLengthOf( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 byteSize = text.ByteSize();
    return byteSize > 0 ? byteSize - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** Whether the text ends with the suffix and is longer than it */
static bool
EndsWith( const CORE::CString& text, const char* suffix )
{GUCEF_TRACE;

    const UInt32 suffixLength = (UInt32) ::strlen( suffix );
    const UInt32 textBytes = ByteLengthOf( text );
    return textBytes > suffixLength && 0 == ::strcmp( text.C_String() + ( textBytes - suffixLength ), suffix );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CRepositoryLayout::GetCataloguePath( void )
{GUCEF_TRACE;

    return "catalogue.json";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRepositoryLayout::GetSignaturePath( const CORE::CString& documentPath )
{GUCEF_TRACE;

    return documentPath + SignatureSuffix;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetPointerPath( const CORE::CString& product, const CORE::CString& channel, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CReleaseDocumentRules::IsIdentifier( product ) || IsReservedTopLevelName( product ) || !CReleaseDocumentRules::IsIdentifier( channel ) )
        return false;
    path = product + "/channels/" + channel + ".json";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetManifestName( UInt64 sequence, const CORE::CString& manifestSha256, CORE::CString& manifestName )
{GUCEF_TRACE;

    manifestName.Clear();
    if ( 0 == sequence || !CORE::IsLowerHexDigest( manifestSha256, 64 ) )
        return false;
    manifestName = CORE::ToString( sequence ) + "-" + manifestSha256 + ".json";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetManifestPath( const CORE::CString& product, const CORE::CString& manifestName, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CReleaseDocumentRules::IsIdentifier( product ) || IsReservedTopLevelName( product ) )
        return false;

    // one name in the manifests directory: a safe relative path that has no directory part
    if ( CReleaseValidationReport::ISSUE_NONE != CReleaseDocumentRules::CheckRelativePath( manifestName ) || manifestName.HasChar( '/' ) >= 0 )
        return false;

    path = product + "/manifests/" + manifestName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetBlobPath( const CORE::CString& contentSha256Hex, const CORE::CString& encoding, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CORE::IsLowerHexDigest( contentSha256Hex, 64 ) )
        return false;

    const bool zlib = encoding == "zlib";
    if ( !zlib && encoding != "identity" )
        return false;

    path = CORE::CString( BlobsDirectory ) + "/" + contentSha256Hex.SubstrToIndex( 2, true ) + "/" + contentSha256Hex + ( zlib ? ZlibSuffix : "" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetBlobTreePath( const CORE::CString& contentSha256Hex, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CORE::IsLowerHexDigest( contentSha256Hex, 64 ) )
        return false;
    path = CORE::CString( BlobsDirectory ) + "/" + contentSha256Hex.SubstrToIndex( 2, true ) + "/" + contentSha256Hex + TreeSuffix;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetTorrentPath( const CORE::CString& product, UInt64 sequence, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CReleaseDocumentRules::IsIdentifier( product ) || IsReservedTopLevelName( product ) || 0 == sequence )
        return false;
    path = product + "/torrents/" + CORE::ToString( sequence ) + ".torrent";
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRepositoryLayout::GetBlobsDirectory( void )
{GUCEF_TRACE;

    return BlobsDirectory;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRepositoryLayout::GetKeysDirectory( void )
{GUCEF_TRACE;

    return KeysDirectory;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::IsReservedTopLevelName( const CORE::CString& name )
{GUCEF_TRACE;

    return name == BlobsDirectory || name == KeysDirectory;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::GetKeyStatementPath( const CORE::CString& keyId, const CORE::CString& action, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    if ( !CORE::IsLowerHexDigest( keyId, CTrustedKeySet::KeyIdSize * 2 ) || ( "rotate" != action && "revoke" != action ) )
        return false;
    path = CORE::CString( KeysDirectory ) + "/" + keyId + "." + action + ".json";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryLayout::ParseBlobPath( const CORE::CString& path, CORE::CString& contentSha256Hex, CORE::CString& encoding )
{GUCEF_TRACE;

    contentSha256Hex.Clear();
    encoding.Clear();

    // blobs/<aa>/<64 hex>[.z]
    const CORE::CString prefix = CORE::CString( BlobsDirectory ) + "/";
    if ( ByteLengthOf( path ) < ByteLengthOf( prefix ) || 0 != ::strncmp( path.C_String(), prefix.C_String(), ByteLengthOf( prefix ) ) )
        return false;

    CORE::CString name = path.CutChars( prefix.Length(), true );
    bool zlib = false;
    if ( EndsWith( name, ZlibSuffix ) )
    {
        zlib = true;
        name = name.CutChars( (UInt32) ::strlen( ZlibSuffix ), false );
    }

    // <aa>/<64 hex>
    if ( 2 + 1 + 64 != ByteLengthOf( name ) || '/' != name.C_String()[ 2 ] )
        return false;
    const CORE::CString digest = name.CutChars( 3, true );
    if ( !CORE::IsLowerHexDigest( digest, 64 ) || 0 != ::strncmp( name.C_String(), digest.C_String(), 2 ) )
        return false;

    contentSha256Hex = digest;
    encoding = zlib ? "zlib" : "identity";
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

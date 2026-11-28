/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "gucefPRODMAN_CReleaseShareProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The file system access of the VFS the share reads from */
static CORE::TFileSystemAccessPtr
MakeVfsFileSystem( void )
{GUCEF_TRACE;

    return ( GUCEF_NEW VFS::CVfsFileSystemAccess() )->CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

/** Whether the text is 64 lower case hex digits; the names of the layout are ASCII, so code points are bytes here */
static bool
IsSha256Hex( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 64 != bytes )
        return false;
    const char* digits = text.C_String();
    for ( UInt32 i=0; i<64; ++i )
    {
        const char c = digits[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseShareProvider::CReleaseShareProvider( const CORE::CString& mountName )
    : DRN::CDRNFileSystemAccessResourceProvider( MakeVfsFileSystem(), "/" + mountName, CORE::CUri( "vfs://" + mountName ) )
    , m_knownDigests( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseShareProvider::~CReleaseShareProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseShareProvider::FileUriOf( const CORE::CString& directory )
{GUCEF_TRACE;

    const CORE::CString forward = directory.ReplaceChar( '\\', '/' );
    if ( !forward.IsNULLOrEmpty() && '/' != forward.C_String()[ 0 ] )
        return "file:///" + forward;
    return "file://" + forward;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseShareProvider::GetKnownDigestCount( void ) const
{GUCEF_TRACE;

    return m_knownDigests.Load();
}

/*-------------------------------------------------------------------------*/

bool
CReleaseShareProvider::DigestOfName( const CORE::CString& name, CORE::CString& sha256Hex )
{GUCEF_TRACE;

    // a blob stored as it is: its name is the digest of its bytes
    CORE::CString encoding;
    if ( PATCHER::CRepositoryLayout::ParseBlobPath( name, sha256Hex, encoding ) )
        return encoding == "identity" && IsSha256Hex( sha256Hex );

    // a manifest: <product>/manifests/<sequence>-<sha256 of its bytes>.json, as the layout makes the name
    const CORE::CString::StringVector parts = name.ParseElements( '/', false );
    if ( 3 != parts.size() || parts[ 1 ] != "manifests" )
        return false;
    const CORE::CString& fileName = parts[ 2 ];
    const Int32 dash = fileName.HasChar( '-', true );
    if ( dash <= 0 || !fileName.EndsWith( ".json" ) )
        return false;
    // indexes in code points, as HasChar() gives them
    const CORE::CString sequenceText = fileName.SubstrFromRange( 0, (UInt32) dash );
    const CORE::CString digest = fileName.SubstrFromRange( (UInt32) dash + 1, fileName.Length() - 5 );
    const UInt64 sequence = CORE::StringToUInt64( sequenceText, 0 );
    CORE::CString rebuilt;
    if ( 0 == sequence || !IsSha256Hex( digest ) || !PATCHER::CRepositoryLayout::GetManifestName( sequence, digest, rebuilt ) || rebuilt != fileName )
        return false;
    sha256Hex = digest;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseShareProvider::GetKnownSha256( const CORE::CString& name, const DRN::CDRNNamespaceEntry& entry, UInt8* digest ) const
{GUCEF_TRACE;

    CORE::CString hex;
    if ( GUCEF_NULL == digest || !DigestOfName( name, hex ) || !DRN::CDRNCrypto::FromHex( hex, digest, 32 ) )
        return false;
    ++m_knownDigests;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

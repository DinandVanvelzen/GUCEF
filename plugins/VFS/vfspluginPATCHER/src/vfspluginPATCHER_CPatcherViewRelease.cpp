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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEFILEENTRY_H
#include "gucefPATCHER_CReleaseFileEntry.h"
#define GUCEF_PATCHER_CRELEASEFILEENTRY_H
#endif /* GUCEF_PATCHER_CRELEASEFILEENTRY_H ? */

#include "vfspluginPATCHER_CPatcherViewRelease.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewRelease::CPatcherViewRelease( void )
    : product()
    , channel()
    , sequence( 0 )
    , version()
    , createdUtc( 0 )
    , expiresUtc( 0 )
    , fileCount( 0 )
    , totalSize( 0 )
    , manifestSha256()
    , manifestUri()
    , pointerUri()
    , blobBase()
    , pointerBytes()
    , summaryBytes()
    , index()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewRelease::~CPatcherViewRelease()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewRelease::HasPointer( void ) const
{GUCEF_TRACE;

    return !pointerUri.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewRelease::GetRevision( void ) const
{GUCEF_TRACE;

    return CORE::ToString( sequence ) + "-" + manifestSha256;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewRelease::GetBlobUri( const CPatcherViewIndex::SEntry& entry, CORE::CString& uri ) const
{GUCEF_TRACE;

    uri.Clear();
    const CORE::CString encoding = CPatcherViewIndex::ENCODING_ZLIB == entry.encoding ? ::GUCEF::PATCHER::CReleaseFileEntry::EncodingZlib
                                                                                      : ::GUCEF::PATCHER::CReleaseFileEntry::EncodingIdentity;
    CORE::CString blobPath;
    if ( !::GUCEF::PATCHER::CRepositoryLayout::GetBlobPath( CPatcherViewIndex::GetSha256Hex( entry ), encoding, blobPath ) )
        return false;

    // the layout gives "blobs/<aa>/<sha256>[.z]"; the base is the URI of the blobs directory itself
    const CORE::CString blobsPrefix = ::GUCEF::PATCHER::CRepositoryLayout::GetBlobsDirectory() + "/";
    if ( blobPath.Length() <= blobsPrefix.Length() )
        return false;
    uri = blobBase + blobPath.CutChars( blobsPrefix.Length(), true );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

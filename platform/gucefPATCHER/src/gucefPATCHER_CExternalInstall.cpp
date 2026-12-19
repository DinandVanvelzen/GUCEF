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

#include <algorithm>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#include "gucefPATCHER_CExternalInstall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CExternalInstall::SInspection::SInspection( void )
    : kind( KIND_NONE )
    , fingerprint()
    , fileCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CExternalInstall::SInspection
CExternalInstall::Inspect( const CORE::CString& currentPath, bool withFingerprint )
{GUCEF_TRACE;

    SInspection result;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    if ( !vfs.DirExists( currentPath ) )
    {
        // a file, or a link to a file; a link that points nowhere is nothing
        if ( vfs.FileExists( currentPath ) )
            result.kind = KIND_FILE;
        return result;
    }

    result.kind = IsLink( currentPath ) ? KIND_LINK : KIND_DIRECTORY;

    if ( !withFingerprint )
        return result;

    // the listing below it, in a fixed order: what a change by others shows in
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, currentPath, true, true, CORE::CString::Empty );
    std::sort( files.begin(), files.end() );
    CORE::CString listing;
    // another version can have files of the same sizes and times: a package can give all its files one time
    CORE::CString target;
    if ( KIND_LINK == result.kind && ReadLinkTarget( currentPath, target ) )
        listing = "->\t" + target + '\n';
    // the listing may give the paths with a leading separator that the given path does not have
    CORE::CString prefix = currentPath;
    while ( prefix.StartsWith( "/" ) )
        prefix = prefix.CutChars( 1, true );
    const UInt32 prefixLength = prefix.Length();
    for ( VFS::CVFS::TStringVector::const_iterator i = files.begin(); i != files.end(); ++i )
    {
        CORE::CResourceMetaData fileData;
        UInt64 size = 0;
        UInt64 modified = 0;
        if ( vfs.GetFileMetaData( (*i), fileData ) )
        {
            if ( fileData.hasResourceSizeInBytes )
                size = fileData.resourceSizeInBytes;
            if ( fileData.hasModifiedDateTime )
                modified = fileData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs();
        }
        CORE::CString listed = (*i);
        while ( listed.StartsWith( "/" ) )
            listed = listed.CutChars( 1, true );
        const CORE::CString relative = listed.Length() > prefixLength ? listed.CutChars( prefixLength, true ) : listed;
        listing += relative + '\t' + CORE::ToString( size ) + '\t' + CORE::ToString( modified ) + '\n';
        ++result.fileCount;
    }

    CORE::CDynamicBuffer bytes;
    const UInt32 byteCount = listing.ByteSize() > 0 ? listing.ByteSize() - 1 : 0;
    if ( byteCount > 0 )
        bytes.CopyFrom( byteCount, listing.C_String() );
    result.fingerprint = CVfsDocumentFile::Sha256Hex( bytes );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CExternalInstall::Reconcile( const SInspection& inspection, CInstallState& state, TVerdict& verdict )
{GUCEF_TRACE;

    verdict = VERDICT_NO_CHANGE;
    switch ( inspection.kind )
    {
        case KIND_FILE:
        {
            return false;
        }
        case KIND_NONE:
        {
            if ( state.IsExternal() )
            {
                state.ClearInstalledRelease();
                verdict = VERDICT_GONE;
                return true;
            }
            return false;
        }
        case KIND_LINK:
        case KIND_DIRECTORY:
        {
            const CORE::CString origin = OriginOf( inspection.kind );
            if ( state.HasInstalledRelease() )
            {
                // a directory is what the engine makes; a link is what a package makes
                if ( KIND_LINK != inspection.kind )
                    return false;
                state.SetExternal( origin, inspection.fingerprint );
                verdict = VERDICT_REPLACED;
                return true;
            }
            if ( state.IsExternal() )
            {
                if ( state.externalOrigin == origin && state.externalFingerprint == inspection.fingerprint )
                    return false;
                state.SetExternal( origin, inspection.fingerprint );
                verdict = VERDICT_CHANGED;
                return true;
            }
            state.SetExternal( origin, inspection.fingerprint );
            verdict = VERDICT_ADOPTED;
            return true;
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

const char*
CExternalInstall::KindToString( TKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_NONE: return "none";
        case KIND_DIRECTORY: return "directory";
        case KIND_LINK: return "link";
        case KIND_FILE: return "file";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CExternalInstall::VerdictToString( TVerdict verdict )
{GUCEF_TRACE;

    switch ( verdict )
    {
        case VERDICT_NO_CHANGE: return "no change";
        case VERDICT_ADOPTED: return "adopted";
        case VERDICT_REPLACED: return "replaced by others";
        case VERDICT_CHANGED: return "changed by others";
        case VERDICT_GONE: return "gone";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CExternalInstall::OriginOf( TKind kind )
{GUCEF_TRACE;

    return KIND_LINK == kind ? "link" : "directory";
}

/*-------------------------------------------------------------------------*/

bool
CExternalInstall::IsLink( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString nativePath;
    if ( vfs.GetNativePath( vfsPath, nativePath, false ) )
        return CORE::IsSymbolicLink( nativePath );

    CORE::CResourceMetaData metaData;
    return vfs.GetFileMetaData( vfsPath, metaData ) && metaData.hasIsSymlink && metaData.isSymlink;
}

/*-------------------------------------------------------------------------*/

bool
CExternalInstall::ReadLinkTarget( const CORE::CString& vfsPath, CORE::CString& target )
{GUCEF_TRACE;

    target.Clear();
    CORE::CString nativePath;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().GetNativePath( vfsPath, nativePath, false ) )
        return false;
    return CORE::ReadLink( nativePath, target ) && !target.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CExternalInstall::MakeLink( const CORE::CString& vfsPath, const CORE::CString& target, bool targetIsDirectory )
{GUCEF_TRACE;

    CORE::CString nativePath;
    if ( target.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().GetNativePath( vfsPath, nativePath, true ) )
        return false;
    return CORE::CreateSymbolicLink( nativePath, target, targetIsDirectory );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

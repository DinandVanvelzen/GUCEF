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

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#define GUCEF_PATCHER_CEXTERNALINSTALL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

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
 *  Looks at the active release of a side by side install (<install root>/current) and says how it stands to the
 *  install state, so that an install made by others is adopted and a change by others is noticed.
 *
 *  Others are a package or an install script: their layout is a directory per version below the install root and
 *  a symbolic link "current" to the active one. The engine's layout has "current" as a real directory and its
 *  earlier releases as directories below versions/. Both can live below one install root, because the names of the
 *  version directories of the others are never "current", "versions" or ".patch".
 *
 *  - A "current" the install state knows nothing of (a link or a directory) is ADOPTED: the baseline becomes an
 *    external install (CInstallState::SetExternal(), no release, no file records: the engine never deletes what it
 *    did not install). The first update keeps it as the rollback target: a directory is moved to versions/ as it is, a
 *    link is removed and recorded with its target text in the journal, so that a rollback makes the same link again
 *    (CApplyTransaction); the version directory the link leads to stays where the package put it.
 *  - A "current" that became a link while the state says the engine installed a release was changed by others (a
 *    package upgrade): the baseline is set to that install, the engine's own release record is dropped, and the
 *    anti-rollback record stays so that the release the engine installed before is not installed again over it.
 *  - A "current" of an external baseline whose listing differs from the fingerprint of the state was changed by
 *    others again: the fingerprint is updated.
 *  - An external baseline whose "current" is gone is forgotten.
 *
 *  The fingerprint is the SHA-256 of the sorted listing below "current" (for a link its target; path, size and modification time of
 *  every file). All of it through the VFS; a link is seen with CORE::IsSymbolicLink() on the native path of the VFS
 *  path, and with the symbolic link flag of the file meta data where the path has no native path.
 */
class GUCEF_PATCHER_EXPORT_CPP CExternalInstall
{
    public:

    enum TKind
    {
        KIND_NONE = 0   ,   /**< there is nothing at the path */
        KIND_DIRECTORY  ,   /**< a directory */
        KIND_LINK       ,   /**< a symbolic link to a directory */
        KIND_FILE           /**< a file or a link to a file: not a release */
    };

    enum TVerdict
    {
        VERDICT_NO_CHANGE = 0   ,   /**< the state describes what is there */
        VERDICT_ADOPTED         ,   /**< something others made is there and the state knew nothing of it: it is the baseline now */
        VERDICT_REPLACED        ,   /**< others replaced the release of the engine: the baseline is theirs now */
        VERDICT_CHANGED         ,   /**< others changed the baseline of theirs again */
        VERDICT_GONE                /**< the baseline of others is gone: nothing is installed */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SInspection
    {
        TKind kind;
        CORE::CString fingerprint;      /**< of a directory and a link: SHA-256 hex of the listing; empty for none and file */
        UInt32 fileCount;

        SInspection( void );
    };

    /**
     *  Looks at the VFS path of the active release. The listing for the fingerprint is read for a directory or a link
     *  and only when asked for: without it the kind says whether the install is still of the same make
     */
    static SInspection Inspect( const CORE::CString& currentPath, bool withFingerprint = true );

    /**
     *  Updates the state to what is there. True when the state changed (the caller stores it). A KIND_FILE is left
     *  alone: the apply refuses it.
     */
    static bool Reconcile( const SInspection& inspection, CInstallState& state, TVerdict& verdict );

    static const char* KindToString( TKind kind );
    static const char* VerdictToString( TVerdict verdict );

    /** The value of CInstallState::externalOrigin for a kind: "link" or "directory" */
    static const char* OriginOf( TKind kind );

    /** Whether the VFS path itself is a symbolic link (not followed), also one that points to a directory or nowhere */
    static bool IsLink( const CORE::CString& vfsPath );

    /** The target text of the symbolic link at the VFS path, as it was made. False when the path is no link or it cannot be read */
    static bool ReadLinkTarget( const CORE::CString& vfsPath, CORE::CString& target );

    /**
     *  Makes a symbolic link at the VFS path with the target text. Nothing that exists there is replaced. Needs a path
     *  that a file system archive serves
     */
    static bool MakeLink( const CORE::CString& vfsPath, const CORE::CString& target, bool targetIsDirectory );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

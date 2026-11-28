/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_PATCHER_TESTAPP_TESTCLIENTVIEW_H
#define GUCEF_PATCHER_TESTAPP_TESTCLIENTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#include "TestReleaseSource.h"
#include "TestScratchInstall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;

/**
 *  A client of a release repository as a launcher would be: it trusts a set of keys, extends it with the key
 *  statements of the repository, verifies the pointer and the manifest of a channel with it, builds a release view
 *  (the files of the blobs and .release/manifest.json and pointer.json, as vfspluginPATCHER presents a release) and
 *  updates an install from it with the engine. Nothing is taken from the source tree of the publisher: the files
 *  come from the blobs of the repository.
 */
class CClientView
{
    public:

    explicit CClientView( const CORE::CString& name );

    /**
     *  Verifies the channel of the product with the keys (with the statements of the repository when asked) and makes
     *  the view; false with the reason in 'error' when a signature or a rule refuses a document
     */
    bool Prepare( const PATCHER::CReleaseRepository& repository   ,
                  const CORE::CString& product                     ,
                  const CORE::CString& channel                     ,
                  const PATCHER::CTrustedKeySet& keys              ,
                  bool useStatements                               ,
                  CORE::CString& error                             );

    /** Updates the install from the view; the result of the engine */
    bool UpdateInstall( CScratchInstall& install, PATCHER::CProductUpdater::SJobResult& result );

    /** The same with the strategies and the policy for packs that are updated by deltas */
    bool UpdateInstall( CScratchInstall& install, PATCHER::CProductUpdater::SJobResult& result, const PATCHER::CContentUpdateRegistry* registry, const PATCHER::CPackDeltaSettings& packDelta );

    /** Repairs the install from the view */
    bool RepairInstall( CScratchInstall& install, PATCHER::CProductUpdater::SJobResult& result, const PATCHER::CContentUpdateRegistry* registry, const PATCHER::CPackDeltaSettings& packDelta );

    /** Where the delta file with the blob is in the view: the path in the view directory of the file system */
    CORE::CString GetDeltaDiskPath( const CORE::CString& blob );

    /** Whether every file of the manifest of the view is in the install with its content */
    bool InstallHoldsRelease( const CScratchInstall& install, CORE::CString& error ) const;

    const PATCHER::CReleaseManifest& GetManifest( void ) const;

    private:

    CTestReleaseSource m_view;
    PATCHER::CReleaseManifest m_manifest;
};

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_TESTAPP_TESTCLIENTVIEW_H ? */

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

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHJOB_H
#include "gucefPATCHER_CReleasePublishJob.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHJOB_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHJOB_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#include "gucefPATCHER_CRepositoryVerifier.h"
#define GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#endif /* GUCEF_PATCHER_CREPOSITORYVERIFIER_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYPRUNER_H
#include "gucefPATCHER_CRepositoryPruner.h"
#define GUCEF_PATCHER_CREPOSITORYPRUNER_H
#endif /* GUCEF_PATCHER_CREPOSITORYPRUNER_H ? */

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
 *  The publisher of releases (design section 5): turns a directory tree of the VFS into a signed release in a
 *  repository of the VFS. It writes the content addressed blobs that the repository lacks (deduplicated across files,
 *  releases and products; identity or zlib per the policy of the settings), optional leaf hash files, the manifest
 *  with its signature and last the pointer of the channel with its signature. A publish that fails or is cancelled
 *  leaves the pointer as it was and no partial file under a final name.
 *
 *  Publish() works on the calling thread and hashes on the cpu pool of the settings ("patcher.cpu"); PublishAsync()
 *  runs the same job on the job pool ("patcher.io") and returns at once. One publish at a time per publisher object;
 *  the progress and the result are those of the latest publish. Cancellation: RequestCancellation(), or
 *  RequestCancellation() on the future of PublishAsync().
 *
 *  The repository maintenance and the key handling of a publisher are here too, as static functions: VerifyRepository(),
 *  PruneRepository(), GenerateKeyPair() and the key files (CReleaseSigningKey). Promotion of a release from one
 *  channel to another is CReleasePromoter; the key statements of a rotation are CKeyStatementStore.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePublisher
{
    public:

    CReleasePublisher( void );

    /** The VFS of the publisher; the global one of CVfsGlobal by default */
    explicit CReleasePublisher( VFS::CVFS& vfs );

    ~CReleasePublisher();

    /**
     *  Publishes on the calling thread
     *
     *  @param privateKeySeed   the 32 byte Ed25519 seed of the signing key (CReleaseSigningKey); a copy is wiped when done
     *  @return whether the pointer names the new release
     */
    bool Publish( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed, CReleasePublishResult& result );

    /**
     *  Starts a publish on the job pool of the settings. The future ends when the publish does: finished when the pointer
     *  names the new release, cancelled, or in an error status. GetResult() gives the result then. A second publish
     *  while one runs is refused (a future in an error status)
     */
    CORE::CFutureResult PublishAsync( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed );

    /**
     *  The strategies that make the deltas of packs (CReleasePublisherSettings::packDelta), not owned; GUCEF_NULL, the
     *  default, publishes every file as it is. Set it before the publish starts
     */
    void SetContentUpdateRegistry( const CContentUpdateRegistry* registry );

    /** Whether a publish runs */
    bool IsBusy( void ) const;

    /** Asks the running publish to stop */
    void RequestCancellation( void );

    /** The counters of the running or latest publish */
    CReleasePublishProgress::SCounters GetProgress( void ) const;

    /** The result of the latest publish; false while one runs or when there was none */
    bool GetResult( CReleasePublishResult& result ) const;

    /** CRepositoryVerifier::Verify() */
    static bool VerifyRepository( VFS::CVFS& vfs                             ,
                                  const CORE::CString& repositoryVfsPath     ,
                                  const CTrustedKeySet& trustedKeys          ,
                                  bool deep                                  ,
                                  CRepositoryVerifier::SReport& report       ,
                                  const CORE::CString& documentCodec = CReleasePublisherSettings::DefaultDocumentCodec );

    /** CRepositoryPruner::Prune() */
    static bool PruneRepository( VFS::CVFS& vfs                              ,
                                 const CORE::CString& repositoryVfsPath      ,
                                 const CRepositoryPruner::SSettings& settings ,
                                 CRepositoryPruner::SReport& report          );

    /** CReleaseSigningKey::GenerateKeyPair() */
    static bool GenerateKeyPair( CORE::CString& privateSeedHex, CORE::CString& publicKeyHex );

    private:

    CReleasePublisher( const CReleasePublisher& src );              /**< not implemented */
    CReleasePublisher& operator=( const CReleasePublisher& src );   /**< not implemented */

    CReleasePublishJobPtr StartJob( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed );

    VFS::CVFS* m_vfs;
    const CContentUpdateRegistry* m_contentRegistry;
    CReleasePublishJobPtr m_job;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

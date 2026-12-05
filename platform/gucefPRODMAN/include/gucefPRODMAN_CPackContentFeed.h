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

#ifndef GUCEF_PRODMAN_CPACKCONTENTFEED_H
#define GUCEF_PRODMAN_CPACKCONTENTFEED_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#include "gucefPRODMAN_CIContentFeed.h"
#define GUCEF_PRODMAN_CICONTENTFEED_H
#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPACK_H
#include "gucefPRODMAN_CContentPack.h"
#define GUCEF_PRODMAN_CCONTENTPACK_H
#endif /* GUCEF_PRODMAN_CCONTENTPACK_H ? */

#ifndef GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#include "gucefPRODMAN_CINewsTargetingProvider.h"
#define GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#endif /* GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The content feed of the public repository: the signed pack (CContentPack) of the art mount, read through the VFS
 *  and verified with the trusted keys. It is the feed "pack" of the CContentFeedRegistry.
 *
 *  Fallback order (gucefPRODMAN design section 6.1): the last pack that was verified, then the pack bundled with the
 *  program (verified in the same way), then a plain feed (no art, no news). A pack that is missing, does not verify,
 *  does not validate, has a lower sequence than the one in use or has expired never replaces a better one, and the one
 *  in use stays in use while the source is unreachable (a stale pack is usable). A pack in use that expires
 *  falls back as if it were gone.
 *
 *  Refresh scheduling: Update() starts a refresh on a pool when the first one has not been made, when the interval
 *  has passed since the last success, when a failed one is due again (a doubling delay from the retry minimum to the
 *  retry maximum, so a source that is down is not hammered), or when RequestRefresh() asked for one. The refresh
 *  itself (reading, verifying, parsing) runs in a task of the thread pool; Update() never blocks and the pulse never
 *  waits for I/O. Refresh() and RefreshAsync() do the work at once, for the first load at start and for tests.
 *
 *  The configuration is for the owner's thread and is not to change while a refresh runs.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CPackContentFeed : public CIContentFeed
{
    public:

    static const CORE::CString DefaultThreadPoolName;       /**< "gucefPRODMAN.Content" */
    static const UInt64 DefaultRefreshIntervalMs = 3600000;
    static const UInt64 DefaultRetryMinimumMs = 5000;
    static const UInt64 DefaultRetryMaximumMs = 900000;

    CPackContentFeed( VFS::CVFS& vfs, CORE::PulseGeneratorPtr pulseGenerator );

    explicit CPackContentFeed( VFS::CVFS& vfs );

    /** Waits for a refresh that runs */
    virtual ~CPackContentFeed();

    /** The VFS path of the pack (the art mount and the file name); empty: there is no pack to refresh from */
    void SetPackPath( const CORE::CString& packVfsPath );

    const CORE::CString& GetPackPath( void ) const;

    /** The VFS path of the pack that is bundled with the program; empty for none */
    void SetBundledPackPath( const CORE::CString& bundledVfsPath );

    const CORE::CString& GetBundledPackPath( void ) const;

    void SetTrustedKeys( const PATCHER::CTrustedKeySet& keys );

    void SetCodec( const CORE::CString& codecName );

    /**
     *  The news targeting providers (not owned, outlives the feed): the provider in use drops and orders the selected news
     *  for the player. It cannot add: only items the selection gave are kept. GUCEF_NULL for no targeting
     */
    void SetNewsTargeting( CNewsTargetingProviderRegistry* registry );

    /** The time between two refreshes that worked; 0 for none but the first and the requested ones */
    void SetRefreshIntervalMs( UInt64 intervalMs );

    UInt64 GetRefreshIntervalMs( void ) const;

    /** The delay after the first failed refresh and the most it grows to */
    void SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs );

    void SetThreadPoolName( const CORE::CString& threadPoolName );

    /**
     *  Makes the refresh at once on the calling thread: reads the pack of the pack path and, as the fallback order
     *  says, the bundled one. True when the pack path gave a pack that is in use now
     *
     *  @param nowUtcMs the time the packs are judged at (their expiry, the validity of the keys)
     */
    bool Refresh( UInt64 nowUtcMs );

    /** Refresh() on a pool; the future ends when it is done. Refused (an empty future) while a refresh runs */
    CORE::CFutureResult RefreshAsync( UInt64 nowUtcMs );

    bool IsRefreshRunning( void ) const;

    /** Waits for the refresh that runs, up to the time given (milliseconds, -1 for no limit); true when none runs */
    bool AwaitRefresh( Int32 timeoutMs );

    /** The monotonic time the next refresh is due at; 0 when the first one has not been scheduled yet */
    UInt64 GetNextRefreshMs( void ) const;

    bool IsRefreshDue( UInt64 nowMonotonicMs ) const;

    /** How the latest refresh of the pack path went, and why */
    CProductDocumentLoader::TLoadStatus GetLastRefreshStatus( void ) const;

    CORE::CString GetLastRefreshDetail( void ) const;

    /** Refreshes in a row that failed; 0 after one that worked */
    UInt32 GetConsecutiveFailures( void ) const;

    /** The sequence of the pack in use, 0 for the plain feed */
    UInt64 GetPackSequence( void ) const;

    /** A copy of the pack in use (empty for the plain feed) */
    CContentPack GetPack( void ) const;

    virtual const CORE::CString& GetFeedId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TContentSource GetContentSource( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 GetRevision( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetProducts( CContentProductArt::TVector& products ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetProductArt( const CORE::CString& productId, CContentProductArt& art ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetNews( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RequestRefresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool RunRefresh( void );
    CORE::CFutureResult StartRefresh( UInt64 nowUtcMs, UInt64 nowMonotonicMs );
    CContentPack::TSharedPtr GetPackPtr( void ) const;
    void UseFallback( UInt64 nowUtcMs, bool& changed );
    void Switch( const CContentPack::TSharedPtr& pack, TContentSource source, bool& changed );

    CPackContentFeed( const CPackContentFeed& src );                /**< not implemented */
    CPackContentFeed& operator=( const CPackContentFeed& src );     /**< not implemented */

    VFS::CVFS* m_vfs;
    CORE::CString m_packPath;
    CORE::CString m_bundledPath;
    PATCHER::CTrustedKeySet m_keys;
    CORE::CString m_codecName;
    CORE::CString m_threadPoolName;
    CNewsTargetingProviderRegistry* m_targeting;
    UInt64 m_refreshIntervalMs;
    UInt64 m_retryMinimumMs;
    UInt64 m_retryMaximumMs;

    CContentPack::TSharedPtr m_pack;
    TContentSource m_source;
    UInt64 m_revision;
    CProductDocumentLoader::TLoadStatus m_lastStatus;
    CORE::CString m_lastDetail;
    UInt32 m_failures;
    UInt64 m_nextRefreshMs;
    bool m_refreshRequested;
    bool m_running;
    UInt64 m_jobNowUtcMs;
    UInt64 m_jobMonotonicMs;
    CORE::CFutureResult m_future;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPACKCONTENTFEED_H ? */

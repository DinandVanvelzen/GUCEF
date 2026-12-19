/*
 *  AssetStoreConverterHook: the render hook of the asset store service: contact sheets by the workbench as a child process
 *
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

#ifndef ASSETSTORECONVERTERHOOK_CWORKBENCHPROCESSRENDERHOOK_H
#define ASSETSTORECONVERTERHOOK_CWORKBENCHPROCESSRENDERHOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETRENDERHOOK_H
#include "gucefASSETSTORE_CIAssetRenderHook.h"
#define GUCEF_ASSETSTORE_CIASSETRENDERHOOK_H
#endif /* GUCEF_ASSETSTORE_CIASSETRENDERHOOK_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H
#include "AssetStoreConverterHook_CCaptureCache.h"
#define ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H
#include "AssetStoreConverterHook_CCaptureProcess.h"
#define ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H
#include "AssetStoreConverterHook_CCaptureSettings.h"
#define ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H
#include "AssetStoreConverterHook_CCaptureTargetResolver.h"
#define ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ASSETSTORE::CIAssetRenderHook on the capture path of the AssetWorkbench ("--capture", offscreen), which runs as a
 *  child process per call: this module draws nothing itself and has no render system, and a capture that crashes takes
 *  nothing but its own process down.
 *
 *  Render() takes the request of render_sheet: arguments "targets" (1 to 4 objects with "packId" and "assetPath", or
 *  "storeAssetId", and optionally "stage" and "profile"), "tile" (128 to 512) and "cookTarget" (the id of a cook target). With "cacheOnly" nothing is captured: a
 *  target whose sheet is not in the cache is failed. It answers a picture per target, in
 *  their order (result.images; empty bytes for a target without one), and the document
 *  { "tile", "targets": [ { "stage", "captureId", "views", "bounds", "statistics", "kind", "cached" } |
 *                         { "withheld": true, "reason" } | { "failed": true, "reason" } ] }.
 *
 *  For every target:
 *  1. CCaptureTargetResolver asks the content gate and finds the files of the asset; nothing of a pack that withholds
 *     its content is read or rendered, and its sheets are dropped from the cache.
 *  2. A sheet that was made before of the same content (the SHA-256 of every file, the stage, the tile size and the build
 *     of the workbench) comes from the cache (CCaptureCache).
 *  3. Otherwise the files are copied into a private work folder, which is all the child sees of the packs, and one child
 *     captures every target of the call that needs it (CCaptureProcess: bounded time, ended on cancel and on stop).
 *     The command line holds fixed options, numbers and the names of the copied files, nothing the request wrote.
 *  4. The gate is asked once more before a picture is given out.
 *
 *  The cook target of a capture decides which engine draws it: the child gets "--cook-target <target>" and makes the
 *  offscreen window of that target. The stage "cooked" follows "cookTarget" of the request ("ogre" without one), the stages
 *  "source" and "intermediate" take it, or the setting CCaptureSettings::previewTarget without one. The target is part of the key
 *  of the sheet only when it is not "ogre", so the keys of sheets of that target stay as they were. Targets of one call that
 *  differ are captured by one child each. One bootstrap file serves every target.
 *
 *  The request observer (CAssetPipelineRequest::observer) cancels a running capture. Thread safe: calls run side by
 *  side, at most CCaptureSettings::maxConcurrentCaptures capture processes at once and a bounded number waiting.
 *  The work folders are removed when a call ends, those an ended process left behind later, by their age.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CWorkbenchProcessRenderHook : public ASSETSTORE::CIAssetRenderHook
{
    public:

    static const CORE::CString HookName;            /**< "workbench-process" */
    static const UInt32 MaxTargets = 4;
    static const UInt32 MinTile = 128;
    static const UInt32 MaxTile = 512;
    static const UInt32 DefaultTile = 256;

    CWorkbenchProcessRenderHook( void );

    /** Shutdown() */
    virtual ~CWorkbenchProcessRenderHook() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Takes the settings: the executable must be there, the folder of the captures is made for the owner alone and
     *  mounted. False with the reason; the hook then renders nothing
     */
    bool Initialize( const CCaptureSettings& settings, CORE::CString& problem );

    /** The service the gate and the assets of the primary store are asked of; not owned. GUCEF_NULL: renders are refused */
    void SetService( ASSETSTORE::CIAssetStoreService* service );

    /** The roots of the pipeline operations, where converter packs are */
    void SetConverterRoots( const ASSETSTORE::TAssetToolRootVector& roots );

    /** Running captures are ended, new calls are refused. Does not wait; safe to call from a signal driven stop */
    void RequestStop( void );

    /** RequestStop(), waits for the calls that run and takes the mounts away */
    void Shutdown( void );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETSTORE::TAssetStoreStatus Render( const ASSETSTORE::CAssetPipelineRequest& request, ASSETSTORE::CAssetServiceDocument& result ) GUCEF_VIRTUAL_OVERRIDE;

    /** Capture processes that were started, and targets answered from the cache */
    UInt32 GetCaptureRunCount( void ) const;
    UInt32 GetCacheHitCount( void ) const;

    /** Calls that are being carried out */
    UInt32 GetActiveCallCount( void ) const;

    CCaptureCache& GetCache( void );

    /** The VFS folder of the captures (tests) */
    CORE::CString GetVfsFolder( void ) const;

    private:

    /** A target of a call on its way */
    struct SJob
    {
        enum EState { PENDING, DONE, WITHHELD, FAILED };

        CCaptureTargetResolver::SRequest request;
        CCaptureTarget target;
        CORE::CString captureTarget;                /**< the cook target whose engine draws the target */
        EState state;
        CORE::CString reason;
        CORE::CString key;
        CCaptureSheet sheet;
        bool cached;

        SJob( void ) : request(), target(), captureTarget(), state( PENDING ), reason(), key(), sheet(), cached( false ) {}
    };
    typedef GUCEF::vector< SJob* > TJobVector;

    CWorkbenchProcessRenderHook( const CWorkbenchProcessRenderHook& src );              /**< not implemented */
    CWorkbenchProcessRenderHook& operator=( const CWorkbenchProcessRenderHook& src );   /**< not implemented */

    static bool ReadRequest( const ASSETSTORE::CAssetPipelineRequest& request, TJobVector& jobs, UInt32& tile, bool& cacheOnly, CORE::CString& problem );
    bool IsCancelled( const ASSETSTORE::CIAssetConversionObserver* observer ) const;
    CORE::CString GetWorkbenchIdentity( void ) const;
    CORE::CString MakeKey( const CCaptureTarget& target, const CORE::CString& captureTarget, const CORE::CString::StringVector& digests, UInt32 tile, const CORE::CString& identity ) const;
    CORE::CString GetCaptureTarget( const SJob& job ) const;
    bool HashFiles( const CORE::CString::StringVector& paths, const ASSETSTORE::CIAssetConversionObserver* observer, CORE::CString::StringVector& digests ) const;
    void Withhold( SJob& job, const CORE::CString& reason );

    /** Waits for the turn to start a capture process; OK, RATE_LIMITED, CANCELLED or UNAVAILABLE */
    ASSETSTORE::TAssetStoreStatus AcquireSlot( const ASSETSTORE::CIAssetConversionObserver* observer, CORE::CString& problem );
    void ReleaseSlot( void );

    /** Copies the files of the pending jobs of one cook target into a work folder, runs the workbench for that target on them and takes the sheets */
    ASSETSTORE::TAssetStoreStatus Capture( TJobVector& jobs, const CORE::CString& captureTarget, UInt32 tile, const CORE::CString& identity, const ASSETSTORE::CIAssetConversionObserver* observer );
    void MakeEnvironment( const CORE::CString& workDiskFolder, CCaptureProcess::TEnvironment& environment ) const;
    void TakeResults( TJobVector& jobs, const GUCEF::vector< size_t >& captured, const CORE::CString& workFolder, const CORE::CString& runProblem );
    void LogCaptureProblems( const CORE::CString& logVfsPath ) const;
    void RemoveStaleWorkFolders( bool force );

    mutable MT::CMutex m_lock;
    CCaptureSettings m_settings;
    CORE::CString m_executable;
    CORE::CString m_directory;                      /**< of the disk */
    CORE::CString m_vfsFolder;
    CORE::CString::StringVector m_mounts;
    ASSETSTORE::CIAssetStoreService* m_service;
    ASSETSTORE::TAssetToolRootVector m_roots;
    CCaptureCache m_cache;
    MT::CTAtomic< UInt32 > m_stop;
    MT::CTAtomic< UInt32 > m_calls;
    MT::CTAtomic< UInt32 > m_captureRuns;
    MT::CTAtomic< UInt32 > m_cacheHits;
    UInt32 m_running;                               /**< capture slots taken */
    UInt32 m_waiting;                               /**< calls that wait for one */
    UInt64 m_lastSweepMs;
    bool m_initialized;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CWORKBENCHPROCESSRENDERHOOK_H ? */

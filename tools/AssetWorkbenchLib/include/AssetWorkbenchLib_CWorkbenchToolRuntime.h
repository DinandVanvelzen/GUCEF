/*
 *  AssetWorkbenchLib: what the MCP tools of the session of the workbench share while calls of them are under way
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_COM_CIMCPTOOL_H
#include "gucefCOM_CIMcpTool.h"
#define GUCEF_COM_CIMCPTOOL_H
#endif /* GUCEF_COM_CIMCPTOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTable.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#include "AssetWorkbenchLib_CWorkbenchChangeSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H
#include "AssetWorkbenchLib_CWorkbenchStoreAssetOpen.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM { class CMcpJobBridge; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchAutomationInbox;
class CWorkbenchAutomationCommand;
class CIWorkbenchSessionHost;

/**
 *  What the tools of a CWorkbenchToolSet share, held by a shared pointer: every tool holds it, and every command of a call that
 *  waits in the inbox holds its tool, so a tool set that goes while calls wait leaves them a runtime that tells them it closed.
 *
 *  Thread safe: the settings, the tool context (ASSETSTORE::CAssetToolContext: exposure, output filter, content gate), the inbox
 *  and the open asset (asset_open records it on the main thread, tools on the pool read it for the content gate) are guarded.
 *  The seat and the regions of the last rig_check belong to the main thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolRuntime
{
    public:

    class ASSETWORKBENCHLIB_PUBLIC_CPP SSettings
    {
        public:

        CORE::CString host;                         /**< "gui" or "headless" */
        CORE::CString::StringSet groups;            /**< the write groups enabled: "session", "rig", "anim", "publish" */
        UInt32 inboxWaitMs;                         /**< a call that waited longer in the inbox answers busy: 5000 */
        UInt32 seatIdleMs;                          /**< the seat is free after this long without a write: 600000 */
        UInt32 defaultWaitMs;                       /**< waits for loads and automatic weights: 20000 */
        UInt32 maxWaitMs;                           /**< 60000 */
        UInt32 maxBriefItems;                       /**< entries of a list in brief detail: 10 */
        UInt32 jobTimeoutMs;                        /**< a session job that has not ended after this long ends with what it has: 900000 */

        SSettings( void );
    };

    /** The asset that is open, as the tools know it */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SOpenAsset
    {
        public:

        CORE::CString vfsPath;
        CORE::CString storeAssetId;                 /**< empty for an asset that was not opened from the store */
        CORE::CString storePackId;
        CORE::CString stage;

        SOpenAsset( void );
    };

    /** A region of the last rig_check, for the tools that take a regionId */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SRegion
    {
        public:

        CORE::CString id;
        UInt32 revision;                            /**< of the rig edit session it was found in */
        CORE::CString code;
        UInt32 mesh;
        UInt32 subMesh;
        UInt32 vertexCount;
        Float64 centroid[ 3 ];
        Float64 farPoint[ 3 ];
        CORE::CString nearestBone;
        GUCEF::vector< UInt32 > vertices;           /**< indices into the submesh */

        SRegion( void );
    };

    CWorkbenchToolRuntime( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CAssetToolSetSettings& toolSettings,
                           const SSettings& settings, CWorkbenchAutomationInbox* inbox );

    ~CWorkbenchToolRuntime();

    /** The tool context is thread safe: it is given out also through a const runtime */
    ASSETSTORE::CAssetToolContext& GetContext( void ) const;

    const SSettings& GetSettings( void ) const;

    bool IsGroupEnabled( const CORE::CString& group ) const;

    void SetGroupEnabled( const CORE::CString& group, bool enabled );

    /** Whether the host enabled the group or the exposure in force does */
    bool IsGroupInForce( const CORE::CString& group ) const;

    /** Main thread: the person who shares the session (not owned, GUCEF_NULL for none), see CIWorkbenchSessionHost */
    void SetSessionHost( CIWorkbenchSessionHost* host );
    CIWorkbenchSessionHost* GetSessionHost( void ) const;

    /** Posts a command to the inbox; false when the runtime closed or has no inbox */
    bool Post( const CWorkbenchAutomationCommand& command );

    /** No call is taken any more; the commands that wait answer backend-unavailable when their turn comes */
    void Close( void );

    bool IsClosed( void ) const;

    /** The tools of the set by name, so a call can keep its tool alive while it waits; cleared when the set goes */
    void SetTool( const CORE::CString& name, const COM::CIMcpToolPtr& tool );
    COM::CIMcpToolPtr GetTool( const CORE::CString& name ) const;
    void ClearTools( void );

    /** The working copies of the workbench the publish tools work on; null for none */
    void SetChangeSet( const TWorkbenchChangeSetPtr& changeSet );
    TWorkbenchChangeSetPtr GetChangeSet( void ) const;

    void SetOpenAsset( const SOpenAsset& asset );
    SOpenAsset GetOpenAsset( void ) const;

    /** Main thread: the open of a store asset that is under way; 'id' names it for the turns of its call */
    void SetStoreAssetOpen( const CORE::CString& id, const TWorkbenchStoreAssetOpenPtr& open );

    /** Main thread: the open of that id, empty when another one took its place */
    TWorkbenchStoreAssetOpenPtr GetStoreAssetOpen( const CORE::CString& id ) const;

    /*
     *  Main thread
     */

    /**
     *  The seat of the session: the first caller that writes takes it; another caller is refused while the holder wrote within
     *  seatIdleMs. False with the holder's client name. A caller is named by GetSeatId()
     */
    bool TakeSeat( UInt64 seatId, const CORE::CString& clientName, UInt64 nowMs, CORE::CString& holder );
    void ReleaseSeat( UInt64 seatId );
    bool HasSeat( UInt64& seatId, CORE::CString& clientName ) const;
    /** The person frees the seat, whoever holds it */
    bool ReleaseSeatByUser( void );

    /**
     *  Who holds a seat: the channel of a stream transport (stdio, TCP); over streamable HTTP, where every request is a
     *  channel of its own, the client name. Thread safe
     */
    static UInt64 GetSeatId( const CORE::CString& transportName, UInt64 channelId, const CORE::CString& clientName );

    void SetRegions( const GUCEF::vector< SRegion >& regions );
    const SRegion* FindRegion( const CORE::CString& id ) const;
    void SetSelectedRegion( const CORE::CString& id );
    const CORE::CString& GetSelectedRegion( void ) const;

    /*
     *  Session jobs
     */
    /**
     *  The job bridge and the task type of the session jobs (CWorkbenchToolSet::AttachJobs()); without them the long tools wait
     *  in the inbox within waitMs instead. The bridge is not owned
     */
    void SetJobHost( COM::CMcpJobBridge* bridge, const CORE::CString& taskTypeName );
    void ClearJobHost( void );
    /** False without a job host */
    bool GetJobHost( COM::CMcpJobBridge*& bridge, CORE::CString& taskTypeName ) const;
    /** Thread safe */
    CWorkbenchSessionJobTable& GetJobs( void ) const;

    static UInt64 NowMs( void );

    private:

    CWorkbenchToolRuntime( const CWorkbenchToolRuntime& src );
    CWorkbenchToolRuntime& operator=( const CWorkbenchToolRuntime& src );

    typedef GUCEF::map< CORE::CString, COM::CIMcpToolPtr > TToolMap;

    mutable ASSETSTORE::CAssetToolContext m_context;
    SSettings m_settings;
    CWorkbenchAutomationInbox* m_inbox;
    bool m_closed;
    TToolMap m_tools;
    SOpenAsset m_openAsset;
    CORE::CString m_storeAssetOpenId;
    TWorkbenchStoreAssetOpenPtr m_storeAssetOpen;
    mutable MT::CMutex m_lock;

    bool m_seated;
    UInt64 m_seatChannel;
    CORE::CString m_seatClient;
    UInt64 m_seatLastWriteMs;
    GUCEF::vector< SRegion > m_regions;
    CORE::CString m_selectedRegion;
    COM::CMcpJobBridge* m_jobBridge;
    CORE::CString m_jobTaskTypeName;
    mutable CWorkbenchSessionJobTable m_jobs;
    TWorkbenchChangeSetPtr m_changeSet;
    CIWorkbenchSessionHost* m_sessionHost;
};

typedef CORE::CTSharedPtr< CWorkbenchToolRuntime, MT::CMutex > CWorkbenchToolRuntimePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

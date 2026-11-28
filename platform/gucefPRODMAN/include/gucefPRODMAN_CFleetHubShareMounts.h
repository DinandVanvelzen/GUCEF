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

#ifndef GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H
#define GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H
#include "gucefDRNUTILS_CRemoteShareMount.h"
#define GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H
#endif /* GUCEF_DRNUTILS_CREMOTESHAREMOUNT_H ? */

#ifndef GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H
#include "gucefPRODMAN_CIRepositoryShareSource.h"
#define GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H
#endif /* GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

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
 *  The shares of the fleet hub a node reads releases from (the repository of the hub, design section 8.7), mounted
 *  in the VFS over the session of the node's link to the hub (CFleetHubLink): one DRNUTILS::CRemoteShareMount per
 *  share on the connection of the link, at CUpdateRepositorySettings::GetHubShareMountPath() of the share. Not over
 *  a connection of its own: the hub counts every session of a device, and a second one would be a second node to it.
 *
 *  - The mounts follow the connection of the link: they are made when the link makes a connection (its
 *    ConnectionStartedEvent, or at Start() when it has one), before the connection is up, so they come online with
 *    the session by themselves and stay over the reconnects of that connection; they are taken away right before the
 *    link closes and destroys a connection (ConnectionEndingEvent: a refusal, new endpoints, Stop()) and made again
 *    on the next one. Nothing is polled and nothing blocks: the mounts of vfspluginDRN are made at once.
 *  - As a CIRepositoryShareSource it tells CUpdateServiceMounts whether a share is online, so the repositories of the
 *    source hubShare are mounted while the hub is there and are unavailable, with the reason, while it is away.
 *
 *  The VFS needs the archive type "drn" (vfspluginDRN, loaded or linked by the application): without it a share is
 *  FAILED with the reason of the mount, which IsShareOnline() gives.
 *
 *  Threading: Start(), Stop() and the events of the link on the thread that drives the link (its pulse generator);
 *  the queries lock and may be called from any thread. The link outlives this object, or this object is stopped
 *  first; the link going first is handled too (its connection ends with it).
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetHubShareMounts : public CORE::CObservingNotifier   ,
                                                      public CIRepositoryShareSource
{
    public:

    /** @param vfs the VFS to mount into, NULL for the global VFS */
    explicit CFleetHubShareMounts( CFleetHubLink& link, VFS::CVFS* vfs = GUCEF_NULL );

    /** Stops */
    virtual ~CFleetHubShareMounts() GUCEF_VIRTUAL_OVERRIDE;

    /** The shares to mount (names at the hub, each once); refused while started or for a name that is not of a plain form */
    bool SetShares( const CORE::CString::StringVector& shares, CORE::CString& error );

    CORE::CString::StringVector GetShares( void ) const;

    /** Follows the link from now on and mounts the shares on its connection when it has one; true when started already */
    bool Start( CORE::CString& error );

    /** Unmounts the shares and stops following the link; safe to call twice */
    void Stop( void );

    bool IsStarted( void ) const;

    /** The state of the mount of a share: IDLE while there is no connection to mount it on (or for a share that is none) */
    DRNUTILS::TRemoteShareState GetShareState( const CORE::CString& share ) const;

    /** Why the mount of a share is not online, the error of the mount; empty when there is none */
    CORE::CString GetShareError( const CORE::CString& share ) const;

    /** The VFS path a share is mounted at */
    static CORE::CString GetMountPath( const CORE::CString& share );

    /** How often the shares were mounted on a connection of the link (one per connection object) */
    UInt32 GetBindCount( void ) const;

    /** CIRepositoryShareSource: the mount of the share is ONLINE; the reason says the state of the mount and of the link otherwise */
    virtual bool IsShareOnline( const CORE::CString& share, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CFleetHubShareMounts > TEventCallback;
    typedef GUCEF::vector< DRNUTILS::CRemoteShareMount* > TMountVector;

    void OnConnectionStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnConnectionEnding( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLinkDestroyed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Mounts the shares on the connection of the link, when it has one that they are not on already */
    void Bind( void );

    /** Unmounts the shares; the connection they were on may be destroyed afterwards */
    void Release( void );

    /** The index of the share, -1 when it is none; with the lock */
    Int32 FindShareLocked( const CORE::CString& share ) const;

    CFleetHubShareMounts( const CFleetHubShareMounts& src );              /**< not implemented */
    CFleetHubShareMounts& operator=( const CFleetHubShareMounts& src );   /**< not implemented */

    CFleetHubLink* m_link;                              /**< NULL once the link went */
    VFS::CVFS* m_vfs;
    mutable MT::CMutex m_lock;
    CORE::CString::StringVector m_shares;
    TMountVector m_mounts;                              /**< by the index of the share while bound, else empty */
    DRNUTILS::CRemoteServiceConnection* m_boundConnection;  /**< compared, never called: the connection the mounts are on */
    bool m_started;
    UInt32 m_binds;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H ? */

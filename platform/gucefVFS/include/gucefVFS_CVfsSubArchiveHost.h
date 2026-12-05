/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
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

#ifndef GUCEF_VFS_CVFSSUBARCHIVEHOST_H
#define GUCEF_VFS_CVFSSUBARCHIVEHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_IFILESYSTEMACCESS_H
#include "gucefCORE_IFileSystemAccess.h"
#define GUCEF_CORE_IFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_IFILESYSTEMACCESS_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_VFS_CVFSCALLRESULT_H
#include "gucefVFS_CVfsCallResult.h"
#define GUCEF_VFS_CVFSCALLRESULT_H
#endif /* GUCEF_VFS_CVFSCALLRESULT_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVEPIN_H
#include "gucefVFS_CVfsSubArchivePin.h"
#define GUCEF_VFS_CVFSSUBARCHIVEPIN_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVEPIN_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_MACROS_H
#include "gucefVFS_macros.h"
#define GUCEF_VFS_MACROS_H
#endif /* GUCEF_VFS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CVFS;

/**
 *  Opens files as folders in place, for the VFS that owns it: a file "a/b.zip" that an archive type claims is mounted at
 *  "a/b.zip/", read only, so the file and the folder with the content of the archive are both there while it is open.
 *  A pack that is open is held by leases: each lease has an owner (an opaque name chosen by the caller) and a pack without
 *  leases stays mounted until it has been idle for a while or the limit of open packs needs its place.
 *
 *  The calls are thread safe. The opens of one path wait on each other, so there is one mount per path. A path
 *  that is open is mounted under the name "subarchive:" followed by the path of the file.
 *
 *  The VFS also opens archives on demand, when a path passes through them (OpenOnDemand()): no lease is taken. A pack that
 *  is in use (a call or an open file below it, CVfsSubArchivePin) or has packs open inside it stays; one without leases that
 *  is not in use is closed for being idle, or first when room is needed. An on demand open can be counted for a party
 *  ("on behalf of"): it counts against the limit per owner like a lease, but the host gives up the one the party used longest
 *  ago to make room for the next, so it only refuses when the party holds its share with leases and files in use.
 */
class GUCEF_VFS_PUBLIC_CPP CVfsSubArchiveHost : public CORE::CObservingNotifier
{
    public:

    static const UInt32 DefaultMaxOpenSubArchives;
    static const UInt32 DefaultMaxOpenSubArchivesPerOwner;
    static const UInt32 DefaultSubArchiveIdleSeconds;
    static const UInt32 DefaultSubArchiveRecheckMs;
    static const UInt32 MaxRevisionBytes;
    static const UInt32 MaxRememberedFailures;
    static const CORE::CString MountNamePrefix;

    /**
     *  The archive that holds the file that is to be opened, as the VFS found it: the first mount that has the file.
     *  Filled by the VFS, which knows its mounts.
     */
    class GUCEF_VFS_PUBLIC_CPP CHolder
    {
        public:

        CHolder( void );

        bool found;                     /**< a mount has the file */
        CORE::CString archiveName;      /**< the name of the archive of that mount */
        CORE::CString mountPath;        /**< where that mount is mounted in the VFS, with a trailing separator */
        CORE::CString remainder;        /**< the path of the file in that archive */
        CORE::CString nativePath;       /**< the path of the file in the native file system, empty when the file is not a file there */
        CIRemoteArchive* remote;        /**< the remote interface of the archive, NULL when it is not a remote archive */
    };

    explicit CVfsSubArchiveHost( CVFS& vfs );

    virtual ~CVfsSubArchiveHost() GUCEF_VIRTUAL_OVERRIDE;

    /** Off: nothing is opened, the state is unknown. On by default */
    void SetEnabled( bool enabled );

    bool IsEnabled( void ) const;

    /** Off: the VFS opens no archive because a path passes through it. On by default; nothing is opened while the host is disabled */
    void SetOnDemandEnabled( bool enabled );

    /** Whether the VFS opens archives on demand now: the setting is on and the host is enabled */
    bool IsOnDemandEnabled( void ) const;

    /** The most packs that are open at once, for all owners together; 0 means no limit */
    void SetMaxOpenSubArchives( UInt32 maxOpen );

    UInt32 GetMaxOpenSubArchives( void ) const;

    /** The most packs one owner holds open at once; 0 means no limit */
    void SetMaxOpenSubArchivesPerOwner( UInt32 maxOpen );

    UInt32 GetMaxOpenSubArchivesPerOwner( void ) const;

    /** The time a pack without leases stays open */
    void SetSubArchiveIdleSeconds( UInt32 seconds );

    UInt32 GetSubArchiveIdleSeconds( void ) const;

    /**
     *  The time a pack that is open is trusted to be what is in its file: a call that reaches a member of the pack looks at the
     *  file of the pack when it was not looked at for this long, and mounts the pack again when it changed. 0 looks at the file
     *  at every call. An open (OpenSubArchive()) always looks.
     */
    void SetSubArchiveRecheckMs( UInt32 milliseconds );

    UInt32 GetSubArchiveRecheckMs( void ) const;

    /** Reads the settings from the "SubArchives" node of the VFS configuration node, when it has one */
    bool LoadConfig( const CORE::CDataNode& vfsNode );

    /** Writes the settings to the "SubArchives" node of the VFS configuration node */
    bool SaveConfig( CORE::CDataNode& vfsNode ) const;

    /**
     *  Whether the file is a plain file, an archive that can be opened or an archive that is open. Never mounts anything.
     *  Only a file that is known to the VFS is looked at: FILESYSTEMACCESS_NOT_FOUND when it is not there.
     */
    CVfsCallResult GetState( const CORE::CString& filePath, const CHolder& holder, CORE::TSubArchiveState& state ) const;

    /**
     *  Opens the file as a folder, or adds a lease to the pack when it is open already. On success 'folderPath' is the
     *  path of the file with a trailing separator. The calling thread does the work and waits for another thread that
     *  opens the same path.
     */
    CVfsCallResult Open( const CORE::CString& filePath        ,
                         const CHolder& holder                ,
                         const CORE::CString& leaseOwner      ,
                         const CORE::CString& expectedRevision,
                         CORE::CString& folderPath            );

    /** Removes the lease of the owner, and what was counted for it; a success also when the owner held none or the pack is not open */
    CVfsCallResult Close( const CORE::CString& filePath, const CORE::CString& leaseOwner );

    /**
     *  Opens the file as a folder because a path passes through it: no lease is taken. 'pin' holds the pack on success. With
     *  'onBehalfOf' the pack is counted for that party. A pack that could not be loaded is remembered with the revision of its
     *  file: until the file changes the same result is given without loading it again. A file that a mount of somebody else
     *  covers is a success without a hold.
     */
    CVfsCallResult OpenOnDemand( const CORE::CString& filePath, const CHolder& holder, const CORE::CString& onBehalfOf, CVfsSubArchivePin& pin );

    /**
     *  When a pack of this host is mounted at the folder given by the first 'folderBytes' bytes of 'path' (the separator at the
     *  end included): holds it with 'pin', notes that it was used and counts it for 'onBehalfOf' when given. False when no pack is
     *  mounted there. 'failure' tells that the party may not have one more. Allocates nothing without a party that is new to the pack.
     */
    bool TryHoldOpenPack( const CORE::CString& path, UInt32 folderBytes, const CORE::CString& onBehalfOf, CVfsSubArchivePin& pin, CVfsCallResult& failure );

    /** Holds the pack that is mounted under the name; false when there is none or it is being closed */
    bool TryHoldByMountName( const CORE::CString& mountName, CVfsSubArchivePin& pin ) const;

    /** Whether the name is one this host mounts packs under */
    static bool IsPackMountName( const CORE::CString& mountName );

    /** Stops counting packs for the party; the leases are not touched and the packs close when they are idle */
    void ReleaseOnDemand( const CORE::CString& onBehalfOf );

    /** The packs that are counted for the party by on demand opens */
    UInt32 GetOnDemandCount( const CORE::CString& onBehalfOf ) const;

    /** A number that changes whenever a pack is mounted or unmounted */
    UInt32 GetChangeSerial( void ) const;

    /**
     *  The revision of the file as the VFS has it now; false when the file is not there. The size and the modification time of the file,
     *  with the revision of the pack in front of that when the file is inside a pack that is open here.
     */
    bool GetFileRevision( const CORE::CString& filePath, CORE::CString& revision ) const;

    /**
     *  The revision of what is inside an open pack: the revision the pack was mounted with, which for a pack inside a pack holds the
     *  revision of the pack around it. False when the archive of that name is no pack of this host (it is not mounted by it, or it is gone).
     */
    bool GetPackRevisionByMountName( const CORE::CString& mountName, CORE::CString& revision ) const;

    /** Whether a pack is open or is being opened: when none is, a path cannot be inside one */
    bool HasPacks( void ) const;

    /**
     *  Looks at the files of the packs that the path is inside, outermost first, and mounts again those that changed since they were
     *  mounted (the leases of the pack stay). Packs that were looked at within the recheck time are not looked at again.
     *  Called by the VFS before it looks for a path; cheap when no pack is open. A thread that must not wait (CVfsThreadPolicy)
     *  mounts nothing: the pack stays mounted as it was, and with MISSACTION_FAIL_AND_FETCH it is mounted again on the pool
     *  (RemountIfChanged()), after which an arrival event of the folder of the pack follows.
     */
    void RecheckPacksOfPath( const CORE::CString& conformedPath );

    /** What a pool task does for a thread that did not wait: looks at the files of the pack and of those around it now and mounts again those that changed */
    void RemountIfChanged( const CORE::CString& filePath );

    /** Whether the file is open as a folder and the mount is what is in the file now: an open of it would only add a lease */
    bool IsOpenAndCurrent( const CORE::CString& filePath ) const;

    /**
     *  The revision of a pack file or a member: the revision of the pack around it (empty for a file outside of packs), a separator, then
     *  the size and the modification time of the file. A result that would be longer than MaxRevisionBytes is replaced by a hash of it,
     *  so that the revision of a member does not grow with the depth of the packs it is inside.
     */
    static CORE::CString ComposeRevision( const CORE::CString& packRevision, UInt64 size, bool hasSize, UInt64 modifiedMs, bool hasModified );

    /** The revision the pack was mounted with; false when the pack is not open through this host */
    bool GetOpenRevision( const CORE::CString& filePath, CORE::CString& revision ) const;

    /** Whether the file is open as a folder now, through this host or by a mount at its folder path */
    bool IsOpen( const CORE::CString& filePath ) const;

    /** The leases the owner holds on the pack, or all the leases when the owner is empty */
    UInt32 GetLeaseCount( const CORE::CString& filePath, const CORE::CString& leaseOwner ) const;

    /** The packs this host holds open now */
    UInt32 GetOpenCount( void ) const;

    /**
     *  Unmounts the packs without leases that are not in use, have no pack open inside them and have been idle for the idle
     *  time; those inside others first. Runs by itself while packs are open (a timer of the application's pulse generator);
     *  calling it is harmless.
     *  @return the number of packs that were unmounted
     */
    UInt32 ExpireIdle( void );

    /** Unmounts every pack, those of packs inside packs first */
    void UnmountAll( void );

    /** Unmounts the packs that are held by the archive of that name, as it is about to be unmounted itself */
    void UnmountHeldBy( const CORE::CString& archiveName );

    /** Tells that the archive of that name was unmounted by someone else: the pack that was mounted under the name is gone */
    void NoteArchiveUnmounted( const CORE::CString& archiveName );

    /** The name a pack is mounted under */
    static CORE::CString MakeMountName( const CORE::CString& filePath );

    private:

    CVfsSubArchiveHost( const CVfsSubArchiveHost& src );                /**< not implemented */
    CVfsSubArchiveHost& operator=( const CVfsSubArchiveHost& src );     /**< not implemented */

    /** One path: the pack that is open for it, and the door that the calls that change it pass one at a time */
    class CPack
    {
        public:

        CPack( const CORE::CString& path );

        MT::CMutex gate;                    /**< held by the call that opens, closes or unmounts this pack */
        CORE::CString filePath;             /**< the path of the file as the VFS conforms it, the key */
        CORE::CString folderPath;           /**< the path of the file with a trailing separator, where the pack is mounted */
        CORE::CString mountName;            /**< the name the pack is mounted under */
        CORE::CString archiveType;
        CORE::CString holderName;           /**< the archive that holds the file */
        CORE::CString revision;             /**< the revision of the file when it was mounted */
        CORE::CString::StringSet owners;    /**< the owners that hold a lease */
        CORE::CString::StringSet demandOwners;  /**< the parties the pack is counted for by on demand opens; they do not hold it open */
        CVfsSubArchiveUsePtr use;           /**< the holds on the current mount, a new one for every mount */
        bool closing;                       /**< the pack is being unmounted: no hold is taken on it */
        UInt64 lastUsedMs;                  /**< the last time a lease was added or removed or a path went through the pack */
        UInt64 lastCheckedMs;               /**< the last time the file of the pack was looked at */
        bool rechecking;                    /**< a call is looking at the file of the pack and mounting it again when it changed */
        bool remountQueued;                 /**< a pool task is to mount the pack again: the threads that must not wait leave it to that */
        bool mounted;                       /**< the pack is mounted now */
        bool external;                      /**< the mount is not ours: another mount sits at the folder path, no unmount, no limit */
        bool opening;                       /**< a mount is under way and counts for the limit */
        UInt32 users;                       /**< the calls that hold the pack; it is forgotten when none does and it is not mounted */
    };
    typedef CORE::CTSharedPtr< CPack, MT::CMutex >      TPackPtr;
    typedef GUCEF::map< CORE::CString, TPackPtr >       TPackMap;

    /** A pack that could not be loaded: the revision of its file then, and what came of it */
    class CFailedOpen
    {
        public:

        CORE::CString revision;
        CVfsCallResult result;
    };
    typedef GUCEF::map< CORE::CString, CFailedOpen >    TFailureMap;
    typedef GUCEF::map< CORE::CString, bool >           TTypeFlagMap;
    typedef CORE::CTEventHandlerFunctor< CVfsSubArchiveHost > TEventCallback;

    /** Takes a pack of the path, makes it when there is none; ReleasePack() must follow */
    TPackPtr AcquirePack( const CORE::CString& filePath, bool createWhenMissing ) const;

    void ReleasePack( TPackPtr pack ) const;

    /** Looks at the file of the pack and mounts the pack again with the leases it had when the file changed; the calls of the VFS made for that do not look at this pack */
    void RecheckPack( TPackPtr pack );

    /** Looks at the VFS: false (and the pack is marked as not mounted) when the mount of the pack is gone */
    bool IsStillMounted( TPackPtr pack ) const;

    /** Unmounts the pack, with its gate held by the caller; drops its leases. False when the archive stayed mounted */
    bool UnmountPack( TPackPtr pack );

    /** The work of Open() and OpenOnDemand() */
    CVfsCallResult OpenPack( const CORE::CString& filePath        ,
                             const CHolder& holder                ,
                             const CORE::CString& leaseOwner      ,
                             const CORE::CString& expectedRevision,
                             bool onDemand                        ,
                             const CORE::CString& onBehalfOf      ,
                             CVfsSubArchivePin* pin               ,
                             CORE::CString& folderPath            );

    /** Whether the pack has leases, is in use or has packs open inside it: it is not closed to make room or for being idle. m_lock held */
    bool IsHeldLocked( const CPack& pack ) const;

    /** The time since which the pack is idle. m_lock held */
    UInt64 IdleSinceLocked( const CPack& pack ) const;

    /** The packs other than 'except' that the owner has a lease on or is counted for. m_lock held */
    UInt32 CountOfOwnerLocked( const CORE::CString& owner, const CPack* except ) const;

    /** Whether the owner may have the pack too, giving up the packs counted for it by on demand opens as needed; false with the failure */
    bool MakeOwnerRoom( TPackPtr pack, const CORE::CString& owner, CVfsCallResult& failure );

    /** Gives up the pack counted for the owner that was used longest ago and is not in use; closes it when nobody else has it. False when there is none */
    bool GiveUpOneOfOwner( TPackPtr except, const CORE::CString& owner );

    /** Counts the pack for the party, making room in the share of the party first */
    bool CountFor( TPackPtr pack, const CORE::CString& onBehalfOf, CVfsCallResult& failure );

    /**
     *  Takes a place in the limits for a pack that is about to be mounted: marks it as opening when there is room. 'noRoom' tells
     *  that the total limit is reached, so that a pack without leases may be unmounted; 'ownerFull' that the owner has its share.
     */
    bool TryReserve( TPackPtr pack, const CORE::CString& owner, bool& noRoom, bool& ownerFull );

    /** The least recently used pack that is not held (IsHeldLocked()), is mounted by this host and is not in the skip list */
    TPackPtr FindEvictionCandidate( TPackPtr except, const CORE::CString::StringSet& skip ) const;

    /** Takes a place for the pack, unmounting packs without leases for it when the limit is reached; false when it cannot be had */
    bool MakeRoom( TPackPtr pack, const CORE::CString& leaseOwner, CVfsCallResult& failure );

    /** Mounts the pack; the result tells how it failed */
    CVfsCallResult MountPack( TPackPtr pack, const CHolder& holder );

    /** Whether the archive type loads from a resource (the type of a file nested in an archive) */
    bool TypeLoadsFromResource( const CORE::CString& archiveType ) const;

    void EnsureTimer( void );

    void UpdateTimer( void );

    void OnTimerCycle( CORE::CNotifier* notifier    ,
                       const CORE::CEvent& eventid  ,
                       CORE::CICloneable* eventdata );

    static UInt64 NowMs( void );

    private:

    CVFS* m_vfs;
    mutable MT::CMutex m_lock;              /**< guards the maps and the data of the packs, never held while the VFS is called */
    mutable TPackMap m_packs;
    TFailureMap m_failures;                 /**< the packs that could not be loaded, by the path of the file, guarded by m_lock */
    mutable MT::CTAtomic< UInt32 > m_changeSerial;
    bool m_onDemand;
    mutable TTypeFlagMap m_resourceTypes;   /**< whether a type loads from a resource, as asked of the type once */
    mutable GUCEF::vector< TThreadId > m_recheckThreads;    /**< the threads that are rechecking packs, guarded by m_lock: their calls do not recheck again */
    MT::CMutex m_timerLock;
    CORE::CTimer* m_timer;
    bool m_enabled;
    UInt32 m_maxOpen;
    UInt32 m_maxOpenPerOwner;
    UInt32 m_idleSeconds;
    UInt32 m_recheckMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFS_CVFSSUBARCHIVEHOST_H ? */

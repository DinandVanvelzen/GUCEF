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

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#include "gucefPRODMAN_CUpdateRepositorySettings.h"
#define GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateServiceTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNPLANSETTINGS_H
#include "gucefDRN_CDRNPlanSettings.h"
#define GUCEF_DRN_CDRNPLANSETTINGS_H
#endif /* GUCEF_DRN_CDRNPLANSETTINGS_H ? */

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
 *  The settings of a whole update service, shared by the headless service and
 *  the launcher: the repositories it mounts, the targets it manages, and how it runs.
 *
 *  Sections of the configuration (a JSON object in the service's settings file):
 *  - "Pools": maxParallelPrepares (over all targets, default 2) and the thread pools of the engine, cpuPool / cpuThreads,
 *    ioPool / ioThreads and jobPool; a name that is given replaces the engine's pool name for every target, a count
 *    of 0 keeps the engine's default.
 *  - "Repositories": a list of CUpdateRepositorySettings.
 *  - "Targets": a list of CUpdateServiceTargetSettings.
 *  - "ServiceControl": command (the systemctl program; empty for "systemctl" from the search path) and scope
 *    ("system", the default, or "user"). Windows uses the service control manager and ignores both.
 *  - "SelfUpdate": launchCommand (empty: "systemd-run" on Linux, none elsewhere; "none": start the helper directly),
 *    launchOptions (a list), copyToHelperDirectory (default true) and keepCopies (default 1): how the helper of a
 *    target with selfUpdate is started (CSelfUpdateHelper).
 *  - "Health": httpEnabled (default false), bindAddress (default "127.0.0.1"), port (default 47820; 0 picks a free
 *    one), checkDetails ("automatic", "included" or "omitted"), checkIntervalMs and stalenessMs of the health
 *    registry.
 *  - "Hub": the link of the node to a fleet hub (CFleetHubLink), the values of SHub.
 *  - "Logging": logFile (a file of the file system; empty for the application's default), minimalLogLevel and
 *    maxRolloverFiles.
 *  - the values pulseIntervalMs (how often the coordinator and the mounts are looked after, default 100) and
 *    shutdownApplyWaitMs (how long a stop waits for an apply under way before it is cancelled, default 60000).
 *  A section or value that is not known is refused, so a typing error is found when the settings are read.
 *
 *  GetCoordinatorTargets() makes the targets for CUpdateCoordinator: each target's install root and sources filled in
 *  from its install mount and its repositories, its product and channel from its first repository when it names
 *  none, and the pool names of "Pools".
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateServiceSettings : public CORE::CIDataNodeSerializable
{
    public:

    static const UInt16 DefaultHealthPort = 47820;
    static const UInt32 DefaultPulseIntervalMs = 100;
    static const UInt32 MaxPulseIntervalMs = 10000;
    static const UInt32 DefaultShutdownApplyWaitMs = 60000;
    static const UInt32 MaxShutdownApplyWaitMs = 86400000;
    static const UInt32 MaxRepositories = 256;
    static const UInt32 MaxTargets = 256;
    static const CORE::CString DefaultHubSession;       /**< "gucef-lab" */
    static const CORE::CString DefaultHubService;       /**< "gucef.patch" */
    static const CORE::CString DefaultHubCredentialsSlot;       /**< "hub" */
    static const CORE::CString DefaultHubDiscoveryServiceType;  /**< "_gucef-patch._tcp" */

    class GUCEF_PRODMAN_PUBLIC_CPP SPools
    {
        public:

        UInt32 maxParallelPrepares;
        CORE::CString cpuPool;
        UInt32 cpuThreads;
        CORE::CString ioPool;
        UInt32 ioThreads;
        CORE::CString jobPool;

        SPools( void );
    };

    class GUCEF_PRODMAN_PUBLIC_CPP SServiceControl
    {
        public:

        CORE::CString command;          /**< empty: "systemctl" */
        CORE::CString scope;            /**< "system" or "user" */

        SServiceControl( void );

        /** Whether the scope is the user's */
        bool IsUserScope( void ) const;
    };

    /** How the helper of a self update is started (CSelfUpdateHelper) */
    class GUCEF_PRODMAN_PUBLIC_CPP SSelfUpdate
    {
        public:

        CORE::CString launchCommand;            /**< empty: "systemd-run" on Linux, none elsewhere; "none": start the helper directly, detached */
        CORE::CString::StringVector launchOptions;  /**< options of the launch command before the unit name */
        bool copyToHelperDirectory;             /**< the helper runs from a copy of the tree of the running executable (default true) */
        UInt32 keepCopies;                      /**< helper copies kept besides the newest (default 1) */

        SSelfUpdate( void );
    };

    class GUCEF_PRODMAN_PUBLIC_CPP SHealth
    {
        public:

        bool httpEnabled;
        CORE::CString bindAddress;
        UInt16 port;
        CORE::CString checkDetails;     /**< "automatic", "included" or "omitted" */
        UInt32 checkIntervalMs;
        UInt32 stalenessMs;

        SHealth( void );
    };

    /**
     *  The link of the node to a fleet hub (CFleetHubLink): the hub is a remote service host of gucefDRNUTILS that the
     *  node pairs with once (CFleetHubLink::Pair(), the verb pair of GUPPatchingService) and then keeps a session with,
     *  over which the hub pushes force push orders and the node announces itself, reports and pulls. Without enabled
     *  (the default) there is no link; the targets follow their own policies, as they also do while the hub is away.
     *  Whether the node is paired is not a setting: the credentials in the credential store say so.
     */
    class GUCEF_PRODMAN_PUBLIC_CPP SHub
    {
        public:

        bool enabled;                   /**< default false */
        CORE::CString discovery;        /**< "mdns": the paired hub is also looked for on the local network (its announcement with the pinned key and the service id); "explicit": only the addresses and those of the pairing. Default "mdns" */
        CORE::CString::StringVector addresses;  /**< "host:port" of the hub's session listener, tried before the endpoints of the pairing; "explicit" needs one */
        CORE::CString key;              /**< the static key of the hub, 64 hex digits: when set a pairing must pin this key and credentials of another key are refused; empty: the key the pairing pinned */
        CORE::CString service;          /**< the DRN service name of the hub that the pairing asks for; default "gucef.patch" */
        CORE::CString session;          /**< the DRN session of the hub's session listener that the pairing asks for; default "gucef-lab" */
        CORE::CString credentials;      /**< the slot of the device credentials in the credential store; default "hub" */
        CORE::CString credentialDirectory;  /**< the directory of the file credential store (AUTH::CFileCredentialStore); empty: the store's default for the application */
        CORE::CString name;             /**< the name the node announces (what the name patterns of an order match) and pairs with; empty: the host name, else the device id */
        CORE::CString discoveryServiceType; /**< "mdns": the service type of the hub's announcement; default "_gucef-patch._tcp" */
        UInt32 pollIntervalMs;          /**< how often the node asks for pending orders (the interval of the hub's answer to Announce takes precedence); default 60000 */
        UInt32 reconnectBaseMs;         /**< reconnects of a lost link: full jitter backoff from this ...; default 500 */
        UInt32 reconnectMaxMs;          /**< ... doubling up to this; default 30000 */
        UInt32 refusedRetryMs;          /**< after the hub refused the device for good (revoked, banned, another key): the next attempt waits this long; default 3600000 */
        UInt32 unsupportedRetryMs;      /**< after a hub without fleet support (gucef.patch not offered): the next try waits this long; default 3600000 */
        UInt32 discoveryIntervalMs;     /**< "mdns": the shortest time between two looks on the local network while the hub is not reached; default 60000 */
        DRN::CDRNPlanSettings plan;     /**< section "plan": the machinery of the link to the hub. It has no bulk channel and carries the release files, so without a machinery or preset "throughput" (CRemoteServiceConnectionSettings) */

        SHub( void );

        /** Whether the values are usable; the reason otherwise */
        bool IsValid( CORE::CString& reason ) const;
    };

    class GUCEF_PRODMAN_PUBLIC_CPP SLogging
    {
        public:

        CORE::CString logFile;
        Int32 minimalLogLevel;
        UInt32 maxRolloverFiles;

        SLogging( void );
    };

    SPools pools;
    TUpdateRepositorySettingsVector repositories;
    TUpdateServiceTargetSettingsVector targets;
    SServiceControl serviceControl;
    SSelfUpdate selfUpdate;
    SHealth health;
    SHub hub;
    SLogging logging;
    bool hasContentUpdate;
    CORE::CDataNode contentUpdate;          /**< the section "contentUpdate", kept as it is and not read here: what the content update strategies of the application trust */
    UInt32 pulseIntervalMs;
    UInt32 shutdownApplyWaitMs;

    CUpdateServiceSettings( void );

    CUpdateServiceSettings( const CUpdateServiceSettings& src );

    virtual ~CUpdateServiceSettings();

    CUpdateServiceSettings& operator=( const CUpdateServiceSettings& src );

    /**
     *  Whether the settings can be used as a whole: every repository and target valid, unique ids, install paths and
     *  mount paths (the mounts of the hub shares included), repositories of the source hubShare only with the section
     *  Hub enabled, targets that name known repositories of their product and channel, a set of targets the
     *  coordinator accepts (dependencies known, no cycle), and sections whose values are in range
     *
     *  @param reason receives the first reason why not
     */
    bool IsValid( CORE::CString& reason ) const;

    /** The targets for the coordinator (see the class description); false with the reason for invalid settings */
    bool GetCoordinatorTargets( TUpdateTargetSettingsVector& coordinatorTargets, CORE::CString& error ) const;

    /** The coordinator's form of one target; false when the target is not known */
    bool GetCoordinatorTarget( const CORE::CString& targetId, CUpdateTargetSettings& coordinatorTarget ) const;

    const CUpdateRepositorySettings* FindRepository( const CORE::CString& repositoryId ) const;

    const CUpdateServiceTargetSettings* FindTarget( const CORE::CString& targetId ) const;

    /** The ids of the targets that read from the repository, in the order of the settings */
    void GetTargetsOfRepository( const CORE::CString& repositoryId, CORE::CString::StringVector& targetIds ) const;

    /** The shares of the fleet hub the repositories of the source hubShare read, each once, in the order of the settings */
    void GetHubShares( CORE::CString::StringVector& shares ) const;

    /**
     *  Reads the settings from the configuration node of the service, replacing the lists
     *
     *  @param error receives why the configuration is refused: an unknown section or value, an element that cannot be read
     */
    bool Load( const CORE::CDataNode& config, CORE::CString& error );

    /** The configuration form; same as Serialize() */
    bool SaveConfig( CORE::CDataNode& config ) const;

    /** The configuration form; same as Load() without the reason */
    bool LoadConfig( const CORE::CDataNode& config );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool ResolveTarget( const CUpdateServiceTargetSettings& serviceTarget, CUpdateTargetSettings& coordinatorTarget, CORE::CString& error ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

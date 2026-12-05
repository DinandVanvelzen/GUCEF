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

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#include "gucefPATCHER_CProductUpdaterSettings.h"
#define GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#include "gucefPRODMAN_CLaunchDescriptor.h"
#define GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#endif /* GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H ? */

#ifndef GUCEF_PRODMAN_FLEETTYPES_H
#include "gucefPRODMAN_FleetTypes.h"
#define GUCEF_PRODMAN_FLEETTYPES_H
#endif /* GUCEF_PRODMAN_FLEETTYPES_H ? */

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
 *  One managed install as the update coordinator knows it (GUPPatchingService design section 4): what is installed
 *  where from which release views, what runs from it and how it is stopped and started, how the health of a new
 *  release is judged, and when and by whom an update may be applied.
 *
 *  Kinds of target:
 *  - SERVICE: an OS service (serviceName) stopped and started through a CORE::CIServiceControl.
 *  - PROCESS: processes whose executable image is below processImageDirectory (a path of the file system, not of the
 *    VFS) are ended before the apply; nothing is started afterwards (the owner of the process does that).
 *  - STDIO_CLIENT: no process of its own (a program that clients start per session): an update is only the switch.
 *  - NONE: nothing to stop or start.
 *
 *  dependsOn names the targets this one needs: a target stops after the targets that depend on it and starts before
 *  them. The coordinator checks that the names are known and that they make no cycle.
 *
 *  Times of day of the maintenance window are "HH:MM" in UTC; a window whose end is before its start wraps over
 *  midnight; no window (both empty) is always. The schedule is a cron expression in UTC (CORE::CCronSchedule), empty
 *  for none.
 *
 *  launch is the launch plan of the product (CLaunchDescriptor: executable relative to the content root of the install,
 *  arguments, working directory, environment additions, wait for exit, detach, entries per platform); CProductLauncher
 *  starts it. A target without one is not launched. It is part of the configuration as the child "launch", and
 *  IsValid() judges it.
 *
 *  The configuration names (LoadConfig(), Deserialize()) are those of the members; the lists are lists of values, the
 *  health parameters the attributes of a child "healthParams", the advanced engine settings a child "engine" in the
 *  form of PATCHER::CProductUpdaterSettings. A value that is not given keeps its default.
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateTargetSettings : public CORE::CIDataNodeSerializable
{
    public:

    enum ETargetKind
    {
        TARGETKIND_NONE = 0     ,
        TARGETKIND_SERVICE      ,
        TARGETKIND_PROCESS      ,
        TARGETKIND_STDIO_CLIENT
    };
    typedef enum ETargetKind TTargetKind;

    enum EHealthType
    {
        HEALTHTYPE_NONE = 0     ,   /**< an applied release is kept at once */
        HEALTHTYPE_FILE         ,   /**< PATCHER::CHealthProbeFile: parameter "path" (a VFS path) or "relativePath" (below the content root of the install) */
        HEALTHTYPE_PROCESS      ,   /**< PATCHER::CHealthProbeProcess: parameters "directory" (file system path; default the process image directory, else the install) and "minimumRunningMs" */
        HEALTHTYPE_EXTERNAL         /**< a probe made by the IUpdateHealthProbeFactory given to the coordinator (an HTTP endpoint, ...) */
    };
    typedef enum EHealthType THealthType;

    enum EUpdatePolicy
    {
        UPDATEPOLICY_AUTOMATIC = 0  ,   /**< check, prepare and apply by schedule, the apply inside the maintenance window */
        UPDATEPOLICY_DOWNLOAD_ONLY  ,   /**< check and prepare by schedule, never apply by itself */
        UPDATEPOLICY_MANUAL             /**< check by schedule only */
    };
    typedef enum EUpdatePolicy TUpdatePolicy;

    static const UInt32 CurrentVersion = 1;
    static const UInt32 MaxIdLength = 128;
    static const UInt64 MaxTimeoutMs;               /**< one day: no timeout of the settings is longer */
    static const UInt32 DefaultGracefulStopTimeoutMs = 30000;
    static const UInt32 DefaultStartTimeoutMs = 30000;
    static const UInt32 DefaultForcedStopWaitMs = 5000;

    CORE::CString id;                               /**< unique among the targets of a coordinator; plain visible ASCII */
    CORE::CString product;
    CORE::CString channel;
    CORE::CString installRoot;                      /**< the VFS path of the install mount */
    CORE::CString::StringVector sources;            /**< VFS path prefixes of release views, in order of preference */
    TTargetKind kind;
    CORE::CString serviceName;                      /**< SERVICE */
    CORE::CString processImageDirectory;            /**< PROCESS: a file system path */
    CORE::CString::StringVector dependsOn;          /**< ids of the targets this one needs */
    UInt32 gracefulStopTimeoutMs;                   /**< how long a stop may take before it is forced */
    bool forceAfterTimeout;                         /**< end the process by force when the graceful stop failed; default true */
    UInt32 forcedStopWaitMs;                        /**< how long a forced end may take */
    UInt32 startTimeoutMs;
    THealthType healthType;
    UInt64 healthSettleMs;                          /**< how long the probe must say healthy without a break */
    UInt64 healthTimeoutMs;                         /**< how long the health gate waits for a decision; 0 is no limit */
    CORE::CString::StringMap healthParams;
    CORE::CString scheduleCron;                     /**< UTC cron expression; empty for no schedule */
    CORE::CString windowStartUtc;                   /**< "HH:MM" UTC; empty with windowEndUtc for always */
    CORE::CString windowEndUtc;
    TUpdatePolicy policy;
    TFleetForcePushPolicy forcePush;                /**< default REFUSE */
    PATCHER::CApplyJournal::TMode applyMode;        /**< default SIDE_BY_SIDE: the mode for services */
    UInt64 bandwidthLimitBytesPerSecond;            /**< 0 is unlimited */
    UInt32 maxParallelFiles;                        /**< files transferred at once; 0 keeps the engine's default */
    CORE::CString installLockPath;                  /**< the advisory lock file of the install (a file system path, see CInstallUpdateLock); empty: none */
    bool selfUpdate;                                /**< the target is the update service itself: its apply is handed to a helper process (CSelfUpdateHelper) */
    CLaunchDescriptor launch;                       /**< how the product is started; empty for none */
    PATCHER::CProductUpdaterSettings engine;        /**< the advanced engine settings; the members above take precedence */

    CUpdateTargetSettings( void );

    CUpdateTargetSettings( const CUpdateTargetSettings& src );

    virtual ~CUpdateTargetSettings();

    CUpdateTargetSettings& operator=( const CUpdateTargetSettings& src );

    /**
     *  Whether the settings of this target can be used on their own: an id of a plain form, a product, an install
     *  root and a source, what the kind needs, timeouts that are not 0 where one is needed and not above MaxTimeoutMs,
     *  a cron expression that CORE::CCronSchedule parses, a maintenance window of two valid times or none, health
     *  parameters the type needs, and no dependency on itself. Whether the dependencies exist and make no cycle is for
     *  the coordinator, which knows all targets.
     *
     *  @param reason receives why not, empty when the settings are valid
     */
    bool IsValid( CORE::CString& reason ) const;

    /** The engine settings these settings give */
    PATCHER::CProductUpdaterSettings GetUpdaterSettings( void ) const;

    /** Whether a maintenance window is set */
    bool HasMaintenanceWindow( void ) const;

    /** Whether the UTC time is inside the maintenance window; always true without one, false for an invalid one */
    bool IsInMaintenanceWindow( UInt64 nowUtcMs ) const;

    /** Whether a schedule is set */
    bool HasSchedule( void ) const;

    /** "HH:MM" (or "H:MM") as minutes after midnight; false for anything else */
    static bool ParseTimeOfDay( const CORE::CString& text, UInt32& minutesAfterMidnight );

    /** Whether the minute of the day is in [start, end), wrapping over midnight when end is before start */
    static bool IsMinuteInWindow( UInt32 minuteOfDay, UInt32 startMinute, UInt32 endMinute );

    static const char* TargetKindToString( TTargetKind kind );
    static bool TryParseTargetKind( const CORE::CString& text, TTargetKind& kind );
    static const char* HealthTypeToString( THealthType type );
    static bool TryParseHealthType( const CORE::CString& text, THealthType& type );
    static const char* UpdatePolicyToString( TUpdatePolicy policy );
    static bool TryParseUpdatePolicy( const CORE::CString& text, TUpdatePolicy& policy );

    /** The configuration form; same as Serialize() */
    bool SaveConfig( CORE::CDataNode& config ) const;

    /** The configuration form; same as Deserialize(). False for an unknown kind, health type, policy, force push policy or apply mode */
    bool LoadConfig( const CORE::CDataNode& config );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CUpdateTargetSettings > TUpdateTargetSettingsVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

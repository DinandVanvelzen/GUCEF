/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H
#define GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_COMCORE_CSERVICEFINDERSETTINGS_H
#include "gucefCOMCORE_CServiceFinderSettings.h"
#define GUCEF_COMCORE_CSERVICEFINDERSETTINGS_H
#endif /* GUCEF_COMCORE_CSERVICEFINDERSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNPLANSETTINGS_H
#include "gucefDRN_CDRNPlanSettings.h"
#define GUCEF_DRN_CDRNPLANSETTINGS_H
#endif /* GUCEF_DRN_CDRNPLANSETTINGS_H ? */

#ifndef GUCEF_DRNUTILS_MACROS_H
#include "gucefDRNUTILS_macros.h"
#define GUCEF_DRNUTILS_MACROS_H
#endif /* GUCEF_DRNUTILS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a paired client connects to its remote service (CRemoteServiceConnection).
 *
 *  The machinery of the links: a link that carries files (shares, bulk data) has the machinery "throughput" and a link
 *  that only carries control calls has "balanced", unless 'plan' and 'bulkPlan' name another one or a preset. The
 *  machinery acts on how a link acknowledges and recovers datagrams: on the "tcp://" links of a remote service the
 *  transport does that and the machinery changes nothing.
 */
class GUCEF_DRNUTILS_PUBLIC_CPP CRemoteServiceConnectionSettings : public CORE::CIConfigurable
{
    public:

    CORE::CString clientKind;                   /**< told in Hello ("viewer", "worker", "relay", "cli", "probe"); default "client" */
    CORE::CString clientVersion;
    CORE::CString::StringVector capabilities;
    CORE::CString::StringVector wantedContracts;    /**< bound on the control channel besides gucef.drnutils.session (major 1) */
    CORE::CString::StringVector optionalContracts;  /**< wanted on the control channel too (major 1), so the HELLO asks the service for them, but not waited for: a service without one connects all the same and the contract is not bound (IsContractBound() of the endpoint says which); for a contract an older service may not have */
    CORE::CString::StringVector bulkContracts;      /**< bound on the bulk channels (major 1) */
    UInt32 bulkChannels;                        /**< bulk channels (DRN links of their own) attached to the session, 0 to 2; default 0 */
    DRN::CDRNPlanSettings plan;                 /**< child "plan": the machinery of the control channel. Without a machinery or preset "balanced" when there are bulk channels, else "throughput" as the control channel then carries the files too */
    DRN::CDRNPlanSettings bulkPlan;             /**< child "bulkPlan": the machinery of the bulk channels. Without a machinery or preset "throughput" */
    CORE::CString hostOverride;                 /**< "host:port" tried first instead of the endpoints of the credentials (tests, a second address) */
    UInt32 connectTimeoutMs;                    /**< the blocking Connect(): link, binding and Hello; default 20000 */
    UInt32 linkTimeoutMs;                       /**< DRN link timeout; default 15000 */
    UInt32 echoIntervalMs;                      /**< DRN echo interval; default 1000 */
    UInt32 resumeGraceMs;                       /**< how long the RPC session waits for its resume; default 600000 */
    UInt32 controlWindowBytes;                  /**< RPC receive window of the control channel; default 1 MiB */
    UInt32 controlMaxMessageBytes;              /**< default 4 MiB */
    UInt32 controlSendQueueBytes;               /**< default 4 MiB */
    UInt32 bulkWindowBytes;                     /**< default 8 MiB */
    UInt32 bulkMaxMessageBytes;                 /**< default 1 MiB */
    UInt32 bulkSendQueueBytes;                  /**< default 16 MiB */
    bool autoReconnect;                         /**< reconnect by itself when the link drops; default true */
    UInt32 reconnectFirstMaxMs;                 /**< the first attempt after a lost link within this; default 250 */
    UInt32 reconnectBaseMs;                     /**< full-jitter exponential backoff from this; default 500 */
    UInt32 reconnectMaxMs;                      /**< ... up to this; default 30000 */
    UInt32 reconnectStableResetMs;              /**< the backoff starts over once connected this long; default 60000 */
    UInt32 wakeDetectMs;                        /**< the wall clock ahead of the monotonic clock by more than this between ticks is a sleep of the machine; 0: off; default 5000 */
    UInt32 clockSkewNoticeMs;                   /**< an offset to the service's clock above this raises ClockSkewEvent; default 2000 */
    bool openEventStream;                       /**< open Session/Events after Hello or Resume; default true */
    UInt32 tickIntervalMs;                      /**< how often the connection looks at its links and calls; default 10 */
    bool lanDiscovery;                          /**< when the credentials hold no session endpoint and there is no hostOverride, the blocking Connect() looks on the local network for the paired service (its pinned key fingerprint and service id) and tries what it finds; the configured endpoints always win, a found endpoint is still authenticated by the pinned key; default true */
    COMCORE::CServiceFinderSettings lanDiscoveryFinder; /**< the look: service type (default "_gucef-service._tcp", a product sets its own), findTimeoutMs (default 3000), the discovery clients (default broadcast, multicast) */

    CRemoteServiceConnectionSettings( void );

    /** The plan of a link: 'configured', with the machinery 'defaultMachinery' when it names no machinery and no preset */
    static DRN::CDRNPlanSettings MakeLinkPlan( const DRN::CDRNPlanSettings& configured, const CORE::CString& defaultMachinery );

    /** Whether the links of a node can be made with a plan: known machinery, preset and values, the one connection "main"; the reason when not */
    static bool CheckLinkPlan( const DRN::CDRNPlanSettings& plan, CORE::CString& reason );

    /** The child of a configuration that holds a plan. False, with the reason logged, when it cannot be read; 'plan' is then left as it was. True without the child */
    static bool LoadPlanSection( const CORE::CDataNode& config, const CORE::CString& name, DRN::CDRNPlanSettings& plan );

    /** Writes a plan as a child of a configuration */
    static bool SavePlanSection( CORE::CDataNode& config, const CORE::CString& name, const DRN::CDRNPlanSettings& plan );

    /**
     *  The settings as a configuration node: every member above by its name, the lists (capabilities, wantedContracts, optionalContracts, bulkContracts) as arrays or as comma
     *  separated text, lanDiscoveryFinder as the child "lanDiscoveryFinder", plan and bulkPlan as children of the form of DRN::CDRNPlanSettings. LoadConfig() refuses a key it does not know (logged) and leaves the settings as they were.
     */
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H ? */

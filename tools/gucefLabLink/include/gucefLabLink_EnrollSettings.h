/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_ENROLLSETTINGS_H
#define GUCEF_LABLINK_ENROLLSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The automatic enrollment of the update service (GUPPatchingService) of a machine at the fleet endpoint of the hub:
 *  an approved machine is given a one-time pairing code over its link to the lab endpoint and pairs the update service
 *  of its own machine with it, so nobody enters a code per PC (see the README of the tool, "Enrollment of the update
 *  service"). On unless switched off with --no-enroll.
 */
class CEnrollSettings
{
    public:

    // cluster (hub)
    bool grant;                                 /**< hand out pairing codes to approved machines; --no-enroll switches it off */
    GUCEF::UInt32 windowSeconds;                /**< the life of a code and of its pairing window */
    GUCEF::UInt32 reconcileIntervalMs;          /**< how often the enrolled devices are compared with the approvals: the device of a machine that is not approved any more is revoked */
    GUCEF::UInt32 maxQueued;                    /**< requests that wait for the main loop at most; more are answered with RESOURCE_EXHAUSTED */
    GUCEF::UInt32 busyRetrySeconds;             /**< what a machine is told to wait when another pairing window is open */

    // machine
    bool enabled;                               /**< ask the hub for a code and pair the update service; --no-enroll switches it off */
    GUCEF::CORE::CString serviceCommand;        /**< --patch-service: the program GUPPatchingService; the enrollment is only done while this file is there */
    GUCEF::CORE::CString serviceConfig;         /**< --patch-config: the settings file of the update service (its section Hub is kept up to date) */
    GUCEF::UInt32 checkIntervalSecs;            /**< how often an enrolled machine looks whether its update service is still paired */
    GUCEF::UInt32 retryMinSecs;                 /**< after a failure: the first wait */
    GUCEF::UInt32 retryMaxSecs;                 /**< the wait doubles up to this */
    GUCEF::UInt32 childTimeoutMs;               /**< the programs of the update service (status, pair) are ended after this */
    GUCEF::CORE::CString restartCommand;        /**< --patch-systemctl: run as "<command> restart <unit>" after a pairing, so the running service reads its settings (the address and key of the hub); empty: not */
    GUCEF::CORE::CString restartUnit;           /**< --patch-unit: the unit of the update service */

    CEnrollSettings( void )
        : grant( true )
        , windowSeconds( 120 )
        , reconcileIntervalMs( 5000 )
        , maxQueued( 64 )
        , busyRetrySeconds( 20 )
        , enabled( true )
        , serviceCommand( "/opt/gup-patching/current/bin/GUPPatchingService" )
        , serviceConfig( "/etc/gup-patching/GUPPatchingService.json" )
        , checkIntervalSecs( 600 )
        , retryMinSecs( 30 )
        , retryMaxSecs( 600 )
        , childTimeoutMs( 120000 )
        , restartCommand( "/usr/bin/systemctl" )
        , restartUnit( "gup-patching.service" )
    {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_ENROLLSETTINGS_H ? */

/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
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

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTDEVICECONTROL_H
#define GUCEF_DEVICECONTROL_TESTAPP_TESTDEVICECONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Milliseconds of the precision timer */
GUCEF::UInt64 DcTestNowInMs( void );

/** Waits on the test thread until the condition holds or the time is up; the work happens on other threads */
#define DC_WAIT_UNTIL( condition, timeoutInMs )                                     \
    {                                                                               \
        GUCEF::UInt64 dcWaitEnd_ = DcTestNowInMs() + (timeoutInMs);                \
        while ( !( condition ) && DcTestNowInMs() < dcWaitEnd_ )                    \
            GUCEF::MT::PrecisionDelay( 5 );                                         \
    }

/** Loads a plugin that was built next to the test application */
bool DcTestLoadPlugin( const GUCEF::CORE::CString& name );

/** The JSON codec, the sha1 codec of the web socket handshake and the Home Assistant plugin */
bool DcTestEnsurePlugins( void );

class CFakeHomeAssistant;

/**
 *  Adds a Home Assistant backend for the fake, with a token file of its own holding 'token' and short intervals
 *  (ping 300 ms, pong 500 ms, reconnect 100..400 ms, refresh 100 ms)
 */
bool DcTestAddHomeAssistantBackend( const CFakeHomeAssistant& fake          ,
                                    const GUCEF::CORE::CString& name        ,
                                    const GUCEF::CORE::CString& token       ,
                                    GUCEF::CORE::CString& error             );

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Commands, typed capabilities, the access policy and the watchdog, without a backend of a plugin */
void PerformDeviceControlCoreTests( void );

/** The Home Assistant backend against a fake Home Assistant */
void PerformHomeAssistantBackendTests( void );

/** The WiiM backend against fake WiiM streamers, and its devices next to those of a fake Home Assistant */
void PerformWiimBackendTests( void );

void PerformRussoundBackendTests( void );

/** The MCP tools over the registry, with the Home Assistant backend against a fake Home Assistant */
void PerformDeviceMcpToolsTests( void );

/** Checks a real Home Assistant. sendCommands switches its devices */
void PerformHomeAssistantLiveTests( const GUCEF::CORE::CString& url, const GUCEF::CORE::CString& tokenFile, bool sendCommands );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTDEVICECONTROL_H ? */

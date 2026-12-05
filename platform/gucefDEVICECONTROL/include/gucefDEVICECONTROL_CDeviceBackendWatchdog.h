/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H
#include "gucefDEVICECONTROL_CIDeviceBackend.h"
#define GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICEBACKEND_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Watches the heartbeats of the backends on a thread of its own. A backend whose thread made no progress for the
 *  stall time is told it is stalled (CIDeviceBackend::OnWatchdogVerdict()): its devices read as unavailable and its
 *  commands fail at once, so one stuck backend does not hold up callers. Told again once it moves.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceBackendWatchdog : public MT::CActiveObject
{
    public:

    static const UInt32 DefaultStallTimeInMs = 10000;

    CDeviceBackendWatchdog( void );

    virtual ~CDeviceBackendWatchdog();

    void SetStallTimeInMs( UInt32 stallTimeInMs );

    UInt32 GetStallTimeInMs( void ) const;

    /** How often it looks */
    void SetCheckIntervalInMs( UInt32 intervalInMs );

    void Watch( const CIDeviceBackendPtr& backend );

    void Unwatch( const CIDeviceBackendPtr& backend );

    void UnwatchAll( void );

    /** Looks at every backend once, on the calling thread */
    void CheckNow( void );

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

    struct SWatched
    {
        CIDeviceBackendPtr backend;
        bool stalled;
    };
    typedef std::vector< SWatched > TWatchedVector;

    TWatchedVector m_watched;
    UInt32 m_stallTimeInMs;
    UInt32 m_checkIntervalInMs;
    UInt64 m_lastCheckInMs;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDWATCHDOG_H ? */

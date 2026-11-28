/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CISERVICECONTROL_H
#define GUCEF_CORE_CISERVICECONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Control of the services of the operating system by name: the systemd units of Linux, the services of the
 *  Windows service control manager. The interface exists so that an application that stops and starts a service
 *  around an update can be tested with a fake and does not contain platform code.
 *
 *  All calls are synchronous on the calling thread and wait for the state they ask for; an application that must
 *  not wait calls them from a pool task.
 */
class GUCEF_CORE_PUBLIC_CPP CIServiceControl
{
    public:

    enum EServiceState
    {
        SERVICESTATE_UNKNOWN = 0    ,   /**< the state could not be determined */
        SERVICESTATE_NOT_INSTALLED  ,   /**< the system knows no service of that name */
        SERVICESTATE_STOPPED        ,
        SERVICESTATE_START_PENDING  ,
        SERVICESTATE_RUNNING        ,
        SERVICESTATE_STOP_PENDING   ,
        SERVICESTATE_PAUSED         ,
        SERVICESTATE_FAILED             /**< systemd: the unit ended in failure and is not running */
    };
    typedef enum EServiceState TServiceState;

    CIServiceControl( void );

    virtual ~CIServiceControl();

    /** The state of a service. False when it could not be determined (then 'state' is SERVICESTATE_UNKNOWN) */
    virtual bool GetState( const CString& serviceName, TServiceState& state ) = 0;

    /** The process id of the main process of a running service. False when it is not running or not known */
    virtual bool GetMainProcessId( const CString& serviceName, TProcessId& processId ) = 0;

    /**
     *  Starts a service and waits until it runs.
     *
     *  @param timeoutInMs  how long to wait for the running state
     *  @return true when the service runs when the call returns (also when it ran already)
     */
    virtual bool Start( const CString& serviceName, UInt32 timeoutInMs = 30000 ) = 0;

    /**
     *  Stops a service and waits until it has stopped.
     *
     *  @param timeoutInMs  how long to wait for the stopped state
     *  @return true when the service is stopped when the call returns (also when it was stopped or is not installed)
     */
    virtual bool Stop( const CString& serviceName, UInt32 timeoutInMs = 30000 ) = 0;

    /** Stops the service, then starts it. The time is the limit of each of the two steps */
    virtual bool Restart( const CString& serviceName, UInt32 timeoutInMs = 30000 );

    /** The name of a state as it appears in logs and settings */
    static const char* StateToString( TServiceState state );

    /**
     *  Whether a string can be a service name: letters, digits and the characters _ . @ : - with a first character that
     *  is not '-' (so it cannot be taken for an option), at most 256 characters
     */
    static bool IsValidServiceName( const CString& serviceName );

    private:

    CIServiceControl( const CIServiceControl& src );
    CIServiceControl& operator=( const CIServiceControl& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CISERVICECONTROL_H ? */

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

#ifndef GUCEF_CORE_CSYSTEMSERVICECONTROL_H
#define GUCEF_CORE_CSYSTEMSERVICECONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CISERVICECONTROL_H
#include "gucefCORE_CIServiceControl.h"
#define GUCEF_CORE_CISERVICECONTROL_H
#endif /* GUCEF_CORE_CISERVICECONTROL_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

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
 *  The services of the system this process runs on.
 *
 *  Linux: systemd, through the command line tool (systemctl by default), which needs no library and works for the
 *  system units (as root) and for the units of the user. macOS: launchd, through launchctl in the same way: a job is
 *  named by its label; the job has to be loaded in its domain (bootstrapped, which a plist in LaunchDaemons or
 *  LaunchAgents is at boot or log in): a job that is not loaded is "not installed". Windows: the service control
 *  manager. Other systems: every call fails with a warning in the log.
 *
 *  launchd keeps a job running when its definition says so (KeepAlive): Stop() of such a job ends the process, launchd
 *  starts it again and Stop() then waits for a state that does not come. Jobs that are updated by stopping them
 *  are defined without KeepAlive, or are stopped by unloading them, which this class does not do.
 */
class GUCEF_CORE_PUBLIC_CPP CSystemServiceControl : public CIServiceControl
{
    public:

    /** Linux and macOS: whose units are controlled */
    enum EScope
    {
        SCOPE_SYSTEM = 0    ,   /**< the units of the system (needs the rights of root to change them) */
        SCOPE_USER              /**< the units of the user manager of the user that runs this process */
    };
    typedef enum EScope TScope;

    /**
     *  Which tool the units are controlled with on a system that has a command line tool for it. The default follows the
     *  system: systemd on Linux and Android, launchd on macOS. Setting it lets the command of the other tool be run
     *  with a stand-in command, which is how the handling of the output of launchctl is tested on every system.
     */
    enum EFlavor
    {
        FLAVOR_AUTOMATIC = 0    ,   /**< the tool of the system this was built for */
        FLAVOR_SYSTEMD          ,
        FLAVOR_LAUNCHD
    };
    typedef enum EFlavor TFlavor;

    CSystemServiceControl( void );

    virtual ~CSystemServiceControl();

    /** Linux and macOS: the units of the system or of the user. The default is the system. systemd: the user manager; launchd: the graphical session of the user (gui/uid) */
    void SetScope( TScope scope );

    TScope GetScope( void ) const;

    /** Linux and macOS: the tool to control units with. Moves the default command along: "systemctl" or "launchctl" */
    void SetFlavor( TFlavor flavor );

    TFlavor GetFlavor( void ) const;

    /** Linux and macOS: the command that is run to control units, a name or a path. The default is "systemctl", on macOS "launchctl" */
    void SetControlCommand( const CString& command );

    const CString& GetControlCommand( void ) const;

    virtual bool GetState( const CString& serviceName, TServiceState& state ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetMainProcessId( const CString& serviceName, TProcessId& processId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Start( const CString& serviceName, UInt32 timeoutInMs = 30000 ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Stop( const CString& serviceName, UInt32 timeoutInMs = 30000 ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSystemServiceControl( const CSystemServiceControl& src );
    CSystemServiceControl& operator=( const CSystemServiceControl& src );

    bool QueryUnit( const CString& serviceName, TServiceState& state, TProcessId& processId );

    /** Whether the units are controlled with launchctl: as asked for, or the tool of the system */
    bool IsLaunchd( void ) const;

    /** The name of a job in its domain as launchctl takes it: system/label or gui/uid/label */
    CString MakeLaunchdTarget( const CString& serviceName ) const;

    bool WaitForState( const CString& serviceName, bool wantRunning, UInt32 timeoutInMs );

    /** Runs the control command with the arguments (the scope option is added) and collects what it writes; false when it could not be run or did not end in time */
    bool RunControlCommand( const CProcess::TStringVector& arguments, UInt32 timeoutInMs, CString& output, Int32& exitCode );

    private:

    TScope m_scope;
    TFlavor m_flavor;
    CString m_controlCommand;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CSYSTEMSERVICECONTROL_H ? */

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

#ifndef GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#define GUCEF_PRODMAN_CSELFUPDATEHELPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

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
 *  What a target of the kind "self update" hands its apply to: the helper process that replaces the update service
 *  while the service itself is out of the way.
 */
class GUCEF_PRODMAN_PUBLIC_CPP ISelfUpdateLauncher
{
    public:

    virtual ~ISelfUpdateLauncher() {}

    /**
     *  Starts the helper for the target. True when the helper runs on its own (it outlives the caller); the apply is
     *  the helper's from then on. False, with the reason, when it could not be started: nothing changed
     */
    virtual bool LaunchSelfUpdate( const CUpdateTargetSettings& target, CORE::CString& error ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  The self update of the update service (GUPPatchingService design section 6). The service cannot apply its own
 *  update: the apply stops it, and a process that stops itself does not get to switch the release and start the new
 *  one. So the apply is done by a helper, a mode of the same executable (the verb "apply-self-update"), that runs
 *  outside the service:
 *
 *  - Linux: a transient systemd unit made by "systemd-run --collect", which is not in the control group of the
 *    service, so stopping the service does not stop the helper. The launch command and its leading options are
 *    settings, so a test runs a stand-in.
 *  - Without a launch command (Windows, macOS, a system without systemd): the helper is started detached, a second
 *    process of its own session that survives the service.
 *
 *  The helper does not run from the files it replaces: when the running executable is below the install of the target,
 *  the tree it belongs to (the first directory below the install, "current" or a version directory) is copied to
 *  <install>/.patch/helper/<time>/ through the VFS and the helper runs from the copy, so a directory with a running
 *  executable in it can be renamed on every platform. Older copies are removed at the next launch.
 *
 *  What the helper does is the update of the target as the one-shot verb does it (stop, switch, start, health gate, and
 *  a rollback to the old release when the new service is not healthy), under the install lock (CInstallUpdateLock).
 *  The health of the new service is the health of the target's settings: a file, a process, or an HTTP endpoint of the
 *  new service.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CSelfUpdateHelper : public ISelfUpdateLauncher
{
    public:

    static const CORE::CString HelperDirName;       /**< ".patch/helper" */

    struct GUCEF_PRODMAN_PUBLIC_CPP SSettings
    {
        CORE::CString executablePath;               /**< the executable the helper is, a file system path; empty: the image of this process */
        CORE::CString::StringVector arguments;      /**< what follows the executable on the command line of the helper; the argument "{target}" is the id of the target */
        CORE::CString launchCommand;                /**< "systemd-run" for a helper outside the control group of the service; empty: start the helper directly, detached */
        CORE::CString::StringVector launchOptions;  /**< options of the launch command before the unit name, e.g. "--user" */
        CORE::CString unitNamePrefix;               /**< the transient unit gets <prefix>-<milliseconds>; default "gup-self-update" */
        bool copyToHelperDirectory;                 /**< run from a copy below the install (default true) */
        UInt32 launchTimeoutMs;                     /**< how long the launch command may take; default 30000 */
        UInt32 keepCopies;                          /**< helper copies kept besides the new one; default 1 */

        SSettings( void );
    };

    CSelfUpdateHelper( void );

    explicit CSelfUpdateHelper( const SSettings& settings );

    virtual ~CSelfUpdateHelper();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    virtual bool LaunchSelfUpdate( const CUpdateTargetSettings& target, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Copies the tree of the running executable below the install to the helper directory (the install is a VFS path,
     *  in a writeable mount). 'helperExecutable' is the executable to start: the copy, or the executable itself when it is
     *  not below the install or copying is off.
     */
    bool StageHelper( const CUpdateTargetSettings& target, CORE::CString& helperExecutable, CORE::CString& error );

    /** Removes the helper copies of the install but the newest 'keep' ones (names sort by time) */
    static void PruneHelperCopies( const CORE::CString& installRoot, UInt32 keep );

    /** The image path of this process, "" when the system does not tell it */
    static CORE::CString GetOwnExecutablePath( void );

    private:

    CSelfUpdateHelper( const CSelfUpdateHelper& src );
    CSelfUpdateHelper& operator=( const CSelfUpdateHelper& src );

    SSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSELFUPDATEHELPER_H ? */

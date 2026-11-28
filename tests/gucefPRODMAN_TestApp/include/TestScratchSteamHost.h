/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H
#define GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace StorePluginTest {

/**
 *  A Linux machine whose home directory is a scratch directory on the real file system: the files, the folders and their
 *  listings are the real ones (the same code that reads the machine reads them), what is made up is the operating system, the
 *  home directory, the environment and which process ids are running. A test writes the files of a Steam installation into the
 *  scratch directory.
 */
class CScratchSteamHostView : public GUCEF::AUTHPLUGIN::STEAM::CSystemSteamHostView
{
    public:

    GUCEF::CORE::CString home;
    GUCEF::CORE::CString::StringMap environment;
    GUCEF::UInt32 runningProcessId;                 /**< the one process id that is running, 0 for none */

    explicit CScratchSteamHostView( const GUCEF::CORE::CString& homeDirectory )
        : GUCEF::AUTHPLUGIN::STEAM::CSystemSteamHostView()
        , home( homeDirectory )
        , environment()
        , runningProcessId( 0 )
    {
    }

    virtual GUCEF::AUTHPLUGIN::STEAM::TSteamHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF::AUTHPLUGIN::STEAM::STEAMHOST_LINUX;
    }

    virtual GUCEF::CORE::CString GetHomeDirectory( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return home;
    }

    /** Only what the test set: the environment of the test program is not the environment of this machine */
    virtual GUCEF::CORE::CString GetEnvironmentValue( const GUCEF::CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CString::StringMap::const_iterator i = environment.find( name );
        return i != environment.end() ? (*i).second : GUCEF::CORE::CString::Empty;
    }

    virtual bool IsProcessRunning( GUCEF::UInt32 processId, const GUCEF::CORE::CString& nameHint ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0 != runningProcessId && runningProcessId == processId;
    }
};

}; /* namespace StorePluginTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H ? */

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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H
#define GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#include "pluginglueEPIC_CSystemEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace StorePluginTest {

/**
 *  A Windows machine whose home directory and %ProgramData% are scratch directories on the real file system: the files, the
 *  folders and their listings are the real ones (the same code that reads the machine reads them), what is made up is the
 *  operating system, the home directory, the environment and the command line of the process. A test writes the files of the
 *  launcher (LauncherInstalled.dat, the .egstore folder of an install) into the scratch directories.
 */
class CScratchEpicHostView : public GUCEF::PLUGINGLUE::EPIC::CSystemEpicHostView
{
    public:

    GUCEF::CORE::CString home;
    GUCEF::CORE::CString::StringMap environment;

    /** @param programData the directory that %ProgramData% is */
    CScratchEpicHostView( const GUCEF::CORE::CString& homeDirectory, const GUCEF::CORE::CString& programData )
        : GUCEF::PLUGINGLUE::EPIC::CSystemEpicHostView()
        , home( homeDirectory )
        , environment()
    {
        environment[ "ProgramData" ] = programData;
        SetCommandLine( GUCEF::CORE::CString::Empty );
    }

    virtual GUCEF::PLUGINGLUE::EPIC::TEpicHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF::PLUGINGLUE::EPIC::EPICHOST_WINDOWS;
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
};

}; /* namespace StorePluginTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H ? */

/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H
#include "pluginglueEPIC_CEpicInstalledApp.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_MACROS_H
#include "pluginglueEPIC_macros.h"
#define GUCEF_PLUGINGLUE_EPIC_MACROS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The apps in LauncherInstalled.dat, the file of the launcher that lists what is installed: json with a list
 *  "InstallationList" of entries, each with InstallLocation, AppName, NamespaceId, ItemId, ArtifactId and AppVersion
 *  (the file is [observed], see CEpicLauncherLocations). An entry without an AppName is skipped; text that is not json,
 *  has no list or is larger than MaxFileBytes gives no apps and is no error. Needs the json codec of the process.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicLauncherInstalled
{
    public:

    static const UInt32 MaxFileBytes = 4 * 1024 * 1024;
    static const UInt32 MaxApps = 4096;

    CEpicLauncherInstalled( void );

    ~CEpicLauncherInstalled();

    void Clear( void );

    /** Replaces the apps with those of the text. True when the text was json with an InstallationList (which may be empty) */
    bool Parse( const CORE::CString& text );

    /** Reads the file through the host view and parses it; false when the platform has no such file, it is not there or not parsable */
    bool Load( const IEpicHostView& view );

    const TEpicInstalledAppVector& GetApps( void ) const;

    /** The app with the AppName (not case sensitive); false when there is none */
    bool FindByAppName( const CORE::CString& appName, CEpicInstalledApp& app ) const;

    /** The app installed in the folder or a folder below it; false when there is none */
    bool FindByInstallLocation( const CORE::CString& folder, bool foldCase, CEpicInstalledApp& app ) const;

    private:

    CEpicLauncherInstalled( const CEpicLauncherInstalled& src );
    CEpicLauncherInstalled& operator=( const CEpicLauncherInstalled& src );

    private:

    TEpicInstalledAppVector m_apps;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H ? */

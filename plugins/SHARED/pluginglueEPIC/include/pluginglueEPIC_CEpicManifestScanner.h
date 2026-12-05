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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H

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
 *  Reads the .item manifests of the launcher (one json file per installed piece of content in the Manifests folder of the
 *  launcher data, see CEpicLauncherLocations) through the host view. A file that is not json, has no AppName or is larger
 *  than MaxFileBytes is skipped. Needs the json codec of the process.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicManifestScanner
{
    public:

    static const UInt32 MaxFileBytes = 1024 * 1024;
    static const UInt32 MaxManifests = 4096;

    explicit CEpicManifestScanner( const IEpicHostView* view = GUCEF_NULL );

    ~CEpicManifestScanner();

    void SetHostView( const IEpicHostView* view );

    /** The apps of all .item files; false when the platform has no manifests folder or it is not there */
    bool GetApps( TEpicInstalledAppVector& apps ) const;

    /** The manifest of the app with the AppName (not case sensitive), an app of its own preferred over an add on; false when none */
    bool FindByAppName( const CORE::CString& appName, CEpicInstalledApp& app ) const;

    /** The manifest of the app installed in the folder or below it, an app of its own preferred over an add on; false when none */
    bool FindByInstallLocation( const CORE::CString& folder, CEpicInstalledApp& app ) const;

    private:

    CEpicManifestScanner( const CEpicManifestScanner& src );
    CEpicManifestScanner& operator=( const CEpicManifestScanner& src );

    private:

    const IEpicHostView* m_view;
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

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H ? */

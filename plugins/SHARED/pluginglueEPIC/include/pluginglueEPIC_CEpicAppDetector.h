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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H
#include "pluginglueEPIC_CEpicAppStatus.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H ? */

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
 *  Puts the facts of the Epic detection together for one app: LauncherInstalled.dat (CEpicLauncherInstalled), the .item
 *  manifests (CEpicManifestScanner), the .egstore folder of the install (CEpicStoreFolder) and the arguments of the launcher
 *  (CEpicLaunchArguments). Everything goes through the host view; nothing is written, and nothing is logged.
 *
 *  Which app: the 'appName' given; without one the app the launcher started this process for (-epicapp); without that the app
 *  whose install location is the install root or a folder above it. An install folder with a .egstore folder that names
 *  another app than the one asked for is not that app.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicAppDetector
{
    public:

    explicit CEpicAppDetector( const IEpicHostView* view = GUCEF_NULL );

    ~CEpicAppDetector();

    void SetHostView( const IEpicHostView* view );

    /** 'installRoot' is the folder of the game, 'appName' the app asked for; either may be empty. True when the launcher knows the app on this machine or started this process */
    bool Detect( const CORE::CString& installRoot, const CORE::CString& appName, CEpicAppStatus& status ) const;

    private:

    CEpicAppDetector( const CEpicAppDetector& src );
    CEpicAppDetector& operator=( const CEpicAppDetector& src );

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

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H ? */

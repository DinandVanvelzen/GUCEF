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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H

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
 *  What the .egstore folder in the root of an install says. The launcher puts that folder in every game it installs. What is
 *  looked at (all [observed], none of it documented by Epic, see CEpicLauncherLocations for the source names):
 *      .egstore                   the folder itself: the install is the launcher's
 *      .egstore, the .manifest files   the manifest of the installed build (named by the hash of the build)
 *      .egstore, the .mancpn files     json with AppName, CatalogNamespace and CatalogItemId of the app: the identity of the install
 *      .egstore/Pending           files staged for an install or an update that is not finished
 *  The folder is looked for in the root only, never searched for. Needs the json codec of the process for the identity.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicStoreFolder
{
    public:

    static const UInt32 MaxIdentityFileBytes = 64 * 1024;

    bool present;                                       /**< the root has a .egstore folder */
    CORE::CString::StringVector manifestFiles;          /**< the names of the .manifest files */
    bool hasStagedFiles;                                /**< .egstore/Pending has something in it */
    bool hasIdentity;                                   /**< a .mancpn file named the app */
    CEpicInstalledApp identity;                         /**< what the .mancpn file says; source is EPICAPPSOURCE_STORE_FOLDER when there is an identity */

    CEpicStoreFolder( void );

    void Clear( void );

    /** Looks in the root of the install through the host view; true when it has a .egstore folder */
    bool Examine( const IEpicHostView& view, const CORE::CString& installRoot );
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

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H ? */

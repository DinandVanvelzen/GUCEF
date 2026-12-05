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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** Which file of the launcher told about an installed app */
enum EEpicAppSource
{
    EPICAPPSOURCE_NONE = 0              ,
    EPICAPPSOURCE_LAUNCHER_INSTALLED    ,   /**< LauncherInstalled.dat */
    EPICAPPSOURCE_ITEM_MANIFEST         ,   /**< a .item file of the launcher's Manifests folder */
    EPICAPPSOURCE_STORE_FOLDER              /**< the .egstore folder of the install */
};

typedef enum EEpicAppSource TEpicAppSource;

/**
 *  An app of the launcher as one of its files describes it. Every text comes out of a file that the user (or anything with
 *  the right to write there) can change: control characters are removed and the length is limited, so the values are safe to show.
 *  Nothing here is an entitlement or an identity.
 *
 *  The member names of the files (sources and the status of each are in the header of CEpicLauncherLocations):
 *      LauncherInstalled.dat, one entry of InstallationList:  InstallLocation, AppName, NamespaceId, ItemId, ArtifactId, AppVersion
 *      .item manifest:  InstallLocation, AppName, CatalogNamespace, CatalogItemId, DisplayName, AppVersionString, LaunchExecutable,
 *                       MainGameAppName, bIsIncompleteInstall, bNeedsValidation
 *      .mancpn of .egstore:  AppName, CatalogNamespace, CatalogItemId
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicInstalledApp
{
    public:

    static const UInt32 MaxTextBytes = 1024;

    CORE::CString installLocation;      /**< the folder the app is installed in, as the file spells it */
    CORE::CString appName;              /**< the id of the app in the launcher (the AppName; the launcher passes it as -epicapp) */
    CORE::CString mainGameAppName;      /**< for a piece of content of another app (an add on) the AppName of that app; empty for an app of its own */
    CORE::CString namespaceId;          /**< the catalog namespace */
    CORE::CString itemId;               /**< the catalog item */
    CORE::CString artifactId;           /**< LauncherInstalled.dat only */
    CORE::CString displayName;          /**< item manifests only */
    CORE::CString version;
    CORE::CString launchExecutable;     /**< item manifests only, relative to the install location */
    bool incompleteInstall;             /**< item manifests: bIsIncompleteInstall */
    bool needsValidation;               /**< item manifests: bNeedsValidation */
    TEpicAppSource source;

    CEpicInstalledApp( void );

    void Clear( void );

    /** One entry of the InstallationList of LauncherInstalled.dat; false when it has no AppName */
    bool ReadInstallationEntry( const CORE::CDataNode& entry );

    /** The text of an .item manifest; false when it is not json or has no AppName */
    bool ReadItemManifest( const CORE::CString& text );

    /** The text of a .mancpn file of the store folder; false when it is not json or has no AppName */
    bool ReadStoreFolderIdentity( const CORE::CString& text );
};

typedef GUCEF::vector< CEpicInstalledApp > TEpicInstalledAppVector;


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICINSTALLEDAPP_H ? */

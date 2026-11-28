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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#include "pluginglueEPIC_EpicJson.h"
#define GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#endif /* GUCEF_PLUGINGLUE_EPIC_EPICJSON_H ? */

#include "pluginglueEPIC_CEpicInstalledApp.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CEpicInstalledApp::MaxTextBytes;

/** The largest item manifest and store folder file that is read */
static const UInt32 MaxManifestBytes = 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicInstalledApp::CEpicInstalledApp( void )
    : installLocation()
    , appName()
    , mainGameAppName()
    , namespaceId()
    , itemId()
    , artifactId()
    , displayName()
    , version()
    , launchExecutable()
    , incompleteInstall( false )
    , needsValidation( false )
    , source( EPICAPPSOURCE_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicInstalledApp::Clear( void )
{GUCEF_TRACE;

    installLocation.Clear();
    appName.Clear();
    mainGameAppName.Clear();
    namespaceId.Clear();
    itemId.Clear();
    artifactId.Clear();
    displayName.Clear();
    version.Clear();
    launchExecutable.Clear();
    incompleteInstall = false;
    needsValidation = false;
    source = EPICAPPSOURCE_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CEpicInstalledApp::ReadInstallationEntry( const CORE::CDataNode& entry )
{GUCEF_TRACE;

    Clear();
    appName = GetJsonText( entry, "AppName", MaxTextBytes );
    if ( appName.IsNULLOrEmpty() )
        return false;
    installLocation = GetJsonText( entry, "InstallLocation", MaxTextBytes );
    namespaceId = GetJsonText( entry, "NamespaceId", MaxTextBytes );
    itemId = GetJsonText( entry, "ItemId", MaxTextBytes );
    artifactId = GetJsonText( entry, "ArtifactId", MaxTextBytes );
    version = GetJsonText( entry, "AppVersion", MaxTextBytes );
    source = EPICAPPSOURCE_LAUNCHER_INSTALLED;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicInstalledApp::ReadItemManifest( const CORE::CString& text )
{GUCEF_TRACE;

    Clear();
    CORE::CDataNode root;
    if ( !ParseJsonText( text, MaxManifestBytes, root ) )
        return false;
    const CORE::CDataNode* node = FindNodeWithMember( root, "AppName" );
    if ( GUCEF_NULL == node )
        return false;

    appName = GetJsonText( *node, "AppName", MaxTextBytes );
    if ( appName.IsNULLOrEmpty() )
        return false;
    installLocation = GetJsonText( *node, "InstallLocation", MaxTextBytes );
    mainGameAppName = GetJsonText( *node, "MainGameAppName", MaxTextBytes );
    namespaceId = GetJsonText( *node, "CatalogNamespace", MaxTextBytes );
    itemId = GetJsonText( *node, "CatalogItemId", MaxTextBytes );
    displayName = GetJsonText( *node, "DisplayName", MaxTextBytes );
    version = GetJsonText( *node, "AppVersionString", MaxTextBytes );
    launchExecutable = GetJsonText( *node, "LaunchExecutable", MaxTextBytes );
    incompleteInstall = GetJsonBool( *node, "bIsIncompleteInstall", false );
    needsValidation = GetJsonBool( *node, "bNeedsValidation", false );
    source = EPICAPPSOURCE_ITEM_MANIFEST;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicInstalledApp::ReadStoreFolderIdentity( const CORE::CString& text )
{GUCEF_TRACE;

    Clear();
    CORE::CDataNode root;
    if ( !ParseJsonText( text, MaxManifestBytes, root ) )
        return false;
    const CORE::CDataNode* node = FindNodeWithMember( root, "AppName" );
    if ( GUCEF_NULL == node )
        return false;

    appName = GetJsonText( *node, "AppName", MaxTextBytes );
    if ( appName.IsNULLOrEmpty() )
        return false;
    namespaceId = GetJsonText( *node, "CatalogNamespace", MaxTextBytes );
    itemId = GetJsonText( *node, "CatalogItemId", MaxTextBytes );
    source = EPICAPPSOURCE_STORE_FOLDER;
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

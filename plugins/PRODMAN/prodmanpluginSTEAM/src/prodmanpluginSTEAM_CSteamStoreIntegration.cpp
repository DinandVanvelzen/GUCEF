/*
 *  prodmanpluginSTEAM: gucefPRODMAN plugin: the store integration of Steam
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H
#include "pluginglueSTEAM_CSteamAppDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#include "pluginglueSTEAM_CSteamLocalDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H
#include "prodmanpluginSTEAM_CSteamContextHostView.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H ? */

#include "prodmanpluginSTEAM_CSteamStoreIntegration.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The host of the pages of the Steam store (UNVERIFIED: the owner checks it in the Steamworks partner portal) */
static const char* SteamStoreHost = "store.steampowered.com";

/*-------------------------------------------------------------------------*/

/** Whether the folder of the app is the install root or a folder above it (separators of either kind, no case on the platforms that have none) */
static bool
IsFolderOfInstall( const AUTHPLUGIN::STEAM::ISteamHostView& view, const CORE::CString& appFolder, const CORE::CString& installRoot )
{GUCEF_TRACE;

    if ( appFolder.IsNULLOrEmpty() || installRoot.IsNULLOrEmpty() )
        return false;

    const bool foldCase = AUTHPLUGIN::STEAM::STEAMHOST_LINUX != view.GetPlatform();
    const CORE::CString app = AUTHPLUGIN::STEAM::NormalizeFolder( appFolder, foldCase );
    const CORE::CString root = AUTHPLUGIN::STEAM::NormalizeFolder( installRoot, foldCase );
    const size_t appBytes = strlen( app.C_String() );
    const char* rootChars = root.C_String();
    return strlen( rootChars ) >= appBytes && 0 == strncmp( rootChars, app.C_String(), appBytes ) && ( '\0' == rootChars[ appBytes ] || '/' == rootChars[ appBytes ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CSteamStoreIntegration::StoreIdText( void )
{GUCEF_TRACE;

    return "steam";
}

/*-------------------------------------------------------------------------*/

CSteamStoreIntegration::CSteamStoreIntegration( const AUTHPLUGIN::STEAM::ISteamHostView* view )
    : PRODMAN::CIStoreIntegration()
    , m_storeId( StoreIdText() )
    , m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &AUTHPLUGIN::STEAM::CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CSteamStoreIntegration::~CSteamStoreIntegration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamStoreIntegration::SetHostView( const AUTHPLUGIN::STEAM::ISteamHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &AUTHPLUGIN::STEAM::CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

const AUTHPLUGIN::STEAM::ISteamHostView&
CSteamStoreIntegration::GetHostView( void ) const
{GUCEF_TRACE;

    return *m_view;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSteamStoreIntegration::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::ParseApplicationId( const CORE::CString& text, UInt32& applicationId )
{GUCEF_TRACE;

    applicationId = 0;
    UInt64 value = 0;
    if ( !AUTHPLUGIN::STEAM::ParseDecimal( text, value ) || 0 == value || value > 0xFFFFFFFFULL )
        return false;
    applicationId = (UInt32) value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSteamStoreIntegration::MakeRunUri( UInt32 applicationId )
{GUCEF_TRACE;

    return "steam://rungameid/" + CORE::UInt32ToString( applicationId );
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::IsSteamStorePage( const CORE::CString& address )
{GUCEF_TRACE;

    if ( address.IsNULLOrEmpty() )
        return false;

    // what no address of a store page has, and what makes parsers disagree about where the host is
    const unsigned char* chars = reinterpret_cast< const unsigned char* >( address.C_String() );
    for ( ; '\0' != *chars; ++chars )
        if ( *chars <= 0x20 || 0x7F == *chars || '\\' == *chars )
            return false;

    CORE::CUri uri( address );
    if ( uri.GetScheme().Lowercase() != "https" )
        return false;
    if ( !uri.GetAuthorityUsername().IsNULLOrEmpty() || !uri.GetAuthorityPassword().IsNULLOrEmpty() )
        return false;
    if ( !uri.GetAuthorityPort().IsNULLOrEmpty() && uri.GetAuthorityPort() != "443" )
        return false;
    return uri.GetAuthorityHost().Lowercase() == SteamStoreHost;
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::Detect( const PRODMAN::CProductDefinition& product ,
                                const PRODMAN::CStoreInstallContext& install ,
                                PRODMAN::CStoreDetection& result             )
{GUCEF_TRACE;

    result = PRODMAN::CStoreDetection();
    result.SetStoreId( m_storeId );

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    if ( GUCEF_NULL == entry )
    {
        result.SetDetail( "the catalogue does not list \"" + product.GetId() + "\" for Steam" );
        return false;
    }
    UInt32 applicationId = 0;
    if ( !ParseApplicationId( entry->GetApplicationId(), applicationId ) )
    {
        result.SetDetail( "the application id of \"" + product.GetId() + "\" at Steam is not a Steam application id (digits)" );
        return false;
    }
    result.SetApplicationId( entry->GetApplicationId() );
    if ( install.GetNativeInstallRoot().IsNULLOrEmpty() )
    {
        result.SetDetail( "the install of \"" + product.GetId() + "\" has no directory on the file system that Steam can be asked about" );
        return false;
    }

    // what Steam knows of the app, as the detection of the glue library sees it, with the environment the context describes
    CSteamContextHostView view( *m_view, install );
    AUTHPLUGIN::STEAM::CSteamAppDetector detector( &view );
    AUTHPLUGIN::STEAM::CSteamAppStatus status;
    detector.Detect( applicationId, install.GetNativeInstallRoot(), status );
    result.SetStartedByStore( status.launchedBySteam );

    // A manifest of the app in a library of the client at this install root. A folder that Steam has under its control is
    // Steam's whatever state the app is in (also while it repairs or updates), so the state does not matter, only that the
    // app is not uninstalled. Without a manifest only a program that Steam started for this very app (SteamAppId) says so.
    bool owned = false;
    if ( !status.libraryFolder.IsNULLOrEmpty() )
    {
        owned = AUTHPLUGIN::STEAM::STEAMAPPSTATE_NOT_INSTALLED != status.state && IsFolderOfInstall( view, status.installPath, install.GetNativeInstallRoot() );
        if ( owned )
            result.SetDetail( "the install root is the folder of Steam application " + entry->GetApplicationId() + " in the Steam library " + status.libraryFolder );
        else
            result.SetDetail( "Steam has application " + entry->GetApplicationId() + " in the Steam library " + status.libraryFolder + ", in a folder that is not this install root" );
    }
    else
    if ( status.installed && status.running )
    {
        owned = true;
        result.SetDetail( "Steam started this program for application " + entry->GetApplicationId() + ", which is installed where it runs" );
    }
    else
        result.SetDetail( "Steam has no record of application " + entry->GetApplicationId() + " at this install root" );

    result.SetManaged( owned );
    if ( owned )
    {
        CORE::CString::StringVector components;
        GetOwnedComponents( product, components );
        result.SetOwnedComponents( components );
    }
    return owned;
}

/*-------------------------------------------------------------------------*/

void
CSteamStoreIntegration::GetOwnedComponents( const PRODMAN::CProductDefinition& product, CORE::CString::StringVector& components ) const
{GUCEF_TRACE;

    components.clear();
    if ( GUCEF_NULL != product.FindStore( m_storeId ) )
        product.GetStoreOwnedComponentNames( components );
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::GetLaunchPlan( const PRODMAN::CProductDefinition& product ,
                                       const PRODMAN::CStoreInstallContext& install ,
                                       const PRODMAN::CStoreDetection& detection    ,
                                       PRODMAN::CStoreLaunchPlan& plan              )
{GUCEF_TRACE;

    plan = PRODMAN::CStoreLaunchPlan();

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    UInt32 applicationId = 0;
    if ( GUCEF_NULL == entry || !ParseApplicationId( entry->GetApplicationId(), applicationId ) )
    {
        plan.SetDetail( "the catalogue has no Steam application id for \"" + product.GetId() + "\"" );
        return false;
    }
    if ( !detection.GetManaged() )
    {
        plan.SetDetail( "Steam does not own the install of \"" + product.GetId() + "\"" );
        return false;
    }

    if ( detection.GetStartedByStore() )
    {
        // Steam started the launcher: the product is a child of it, with what Steam gave this program, so the overlay, the
        // entitlement checks and the arguments reach it unchanged
        plan.SetKind( PRODMAN::CStoreLaunchPlan::KindChildProcess );
        plan.SetArguments( install.GetArguments() );
        CORE::CString::StringMap environment;
        CORE::CString value;
        if ( install.GetEnvironmentValue( "SteamAppId", value ) )
            environment[ "SteamAppId" ] = value;
        if ( install.GetEnvironmentValue( "SteamGameId", value ) )
            environment[ "SteamGameId" ] = value;
        plan.SetEnvironment( environment );
        plan.SetDetail( "Steam started the launcher: the product starts as a child process with the arguments and the environment of Steam passed on unchanged" );
        return true;
    }

    plan.SetKind( PRODMAN::CStoreLaunchPlan::KindStoreUri );
    plan.SetUri( MakeRunUri( applicationId ) );
    plan.SetDetail( "the player started the launcher alone: the product starts through Steam" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::GetStoreInfo( PRODMAN::CStoreInfo& info )
{GUCEF_TRACE;

    info = PRODMAN::CStoreInfo();
    info.SetStoreId( m_storeId );
    info.SetDisplayName( "Steam" );

    AUTHPLUGIN::STEAM::CSteamLocalDetector detector( m_view );
    AUTHPLUGIN::STEAM::CSteamLocalInfo client;
    detector.Detect( client );
    info.SetAvailable( client.installed );
    info.SetRunning( client.installed && client.running );
    if ( !client.installed )
    {
        info.SetDetail( "no Steam client was found on this machine" );
        return false;
    }
    if ( client.hasUser )
    {
        // a hint from the files of the client, for display: not an identity, not a login
        info.SetUserName( client.user.personaName.IsNULLOrEmpty() ? client.user.accountName : client.user.personaName );
    }
    info.SetDetail( client.running ? "the Steam client is running" : "the Steam client is installed and not running" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::GetPurchaseAction( const PRODMAN::CProductDefinition& product ,
                                           PRODMAN::CStorePurchaseAction& action      )
{GUCEF_TRACE;

    action = PRODMAN::CStorePurchaseAction();
    action.SetStoreId( m_storeId );

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    if ( GUCEF_NULL == entry )
        action.SetDetail( "the product is not sold on Steam" );
    else
    if ( !product.GetEntitlement().GetPurchasable() )
        action.SetDetail( "the publisher offers no purchase of this product" );
    else
    if ( !IsSteamStorePage( entry->GetPageUrl() ) )
        action.SetDetail( "the catalogue has no page of the Steam store for this product; a page of anything else is never offered" );
    else
    {
        action.SetPurchasable( true );
        action.SetDetail( "opens the page of the Steam store where the product is sold" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteamStoreIntegration::BeginPurchase( const PRODMAN::CProductDefinition& product ,
                                       CORE::CString& openUri                     ,
                                       CORE::CString& error                       )
{GUCEF_TRACE;

    openUri.Clear();
    PRODMAN::CStorePurchaseAction action;
    GetPurchaseAction( product, action );
    if ( !action.GetPurchasable() )
    {
        error = "the product \"" + product.GetId() + "\" cannot be bought on Steam: " + action.GetDetail();
        return false;
    }
    openUri = product.FindStore( m_storeId )->GetPageUrl();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

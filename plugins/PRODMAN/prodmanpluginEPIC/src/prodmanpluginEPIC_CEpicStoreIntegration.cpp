/*
 *  prodmanpluginEPIC: gucefPRODMAN plugin: the store integration of the Epic Games launcher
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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#include "pluginglueEPIC_CSystemEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H
#include "pluginglueEPIC_CEpicAppDetector.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICAPPDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#include "pluginglueEPIC_CEpicLaunchArguments.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H
#include "pluginglueEPIC_CEpicLauncherLocations.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H
#include "prodmanpluginEPIC_CEpicContextHostView.h"
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H ? */

#include "prodmanpluginEPIC_CEpicStoreIntegration.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The hosts of the pages of the Epic store (UNVERIFIED: the owner checks them in the Epic partner portal) */
static const char* EpicStoreHost = "store.epicgames.com";
static const char* EpicSiteHost = "www.epicgames.com";
static const char* EpicSiteStorePath = "/store";

/** The marker of the AppName in a launch URI template */
static const char* AppPlaceholder = "{app}";

/*-------------------------------------------------------------------------*/

/** Whether the folder of the app is the install root or a folder above it (separators of either kind, no case on the platforms that have none) */
static bool
IsFolderOfInstall( const PLUGINGLUE::EPIC::IEpicHostView& view, const CORE::CString& appFolder, const CORE::CString& installRoot )
{GUCEF_TRACE;

    if ( appFolder.IsNULLOrEmpty() || installRoot.IsNULLOrEmpty() )
        return false;

    const bool foldCase = PLUGINGLUE::EPIC::EPICHOST_LINUX != view.GetPlatform();
    const CORE::CString app = PLUGINGLUE::EPIC::NormalizeFolder( appFolder, foldCase );
    const CORE::CString root = PLUGINGLUE::EPIC::NormalizeFolder( installRoot, foldCase );
    const size_t appBytes = strlen( app.C_String() );
    const char* rootChars = root.C_String();
    return strlen( rootChars ) >= appBytes && 0 == strncmp( rootChars, app.C_String(), appBytes ) && ( '\0' == rootChars[ appBytes ] || '/' == rootChars[ appBytes ] );
}

/*-------------------------------------------------------------------------*/

/** Whether the address is plain: no blank, control character or backslash, which make parsers disagree about where the host is */
static bool
IsPlainAddress( const CORE::CString& address )
{GUCEF_TRACE;

    if ( address.IsNULLOrEmpty() )
        return false;
    const unsigned char* chars = reinterpret_cast< const unsigned char* >( address.C_String() );
    for ( ; '\0' != *chars; ++chars )
        if ( *chars <= 0x20 || 0x7F == *chars || '\\' == *chars )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CEpicStoreIntegration::StoreIdText( void )
{GUCEF_TRACE;

    return "epic";
}

/*-------------------------------------------------------------------------*/

const char*
CEpicStoreIntegration::DefaultLaunchUriTemplate( void )
{GUCEF_TRACE;

    return "com.epicgames.launcher://apps/{app}?action=launch&silent=true";
}

/*-------------------------------------------------------------------------*/

CEpicStoreIntegration::CEpicStoreIntegration( const PLUGINGLUE::EPIC::IEpicHostView* view )
    : PRODMAN::CIStoreIntegration()
    , m_storeId( StoreIdText() )
    , m_launchUriTemplate( DefaultLaunchUriTemplate() )
    , m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &PLUGINGLUE::EPIC::CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CEpicStoreIntegration::~CEpicStoreIntegration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicStoreIntegration::SetHostView( const PLUGINGLUE::EPIC::IEpicHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &PLUGINGLUE::EPIC::CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::EPIC::IEpicHostView&
CEpicStoreIntegration::GetHostView( void ) const
{GUCEF_TRACE;

    return *m_view;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::SetLaunchUriTemplate( const CORE::CString& launchUriTemplate )
{GUCEF_TRACE;

    if ( !launchUriTemplate.IsNULLOrEmpty() )
    {
        // a scheme, the AppName once, and nothing a parser could read differently
        CORE::CString probe;
        if ( !MakeLaunchUri( launchUriTemplate, "App", probe ) || !IsPlainAddress( launchUriTemplate ) )
            return false;
        const CORE::CUri uri( probe );
        if ( uri.GetScheme().IsNULLOrEmpty() )
            return false;
    }
    m_launchUriTemplate = launchUriTemplate;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEpicStoreIntegration::GetLaunchUriTemplate( void ) const
{GUCEF_TRACE;

    return m_launchUriTemplate;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEpicStoreIntegration::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::IsUsableAppName( const CORE::CString& appName )
{GUCEF_TRACE;

    if ( appName.IsNULLOrEmpty() )
        return false;
    const char* chars = appName.C_String();
    const size_t bytes = strlen( chars );
    if ( bytes > 128 )
        return false;
    for ( size_t i=0; i<bytes; ++i )
    {
        const char c = chars[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c;
        if ( !plain )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::MakeLaunchUri( const CORE::CString& launchUriTemplate, const CORE::CString& appName, CORE::CString& launchUri )
{GUCEF_TRACE;

    launchUri.Clear();
    if ( launchUriTemplate.IsNULLOrEmpty() || !IsUsableAppName( appName ) )
        return false;

    const char* text = launchUriTemplate.C_String();
    const char* marker = strstr( text, AppPlaceholder );
    const size_t markerBytes = strlen( AppPlaceholder );
    if ( GUCEF_NULL == marker || GUCEF_NULL != strstr( marker + markerBytes, AppPlaceholder ) )
        return false;

    launchUri = CORE::CString( text, (UInt32) ( marker - text ) ) + appName + CORE::CString( marker + markerBytes );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::IsEpicStorePage( const CORE::CString& address )
{GUCEF_TRACE;

    if ( !IsPlainAddress( address ) )
        return false;

    CORE::CUri uri( address );
    if ( uri.GetScheme().Lowercase() != "https" )
        return false;
    if ( !uri.GetAuthorityUsername().IsNULLOrEmpty() || !uri.GetAuthorityPassword().IsNULLOrEmpty() )
        return false;
    if ( !uri.GetAuthorityPort().IsNULLOrEmpty() && uri.GetAuthorityPort() != "443" )
        return false;

    const CORE::CString host = uri.GetAuthorityHost().Lowercase();
    if ( host == EpicStoreHost )
        return true;
    if ( host == EpicSiteHost )
    {
        // the store has lived below /store of the site: that part of the site only
        // (the path of a parsed address may or may not carry its first separator)
        const CORE::CString& path = uri.GetPath();
        const char* pathChars = path.C_String() + ( '/' == path.C_String()[ 0 ] ? 1 : 0 );
        const size_t bytes = strlen( EpicSiteStorePath ) - 1;
        return 0 == strncmp( pathChars, EpicSiteStorePath + 1, bytes ) && ( '\0' == pathChars[ bytes ] || '/' == pathChars[ bytes ] );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::Detect( const PRODMAN::CProductDefinition& product ,
                               const PRODMAN::CStoreInstallContext& install ,
                               PRODMAN::CStoreDetection& result             )
{GUCEF_TRACE;

    result = PRODMAN::CStoreDetection();
    result.SetStoreId( m_storeId );

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    if ( GUCEF_NULL == entry )
    {
        result.SetDetail( "the catalogue does not list \"" + product.GetId() + "\" for the Epic Games launcher" );
        return false;
    }
    const CORE::CString& appName = entry->GetApplicationId();
    if ( !IsUsableAppName( appName ) )
    {
        result.SetDetail( "the application id of \"" + product.GetId() + "\" at Epic is not an AppName of the launcher (letters, digits, '.', '_', '-')" );
        return false;
    }
    result.SetApplicationId( appName );
    if ( install.GetNativeInstallRoot().IsNULLOrEmpty() )
    {
        result.SetDetail( "the install of \"" + product.GetId() + "\" has no directory on the file system that the Epic launcher can be asked about" );
        return false;
    }

    // what the launcher knows of the app, as the detection of the glue library sees it, with the arguments the context describes
    CEpicContextHostView view( *m_view, install );
    PLUGINGLUE::EPIC::CEpicAppDetector detector( &view );
    PLUGINGLUE::EPIC::CEpicAppStatus status;
    detector.Detect( install.GetNativeInstallRoot(), appName, status );
    result.SetStartedByStore( status.launchedByLauncher );

    // The folder of an app of the launcher is the launcher's whatever state the install is in (also incomplete, or with staged
    // files): only an app that is not installed at all is nothing. A folder that names another app is not this app.
    const bool sameApp = status.appId.IsNULLOrEmpty() || PLUGINGLUE::EPIC::EqualsNoCase( status.appId, appName );
    const bool owned = PLUGINGLUE::EPIC::EPICAPPSTATE_NOT_INSTALLED != status.state && sameApp &&
                       IsFolderOfInstall( view, status.installPath, install.GetNativeInstallRoot() );
    if ( owned )
        result.SetDetail( "the Epic launcher has this install root as the folder of the app \"" + appName + "\"" );
    else
    if ( PLUGINGLUE::EPIC::EPICAPPSTATE_NOT_INSTALLED == status.state )
        result.SetDetail( "the Epic launcher has no record of the app \"" + appName + "\" at this install root" );
    else
        result.SetDetail( "the Epic launcher has the app \"" + appName + "\" or another app in a folder that is not this install root" );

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
CEpicStoreIntegration::GetOwnedComponents( const PRODMAN::CProductDefinition& product, CORE::CString::StringVector& components ) const
{GUCEF_TRACE;

    components.clear();
    if ( GUCEF_NULL != product.FindStore( m_storeId ) )
        product.GetStoreOwnedComponentNames( components );
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::GetLaunchPlan( const PRODMAN::CProductDefinition& product ,
                                      const PRODMAN::CStoreInstallContext& install ,
                                      const PRODMAN::CStoreDetection& detection    ,
                                      PRODMAN::CStoreLaunchPlan& plan              )
{GUCEF_TRACE;

    plan = PRODMAN::CStoreLaunchPlan();

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    if ( GUCEF_NULL == entry || !IsUsableAppName( entry->GetApplicationId() ) )
    {
        plan.SetDetail( "the catalogue has no AppName of the Epic launcher for \"" + product.GetId() + "\"" );
        return false;
    }
    if ( !detection.GetManaged() )
    {
        plan.SetDetail( "the Epic launcher does not own the install of \"" + product.GetId() + "\"" );
        return false;
    }

    if ( detection.GetStartedByStore() )
    {
        // The launcher started this program: the product is a child of it and gets the arguments of the launcher, the exchange
        // code included, exactly as they came. They are in the arguments of the plan and nowhere in a text.
        plan.SetKind( PRODMAN::CStoreLaunchPlan::KindChildProcess );
        plan.SetArguments( install.GetArguments() );
        plan.SetDetail( "the Epic launcher started the launcher: the product starts as a child process with the arguments of the Epic launcher passed on unchanged" );
        return true;
    }

    CORE::CString launchUri;
    if ( m_launchUriTemplate.IsNULLOrEmpty() )
    {
        plan.SetDetail( "no launch URI of the Epic launcher is configured, so the product cannot be started through it" );
        return false;
    }
    if ( !MakeLaunchUri( m_launchUriTemplate, entry->GetApplicationId(), launchUri ) )
    {
        plan.SetDetail( "the launch URI of the Epic launcher cannot be made for \"" + product.GetId() + "\"" );
        return false;
    }
    plan.SetKind( PRODMAN::CStoreLaunchPlan::KindStoreUri );
    plan.SetUri( launchUri );
    plan.SetDetail( "the player started the launcher alone: the product starts through the Epic launcher" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::GetStoreInfo( PRODMAN::CStoreInfo& info )
{GUCEF_TRACE;

    info = PRODMAN::CStoreInfo();
    info.SetStoreId( m_storeId );
    info.SetDisplayName( "Epic Games" );

    // the launcher has been used on this machine when it left its list of installs
    PLUGINGLUE::EPIC::CEpicLauncherLocations locations( m_view );
    CORE::CString listPath;
    const bool available = locations.GetLauncherInstalledPath( listPath ) && m_view->FileExists( listPath );
    info.SetAvailable( available );

    // whether the launcher runs is known only when it started this program; and the user is the one it names then
    PLUGINGLUE::EPIC::CEpicLaunchArguments arguments;
    {
        CORE::CString commandLine = m_view->GetCommandLineText();
        arguments.Parse( commandLine );
        CORE::SecureWipeString( commandLine );
    }
    const bool started = arguments.IsLaunchedByEpic();
    info.SetRunning( started );
    if ( !arguments.userName.IsNULLOrEmpty() )
        info.SetUserName( arguments.userName );

    if ( !available && !started )
    {
        info.SetDetail( "no Epic Games launcher was found on this machine" );
        return false;
    }
    info.SetDetail( started ? "the Epic Games launcher started this program" : "the Epic Games launcher is installed; whether it runs is not known" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::GetPurchaseAction( const PRODMAN::CProductDefinition& product ,
                                          PRODMAN::CStorePurchaseAction& action      )
{GUCEF_TRACE;

    action = PRODMAN::CStorePurchaseAction();
    action.SetStoreId( m_storeId );

    const PRODMAN::CProductStoreEntry* entry = product.FindStore( m_storeId );
    if ( GUCEF_NULL == entry )
        action.SetDetail( "the product is not sold on the Epic store" );
    else
    if ( !product.GetEntitlement().GetPurchasable() )
        action.SetDetail( "the publisher offers no purchase of this product" );
    else
    if ( !IsEpicStorePage( entry->GetPageUrl() ) )
        action.SetDetail( "the catalogue has no page of the Epic store for this product; a page of anything else is never offered" );
    else
    {
        action.SetPurchasable( true );
        action.SetDetail( "opens the page of the Epic store where the product is sold" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreIntegration::BeginPurchase( const PRODMAN::CProductDefinition& product ,
                                      CORE::CString& openUri                     ,
                                      CORE::CString& error                       )
{GUCEF_TRACE;

    openUri.Clear();
    PRODMAN::CStorePurchaseAction action;
    GetPurchaseAction( product, action );
    if ( !action.GetPurchasable() )
    {
        error = "the product \"" + product.GetId() + "\" cannot be bought on the Epic store: " + action.GetDetail();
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

}; /* namespace EPIC */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

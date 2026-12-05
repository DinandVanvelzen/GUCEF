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

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CISTOREINTEGRATION_H
#include "gucefPRODMAN_CIStoreIntegration.h"
#define GUCEF_PRODMAN_CISTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CISTOREINTEGRATION_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#include "prodmanpluginEPIC_macros.h"
#define GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The store integration "epic" of gucefPRODMAN (design section 4): a mapping of the generic CIStoreIntegration onto the
 *  detection of the Epic Games launcher of pluginglueEPIC. It holds no Epic logic of its own: where the files of the launcher
 *  are, how they are read and how the launch arguments are split is the business of CEpicAppDetector and its parts; this class
 *  asks them, through a host view of the machine (the system view, or a made up one in a test), and translates the answer.
 *
 *  What each member does:
 *  - Detect(): the catalogue lists the product for the store "epic" under the AppName of the launcher. The launcher owns the
 *    install when CEpicAppDetector finds that app, it is not "not installed" (also an incomplete install or one with staged
 *    files is the launcher's folder: nothing in it may be written) and its folder is the install root or is above it: the
 *    .egstore folder, LauncherInstalled.dat or an .item manifest says so, or the launcher started this program for that app
 *    (-epicapp). A folder with an .egstore that names another app is not this app. Whether the launcher started the program
 *    that manages the install is in the detection (GetStartedByStore()): -epicapp in the arguments of the context, or in the
 *    command line of the view when the context has no arguments.
 *  - GetOwnedComponents(): what the catalogue marks as owned by a store; nothing is guessed.
 *  - GetLaunchPlan(): when the launcher started this program, the product starts as a child process and gets the arguments of
 *    the context AS THEY ARE, the exchange-code arguments included (the product logs in with them); nothing is added, removed,
 *    reordered or logged. When the player started the launcher alone, the product starts through the launcher: the plan is a
 *    store URI made from the launch URI template and the AppName, for the caller to hand to the system. The application fills
 *    the arguments of the context (CProductManager::SetStoreContext()) from its own command line; without them the child
 *    process has no arguments to pass on.
 *  - GetStoreInfo(): "Epic Games", whether the launcher has been used on this machine (LauncherInstalled.dat is there), whether
 *    it runs (known only when it started this program: the launcher has no query for its process) and the user of -epicusername
 *    in the command line of the view.
 *  - GetPurchaseAction() and BeginPurchase(): the product is offered for purchase when the entitlement hint of the catalogue says
 *    it is purchasable and the catalogue entry of Epic has a page that is a page of the Epic store (IsEpicStorePage()). Epic allows
 *    links elsewhere; this provider offers only its own store page. The price is not known here and the text stays empty.
 *
 *  THE SECRET. The arguments of the launcher can hold the exchange code (-AUTH_PASSWORD). This class never writes an argument to a
 *  log, to the detail of a detection, a plan or a purchase, or to an error: the detail texts say what was decided and name no
 *  argument. The only place the arguments go is the arguments of the launch plan, unchanged, for the product to log in with; the
 *  plan's arguments are therefore as sensitive as the context's and are not to be logged by a caller either (a command line that
 *  has to be logged goes through CEpicLaunchArguments::RedactSecrets()). The detection that reads them wipes its copies.
 *
 *  Entitlements: the glue library cannot tell whether the player owns a product (an install is not a purchase), so this
 *  provider offers no entitlement provider and invents no ownership.
 *
 *  What is verified in the tree and what is not:
 *  - The shape of the interface, the registry and the catalogue entry (store id, application id, page URL) are in the design
 *    (gucefPRODMAN design, section 4).
 *  - Which files, arguments and folders the detection reads (.egstore, LauncherInstalled.dat, the .item manifests, -epicapp,
 *    -epicenv, -epicusername, -AUTH_LOGIN, -AUTH_TYPE, -AUTH_PASSWORD, -EpicPortal) comes from pluginglueEPIC and is on its
 *    'unverified' list (header of CEpicLaunchArguments and CEpicLauncherLocations, gucefPRODMAN design section 4.1): -epicapp as the
 *    marker of a launch by the launcher is UNVERIFIED, the files are observed on installs and not documented by Epic, and
 *    there is no Linux launcher.
 *  - The launch URI form "com.epicgames.launcher://apps/{app}?action=launch&silent=true" is NOT stated in the tree (the design
 *    only says "Epic's launch URI") and is UNVERIFIED: the owner verifies it in the Epic partner portal. It is the default of a
 *    template that is configurable (SetLaunchUriTemplate(), the plugin parameter "LaunchUriTemplate"), {app} standing for the
 *    AppName, which is only used when it is made of letters, digits, '.', '_' and '-'.
 *  - The hosts of the Epic store ("store.epicgames.com", and "www.epicgames.com" below /store) that IsEpicStorePage() accepts are
 *    UNVERIFIED as well.
 *
 *  Threading: every function is called on the owner's thread. Detect() and GetStoreInfo() read a few small files through the host
 *  view (bounded sizes; the manifests are json, read with the json data store codec that the application loads) and are called
 *  when the facts of an install are established, not per frame; the purchase and launch functions read nothing.
 */
class GUCEF_PRODMANPLUGIN_EPIC_EXPORT_CPP CEpicStoreIntegration : public PRODMAN::CIStoreIntegration
{
    public:

    /** The id of the store: the name the provider is registered under and the store id of the catalogue entries */
    static const char* StoreIdText( void );

    /** The launch URI template of the integration until it is configured (UNVERIFIED form, see above) */
    static const char* DefaultLaunchUriTemplate( void );

    /** @param view the machine the detection looks at, not owned; without one the real machine */
    explicit CEpicStoreIntegration( const PLUGINGLUE::EPIC::IEpicHostView* view = GUCEF_NULL );

    virtual ~CEpicStoreIntegration();

    /** Looks at 'view' from now on, not owned; GUCEF_NULL for the real machine */
    void SetHostView( const PLUGINGLUE::EPIC::IEpicHostView* view );

    const PLUGINGLUE::EPIC::IEpicHostView& GetHostView( void ) const;

    /**
     *  The URI the launcher is asked to start an app with, {app} standing for the AppName. False, and nothing changes, for a
     *  text that is not usable: it must have {app} once, no blank or control character and a scheme. An empty text is accepted
     *  and means that no launch URI is known: a product is then not started through the launcher.
     */
    bool SetLaunchUriTemplate( const CORE::CString& launchUriTemplate );

    const CORE::CString& GetLaunchUriTemplate( void ) const;

    virtual const CORE::CString& GetStoreId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Detect( const PRODMAN::CProductDefinition& product    ,
                         const PRODMAN::CStoreInstallContext& install  ,
                         PRODMAN::CStoreDetection& result              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetOwnedComponents( const PRODMAN::CProductDefinition& product ,
                                     CORE::CString::StringVector& components    ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetLaunchPlan( const PRODMAN::CProductDefinition& product    ,
                                const PRODMAN::CStoreInstallContext& install  ,
                                const PRODMAN::CStoreDetection& detection     ,
                                PRODMAN::CStoreLaunchPlan& plan               ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetStoreInfo( PRODMAN::CStoreInfo& info ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPurchaseAction( const PRODMAN::CProductDefinition& product ,
                                    PRODMAN::CStorePurchaseAction& action      ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BeginPurchase( const PRODMAN::CProductDefinition& product ,
                                CORE::CString& openUri                     ,
                                CORE::CString& error                       ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Whether the address is a page of the Epic store and nothing else: https, the host of the Epic store exactly (no other host,
     *  no subdomain trick, no user information in front of it), the default port, no blanks or control characters and no backslash.
     *  The only kind of address this provider hands out for a purchase.
     */
    static bool IsEpicStorePage( const CORE::CString& address );

    /** Whether the text can be the AppName of an app in a URI: letters, digits, '.', '_' and '-', not empty, at most 128 bytes */
    static bool IsUsableAppName( const CORE::CString& appName );

    /** The launch URI of an app: the template with {app} replaced by the AppName; false for a template without {app} or an AppName that is not usable */
    static bool MakeLaunchUri( const CORE::CString& launchUriTemplate, const CORE::CString& appName, CORE::CString& launchUri );

    private:

    CEpicStoreIntegration( const CEpicStoreIntegration& src );                  /**< not implemented */
    CEpicStoreIntegration& operator=( const CEpicStoreIntegration& src );       /**< not implemented */

    private:

    CORE::CString m_storeId;
    CORE::CString m_launchUriTemplate;
    const PLUGINGLUE::EPIC::IEpicHostView* m_view;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H ? */

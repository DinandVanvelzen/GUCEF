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

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CISTOREINTEGRATION_H
#include "gucefPRODMAN_CIStoreIntegration.h"
#define GUCEF_PRODMAN_CISTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CISTOREINTEGRATION_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#include "prodmanpluginSTEAM_macros.h"
#define GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The store integration "steam" of gucefPRODMAN (design section 4): a mapping of the generic CIStoreIntegration onto the
 *  Steam detection of pluginglueSTEAM. It holds no Steam logic of its own: where the client, the libraries, the manifests and
 *  the environment of a game are looked for and read is the business of CSteamAppDetector, CSteamLocalDetector and their
 *  parts; this class asks them, through a host view of the machine (the system view, or a made up one in a test), and
 *  translates the answer.
 *
 *  What each member does:
 *  - Detect(): the catalogue lists the product for the store "steam" under a Steam application id (digits). Steam owns the
 *    install when CSteamAppDetector finds that app installed and the folder of the app is the install root (or the install
 *    root is a folder below it): a manifest in a library of the client, or, without a manifest, a program that Steam started
 *    for that very app (the environment says so). Whether Steam started the program that manages the install is in the
 *    detection (GetStartedByStore()): SteamAppId or SteamGameId in the environment of the context or of the view.
 *  - GetOwnedComponents(): what the catalogue marks as owned by a store. Steam verifies and updates the files of the app, and
 *    the catalogue says which components those are; nothing is guessed.
 *  - GetLaunchPlan(): when Steam started the launcher, the product starts as a child process, so that the overlay, the
 *    entitlement checks and the arguments pass through unchanged: the arguments of the context are the arguments of the plan,
 *    as they are, and SteamAppId and SteamGameId go along as environment. When the player started the launcher alone, the
 *    product starts through Steam: the plan is a store URI (steam://rungameid/<application id>) for the caller to hand to the
 *    system.
 *  - GetStoreInfo(): "Steam", whether the client is installed and running, and the user the client has logged in (the
 *    detector's hint: a name for display, never an identity).
 *  - GetPurchaseAction() and BeginPurchase(): the product is offered for purchase when the entitlement hint of the catalogue
 *    says it is purchasable and the catalogue entry of Steam has a page that is a page of the Steam store. THE STEAM RULE: the
 *    provider never returns a purchase target that is not a Steam store page (no other store, no payment link, no other site
 *    of Valve): see IsSteamStorePage(). The price is not known here and the text stays empty.
 *
 *  Entitlements: the glue library cannot tell whether the player owns a product (a manifest says installed, not bought), so
 *  this provider offers no entitlement provider and invents no ownership.
 *
 *  What is verified in the tree and what is not:
 *  - The shape of the interface, the registry and the catalogue entry (store id, application id, page URL), and the launch
 *    URI form steam://rungameid/<id>, are in the design (gucefPRODMAN design, section 4); the URI form is the owner's design
 *    text and is NOT verified against the documentation of Steam: UNVERIFIED.
 *  - Everything the detection reads (appmanifest_<appid>.acf and libraryfolders.vdf, SteamAppId and SteamGameId in the
 *    environment, steam_appid.txt, the running flag, the user of loginusers.vdf) comes from pluginglueSTEAM and is on its
 *    'unverified' list (header of CSteamLaunchDetector, gucefPRODMAN design section 4.1): observed behaviour of the client, not
 *    documented by Valve, apart from steam_appid.txt (Steamworks SDK documentation).
 *  - The host of the Steam store ("store.steampowered.com") that IsSteamStorePage() accepts is UNVERIFIED: the owner checks it
 *    in the Steamworks partner portal.
 *
 *  Threading: every function is called on the owner's thread. Detect() and GetStoreInfo() read a few small files through the
 *  host view (bounded sizes) and are called when the facts of an install are established, not per frame; the purchase and
 *  launch functions read nothing.
 */
class GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP CSteamStoreIntegration : public PRODMAN::CIStoreIntegration
{
    public:

    /** The id of the store: the name the provider is registered under and the store id of the catalogue entries */
    static const char* StoreIdText( void );

    /** @param view the machine the detection looks at, not owned; without one the real machine */
    explicit CSteamStoreIntegration( const AUTHPLUGIN::STEAM::ISteamHostView* view = GUCEF_NULL );

    virtual ~CSteamStoreIntegration();

    /** Looks at 'view' from now on, not owned; GUCEF_NULL for the real machine */
    void SetHostView( const AUTHPLUGIN::STEAM::ISteamHostView* view );

    const AUTHPLUGIN::STEAM::ISteamHostView& GetHostView( void ) const;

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
     *  Whether the address is a page of the Steam store and nothing else: https, the host of the Steam store exactly (no
     *  other host, no subdomain trick, no user information in front of it), the default port, no blanks or control characters
     *  and no backslash. The only kind of address this provider hands out for a purchase.
     */
    static bool IsSteamStorePage( const CORE::CString& address );

    /** The Steam application id of the text: digits only, not 0, fits 32 bits */
    static bool ParseApplicationId( const CORE::CString& text, UInt32& applicationId );

    /** The URI that has the Steam client start the application: steam://rungameid/<application id> (UNVERIFIED form) */
    static CORE::CString MakeRunUri( UInt32 applicationId );

    private:

    CSteamStoreIntegration( const CSteamStoreIntegration& src );                /**< not implemented */
    CSteamStoreIntegration& operator=( const CSteamStoreIntegration& src );     /**< not implemented */

    private:

    CORE::CString m_storeId;
    const AUTHPLUGIN::STEAM::ISteamHostView* m_view;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H ? */

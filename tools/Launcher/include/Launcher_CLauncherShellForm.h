/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CLAUNCHERSHELLFORM_H
#define LAUNCHER_CLAUNCHERSHELLFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CPOPUPMENU_H
#include "gucefGUI_CPopupMenu.h"
#define GUCEF_GUI_CPOPUPMENU_H
#endif /* GUCEF_GUI_CPOPUPMENU_H ? */

#ifndef GUCEF_GUI_CTRANSFERQUEUEFORM_H
#include "gucefGUI_CTransferQueueForm.h"
#define GUCEF_GUI_CTRANSFERQUEUEFORM_H
#endif /* GUCEF_GUI_CTRANSFERQUEUEFORM_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H
#include "gucefPRODMANGUI_CProductListForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#include "gucefPRODMANGUI_CProductActionForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#include "gucefPRODMANGUI_CProductStatusBarForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H
#include "gucefPRODMANGUI_CUpdateQueueModel.h"
#define GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H
#endif /* GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H ? */

#ifndef LAUNCHER_CHEROPANELFORM_H
#include "Launcher_CHeroPanelForm.h"
#define LAUNCHER_CHEROPANELFORM_H
#endif /* LAUNCHER_CHEROPANELFORM_H ? */

#ifndef LAUNCHER_CNEWSCAROUSELFORM_H
#include "Launcher_CNewsCarouselForm.h"
#define LAUNCHER_CNEWSCAROUSELFORM_H
#endif /* LAUNCHER_CNEWSCAROUSELFORM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The window of the launcher (PatcherLauncher design section 3.1): a top bar with the name of the program, the state of the
 *  connection, the update of the launcher itself and the buttons for the account, the downloads and the settings; at the left
 *  the rail of products (CProductListForm, rail style); the hero panel (CHeroPanelForm) with the art, the logo and the text of
 *  the selected product; the news area (CNewsCarouselForm) in its lower right; and the bottom bar with the status of the
 *  product (CProductStatusBarForm), the options button (verify and repair, show folder, uninstall) and the primary action
 *  (CProductActionForm). The downloads open as a panel over the right of the hero art (CTransferQueueForm over a CUpdateQueueModel).
 *
 *  The shell has no update logic: it follows a CProductManager (SetProductManager(): the forms subscribe to its events and
 *  nothing is polled), or shows the statuses it is given (SetInjectedProducts(): the captures of --shot and the tests). What
 *  the player asks for that is not an action of the product goes out as an event for the application: SettingsRequestedEvent,
 *  AccountRequestedEvent, GearActionRequestedEvent (uninstall), SelfUpdateApplyRequestedEvent, ProductSelectedEvent.
 *
 *  The accent colour of the selected product (the art of the content pack) tints the primary button, the progress bar and the
 *  accent bar; the controls keep a contrast of 4.5 to 1 whatever it is. The layout follows the real size of the window (no
 *  fixed aspect): the news area makes room for the text of the hero when the window is narrow. Sizes follow the line height of
 *  the theme font. Everything is reached with the keyboard and the controller: every button and row is focusable and the
 *  spatial navigation of the context moves between them.
 *
 *  Built in code, as the other forms. For the thread of the GUI.
 */
class CLauncherShellForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ProductSelectedEvent;             /**< CORE::TCloneableString: the id of the product the player selected */
    static const CORE::CEvent SettingsRequestedEvent;           /**< no data: the settings button */
    static const CORE::CEvent AccountRequestedEvent;            /**< no data: the account button */
    static const CORE::CEvent GearActionRequestedEvent;         /**< CORE::TCloneableString: "<action>:<product id>", an action of EGearAction as text: "uninstall" for the application to do */
    static const CORE::CEvent SelfUpdateApplyRequestedEvent;    /**< no data: the player wants the update of the launcher now */
    static const CORE::CEvent DownloadsToggledEvent;            /**< no data: the downloads panel opened or closed */

    static void RegisterEvents( void );

    /** What the options button offers for the selected product */
    enum EGearAction
    {
        GEAR_VERIFY_REPAIR = 0  ,
        GEAR_SHOW_FOLDER        ,
        GEAR_UNINSTALL
    };
    typedef enum EGearAction TGearAction;

    /** What the strip of the self update shows */
    enum ESelfUpdateView
    {
        SELFUPDATEVIEW_HIDDEN = 0   ,
        SELFUPDATEVIEW_AVAILABLE    ,   /**< a newer launcher is there; Update and Later */
        SELFUPDATEVIEW_PREPARING    ,   /**< the new launcher is being fetched */
        SELFUPDATEVIEW_STAGED       ,   /**< the new launcher is ready; restart and update, or later */
        SELFUPDATEVIEW_HANDED_OVER  ,   /**< the helper takes over */
        SELFUPDATEVIEW_FAILED       ,   /**< it did not work; the reason */
        SELFUPDATEVIEW_STORE            /**< the store updates the launcher */
    };
    typedef enum ESelfUpdateView TSelfUpdateView;

    /** What the line of the connection says */
    enum EConnection
    {
        CONNECTION_CONNECTING = 0   ,
        CONNECTION_ONLINE           ,
        CONNECTION_OFFLINE
    };
    typedef enum EConnection TConnection;

    CLauncherShellForm( void );

    explicit CLauncherShellForm( GUI::CIGUIContext* context );

    virtual ~CLauncherShellForm() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Makes the window: a widget of its own that fills the context. The heights follow the line height of the font of the
     *  theme, which has to be set in the context before
     */
    bool Build( void );

    // ---- what the shell shows -------------------------------------------------------------------------------------

    /** Follows the products of the manager (not owned, NULL for none; it has to outlive the shell or be taken away) */
    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    /** Shows these statuses and no others (for a capture or a test); the manager, when there is one, is left alone */
    void SetInjectedProducts( const PRODMAN::CProductStatus::TVector& statuses );

    /** The content feed of the art and the news, and the VFS folder its paths are relative to */
    void SetContentFeed( const PRODMAN::CContentFeedPtr& feed, const CORE::CString& artBasePath );

    /** Where the buttons of the forms send the actions (and where the options menu does); not owned */
    void SetActionSink( PRODMANGUI::CIProductActionSink* sink );

    /** Where the actions of the news go; not owned */
    void SetNewsActionRunner( CNewsActionRunner* runner );

    /** The news is selected for these: the store the program runs under, the language and its fallback, the data saving mode */
    void SetNewsRequest( const CORE::CString& storeId, const CORE::CString& language, const CORE::CString& fallbackLanguage, bool reducedData );

    /** Selects the news of the content feed again for the product that is selected, now */
    void RefreshNews( UInt64 nowUtcMs );

    /** The news given directly (a capture or a test); replaces what the feed gave until the next RefreshNews() */
    void SetNewsItems( const PRODMAN::CResolvedNewsItem::TVector& items );

    /** The product that is shown first when nothing is selected (the --product of the command line) */
    void SetPreferredProduct( const CORE::CString& productId );

    bool SelectProduct( const CORE::CString& productId );

    const CORE::CString& GetSelectedProductId( void ) const;

    /** The products are being loaded: the rail is empty and the hero says so */
    void SetLoading( bool loading );

    bool IsLoading( void ) const;

    /** No source can be reached: the last known state is shown with a notice */
    void SetOffline( bool offline, const CORE::CString& detail );

    bool IsOffline( void ) const;

    /** The product list could not be loaded at all: a failure line in the hero */
    void SetCatalogueError( const CORE::CString& reason );

    void SetConnection( TConnection connection );

    /** The program runs under a store: the id of the store ("direct" when not) and its name for the badge */
    void SetStore( const CORE::CString& storeId, const CORE::CString& storeName );

    void SetSelfUpdate( TSelfUpdateView view, const CORE::CString& detail );

    TSelfUpdateView GetSelfUpdateView( void ) const;

    /** Whether the account button is there (the sign in plugins are loaded) */
    void SetAccountAvailable( bool available );

    /** The art shows without animation and the news does not rotate */
    void SetReducedMotion( bool reduced );

    void SetNewsAdvanceMs( UInt32 intervalMs );

    /** A line of text above the bottom bar for a while: what refused to happen and why */
    void ShowToast( const CORE::CString& text, bool failure );

    CORE::CString GetToastText( void );

    // ---- the downloads and the options ----------------------------------------------------------------------------

    void ShowDownloads( bool show );

    bool AreDownloadsShown( void ) const;

    /** Opens the options menu for the selected product at its button */
    bool ShowGearMenu( void );

    /** Does the option for the selected product: false with the reason (a sink that refuses, nothing selected) */
    bool InvokeGearAction( TGearAction action, CORE::CString& reason );

    /** Whether the option is offered for the selected product now (uninstall is not for a store-managed or a running product) */
    bool IsGearActionAvailable( TGearAction action ) const;

    // ---- parts, for the application and the tests -----------------------------------------------------------------

    PRODMANGUI::CProductListForm& GetProductList( void );
    PRODMANGUI::CProductActionForm& GetActionForm( void );
    PRODMANGUI::CProductStatusBarForm& GetStatusBar( void );
    CHeroPanelForm& GetHeroPanel( void );
    CNewsCarouselForm& GetNewsForm( void );
    GUI::CTransferQueueForm& GetQueueForm( void );
    PRODMANGUI::CUpdateQueueModel& GetQueueModel( void );
    GUI::CPopupMenu* GetGearMenu( void );

    /** The text of a widget of the shell, empty when it is not there or hidden */
    CORE::CString GetWidgetText( const CORE::CString& widgetName );

    bool IsWidgetShown( const CORE::CString& widgetName );

    /** Whether the news area has the room it needs; it gives way to the text of the hero in a narrow window */
    bool IsNewsAreaShown( void );

    /** The height of a line of the font of the theme, what the heights of the bars are made of */
    Int32 GetLineHeight( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLauncherShellForm > TEventCallback;

    void Initialize( void );
    void BuildLayout( CORE::CDataNode& layout );
    void BuildParts( void );
    void OnRailSelection( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnNewsRefused( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnGearItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnManagerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ApplyTexts( void );
    void ApplySelection( void );
    void ApplyProductInfo( void );
    void ApplyNotice( void );
    void ApplyResponsiveLayout( void );
    void ApplySelfUpdate( void );
    void LayoutTopBar( void );
    bool FindStatus( const CORE::CString& productId, PRODMAN::CProductStatus& status ) const;
    void Raise( const CORE::CEvent& eventId );
    void SetWidgetVisible( const char* widgetName, bool visible );
    void SetWidgetTextOf( const char* widgetName, const CORE::CString& text );

    CLauncherShellForm( const CLauncherShellForm& src );                /**< not implemented */
    CLauncherShellForm& operator=( const CLauncherShellForm& src );     /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    PRODMANGUI::CIProductActionSink* m_sink;
    PRODMAN::CContentFeedPtr m_feed;
    CORE::CString m_artBasePath;
    PRODMAN::CProductStatus::TVector m_injected;
    bool m_hasInjected;
    PRODMAN::CResolvedNewsItem::TVector m_news;
    bool m_newsInjected;
    CORE::CString m_newsStore;
    CORE::CString m_newsLanguage;
    CORE::CString m_newsFallbackLanguage;
    bool m_newsReducedData;
    CORE::CString m_preferredProduct;
    CORE::CString m_selected;
    bool m_loading;
    bool m_offline;
    CORE::CString m_offlineDetail;
    CORE::CString m_catalogueError;
    TConnection m_connection;
    CORE::CString m_storeId;
    CORE::CString m_storeName;
    TSelfUpdateView m_selfUpdateView;
    CORE::CString m_selfUpdateDetail;
    bool m_accountAvailable;
    bool m_reducedMotion;
    UInt32 m_newsAdvanceMs;
    bool m_selfTextWanted;
    bool m_downloadsShown;
    Int32 m_lineHeight;
    UInt32 m_toastRemainingMs;
    bool m_frameSubscribed;
    bool m_partsBuilt;
    UInt32 m_lastWidth;
    UInt32 m_lastHeight;
    bool m_newsAreaShown;
    UInt64 m_lastNewsUtcMs;
    GUI::CWidget* m_gearMenu;
    PRODMANGUI::CProductListForm m_list;
    PRODMANGUI::CProductActionForm m_action;
    PRODMANGUI::CProductStatusBarForm m_status;
    CHeroPanelForm m_hero;
    CNewsCarouselForm m_newsForm;
    GUI::CTransferQueueForm m_queueForm;
    PRODMANGUI::CUpdateQueueModel m_queue;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERSHELLFORM_H ? */

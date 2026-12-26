/*
 *  AssetWorkbenchLib: the frame of the workbench window: top bar, workspaces, bottom drawer and status strip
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHFRAME_H
#define ASSETWORKBENCHLIB_CWORKBENCHFRAME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#ifndef GUCEF_GUI_CWORKSPACESWITCHERFORM_H
#include "gucefGUI_CWorkspaceSwitcherForm.h"
#define GUCEF_GUI_CWORKSPACESWITCHERFORM_H
#endif /* GUCEF_GUI_CWORKSPACESWITCHERFORM_H ? */

#ifndef GUCEF_GUI_CSTATUSSTRIPFORM_H
#include "gucefGUI_CStatusStripForm.h"
#define GUCEF_GUI_CSTATUSSTRIPFORM_H
#endif /* GUCEF_GUI_CSTATUSSTRIPFORM_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The frame of the workbench window: what every workspace (mode) shares.
 *
 *  - Top bar (TopBarHeight, or the height of the text of the menus when that is more): the menu bar at the left (made by the
 *    application, placed with SetMenuBar()), the switcher of the workspaces in the middle, the asset chip at the right: the name
 *    of the current asset and its source; a click on it raises AssetChipActivatedEvent (the application shows the recent assets).
 *    In a narrow window the menus and the tabs of the switcher keep their room and the chip gets what is left, up to
 *    AssetChipWidth; with less than AssetChipMinWidth left it is not shown.
 *  - Deck: the room of the workspaces between the top bar and the drawer; the workspace manager (GetWorkspaces()) keeps their
 *    roots there and shows the active one.
 *  - Bottom drawer: pages Messages, Jobs, Changes and Agent above the status strip, closed by default (0 pixels); open it takes DrawerPercent of
 *    the height below the top bar, at least DrawerMinHeight as long as the workspace keeps DeckMinHeight. Its header has the tabs
 *    of the pages and Close. It is global: not part of the layout of a workspace and not kept in the settings.
 *  - Status strip (CStatusStripForm, StatusStripHeight): the activity of the application in its first cell, the cells the
 *    application adds at the right (agent, changes, jobs, remote store, messages).
 *
 *  Resolution classes: the workspace manager checks the size of the deck after every frame of the context, and the frame once more
 *  after the frame of the application (Update()), so a workspace gets the layout of its resolution class at once; a workspace that
 *  keeps one layout for every size says so itself (GUI::CWorkspace::HasLayoutPerResolutionClass()).
 *
 *  Events:
 *      DrawerChangedEvent          TCloneableString: the page shown ("messages", "jobs", "changes", "agent"), empty when the drawer closed
 *      AssetChipActivatedEvent     no data: the asset chip was clicked
 *
 *  Widgets (by name, below the root given to Build()): TopBar, TopBar/MenuHost, TopBar/SwitcherHost, TopBar/AssetChip, Deck,
 *  Drawer, Drawer/DrawerTabs (pages DrawerTabsPage0 Messages, DrawerTabsPage1 Jobs, DrawerTabsPage2 Changes and DrawerTabsPage3
 *  Agent), Drawer/DrawerClose, StatusHost.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchFrame : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent DrawerChangedEvent;
    static const CORE::CEvent AssetChipActivatedEvent;

    static void RegisterEvents( void );

    enum EDrawerPage
    {
        DRAWERPAGE_MESSAGES = 0 ,
        DRAWERPAGE_JOBS         ,
        DRAWERPAGE_CHANGES      ,
        DRAWERPAGE_AGENT        ,
        DRAWERPAGE_COUNT
    };
    typedef enum EDrawerPage TDrawerPage;

    enum EDefaults
    {
        TopBarHeight = 30       ,   /**< the least height of the top bar, logical pixels */
        AssetChipWidth = 300    ,   /**< the width of the asset chip */
        AssetChipMinWidth = 120 ,   /**< a narrower window gives the chip less, down to this; below it the chip is not shown */
        StatusStripHeight = 26  ,   /**< the least height of the status strip: more when a line of its text needs more */
        DrawerPercent = 30      ,   /**< the part of the height below the top bar the open drawer takes */
        DrawerMinHeight = 240   ,   /**< but at least this, so the lists of its pages show some rows in a low window */
        DeckMinHeight = 200     ,   /**< and the workspace keeps at least this */
        BarHeight = 30          ,   /**< the height of the bar between the top bar and the workspaces */
        DrawerCloseWidth = 80       /**< the room of Close at the right of the tabs of the drawer */
    };

    /** "messages", "jobs", "changes", "agent" */
    static CORE::CString DrawerPageToString( TDrawerPage page );
    static bool StringToDrawerPage( const CORE::CString& text, TDrawerPage& page );

    CWorkbenchFrame( void );

    virtual ~CWorkbenchFrame() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the frame below the root (which it fills), and attaches the workspace manager to the deck; false when it cannot */
    bool Build( GUI::CGUIContext& context, GUI::CWidget& root );

    /** Lets go of the workspaces and the forms of the frame; the widgets stay with the context */
    void Shutdown( void );

    bool IsBuilt( void ) const;

    /** The menu bar of the application (a "MenuBar" widget below GetMenuHost()); the frame sizes the host to it */
    void SetMenuBar( GUI::CWidget* menuBar );
    GUI::CWidget* GetMenuHost( void ) const;
    GUI::CWidget* GetTopBar( void ) const;
    GUI::CWidget* GetDeckHost( void ) const;
    GUI::CWidget* GetDrawer( void ) const;
    GUI::CTabControl* GetDrawerTabs( void ) const;

    /** The panel of a page of the drawer: where the application builds its content */
    GUI::CWidget* GetDrawerPageHost( TDrawerPage page ) const;

    /** The bar between the top bar and the workspaces: where the application builds what every workspace shows for a while */
    GUI::CWidget* GetBarHost( void ) const;
    /** It takes room only while it is shown; hidden after Build() */
    void SetBarVisible( bool isVisible );
    bool IsBarVisible( void ) const;

    GUI::CWorkspaceManager& GetWorkspaces( void );
    GUI::CWorkspaceSwitcherForm* GetSwitcher( void ) const;
    GUI::CStatusStripForm* GetStatusStrip( void ) const;

    /*
     *  The asset chip
     */

    /** The text of the chip (the name of the asset and its source) and its tooltip; an empty text shows "Nothing open" */
    void SetAsset( const CORE::CString& text, const CORE::CString& tooltip );
    CORE::CString GetAssetText( void ) const;
    GUI::CWidget* GetAssetChip( void ) const;

    /*
     *  The drawer
     */

    /** Opens the drawer on the page (DrawerChangedEvent when that changed); false before Build() */
    bool OpenDrawer( TDrawerPage page );

    /** Closes the drawer; false when it was closed */
    bool CloseDrawer( void );

    /** Closed or on another page: opens on the page; open on the page: closes */
    bool ToggleDrawer( TDrawerPage page );

    bool IsDrawerOpen( void ) const;

    /** The page of the drawer, also while it is closed (the page it opens on by Ctrl+J, Ctrl+M or the cells) */
    TDrawerPage GetDrawerPage( void ) const;

    /** The height the top bar has now */
    UInt32 GetTopBarHeight( void ) const;

    /** The height the status strip has now */
    UInt32 GetStatusStripHeight( void ) const;

    /** After a frame of the context: the height of the top bar follows the text of the menus, the workspaces the size of the deck */
    void Update( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchFrame > TEventCallback;

    void Relayout( void );
    UInt32 GetMenuWidth( void ) const;
    Int32 GetSwitcherWidth( void ) const;
    UInt32 GetWantedStripHeight( void ) const;
    void OnAssetChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDrawerCloseActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDrawerTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void NotifyDrawerChanged( void );

    CWorkbenchFrame( const CWorkbenchFrame& src );
    CWorkbenchFrame& operator=( const CWorkbenchFrame& src );

    private:

    GUI::CGUIContext* m_context;
    GUI::CWidget* m_root;
    GUI::CWidget* m_topBar;
    GUI::CWidget* m_menuHost;
    GUI::CWidget* m_menuBar;
    GUI::CWidget* m_switcherHost;
    GUI::CWidget* m_assetChip;
    GUI::CWidget* m_bar;
    GUI::CWidget* m_deck;
    GUI::CWidget* m_drawer;
    GUI::CTabControl* m_drawerTabs;
    GUI::CWidget* m_drawerClose;
    GUI::CWidget* m_drawerPages[ DRAWERPAGE_COUNT ];
    GUI::CWidget* m_statusHost;
    GUI::CWorkspaceManager m_workspaces;
    GUI::CWorkspaceSwitcherForm* m_switcher;
    GUI::CStatusStripForm* m_statusStrip;
    CORE::CString m_assetText;
    TDrawerPage m_drawerPage;
    bool m_drawerOpen;
    bool m_barVisible;
    bool m_syncingTabs;
    UInt32 m_topBarHeight;
    UInt32 m_stripHeight;
    UInt32 m_menuWidth;
    UInt32 m_laidOutHeight;         /**< the height of the context the drawer was sized for */
    UInt32 m_laidOutWidth;          /**< the width of the context the top bar was arranged for */
    Int32 m_switcherWidth;          /**< the width the tabs of the switcher need, as of the last arrangement */
    bool m_laidOut;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHFRAME_H ? */

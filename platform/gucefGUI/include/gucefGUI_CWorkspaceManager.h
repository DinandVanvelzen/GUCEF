/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#define GUCEF_GUI_CWORKSPACEMANAGER_H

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

#ifndef GUCEF_GUI_CWORKSPACE_H
#include "gucefGUI_CWorkspace.h"
#define GUCEF_GUI_CWORKSPACE_H
#endif /* GUCEF_GUI_CWORKSPACE_H ? */

#ifndef GUCEF_GUI_CLAYOUTMANAGER_H
#include "gucefGUI_CLayoutManager.h"
#define GUCEF_GUI_CLAYOUTMANAGER_H
#endif /* GUCEF_GUI_CLAYOUTMANAGER_H ? */

#ifndef GUCEF_GUI_CNAVIGATIONHISTORY_H
#include "gucefGUI_CNavigationHistory.h"
#define GUCEF_GUI_CNAVIGATIONHISTORY_H
#endif /* GUCEF_GUI_CNAVIGATIONHISTORY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;
class CWidget;

/**
 *  The workspaces (task modes) of a window: the registry, the switching, the deck of their roots, the navigation history,
 *  the layout of each workspace per resolution class, the keys and the persistence.
 *
 *  Deck: the roots of the workspaces ("<id>.Root") are children of the deck host, all sized "1,0 1,0", and only the root of
 *  the active workspace is visible. A workspace is built on its first entry (lazily), once.
 *
 *  Switching: SwitchTo() asks the active workspace to leave (CWorkspace::OnLeaveRequested()). Refused: SwitchCancelledEvent
 *  and false. Asking: the switch is pending (IsSwitchPending()) until the workspace answers (CWorkspace::AnswerLeave()); yes
 *  completes the switch, no cancels it (SwitchCancelledEvent); CancelPendingSwitch() cancels it as well. A switch completes as:
 *  build the target when it is not built, WorkspaceChangingEvent, OnLeave() and hide the old one, show the target, apply its
 *  layout, OnEnter() of the target, a step in the history, WorkspaceChangedEvent.
 *
 *  Layout: one CLayoutManager per workspace, attached to its root once it is built. A window is compact (narrower than
 *  CompactBelowWidth), standard, or wide (WideFromWidth and wider). A layout the user shaped (LayoutChangedEvent or a preset of
 *  the workspace's layout manager) is kept for the class it was shaped in only; in a class the user did not shape, the
 *  workspace's GetDefaultLayout() for the size of the view applies. A workspace whose HasLayoutPerResolutionClass() is false keeps
 *  one layout for every size: the manager leaves its layout as the user shaped it, ResetLayout() puts it back as it was built. The size of the view is the size of the deck host as it is
 *  laid out (checked after every frame of the context, a comparison of two numbers), unless SetViewSize() gives one.
 *
 *  History: every switch, and every LocationChangedEvent of the active workspace, is a place ("<id>:<location>") in the
 *  history; Back() and Forward() go to the workspace and the place, through the same leave protocol: the history moves only
 *  when the switch happens.
 *
 *  Keys: the manager's own map (GetSwitchShortcuts()) has an action per workspace ("workspace.switch.<id>", Ctrl+1 .. Ctrl+9 in
 *  the order of adding) and Back and Forward (Alt+Left, Alt+Right); HandleKey() looks there first and then in the map of the
 *  active workspace (CWorkspace::HandleAction()). The global keys of the application come before HandleKey(), the keys of the
 *  focused form after it: that order is the application's.
 *
 *  Settings (Save() and Load(), a section such as "Workspaces"): the attribute Active, and a child per workspace named by its
 *  id with Layout (a child per resolution class the user shaped: Compact, Standard, Wide), Presets (the presets of the user)
 *  and State (what CWorkspace::SaveState() writes). What Load() reads for a workspace that is added later is given to it when
 *  it is added; Save() writes it again for a workspace that never was.
 *
 *  Events:
 *      WorkspaceChangingEvent      TCloneableString: the id that is about to be shown
 *      WorkspaceChangedEvent       TCloneableString: the id now shown
 *      SwitchCancelledEvent        TCloneableString: the id that was asked for; the workspace refused or the user cancelled
 *      WorkspacesChangedEvent      added, removed, a badge or a title changed
 *      LayoutChangedEvent          TCloneableString: the id of the workspace whose layout the user changed (save the settings)
 */
class GUCEF_GUI_PUBLIC_CPP CWorkspaceManager : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent WorkspaceChangingEvent;
    static const CORE::CEvent WorkspaceChangedEvent;
    static const CORE::CEvent SwitchCancelledEvent;
    static const CORE::CEvent WorkspacesChangedEvent;
    static const CORE::CEvent LayoutChangedEvent;

    static void RegisterEvents( void );

    /** The classes of window width that keep their own layout */
    enum EResolutionClass
    {
        RESOLUTIONCLASS_COMPACT = 0 ,
        RESOLUTIONCLASS_STANDARD    ,
        RESOLUTIONCLASS_WIDE        ,

        RESOLUTIONCLASS_COUNT
    };

    enum EDefaults
    {
        CompactBelowWidth = 1700    ,   /**< narrower is compact */
        WideFromWidth = 2560        ,   /**< this wide and wider is wide */
        SwitchChordCount = 9            /**< Ctrl+1 .. Ctrl+9 for the first nine workspaces */
    };

    static const CString BackActionId;          /**< "workspace.back" */
    static const CString ForwardActionId;       /**< "workspace.forward" */
    static const CString SwitchActionPrefix;    /**< "workspace.switch." */

    static EResolutionClass GetResolutionClass( UInt32 width );

    /** "Compact", "Standard", "Wide" */
    static CString ResolutionClassToString( EResolutionClass resolutionClass );

    static bool StringToResolutionClass( const CString& text, EResolutionClass& resolutionClass );

    /** The action that switches to a workspace: "workspace.switch.<id>" */
    static CString GetSwitchActionId( const CString& workspaceId );

    CWorkspaceManager( void );

    virtual ~CWorkspaceManager();

    /** The context the roots are made in and the widget that holds them (the deck host); both must outlive the manager or be detached */
    bool Attach( CGUIContext& context, CWidget& deckHost );

    /** Forgets the context and the deck host; the roots that were built stay where they are */
    void Detach( void );

    CGUIContext* GetContext( void ) const;

    CWidget* GetDeckHost( void ) const;

    /*
     *  The workspaces
     */

    /** Not owned (a workspace that is destroyed is let go); the order of adding is the order of the switcher and of Ctrl+1 .. Ctrl+9. False for an id that is there already, empty or has a ':' */
    bool Add( CWorkspace& workspace );

    /** Lets go of a workspace: the active one is left (OnLeave()) and the root it was built in is hidden; it is not destroyed */
    bool Remove( const CString& id );

    UInt32 GetCount( void ) const;

    CWorkspace* GetAt( UInt32 index ) const;

    CWorkspace* Find( const CString& id ) const;

    /** -1 for an id that is not there */
    Int32 GetIndexOf( const CString& id ) const;

    CWorkspace* GetActive( void ) const;

    /** The id of the active workspace, empty for none */
    CString GetActiveId( void ) const;

    /*
     *  Switching
     */

    /**
     *  Switches to the workspace: see the class. True when it switched or the switch waits for the answer of the active
     *  workspace; false when the id is unknown, the manager is not attached, a switch is pending, the workspace refused or the
     *  target could not be built. The same id again: OnEnter() with the argument when there is one, nothing otherwise.
     */
    bool SwitchTo( const CString& id, const CString& argument = CString::Empty );

    bool IsSwitchPending( void ) const;

    /** The id the pending switch goes to, empty for none */
    const CString& GetPendingId( void ) const;

    /** Cancels a pending switch (SwitchCancelledEvent); a later answer of the workspace is ignored. False without one */
    bool CancelPendingSwitch( void );

    bool Back( void );

    bool Forward( void );

    /** A choice in a menu of the history: GoToIndex() of the history goes through the leave protocol as Back() does */
    CNavigationHistory& GetHistory( void );

    /** The time the last first entry took to build its workspace, in milliseconds */
    UInt32 GetLastBuildTimeInMs( void ) const;

    /*
     *  Layout
     */

    /** The size the layouts are chosen for; 0 x 0 (the default): the size of the deck host, else of the context */
    void SetViewSize( UInt32 width, UInt32 height );

    void GetViewSize( UInt32& width, UInt32& height ) const;

    EResolutionClass GetCurrentResolutionClass( void ) const;

    /**
     *  Checks the size of the view and applies the layout of the class to the active workspace when the class changed; within the
     *  class the default of the workspace is applied again for the new size as long as the user did not shape the layout in the
     *  class (a default may keep a panel at a fixed width, which a ratio would stretch)
     */
    void CheckViewSize( void );

    /** The layout manager of the workspace (attached to its root once it is built); NULL for an id that is not there */
    CLayoutManager* GetLayoutManager( const CString& id );

    /** Forgets the layout the user shaped in the current class and applies the default; false for an id that is not there */
    bool ResetLayout( const CString& id );

    /** Whether the user shaped the layout of the workspace in the class */
    bool HasUserLayout( const CString& id, EResolutionClass resolutionClass ) const;

    /** The layout the user shaped in the class; false when there is none */
    bool GetUserLayout( const CString& id, EResolutionClass resolutionClass, CLayoutState& layout ) const;

    /**
     *  Whether the splitters and foldable panels of the built workspaces have names that are unique in the window (the layout
     *  state is kept by name); 'duplicates' lists the names that are not, one per line
     */
    bool CheckUniqueLayoutNames( CString& duplicates ) const;

    /*
     *  Keys and actions
     */

    /** The chords of the switch, Back and Forward actions; the application may rebind them (CInputSettingsForm groups) */
    CKeyboardShortcutMap& GetSwitchShortcuts( void );

    /**
     *  The chord of the manager's map, else of the active workspace's map; true when a chord was bound. A key that types
     *  (IsTypingKey()) is not taken from the active workspace's map while a text field has the focus (IsTextEntryFocused()):
     *  a workspace may bind single letters, Space or Delete without stealing them from a field the user types in
     */
    bool HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers );

    /** Whether a chord types into a text field: no Ctrl and no Alt, not a function key and not Escape (Shift may be held) */
    static bool IsTypingKey( INPUT::KeyCode keyCode, UInt32 modifiers );

    /** Whether the focus of the context is in a text field the user can type in (an editbox that is shown and not read-only) */
    bool IsTextEntryFocused( void ) const;

    /** An action of the manager (switch, Back, Forward), else of the active workspace; false when it was not done */
    bool HandleAction( const CString& actionId );

    /*
     *  Settings
     */

    /** Active, and per workspace Layout, Presets and State, as children of the section (replacing those of the same id) */
    bool Save( CORE::CDataNode& section ) const;

    /** Reads what Save() wrote; the active workspace is not switched to (GetLoadedActiveId(): the application decides) */
    bool Load( const CORE::CDataNode& section );

    /** The workspace that was active when the settings were saved, empty for none */
    const CString& GetLoadedActiveId( void ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The destruction of a workspace: the manager lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkspaceManager > TEventCallback;

    struct SPreset
    {
        CString name;
        CLayoutState state;
    };
    typedef GUCEF::vector< SPreset > TPresetVector;

    /** What the manager keeps of a workspace, also of one that was only loaded */
    struct SRecord
    {
        CLayoutState layouts[ RESOLUTIONCLASS_COUNT ];
        bool userLayout[ RESOLUTIONCLASS_COUNT ];
        TPresetVector presets;          /**< loaded for a workspace that is not added yet */
        CORE::CDataNode state;
        bool hasState;

        SRecord( void );
    };
    typedef GUCEF::map< CString, SRecord > TRecordMap;

    struct SEntry
    {
        CString id;                     /**< kept: a workspace that is destroyed cannot be asked */
        CWorkspace* workspace;
        CLayoutManager* layoutManager;
        CLayoutState baseline;          /**< the layout as built, before any default or user layout */
    };
    typedef GUCEF::vector< SEntry > TEntryVector;

    Int32 FindEntry( const CString& id ) const;
    Int32 FindEntry( const CORE::CNotifier* notifier ) const;
    Int32 FindEntryOfLayoutManager( const CORE::CNotifier* notifier ) const;

    bool BeginSwitch( const CString& id, const CString& argument, Int32 historyIndex, const CString& location );
    bool CompleteSwitch( void );
    void CancelSwitch( void );
    void ClearPending( void );
    bool BuildWorkspace( SEntry& entry );
    /** The layout of the class of the view; 'reset' (ResetLayout()) also for a workspace with one layout for every size */
    void ApplyLayout( SEntry& entry, bool reset = false );
    void CaptureUserLayout( SEntry& entry );
    bool NavigateToIndex( Int32 index );
    void VisitHistory( CWorkspace& workspace );
    /** Moves the history itself; its NavigatedEvent, told now or later (queued within a notification), is then not taken as a request */
    void MoveHistory( Int32 index );
    void ForgetEntry( UInt32 index, bool workspaceAlive );
    void GiveLoadedRecord( SEntry& entry );
    void ResolveViewSize( UInt32& width, UInt32& height ) const;

    static CString MakeLocation( const CString& id, const CString& location );
    static void SplitLocation( const CString& historyLocation, CString& id, CString& location );

    void OnWorkspaceBadgeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWorkspaceLeaveAnswered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWorkspaceLocationChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLayoutChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnHistoryNavigated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameRendered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkspaceManager( const CWorkspaceManager& src );
    CWorkspaceManager& operator=( const CWorkspaceManager& src );

    private:

    CGUIContext* m_context;
    CWidget* m_deckHost;
    TEntryVector m_entries;
    TRecordMap m_records;
    CWorkspace* m_active;
    CNavigationHistory m_history;
    CKeyboardShortcutMap m_switchShortcuts;

    bool m_switchPending;
    CString m_pendingId;
    CString m_pendingArgument;
    Int32 m_pendingHistoryIndex;        /**< the place of the history the pending switch goes to, -1 for a new step */
    CString m_pendingLocation;
    bool m_askingLeave;                 /**< within OnLeaveRequested(): an answer given at once is kept for after it */
    Int32 m_immediateAnswer;            /**< -1 none, 0 no, 1 yes */
    bool m_navigating;                  /**< the manager moves the history itself */
    Int32 m_shownHistoryIndex;          /**< the place of the history that is shown */
    UInt32 m_ownHistoryMoves;           /**< moves of the history by the manager whose NavigatedEvent did not come yet */

    UInt32 m_viewWidth;                 /**< 0: the size of the deck host */
    UInt32 m_viewHeight;
    EResolutionClass m_appliedClass;    /**< the class the layout of the active workspace was applied for */
    UInt32 m_appliedWidth;              /**< the size of the view the layout of the active workspace was applied for */
    UInt32 m_appliedHeight;
    bool m_applyingLayout;
    UInt32 m_lastBuildTimeInMs;
    CString m_loadedActiveId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

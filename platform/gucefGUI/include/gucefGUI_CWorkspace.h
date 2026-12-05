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

#ifndef GUCEF_GUI_CWORKSPACE_H
#define GUCEF_GUI_CWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#ifndef GUCEF_GUI_CCONTEXTMENUITEM_H
#include "gucefGUI_CContextMenuItem.h"
#define GUCEF_GUI_CCONTEXTMENUITEM_H
#endif /* GUCEF_GUI_CCONTEXTMENUITEM_H ? */

#ifndef GUCEF_GUI_CLAYOUTSTATE_H
#include "gucefGUI_CLayoutState.h"
#define GUCEF_GUI_CLAYOUTSTATE_H
#endif /* GUCEF_GUI_CLAYOUTSTATE_H ? */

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
class CWorkspaceManager;

/**
 *  A task workspace of an application (a "mode"): a page of the window with its own panels, keys, task menu, layout and
 *  state, of which one is shown at a time by a CWorkspaceManager. The application derives one class per workspace; the
 *  manager builds it on its first entry, asks it before it is left and keeps its layout per resolution class.
 *
 *  Building: the manager makes the root of the workspace, a panel named "<id>.Root" that fills the deck host, and calls
 *  Build() with it once, on the first entry. Everything the workspace makes goes below that root. Splitters and foldable
 *  panels whose layout is kept are named "<id>.<panel>", so that the names are unique in the window (CLayoutState).
 *
 *  Leaving: OnLeaveRequested() answers LEAVE_NOW (nothing holds it), LEAVE_REFUSED (not now, for example a drag is in
 *  progress; the switch is cancelled) or LEAVE_ASKING: the workspace shows its own question (unsaved edits) and answers later
 *  with AnswerLeave( true or false ); the switch waits for that answer. OnLeave() follows only when the switch happens.
 *
 *  Events:
 *      BadgeChangedEvent       the badge, the title or the short title changed (a switcher shows them again)
 *      LeaveAnsweredEvent      TCloneableBool: the answer to a leave that was asked (LEAVE_ASKING)
 *      LocationChangedEvent    the place within the workspace changed (GetLocation()), for the navigation history
 *
 *  Nothing in a workspace refers to what the application does: the camera, the asset or the document of a workspace are
 *  the business of the derived class.
 */
class GUCEF_GUI_PUBLIC_CPP CWorkspace : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent BadgeChangedEvent;        /**< the badge, title or short title changed */
    static const CORE::CEvent LeaveAnsweredEvent;       /**< TCloneableBool: the answer to a leave that was asked */
    static const CORE::CEvent LocationChangedEvent;     /**< the place within the workspace changed */

    static void RegisterEvents( void );

    enum ELeaveAnswer
    {
        LEAVE_NOW = 0   ,   /**< nothing holds the workspace */
        LEAVE_REFUSED   ,   /**< not now (a drag in progress); the manager stays */
        LEAVE_ASKING        /**< the workspace shows its own question and answers with AnswerLeave() */
    };

    /** The id is what the manager, the settings and the history know the workspace by: no ':' in it, not empty */
    CWorkspace( const CString& id, const CString& title, const CString& shortTitle = CString::Empty );

    virtual ~CWorkspace();

    const CString& GetId( void ) const;

    const CString& GetTitle( void ) const;

    /** The short title, for a narrow switcher; the title when none was given */
    const CString& GetShortTitle( void ) const;

    /** What the switcher shows as the tooltip of the workspace (the manager adds the key); the title by default */
    virtual CString GetTooltip( void ) const;

    /** Empty: no badge; "*": a dot (unsaved edits); any other text: a pill (a count) */
    virtual CString GetBadge( void ) const;

    /** Builds the widgets below the root the manager made for it ("<id>.Root"), once, on the first entry; false: it could not */
    virtual bool Build( CGUIContext& context, CWidget& root ) = 0;

    bool IsBuilt( void ) const;

    /** The root the manager made for the workspace, NULL before it was built */
    CWidget* GetRoot( void ) const;

    /** The manager that has the workspace, NULL for none */
    CWorkspaceManager* GetManager( void ) const;

    /**
     *  The default layout of the workspace for a window of this size: the split ratios and folds of its splitters and
     *  foldable panels. The manager asks it for the resolution class of the window (compact, standard, wide) when the user has
     *  not shaped the layout in that class. Empty by default: the layout the widgets were made with.
     */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, CLayoutState& layout ) const;

    /**
     *  Whether the workspace has a layout per resolution class (true by default). A workspace that keeps one layout for every
     *  size of the window (false) keeps what the user shaped when the window changes class and when it is entered again; the
     *  manager does not ask it for GetDefaultLayout(), and ResetLayout() puts the layout as it was built back.
     */
    virtual bool HasLayoutPerResolutionClass( void ) const;

    /** The place within the workspace for the navigation history (a folder, a document), empty for none */
    virtual CString GetLocation( void ) const;

    /** Goes back to a place GetLocation() gave; false when it cannot */
    virtual bool RestoreLocation( const CString& location );

    /** The workspace is shown: 'previousId' is the workspace before it (empty for none), 'argument' what the switch carries */
    virtual void OnEnter( const CString& previousId, const CString& argument ) = 0;

    /** Whether the workspace may be left for the workspace 'nextId'; LEAVE_NOW by default */
    virtual ELeaveAnswer OnLeaveRequested( const CString& nextId );

    /** The workspace is no longer shown */
    virtual void OnLeave( void ) = 0;

    /** The keys and actions of the workspace, asked only while it is active */
    CKeyboardShortcutMap& GetShortcuts( void );

    const CKeyboardShortcutMap& GetShortcuts( void ) const;

    /** Does an action of the workspace (a key of its map, its task menu); false for an action it does not know */
    virtual bool HandleAction( const CString& actionId );

    /** The task menu of the workspace: its title (the title of the workspace by default) and its items (none by default) */
    virtual CString GetMenuTitle( void ) const;

    virtual void GetMenuItems( TContextMenuItemVector& items ) const;

    /** Its own state for the settings, small (layouts are kept by the manager); false: nothing to keep */
    virtual bool SaveState( CORE::CDataNode& node ) const;

    virtual bool LoadState( const CORE::CDataNode& node );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The answer to a leave that OnLeaveRequested() answered with LEAVE_ASKING */
    void AnswerLeave( bool leave );

    /** Tells the switchers that GetBadge() says something else */
    void NotifyBadgeChanged( void );

    /** Tells the history that GetLocation() says something else */
    void NotifyLocationChanged( void );

    void SetTitle( const CString& title );

    void SetShortTitle( const CString& shortTitle );

    private:

    friend class CWorkspaceManager;

    CWorkspace( void );
    CWorkspace( const CWorkspace& src );
    CWorkspace& operator=( const CWorkspace& src );

    private:

    CString m_id;
    CString m_title;
    CString m_shortTitle;
    CWidget* m_root;
    CWorkspaceManager* m_manager;
    CKeyboardShortcutMap m_shortcuts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CWORKSPACE_H ? */

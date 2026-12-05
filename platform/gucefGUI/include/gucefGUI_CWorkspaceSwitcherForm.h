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

#ifndef GUCEF_GUI_CWORKSPACESWITCHERFORM_H
#define GUCEF_GUI_CWORKSPACESWITCHERFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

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

class CTabControl;

/**
 *  The tabs of the workspaces of a CWorkspaceManager, for the top bar of a window: a tab control without pages (TabSizing
 *  Content), a tab per workspace in the order of the manager, the active one selected, the badge of each workspace (CWorkspace::
 *  GetBadge()) on its tab, and as the tooltip of a tab the tooltip of the workspace with the key that switches to it ("Catalog
 *  (Ctrl+1)"). Tabs that do not fit go into the overflow menu of the tab control.
 *
 *  Narrow: when the context is at most ShortTitleWidth wide (1280 by default), or when the full titles do not fit in the form,
 *  the tabs show the short titles of the workspaces.
 *
 *  A click on a tab asks the manager to switch (SwitchTo()); the selected tab is the active workspace of the manager, so a switch
 *  that waits for an answer or is refused leaves the tab of the workspace that is still shown selected. The form follows the
 *  manager by its events (WorkspacesChangedEvent, WorkspaceChangedEvent, SwitchCancelledEvent).
 *
 *  Widgets (by name): Tabs.
 */
class GUCEF_GUI_PUBLIC_CPP CWorkspaceSwitcherForm : public CFormEx
{
    public:

    enum EDefaults
    {
        SwitcherHeight = 30             ,   /**< the height the form is made for, logical pixels */
        DefaultShortTitleWidth = 1280       /**< a context this wide or narrower shows the short titles */
    };

    CWorkspaceSwitcherForm( void );

    explicit CWorkspaceSwitcherForm( CIGUIContext* context );

    virtual ~CWorkspaceSwitcherForm();

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( CWidget* placeholder );

    /** The manager whose workspaces the tabs are; not owned, it must outlive the form or be destroyed while set (the form notices) */
    void SetManager( CWorkspaceManager* manager );

    CWorkspaceManager* GetManager( void ) const;

    /** Reads the manager again: done on its events, public for a test and for an application that wants it at once */
    void Refresh( void );

    /** A context this wide or narrower shows the short titles; 0: only when the full titles do not fit */
    void SetShortTitleWidth( UInt32 width );

    UInt32 GetShortTitleWidth( void ) const;

    /** Whether the tabs show the short titles now */
    bool AreShortTitlesShown( void ) const;

    /** The tab control, NULL before the form is built */
    CTabControl* GetTabControl( void );

    /** The text of a tab as shown (the title or the short title), empty for an index that is no tab */
    CString GetTabText( UInt32 index );

    /** The tooltip of the tab of a workspace: its tooltip and its key ("Catalog (Ctrl+1)") */
    CString GetTabTooltip( UInt32 index ) const;

    /** Does what a click on the tab does: asks the manager to switch to its workspace */
    bool ActivateTab( UInt32 index );

    static UInt32 GetPreferredHeight( void ) { return (UInt32) SwitcherHeight; }

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The destruction of the manager: the form lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkspaceSwitcherForm > TEventCallback;

    void OnManagerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameRendered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Whether the short titles are to be shown at the width the tabs have */
    bool WantsShortTitles( void );

    void SelectActive( void );

    CWorkspaceSwitcherForm( const CWorkspaceSwitcherForm& src );
    CWorkspaceSwitcherForm& operator=( const CWorkspaceSwitcherForm& src );

    private:

    CWorkspaceManager* m_manager;
    UInt32 m_shortTitleWidth;
    bool m_shortTitles;
    bool m_syncing;
    Int32 m_laidOutWidth;           /**< the width of the tabs the titles were chosen for, -1 for not yet */
    bool m_frameSubscribed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CWORKSPACESWITCHERFORM_H ? */

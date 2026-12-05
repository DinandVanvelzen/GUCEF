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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CWorkspaceSwitcherForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkspaceSwitcherForm::CWorkspaceSwitcherForm( void )
    : CFormEx()
    , m_manager( GUCEF_NULL )
    , m_shortTitleWidth( DefaultShortTitleWidth )
    , m_shortTitles( false )
    , m_syncing( false )
    , m_laidOutWidth( -1 )
    , m_frameSubscribed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkspaceSwitcherForm::CWorkspaceSwitcherForm( CIGUIContext* context )
    : CFormEx( context )
    , m_manager( GUCEF_NULL )
    , m_shortTitleWidth( DefaultShortTitleWidth )
    , m_shortTitles( false )
    , m_syncing( false )
    , m_laidOutWidth( -1 )
    , m_frameSubscribed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkspaceSwitcherForm::~CWorkspaceSwitcherForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceSwitcherForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = CFormLayout::AddWidgetNode( layout, "Panel", "WorkspaceSwitcherForm", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* tabs = CFormLayout::AddWidgetNode( *root, "TabControl", "Tabs", "0,0 0,0", "1,0 1,0" );
    CFormLayout::SetWidgetNodeProperty( *tabs, EWidgetProperty_TabSizing, "Content" );
    CFormLayout::SetWidgetNodeProperty( *tabs, EWidgetProperty_TextOverflow, "Ellipsis" );
    CFormLayout::SetWidgetNodeProperty( *tabs, EWidgetProperty_TabHeight, CORE::Int32ToString( SwitcherHeight ) );
    if ( !LoadLayout( layout ) )
        return false;
    Refresh();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();

    CWidget* tabs = GetWidget( "Tabs" );
    if ( GUCEF_NULL != tabs )
    {
        TEventCallback callback( this, &CWorkspaceSwitcherForm::OnTabChanged );
        SubscribeTo( tabs, CTabControl::ActiveTabChangedEvent, callback );
    }
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        TEventCallback callback( this, &CWorkspaceSwitcherForm::OnFrameRendered );
        SubscribeTo( context, CGUIContext::FrameRenderedEvent, callback );
        m_frameSubscribed = true;
    }
    m_laidOutWidth = -1;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::SetManager( CWorkspaceManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback callback( this, &CWorkspaceSwitcherForm::OnManagerChanged );
        SubscribeTo( m_manager, CWorkspaceManager::WorkspacesChangedEvent, callback );
        SubscribeTo( m_manager, CWorkspaceManager::WorkspaceChangedEvent, callback );
        SubscribeTo( m_manager, CWorkspaceManager::SwitchCancelledEvent, callback );
    }
    Refresh();
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager*
CWorkspaceSwitcherForm::GetManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::SetShortTitleWidth( UInt32 width )
{GUCEF_TRACE;

    m_shortTitleWidth = width;
    Refresh();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkspaceSwitcherForm::GetShortTitleWidth( void ) const
{GUCEF_TRACE;

    return m_shortTitleWidth;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceSwitcherForm::AreShortTitlesShown( void ) const
{GUCEF_TRACE;

    return m_shortTitles;
}

/*-------------------------------------------------------------------------*/

CTabControl*
CWorkspaceSwitcherForm::GetTabControl( void )
{GUCEF_TRACE;

    return GetWidgetAs< CTabControl >( "Tabs" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceSwitcherForm::WantsShortTitles( void )
{GUCEF_TRACE;

    CTabControl* tabs = GetTabControl();
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == m_manager || GUCEF_NULL == tabs || GUCEF_NULL == context )
        return false;
    const UInt32 contextWidth = context->GetLogicalWidth();
    if ( m_shortTitleWidth > 0 && contextWidth > 0 && contextWidth <= m_shortTitleWidth )
        return true;

    // the full titles with their padding and badges, as TabSizing Content makes the tabs
    const Int32 room = tabs->GetRect().width;
    if ( room <= 0 )
        return false;
    const CString& font = tabs->GetPropertyRef( EWidgetProperty_Font );
    Int32 needed = 0;
    for ( UInt32 i=0; i<m_manager->GetCount(); ++i )
    {
        const CWorkspace* workspace = m_manager->GetAt( i );
        Int32 width = 0, height = 0;
        context->MeasureText( font, workspace->GetTitle(), 0, width, height );
        Int32 tab = width + 2 * (Int32) CTabControl::TAB_TEXT_PADDING;
        const CString badge = workspace->GetBadge();
        if ( "*" == badge )
            tab += (Int32) CTabControl::BADGE_DOT_SIZE + (Int32) CTabControl::BADGE_GAP;
        else
        if ( !badge.IsNULLOrEmpty() )
        {
            Int32 badgeWidth = 0;
            context->MeasureText( font, badge, 0, badgeWidth, height );
            tab += badgeWidth + 2 * (Int32) CTabControl::BADGE_PADDING + (Int32) CTabControl::BADGE_GAP;
        }
        needed += tab > (Int32) CTabControl::MIN_TAB_WIDTH ? tab : (Int32) CTabControl::MIN_TAB_WIDTH;
    }
    return needed > room;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceSwitcherForm::GetTabText( UInt32 index )
{GUCEF_TRACE;

    CTabControl* tabs = GetTabControl();
    return GUCEF_NULL != tabs ? tabs->GetTabTitle( index ) : CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspaceSwitcherForm::GetTabTooltip( UInt32 index ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
        return CString::Empty;
    const CWorkspace* workspace = m_manager->GetAt( index );
    if ( GUCEF_NULL == workspace )
        return CString::Empty;
    CString tooltip = workspace->GetTooltip();
    if ( tooltip.IsNULLOrEmpty() )
        tooltip = workspace->GetTitle();
    const CString chord = m_manager->GetSwitchShortcuts().GetShortcutText( CWorkspaceManager::GetSwitchActionId( workspace->GetId() ) );
    if ( !chord.IsNULLOrEmpty() )
        tooltip += " (" + chord + ")";
    return tooltip;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::Refresh( void )
{GUCEF_TRACE;

    CTabControl* tabs = GetTabControl();
    if ( GUCEF_NULL == tabs )
        return;

    m_shortTitles = WantsShortTitles();
    CWidget::TStringVector titles, tooltips, badges;
    const UInt32 count = GUCEF_NULL != m_manager ? m_manager->GetCount() : 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CWorkspace* workspace = m_manager->GetAt( i );
        titles.push_back( m_shortTitles ? workspace->GetShortTitle() : workspace->GetTitle() );
        tooltips.push_back( GetTabTooltip( i ) );
        badges.push_back( workspace->GetBadge() );
    }
    m_syncing = true;
    tabs->SetStringListProperty( EWidgetProperty_Tabs, titles );
    tabs->SetStringListProperty( "TabTooltips", tooltips );
    tabs->SetStringListProperty( EWidgetProperty_TabBadges, badges );
    m_syncing = false;
    SelectActive();
    m_laidOutWidth = tabs->GetRect().width;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::SelectActive( void )
{GUCEF_TRACE;

    CTabControl* tabs = GetTabControl();
    if ( GUCEF_NULL == tabs )
        return;
    const Int32 active = GUCEF_NULL != m_manager ? m_manager->GetIndexOf( m_manager->GetActiveId() ) : -1;
    if ( tabs->GetActiveTab() == active )
        return;
    m_syncing = true;
    tabs->SetProperty( EWidgetProperty_ActiveTab, CORE::Int32ToString( active ) );
    m_syncing = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspaceSwitcherForm::ActivateTab( UInt32 index )
{GUCEF_TRACE;

    const CWorkspace* workspace = GUCEF_NULL != m_manager ? m_manager->GetAt( index ) : GUCEF_NULL;
    if ( GUCEF_NULL == workspace )
        return false;
    const bool switched = m_manager->SwitchTo( workspace->GetId() );
    // the tab of the workspace that is shown: the new one, or the old one while the switch waits or after it was refused
    SelectActive();
    return switched;
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::OnTabChanged( CORE::CNotifier* notifier    ,
                                      const CORE::CEvent& eventId  ,
                                      CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_syncing )
        return;
    CTabControl* tabs = GetTabControl();
    const Int32 index = GUCEF_NULL != tabs ? tabs->GetActiveTab() : -1;
    if ( index >= 0 )
        ActivateTab( (UInt32) index );
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::OnManagerChanged( CORE::CNotifier* notifier    ,
                                          const CORE::CEvent& eventId  ,
                                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::OnFrameRendered( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the titles are chosen again only when the room of the tabs changed
    CTabControl* tabs = GetTabControl();
    if ( GUCEF_NULL != tabs && tabs->GetRect().width != m_laidOutWidth )
        Refresh();
}

/*-------------------------------------------------------------------------*/

void
CWorkspaceSwitcherForm::OnNotify( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_manager )
    {
        m_manager = GUCEF_NULL;
        Refresh();
        return;
    }
    CFormEx::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspaceSwitcherForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CWorkspaceSwitcherForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#include "AssetWorkbenchLib_CWorkbenchFrame.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

GUI::CWidget*
MakeFramePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* colour )
{
    GUI::CWidget* panel = context.CreateWidget( "Panel", name, parent );
    if ( GUCEF_NULL == panel )
        return GUCEF_NULL;
    panel->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    panel->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, colour );
    return panel;
}

/** "<relative>,<absolute>" of a position or size component */
CORE::CString
Part( const char* relative, Int32 absolute )
{
    return CORE::CString( relative ) + "," + CORE::Int32ToString( absolute );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchFrame::DrawerChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchFrame::DrawerChangedEvent";
const CORE::CEvent CWorkbenchFrame::AssetChipActivatedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchFrame::AssetChipActivatedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchFrame::RegisterEvents( void )
{GUCEF_TRACE;

    DrawerChangedEvent.Initialize();
    AssetChipActivatedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchFrame::DrawerPageToString( TDrawerPage page )
{GUCEF_TRACE;

    if ( DRAWERPAGE_CHANGES == page )
        return "changes";
    if ( DRAWERPAGE_AGENT == page )
        return "agent";
    return DRAWERPAGE_JOBS == page ? CORE::CString( "jobs" ) : CORE::CString( "messages" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::StringToDrawerPage( const CORE::CString& text, TDrawerPage& page )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( "messages" == lower )
        page = DRAWERPAGE_MESSAGES;
    else
    if ( "jobs" == lower )
        page = DRAWERPAGE_JOBS;
    else
    if ( "changes" == lower )
        page = DRAWERPAGE_CHANGES;
    else
    if ( "agent" == lower )
        page = DRAWERPAGE_AGENT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchFrame::CWorkbenchFrame( void )
    : CORE::CObservingNotifier()
    , m_context( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_topBar( GUCEF_NULL )
    , m_menuHost( GUCEF_NULL )
    , m_menuBar( GUCEF_NULL )
    , m_switcherHost( GUCEF_NULL )
    , m_assetChip( GUCEF_NULL )
    , m_bar( GUCEF_NULL )
    , m_deck( GUCEF_NULL )
    , m_drawer( GUCEF_NULL )
    , m_drawerTabs( GUCEF_NULL )
    , m_drawerClose( GUCEF_NULL )
    , m_statusHost( GUCEF_NULL )
    , m_workspaces()
    , m_switcher( GUCEF_NULL )
    , m_statusStrip( GUCEF_NULL )
    , m_assetText()
    , m_drawerPage( DRAWERPAGE_MESSAGES )
    , m_drawerOpen( false )
    , m_barVisible( false )
    , m_syncingTabs( false )
    , m_topBarHeight( (UInt32) TopBarHeight )
    , m_stripHeight( (UInt32) StatusStripHeight )
    , m_menuWidth( 0 )
    , m_laidOutHeight( 0 )
    , m_laidOutWidth( 0 )
    , m_switcherWidth( 0 )
    , m_laidOut( false )
{GUCEF_TRACE;

    RegisterEvents();
    for ( UInt32 i=0; i<(UInt32) DRAWERPAGE_COUNT; ++i )
        m_drawerPages[ i ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWorkbenchFrame::~CWorkbenchFrame()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    if ( IsBuilt() )
        return true;
    m_context = &context;
    m_root = &root;

    // top bar: the menus, the switcher of the workspaces, the asset chip
    m_topBar = MakeFramePanel( context, "TopBar", &root, "22,24,30,255" );
    m_menuHost = MakeFramePanel( context, "MenuHost", m_topBar, "0,0,0,0" );
    m_switcherHost = MakeFramePanel( context, "SwitcherHost", m_topBar, "0,0,0,0" );
    m_assetChip = context.CreateWidget( "Button", "AssetChip", m_topBar );
    // the room of the workspaces, the drawer and the status strip
    m_bar = MakeFramePanel( context, "BarHost", &root, "36,44,62,255" );
    m_deck = MakeFramePanel( context, "Deck", &root, "0,0,0,0" );
    m_drawer = MakeFramePanel( context, "Drawer", &root, "30,32,40,255" );
    m_statusHost = MakeFramePanel( context, "StatusHost", &root, "22,24,30,255" );
    if ( GUCEF_NULL == m_topBar || GUCEF_NULL == m_menuHost || GUCEF_NULL == m_switcherHost || GUCEF_NULL == m_assetChip ||
         GUCEF_NULL == m_bar || GUCEF_NULL == m_deck || GUCEF_NULL == m_drawer || GUCEF_NULL == m_statusHost )
        return false;
    m_assetChip->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    m_assetChip->SetProperty( GUI::EWidgetProperty_Text, "Nothing open" );
    m_assetChip->SetProperty( GUI::EWidgetProperty_Tooltip, "The asset that is open; click for the places opened lately" );
    TEventCallback chipCallback( this, &CWorkbenchFrame::OnAssetChipActivated );
    SubscribeTo( m_assetChip, GUI::CWidget::ActivatedEvent, chipCallback );

    // the drawer: the pages as tabs, Close at the right of the tabs
    m_drawerTabs = GUI::CWidget::As< GUI::CTabControl >( context.CreateWidget( "TabControl", "DrawerTabs", m_drawer ) );
    m_drawerClose = context.CreateWidget( "Button", "DrawerClose", m_drawer );
    if ( GUCEF_NULL == m_drawerTabs || GUCEF_NULL == m_drawerClose )
        return false;
    m_drawerTabs->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_drawerTabs->SetProperty( GUI::EWidgetProperty_Size, Part( "1", -(Int32) DrawerCloseWidth ) + " 1,0" );
    m_drawerTabs->SetProperty( GUI::EWidgetProperty_Tabs, "Messages\nJobs\nChanges\nAgent" );
    m_drawerTabs->SetProperty( GUI::EWidgetProperty_TabSizing, "Content" );
    m_drawerTabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<(UInt32) DRAWERPAGE_COUNT; ++i )
    {
        GUI::CWidget* page = context.CreateWidget( "TabContentPane", "DrawerTabsPage" + CORE::UInt32ToString( i ), m_drawerTabs );
        static const char* const hosts[ DRAWERPAGE_COUNT ] = { "MessagesHost", "JobsHost", "ChangesHost", "AgentHost" };
        m_drawerPages[ i ] = GUCEF_NULL != page ? MakeFramePanel( context, hosts[ i ], page, "0,0,0,0" ) : GUCEF_NULL;
        if ( GUCEF_NULL == m_drawerPages[ i ] )
            return false;
    }
    m_drawerClose->SetProperty( GUI::EWidgetProperty_Position, Part( "1", -(Int32) DrawerCloseWidth + 4 ) + " 0,2" );
    m_drawerClose->SetProperty( GUI::EWidgetProperty_Size, "0,72 0,24" );
    m_drawerClose->SetProperty( GUI::EWidgetProperty_Text, "Close" );
    m_drawerClose->SetProperty( GUI::EWidgetProperty_Tooltip, "Close the drawer (Ctrl+M messages, Ctrl+J jobs open it again)" );
    TEventCallback closeCallback( this, &CWorkbenchFrame::OnDrawerCloseActivated );
    SubscribeTo( m_drawerClose, GUI::CWidget::ActivatedEvent, closeCallback );
    TEventCallback tabCallback( this, &CWorkbenchFrame::OnDrawerTabChanged );
    SubscribeTo( m_drawerTabs, GUI::CTabControl::ActiveTabChangedEvent, tabCallback );
    m_drawer->SetVisibility( false );
    m_bar->SetVisibility( false );

    // the forms of the frame
    m_switcher = GUCEF_NEW GUI::CWorkspaceSwitcherForm( &context );
    m_statusStrip = GUCEF_NEW GUI::CStatusStripForm( &context );
    if ( !m_switcher->Build( m_switcherHost ) || !m_statusStrip->Build( m_statusHost ) )
        return false;
    if ( !m_workspaces.Attach( context, *m_deck ) )
        return false;
    m_switcher->SetManager( &m_workspaces );

    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_switcher )
        m_switcher->SetManager( GUCEF_NULL );
    while ( m_workspaces.GetCount() > 0 )
        m_workspaces.Remove( m_workspaces.GetAt( 0 )->GetId() );
    m_workspaces.Detach();
    if ( GUCEF_NULL != m_statusStrip )
        m_statusStrip->SetActivityService( GUCEF_NULL );
    GUCEF_DELETE m_switcher;        m_switcher = GUCEF_NULL;
    GUCEF_DELETE m_statusStrip;     m_statusStrip = GUCEF_NULL;
    m_context = GUCEF_NULL;
    m_root = GUCEF_NULL;
    m_topBar = GUCEF_NULL;
    m_menuHost = GUCEF_NULL;
    m_menuBar = GUCEF_NULL;
    m_switcherHost = GUCEF_NULL;
    m_assetChip = GUCEF_NULL;
    m_bar = GUCEF_NULL;
    m_barVisible = false;
    m_deck = GUCEF_NULL;
    m_drawer = GUCEF_NULL;
    m_drawerTabs = GUCEF_NULL;
    m_drawerClose = GUCEF_NULL;
    for ( UInt32 i=0; i<(UInt32) DRAWERPAGE_COUNT; ++i )
        m_drawerPages[ i ] = GUCEF_NULL;
    m_statusHost = GUCEF_NULL;
    m_drawerOpen = false;
    m_laidOut = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::IsBuilt( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::SetMenuBar( GUI::CWidget* menuBar )
{GUCEF_TRACE;

    m_menuBar = menuBar;
    if ( GUCEF_NULL != m_menuBar )
    {
        m_menuBar->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        m_menuBar->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    }
    m_laidOut = false;
    Relayout();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget* CWorkbenchFrame::GetMenuHost( void ) const { return m_menuHost; }
GUI::CWidget* CWorkbenchFrame::GetTopBar( void ) const { return m_topBar; }
GUI::CWidget* CWorkbenchFrame::GetBarHost( void ) const { return m_bar; }
bool CWorkbenchFrame::IsBarVisible( void ) const { return m_barVisible; }
GUI::CWidget* CWorkbenchFrame::GetDeckHost( void ) const { return m_deck; }
GUI::CWidget* CWorkbenchFrame::GetDrawer( void ) const { return m_drawer; }
GUI::CTabControl* CWorkbenchFrame::GetDrawerTabs( void ) const { return m_drawerTabs; }
GUI::CWorkspaceManager& CWorkbenchFrame::GetWorkspaces( void ) { return m_workspaces; }
GUI::CWorkspaceSwitcherForm* CWorkbenchFrame::GetSwitcher( void ) const { return m_switcher; }
GUI::CStatusStripForm* CWorkbenchFrame::GetStatusStrip( void ) const { return m_statusStrip; }
GUI::CWidget* CWorkbenchFrame::GetAssetChip( void ) const { return m_assetChip; }
bool CWorkbenchFrame::IsDrawerOpen( void ) const { return m_drawerOpen; }
CWorkbenchFrame::TDrawerPage CWorkbenchFrame::GetDrawerPage( void ) const { return m_drawerPage; }
UInt32 CWorkbenchFrame::GetTopBarHeight( void ) const { return m_topBarHeight; }
UInt32 CWorkbenchFrame::GetStatusStripHeight( void ) const { return m_stripHeight; }

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchFrame::GetWantedStripHeight( void ) const
{GUCEF_TRACE;

    // a line of the text of the cells in their fonts, at least StatusStripHeight (a larger font, a larger line spacing)
    Int32 line = 0;
    GUI::CWidget* strip = GUCEF_NULL != m_statusStrip ? m_statusStrip->GetRootWidget() : GUCEF_NULL;
    if ( GUCEF_NULL != m_context && GUCEF_NULL != strip )
    {
        const GUI::CWidget::TWidgetVector& cells = strip->GetChildren();
        for ( size_t i=0; i<cells.size(); ++i )
        {
            const GUI::CWidget* text = GUCEF_NULL != cells[ i ] ? cells[ i ]->FindWidget( "Text" ) : GUCEF_NULL;
            if ( GUCEF_NULL == text )
                continue;
            const Int32 height = m_context->GetMinimumLineHeight( text->GetPropertyRef( GUI::EWidgetProperty_Font ) );
            if ( height > line )
                line = height;
        }
    }
    return line > (Int32) StatusStripHeight ? (UInt32) line : (UInt32) StatusStripHeight;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchFrame::GetDrawerPageHost( TDrawerPage page ) const
{GUCEF_TRACE;

    return page < DRAWERPAGE_COUNT ? m_drawerPages[ page ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::SetBarVisible( bool isVisible )
{GUCEF_TRACE;

    if ( !IsBuilt() || isVisible == m_barVisible )
        return;
    m_barVisible = isVisible;
    m_bar->SetVisibility( isVisible );
    Relayout();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::SetAsset( const CORE::CString& text, const CORE::CString& tooltip )
{GUCEF_TRACE;

    m_assetText = text;
    if ( GUCEF_NULL == m_assetChip )
        return;
    m_assetChip->SetProperty( GUI::EWidgetProperty_Text, text.IsNULLOrEmpty() ? CORE::CString( "Nothing open" ) : text );
    m_assetChip->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip.IsNULLOrEmpty() ? CORE::CString( "Nothing is open; click for the places opened lately" ) : tooltip );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchFrame::GetAssetText( void ) const
{GUCEF_TRACE;

    return m_assetText;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::OpenDrawer( TDrawerPage page )
{GUCEF_TRACE;

    if ( !IsBuilt() || page >= DRAWERPAGE_COUNT )
        return false;
    const bool changed = !m_drawerOpen || page != m_drawerPage;
    m_drawerPage = page;
    if ( GUCEF_NULL != m_drawerTabs && m_drawerTabs->GetActiveTab() != (Int32) page )
    {
        m_syncingTabs = true;
        m_drawerTabs->SetActiveTab( (UInt32) page );
        m_syncingTabs = false;
    }
    if ( !m_drawerOpen )
    {
        m_drawerOpen = true;
        m_drawer->SetVisibility( true );
        Relayout();
    }
    if ( changed )
        NotifyDrawerChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::CloseDrawer( void )
{GUCEF_TRACE;

    if ( !m_drawerOpen )
        return false;
    m_drawerOpen = false;
    if ( GUCEF_NULL != m_drawer )
        m_drawer->SetVisibility( false );
    Relayout();
    NotifyDrawerChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchFrame::ToggleDrawer( TDrawerPage page )
{GUCEF_TRACE;

    if ( m_drawerOpen && page == m_drawerPage )
        return CloseDrawer();
    return OpenDrawer( page );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::NotifyDrawerChanged( void )
{GUCEF_TRACE;

    CORE::TCloneableString page( m_drawerOpen ? DrawerPageToString( m_drawerPage ) : CORE::CString::Empty );
    NotifyObservers( DrawerChangedEvent, &page );
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchFrame::GetMenuWidth( void ) const
{GUCEF_TRACE;

    Int32 width = 0, height = 0;
    if ( GUCEF_NULL == m_menuBar || !m_menuBar->GetNaturalSize( width, height ) || width <= 0 )
        return 0;
    return (UInt32) width + 8;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchFrame::GetSwitcherWidth( void ) const
{GUCEF_TRACE;

    // the tabs of the workspaces at the width of their titles
    GUI::CTabControl* tabs = GUCEF_NULL != m_switcher ? m_switcher->GetTabControl() : GUCEF_NULL;
    if ( GUCEF_NULL == tabs )
        return 0;
    Int32 width = 0;
    for ( UInt32 i=0; i<tabs->GetTabCount(); ++i )
        width += tabs->GetTabWidth( i );
    return width + 8;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::Relayout( void )
{GUCEF_TRACE;

    if ( !IsBuilt() )
        return;

    // the top bar is as high as the text of the menus needs, at least TopBarHeight
    UInt32 topHeight = (UInt32) TopBarHeight;
    Int32 naturalWidth = 0, naturalHeight = 0;
    if ( GUCEF_NULL != m_menuBar && m_menuBar->GetNaturalSize( naturalWidth, naturalHeight ) && naturalHeight > (Int32) topHeight )
        topHeight = (UInt32) naturalHeight;
    m_topBarHeight = topHeight;
    m_menuWidth = GetMenuWidth();
    const Int32 top = (Int32) topHeight;
    m_stripHeight = GetWantedStripHeight();
    const Int32 strip = (Int32) m_stripHeight;
    const Int32 menu = (Int32) m_menuWidth;
    m_switcherWidth = GetSwitcherWidth();
    // the chip gets what the menus and the tabs leave, up to its width; too little and it is not shown
    const Int32 width = (Int32) m_context->GetLogicalWidth();
    Int32 chip = width - menu - 8 - m_switcherWidth - 12;
    if ( chip > (Int32) AssetChipWidth )
        chip = (Int32) AssetChipWidth;
    if ( chip < (Int32) AssetChipMinWidth )
        chip = 0;
    m_assetChip->SetVisibility( chip > 0 );

    m_topBar->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_topBar->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "0", top ) );
    m_menuHost->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_menuHost->SetProperty( GUI::EWidgetProperty_Size, Part( "0", menu ) + " 1,0" );
    m_switcherHost->SetProperty( GUI::EWidgetProperty_Position, Part( "0", menu + 8 ) + " 0,0" );
    m_switcherHost->SetProperty( GUI::EWidgetProperty_Size, Part( "1", -( menu + 8 + chip + ( chip > 0 ? 12 : 4 ) ) ) + " 1,0" );
    m_assetChip->SetProperty( GUI::EWidgetProperty_Position, Part( "1", -( chip + 4 ) ) + " 0,3" );
    m_assetChip->SetProperty( GUI::EWidgetProperty_Size, Part( "0", chip ) + " 1,-6" );
    m_statusHost->SetProperty( GUI::EWidgetProperty_Position, "0,0 " + Part( "1", -strip ) );
    m_statusHost->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "0", strip ) );

    // the bar is below the top bar and takes its room from the workspaces
    const Int32 bar = m_barVisible ? (Int32) BarHeight : 0;
    m_bar->SetProperty( GUI::EWidgetProperty_Position, "0,0 " + Part( "0", top ) );
    m_bar->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "0", (Int32) BarHeight ) );
    m_deck->SetProperty( GUI::EWidgetProperty_Position, "0,0 " + Part( "0", top + bar ) );
    if ( !m_drawerOpen )
    {
        m_deck->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "1", -( top + bar + strip ) ) );
    }
    else
    {
        // the room below the top bar: the drawer DrawerPercent of it, at least DrawerMinHeight while the deck keeps DeckMinHeight
        const Int32 inner = (Int32) m_context->GetLogicalHeight() - top - bar - strip;
        Int32 drawer = inner * (Int32) DrawerPercent / 100;
        if ( drawer < (Int32) DrawerMinHeight )
            drawer = (Int32) DrawerMinHeight;
        if ( drawer > inner - (Int32) DeckMinHeight )
            drawer = inner - (Int32) DeckMinHeight;
        if ( drawer < 0 )
            drawer = 0;
        m_deck->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "1", -( top + bar + strip + drawer ) ) );
        m_drawer->SetProperty( GUI::EWidgetProperty_Position, "0,0 " + Part( "1", -( strip + drawer ) ) );
        m_drawer->SetProperty( GUI::EWidgetProperty_Size, "1,0 " + Part( "0", drawer ) );
    }
    m_laidOutHeight = m_context->GetLogicalHeight();
    m_laidOutWidth = m_context->GetLogicalWidth();
    m_laidOut = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::Update( void )
{GUCEF_TRACE;

    if ( !IsBuilt() )
        return;
    // the text of the menus decides the height of the top bar and the room of the menus (a font of another size)
    UInt32 height = (UInt32) TopBarHeight;
    Int32 naturalWidth = 0, naturalHeight = 0;
    if ( GUCEF_NULL != m_menuBar && m_menuBar->GetNaturalSize( naturalWidth, naturalHeight ) && naturalHeight > (Int32) height )
        height = (UInt32) naturalHeight;
    // and an open drawer the height of the window
    if ( !m_laidOut || height != m_topBarHeight || GetMenuWidth() != m_menuWidth || GetSwitcherWidth() != m_switcherWidth || GetWantedStripHeight() != m_stripHeight ||
         m_context->GetLogicalWidth() != m_laidOutWidth || ( m_drawerOpen && m_context->GetLogicalHeight() != m_laidOutHeight ) )
        Relayout();

    // the layout of the resolution class of the deck: a top bar that changed its height changed the deck
    m_workspaces.CheckViewSize();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::OnAssetChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( AssetChipActivatedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::OnDrawerCloseActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CloseDrawer();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchFrame::OnDrawerTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_syncingTabs || GUCEF_NULL == m_drawerTabs )
        return;
    const Int32 active = m_drawerTabs->GetActiveTab();
    if ( active < 0 || active >= (Int32) DRAWERPAGE_COUNT || (TDrawerPage) active == m_drawerPage )
        return;
    m_drawerPage = (TDrawerPage) active;
    if ( m_drawerOpen )
        NotifyDrawerChanged();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchFrame::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchFrame";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

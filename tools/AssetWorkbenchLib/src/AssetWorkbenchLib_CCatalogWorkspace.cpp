/*
 *  AssetWorkbenchLib: the Asset Catalog mode of the workbench: find an asset, see it, understand it, hand it to another mode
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetWorkbenchLib_CCatalogWorkspace.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#include "AssetWorkbenchLib_CRiggingWorkspace.h"
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#include "AssetWorkbenchLib_CPhotoboothWorkspace.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#include "AssetWorkbenchLib_CWorkbenchHelp.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHELP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CCatalogWorkspace::WorkspaceId = "catalog";
const CORE::CString CCatalogWorkspace::ActionGrid = "catalog.grid";
const CORE::CString CCatalogWorkspace::ActionViewer = "catalog.viewer";
const CORE::CString CCatalogWorkspace::ActionPhotobooth = "catalog.photobooth";
const CORE::CString CCatalogWorkspace::ActionAnimator = "catalog.animator";
const CORE::CString CCatalogWorkspace::ActionRigging = "catalog.rigging";
const CORE::CString CCatalogWorkspace::ActionReveal = "catalog.reveal";

namespace {

/** Backspace in the viewer: back to the grid, as Esc */
const char* const GridByBackspace = "catalog.gridbybackspace";

}
const CORE::CString CCatalogWorkspace::LegacyWorkspaceId = "workbench";
const CORE::CString CCatalogWorkspace::PreviewToggleSet = "catalog.preview";
const CORE::CString CCatalogWorkspace::ViewerToggleSet = "catalog.viewer";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The part of the height of the right panel the preview takes in the grid state */
const char* const PreviewHeight = "1,0 0.42,0";
const char* const HandoffsBelowPreview = "0,0 0.42,0";
const char* const InspectorBelowPreview = "0,0 0.42,32";
const char* const InspectorBelowPreviewSize = "1,0 0.58,-32";

/** The width of the right panel per resolution class */
const UInt32 RightWidthCompact = 360;
const UInt32 RightWidthStandard = 440;
const UInt32 RightWidthWide = 560;

/** The default layout for a window of the width: the right panel per resolution class */
void
MakeDefaultLayout( UInt32 width, GUI::CLayoutState& layout )
{
    layout.Clear();
    if ( 0 == width )
        return;
    const GUI::CWorkspaceManager::EResolutionClass resolutionClass = GUI::CWorkspaceManager::GetResolutionClass( width );
    UInt32 right = RightWidthStandard;
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == resolutionClass )
        right = RightWidthCompact;
    else
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == resolutionClass )
        right = RightWidthWide;
    if ( right * 3 > width )
        right = width / 3;
    layout.SetSplitRatio( "catalog.Split", 1.0f - (Float32) right / (Float32) width );
    layout.SetFolded( "catalog.Right", false );
}

/** A width of the window per resolution class, for the layout a migration writes */
const UInt32 ClassWidths[ GUI::CWorkspaceManager::RESOLUTIONCLASS_COUNT ] = { 1600, 1920, 3440 };

/** The viewer pages */
const UInt32 ViewerPage3D = CCatalogWorkspace::VIEWERPAGE_3D;
const UInt32 ViewerPageImage = CCatalogWorkspace::VIEWERPAGE_IMAGE;
const UInt32 ViewerPageUv = CCatalogWorkspace::VIEWERPAGE_UV;
const UInt32 ViewerPageScene = CCatalogWorkspace::VIEWERPAGE_SCENE;

GUI::CWidget*
MakePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* position, const char* size )
{
    GUI::CWidget* panel = context.CreateWidget( "Panel", name, parent );
    if ( GUCEF_NULL == panel )
        return GUCEF_NULL;
    panel->SetProperty( GUI::EWidgetProperty_Position, position );
    panel->SetProperty( GUI::EWidgetProperty_Size, size );
    panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return panel;
}

GUI::CWidget*
MakeButton( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& text, const CORE::CString& tooltip )
{
    GUI::CWidget* button = context.CreateWidget( "Button", name, parent );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return button;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::IsHandoffFor( EHandoff handoff, EAssetKind kind )
{GUCEF_TRACE;

    switch ( handoff )
    {
        case HANDOFF_PHOTOBOOTH: return ASSETKIND_MODEL == kind || ASSETKIND_SCENE == kind || ASSETKIND_MATERIAL == kind || ASSETKIND_PARTICLE == kind;
        case HANDOFF_ANIMATOR:
        case HANDOFF_RIGGING: return ASSETKIND_MODEL == kind;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::IsViewerKind( EAssetKind kind )
{GUCEF_TRACE;

    return ASSETKIND_MODEL == kind || ASSETKIND_SCENE == kind || ASSETKIND_TEXTURE == kind || ASSETKIND_IMAGE == kind ||
           ASSETKIND_MATERIAL == kind || ASSETKIND_PARTICLE == kind || ASSETKIND_SKELETON == kind;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::MigrateLegacySettings( const CORE::CDataNode* legacyLayout, CORE::CDataNode& workspaces )
{GUCEF_TRACE;

    bool changed = false;
    if ( GUCEF_NULL != workspaces.FindChild( LegacyWorkspaceId ) )
    {
        workspaces.DelChild( LegacyWorkspaceId );
        changed = true;
    }
    const CORE::CDataNode::TKeyValuePair* active = workspaces.GetAttribute( "Active" );
    if ( GUCEF_NULL != active && LegacyWorkspaceId == active->second.AsString( CORE::CString::Empty, true ) )
    {
        workspaces.SetAttribute( "Active", WorkspaceId );
        changed = true;
    }
    if ( GUCEF_NULL == legacyLayout )
        return changed;

    // a Catalog the user shaped already keeps its own layout
    CORE::CDataNode* catalog = workspaces.FindChild( WorkspaceId );
    const CORE::CDataNode* catalogLayout = GUCEF_NULL != catalog ? catalog->FindChild( "Layout" ) : GUCEF_NULL;
    if ( GUCEF_NULL != catalogLayout && catalogLayout->HasChildren() )
        return changed;

    // in the legacy layout the inspector is the right side ("RightSide"); the preset Preview has it folded, Browse and Review open
    const CORE::CDataNode::TKeyValuePair* preset = legacyLayout->GetAttribute( "active" );
    const CORE::CString presetName = GUCEF_NULL != preset ? preset->second.AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
    bool rightFolded = presetName.Equals( "Preview", false );
    const CORE::CDataNode* current = legacyLayout->FindChild( "Current" );
    GUI::CLayoutState currentState;
    bool folded = false;
    if ( !rightFolded && presetName.IsNULLOrEmpty() && GUCEF_NULL != current && currentState.Load( *current ) && currentState.TryGetFolded( "RightSide", folded ) )
        rightFolded = folded;

    if ( GUCEF_NULL == catalog )
        catalog = workspaces.AddChild( WorkspaceId );
    if ( GUCEF_NULL == catalog )
        return changed;
    catalog->DelChild( "Layout" );
    CORE::CDataNode* layoutNode = catalog->AddChild( "Layout" );
    if ( GUCEF_NULL == layoutNode )
        return true;
    if ( rightFolded )
    {
        for ( UInt32 c=0; c<(UInt32) GUI::CWorkspaceManager::RESOLUTIONCLASS_COUNT; ++c )
        {
            GUI::CLayoutState state;
            MakeDefaultLayout( ClassWidths[ c ], state );
            state.SetFolded( "catalog.Right", true );
            CORE::CDataNode* classNode = layoutNode->AddChild( GUI::CWorkspaceManager::ResolutionClassToString( (GUI::CWorkspaceManager::EResolutionClass) c ) );
            if ( GUCEF_NULL != classNode )
                state.Save( *classNode );
        }
    }
    // the Browse preset is the grid of the Catalog
    if ( GUCEF_NULL == catalog->FindChild( "State" ) )
    {
        CORE::CDataNode* stateNode = catalog->AddChild( "State" );
        if ( GUCEF_NULL != stateNode )
            stateNode->SetAttribute( "State", "grid" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CCatalogWorkspace::CCatalogWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Asset Catalog", "Catalog" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_split( GUCEF_NULL )
    , m_centre( GUCEF_NULL )
    , m_grid( GUCEF_NULL )
    , m_viewer( GUCEF_NULL )
    , m_viewerBar( GUCEF_NULL )
    , m_backButton( GUCEF_NULL )
    , m_title( GUCEF_NULL )
    , m_viewerTabs( GUCEF_NULL )
    , m_right( GUCEF_NULL )
    , m_previewHost( GUCEF_NULL )
    , m_handoffRow( GUCEF_NULL )
    , m_openButton( GUCEF_NULL )
    , m_revealButton( GUCEF_NULL )
    , m_inspectorHost( GUCEF_NULL )
    , m_borrowed()
    , m_state( STATE_GRID )
    , m_active( false )
    , m_subscribed( false )
    , m_viewerPath()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) VIEWERPAGE_COUNT; ++i )
        m_viewerPages[ i ] = GUCEF_NULL;
    for ( UInt32 i=0; i<(UInt32) HANDOFF_COUNT; ++i )
        m_handoffButtons[ i ] = GUCEF_NULL;

    // the keys of the Catalog, asked only while it is active (after the global keys of the window)
    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );
}

/*-------------------------------------------------------------------------*/

CCatalogWorkspace::~CCatalogWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        GiveBack();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCatalogWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "Find an asset, see it and understand it: the folders and packs with thumbnails, the preview, the inspector; a double click opens the viewer";
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    m_context = &context;
    root.SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicCatalog );

    // the centre (the grid or the viewer) and the right panel (the preview, the handoffs and the inspector), the right one folds
    m_split = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", "catalog.Split", &root ) );
    if ( GUCEF_NULL == m_split )
        return false;
    m_split->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_split->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_split->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, "0.77" );
    m_split->SetProperty( GUI::EWidgetProperty_SplitRatio, "0.77" );
    m_split->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    m_split->SetProperty( GUI::EWidgetProperty_FirstMinSize, "320" );
    m_split->SetProperty( GUI::EWidgetProperty_SecondMinSize, "220" );
    m_split->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_centre = MakePanel( context, "catalog.Centre", m_split, "0,0 0,0", "1,0 1,0" );
    m_right = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", "catalog.Right", m_split ) );
    if ( GUCEF_NULL == m_centre || GUCEF_NULL == m_right )
        return false;
    m_right->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_right->SetProperty( GUI::EWidgetProperty_Dock, "Right" );
    m_right->SetProperty( GUI::EWidgetProperty_TitleHeight, "22" );
    m_right->SetProperty( GUI::EWidgetProperty_Title, "Preview and inspector" );
    m_right->SetProperty( GUI::EWidgetProperty_Tooltip, "Fold the preview and the inspector away or bring them back (F10)" );
    m_right->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );

    // the grid: the forms of the content browser are borrowed into it while the Catalog is active
    m_grid = MakePanel( context, "catalog.Grid", m_centre, "0,0 0,0", "1,0 1,0" );
    // the viewer: Back and the title, and the pages 3D, Image and UV
    m_viewer = MakePanel( context, "catalog.Viewer", m_centre, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_grid || GUCEF_NULL == m_viewer )
        return false;
    m_viewer->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicViews );
    const CORE::CString barSize = "1,0 0," + CORE::UInt32ToString( ViewerBarHeight );
    m_viewerBar = MakePanel( context, "catalog.ViewerBar", m_viewer, "0,0 0,0", barSize.C_String() );
    if ( GUCEF_NULL == m_viewerBar )
        return false;
    m_viewerBar->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,33,40,255" );
    m_backButton = MakeButton( context, "catalog.Back", m_viewerBar, "< Back", "Back to the grid with the same folder and selection (Esc)" );
    m_title = context.CreateWidget( "Label", "catalog.Title", m_viewerBar );
    if ( GUCEF_NULL == m_backButton || GUCEF_NULL == m_title )
        return false;
    m_backButton->SetProperty( GUI::EWidgetProperty_Position, "0,4 0,3" );
    m_backButton->SetProperty( GUI::EWidgetProperty_Size, "0,90 0,24" );
    m_title->SetProperty( GUI::EWidgetProperty_Position, "0,104 0,0" );
    m_title->SetProperty( GUI::EWidgetProperty_Size, "1,-108 1,0" );
    m_title->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    m_title->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    m_title->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_title->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    m_viewerTabs = context.CreateWidget( "TabControl", "catalog.ViewerTabs", m_viewer );
    if ( GUCEF_NULL == m_viewerTabs )
        return false;
    const CORE::CString tabsPosition = "0,0 0," + CORE::UInt32ToString( ViewerBarHeight );
    const CORE::CString tabsSize = "1,0 1,-" + CORE::UInt32ToString( ViewerBarHeight );
    m_viewerTabs->SetProperty( GUI::EWidgetProperty_Position, tabsPosition );
    m_viewerTabs->SetProperty( GUI::EWidgetProperty_Size, tabsSize );
    m_viewerTabs->SetProperty( GUI::EWidgetProperty_Tabs, "3D\nImage\nUV\nScene" );
    m_viewerTabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<(UInt32) VIEWERPAGE_COUNT; ++i )
    {
        m_viewerPages[ i ] = context.CreateWidget( "TabContentPane", "catalog.ViewerTabsPage" + CORE::UInt32ToString( i ), m_viewerTabs );
        if ( GUCEF_NULL == m_viewerPages[ i ] )
            return false;
    }
    m_viewerPages[ ViewerPageScene ]->SetProperty( GUI::EWidgetProperty_Tooltip, "The nodes of a scene; the inspector shows the selected node" );
    m_viewer->SetVisibility( false );

    // right: the preview (the shared 3D view in the grid state), the handoffs and the inspector
    m_previewHost = MakePanel( context, "catalog.PreviewHost", m_right, "0,0 0,0", PreviewHeight );
    m_handoffRow = MakePanel( context, "catalog.Handoffs", m_right, HandoffsBelowPreview, "1,0 0,32" );
    m_inspectorHost = MakePanel( context, "catalog.InspectorHost", m_right, InspectorBelowPreview, InspectorBelowPreviewSize );
    if ( GUCEF_NULL == m_previewHost || GUCEF_NULL == m_handoffRow || GUCEF_NULL == m_inspectorHost )
        return false;
    m_previewHost->SetProperty( GUI::EWidgetProperty_BackgroundColour, "20,22,28,255" );
    m_openButton = MakeButton( context, "catalog.Open", m_handoffRow, "View", "Open the asset in the viewer of the Catalog (a double click does it too)" );
    m_handoffButtons[ HANDOFF_PHOTOBOOTH ] = MakeButton( context, "catalog.Photobooth", m_handoffRow, "Photo", "Open the asset in Photobooth: frame it, light it and take pictures (Ctrl+P)" );
    m_handoffButtons[ HANDOFF_ANIMATOR ] = MakeButton( context, "catalog.Animator", m_handoffRow, "Animate", "Open the model in Animator: its clips, the clip library and clip authoring (Ctrl+Shift+A)" );
    m_handoffButtons[ HANDOFF_RIGGING ] = MakeButton( context, "catalog.Rigging", m_handoffRow, "Rig", "Open the model in Rigging: the bones, joint edit and the skin weights (Ctrl+Shift+R)" );
    m_revealButton = MakeButton( context, "catalog.Reveal", m_handoffRow, "Reveal", "Go to the folder of the asset that is shown and select it (Ctrl+Shift+E)" );
    if ( GUCEF_NULL == m_openButton || GUCEF_NULL == m_revealButton )
        return false;
    for ( UInt32 i=0; i<(UInt32) HANDOFF_COUNT; ++i )
        if ( GUCEF_NULL == m_handoffButtons[ i ] )
            return false;

    // the tool bars of the shared 3D view: small in the preview; the viewer has the look of the asset, its UV layout and the corrections of
    // how it stands (up axis, placement), the editing choices are the other modes
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    CWorkbenchStageView::TToggleSet preview;
    preview.toggleIds.push_back( CWorkbenchStageView::ToggleDisplay );
    preview.toggleIds.push_back( CWorkbenchStageView::ToggleView );
    preview.toggleIds.push_back( CWorkbenchStageView::TogglePresentation );
    stageView.SetToggleSet( PreviewToggleSet, preview );
    CWorkbenchStageView::TToggleSet viewer;
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleDisplay );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleLighting );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleView );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleGrid );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleAxes );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleBounds );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleBloom );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleBones );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleCloth );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleHair );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleRigLogic );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleUv );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleShape );
    viewer.toggleIds.push_back( CWorkbenchStageView::ToggleUpAxis );
    viewer.toggleIds.push_back( CWorkbenchStageView::TogglePlacement );
    viewer.toggleIds.push_back( CWorkbenchStageView::TogglePresentation );
    viewer.skeletonChoiceCount = (Int32) CWorkbenchStageView::SKELETONCHOICE_JOINTS;
    stageView.SetToggleSet( ViewerToggleSet, viewer );

    // what the Catalog follows: the browser (double click, selection, its menu), what is shown, its own buttons
    TEventCallback buttonCallback( this, &CCatalogWorkspace::OnButtonActivated );
    SubscribeTo( m_backButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    SubscribeTo( m_openButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    SubscribeTo( m_revealButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    for ( UInt32 i=0; i<(UInt32) HANDOFF_COUNT; ++i )
        SubscribeTo( m_handoffButtons[ i ], GUI::CWidget::ActivatedEvent, buttonCallback );
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( GUCEF_NULL != browser )
    {
        TEventCallback activatedCallback( this, &CCatalogWorkspace::OnBrowserItemActivated );
        SubscribeTo( browser, GUI::CContentBrowserForm::ItemActivatedEvent, activatedCallback );
        TEventCallback selectionCallback( this, &CCatalogWorkspace::OnBrowserSelectionChanged );
        SubscribeTo( browser, GUI::CContentBrowserForm::SelectionChangedEvent, selectionCallback );
        TEventCallback actionCallback( this, &CCatalogWorkspace::OnBrowserItemAction );
        SubscribeTo( browser, GUI::CContentBrowserForm::ItemActionEvent, actionCallback );
    }
    TEventCallback assetCallback( this, &CCatalogWorkspace::OnAssetChanged );
    SubscribeTo( &m_shell.GetAssetContext(), CWorkbenchAssetContext::AssetChangedEvent, assetCallback );
    m_subscribed = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

    MakeDefaultLayout( width, layout );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCatalogWorkspace::GetLocation( void ) const
{GUCEF_TRACE;

    return STATE_VIEWER == m_state ? "viewer:" + m_viewerPath : CORE::CString( "grid" );
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::RestoreLocation( const CORE::CString& location )
{GUCEF_TRACE;

    if ( "grid" == location || location.IsNULLOrEmpty() )
        return ShowGrid();
    if ( 0 == location.HasSubstr( "viewer:" ) )
        return ShowViewer( location.CutChars( 7, true ) );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !m_active )
    {
        m_active = true;
        // the forms of the shell: the open strip, the path and the browser in the grid; the inspector at the right; the image and the
        // UV layout on the pages of the viewer (each fills the host it gets, as it filled the one it came from)
        GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
        GUI::COpenActionStripForm* openStrip = m_shell.GetOpenStrip();
        GUI::CBreadcrumbBar* breadcrumb = m_shell.GetBreadcrumbBar();
        if ( GUCEF_NULL != openStrip && GUCEF_NULL != openStrip->GetRootWidget() )
            Borrow( openStrip->GetRootWidget()->GetParentWidget(), m_grid );
        if ( GUCEF_NULL != breadcrumb )
            Borrow( breadcrumb->GetParentWidget(), m_grid );
        if ( GUCEF_NULL != browser && GUCEF_NULL != browser->GetRootWidget() )
            Borrow( browser->GetRootWidget()->GetParentWidget(), m_grid );
        // the details of the asset: the inspector and the History tab
        if ( GUCEF_NULL != m_shell.GetAssetDetails() )
            Borrow( m_shell.GetAssetDetails(), m_inspectorHost );
        if ( GUCEF_NULL != m_shell.GetImageView() )
            Borrow( m_shell.GetImageView()->GetRootWidget(), m_viewerPages[ ViewerPageImage ] );
        if ( GUCEF_NULL != m_shell.GetUvView() )
            Borrow( m_shell.GetUvView()->GetRootWidget(), m_viewerPages[ ViewerPageUv ] );
        GUI::CContentBrowserForm* sceneBrowser = m_shell.GetSceneBrowser();
        if ( GUCEF_NULL != sceneBrowser && GUCEF_NULL != sceneBrowser->GetRootWidget() )
            Borrow( sceneBrowser->GetRootWidget()->GetParentWidget(), m_viewerPages[ ViewerPageScene ] );
    }
    if ( "viewer" == argument )
        m_state = STATE_VIEWER;
    else
    if ( "grid" == argument )
        m_state = STATE_GRID;
    else
    if ( 0 == argument.HasSubstr( "viewer:" ) )
    {
        ApplyState();
        ShowViewer( argument.CutChars( 7, true ) );
    }
    ApplyState();
    RestoreCamera();
    UpdateHandoffs();
    UpdateItemActions();
    UpdateViewerTitle();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    KeepCamera();
    m_shell.SetExtraItemActions( GUI::TContextMenuItemVector() );
    GiveBack();
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveHome();
    stageView.SetActiveToggleSet( CORE::CString::Empty );
    m_active = false;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( ActionGrid == actionId || actionId == GridByBackspace )
    {
        // Esc in the grid is not the Catalog's: it goes on to what has the focus
        if ( STATE_VIEWER != m_state )
            return false;
        return ShowGrid();
    }
    if ( ActionViewer == actionId )
        return ShowViewer( GetSubjectPath() );
    if ( ActionReveal == actionId )
        return Reveal();
    EHandoff handoff = HANDOFF_COUNT;
    if ( ActionPhotobooth == actionId )
        handoff = HANDOFF_PHOTOBOOTH;
    else
    if ( ActionAnimator == actionId )
        handoff = HANDOFF_ANIMATOR;
    else
    if ( ActionRigging == actionId )
        handoff = HANDOFF_RIGGING;
    if ( HANDOFF_COUNT == handoff )
        return false;
    const bool done = Handoff( handoff, problem );
    if ( !done )
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Catalog: " << problem );
    return done;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCatalogWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return "Asset";
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::GetMenuItems( GUI::TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    const EAssetKind kind = GetSubjectKind();
    items.push_back( GUI::CContextMenuItem( ActionViewer, "Open", "Enter", IsViewerKind( kind ) ) );
    items.push_back( GUI::CContextMenuItem( ActionPhotobooth, "Open in Photobooth", "Ctrl+P", IsHandoffFor( HANDOFF_PHOTOBOOTH, kind ) ) );
    items.push_back( GUI::CContextMenuItem( ActionAnimator, "Open in Animator", "Ctrl+Shift+A", IsHandoffFor( HANDOFF_ANIMATOR, kind ) ) );
    items.push_back( GUI::CContextMenuItem( ActionRigging, "Open in Rigging", "Ctrl+Shift+R", IsHandoffFor( HANDOFF_RIGGING, kind ) ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionReveal, "Reveal", "Ctrl+Shift+E", m_shell.GetAssetContext().HasShown() ) );
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "State", STATE_VIEWER == m_state ? "viewer" : "grid" );
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( GUCEF_NULL != browser )
        node.SetAttribute( "TileSize", browser->GetThumbnailSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    // the viewer needs an asset: a new session starts in the grid, the size of the tiles comes back
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    const UInt32 tileSize = node.GetAttributeValueOrChildValueByName( "TileSize" ).AsUInt32( 0, true );
    if ( GUCEF_NULL != browser && tileSize > 0 )
        browser->SetThumbnailSize( tileSize );
    return true;
}

/*-------------------------------------------------------------------------*/

CCatalogWorkspace::EState
CCatalogWorkspace::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::ShowViewer( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CWorkbenchAssetContext& context = m_shell.GetAssetContext();
    CORE::CString path = vfsPath.IsNULLOrEmpty() ? context.GetShownPath() : CAssetMounter::NormalizePath( vfsPath );
    if ( path.IsNULLOrEmpty() )
        return false;
    const EAssetKind kind = CAssetTypeResolver::GetKind( path );
    if ( !IsViewerKind( kind ) && !( path == context.GetShownPath() && IsViewerKind( context.GetShownKind() ) ) )
        return false;
    if ( path != context.GetShownPath() && !OpenSubject( path ) )
        return false;
    m_viewerPath = path;
    m_state = STATE_VIEWER;
    if ( m_active )
    {
        ApplyState();
        ShowViewerPageOfKind( path == context.GetShownPath() ? context.GetShownKind() : kind );
        UpdateViewerTitle();
        UpdateHandoffs();
    }
    NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::ShowGrid( void )
{GUCEF_TRACE;

    m_state = STATE_GRID;
    if ( m_active )
    {
        ApplyState();
        UpdateHandoffs();
    }
    NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::Handoff( EHandoff handoff, CORE::CString& problem )
{GUCEF_TRACE;

    // a multi-selection goes to Photobooth as its queue, the first of it is opened
    const CORE::CString::StringVector queue = HANDOFF_PHOTOBOOTH == handoff ? GetSelectedPhotoPaths() : CORE::CString::StringVector();
    const CORE::CString path = queue.size() > 1 ? queue[ 0 ] : GetSubjectPath();
    if ( path.IsNULLOrEmpty() )
    {
        problem = "There is no asset to hand over: select one";
        return false;
    }
    const EAssetKind kind = CAssetTypeResolver::GetKind( path );
    if ( !IsHandoffFor( handoff, kind ) )
    {
        problem = "Open in " + CORE::CString( HANDOFF_PHOTOBOOTH == handoff ? "Photobooth" : ( HANDOFF_ANIMATOR == handoff ? "Animator" : "Rigging" ) ) +
                  " does not apply to a " + CAssetTypeResolver::GetKindName( kind );
        return false;
    }
    if ( path != m_shell.GetAssetContext().GetShownPath() && !OpenSubject( path ) )
    {
        problem = m_shell.GetAssetContext().GetVetoReason().IsNULLOrEmpty() ? CORE::CString( "The asset cannot be opened" ) : m_shell.GetAssetContext().GetVetoReason();
        return false;
    }
    CWorkbenchFrame* frame = m_shell.GetFrame();
    if ( GUCEF_NULL == frame )
    {
        problem = "The window has no modes";
        return false;
    }

    // Photobooth is a mode of its own
    if ( HANDOFF_PHOTOBOOTH == handoff )
    {
        CPhotoboothWorkspace* photobooth = m_shell.GetPhotoboothWorkspace();
        if ( GUCEF_NULL == photobooth )
        {
            problem = "There is no Photobooth";
            return false;
        }
        photobooth->SetQueue( queue.size() > 1 ? queue : CORE::CString::StringVector() );
        if ( !frame->GetWorkspaces().SwitchTo( CPhotoboothWorkspace::WorkspaceId, "handoff" ) || !photobooth->IsActive() )
        {
            problem = "Photobooth cannot be shown now";
            return false;
        }
        return true;
    }

    // Rigging is a mode of its own: it adopts the view of the Catalog and starts the joint edit of the rest pose
    if ( HANDOFF_RIGGING == handoff )
    {
        CRiggingWorkspace* rigging = m_shell.GetRiggingWorkspace();
        if ( GUCEF_NULL == rigging || !frame->GetWorkspaces().SwitchTo( CRiggingWorkspace::WorkspaceId, "handoff" ) || !rigging->IsActive() )
        {
            problem = "Rigging cannot be shown now";
            return false;
        }
        return true;
    }

    // the Animator is a mode of its own, with its own camera (framed on the motion)
    CAnimatorWorkspace* animator = m_shell.GetAnimatorWorkspace();
    if ( HANDOFF_ANIMATOR != handoff || GUCEF_NULL == animator || !frame->GetWorkspaces().SwitchTo( CAnimatorWorkspace::WorkspaceId, "handoff" ) || !animator->IsActive() )
    {
        problem = "The Animator cannot be shown now";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::Reveal( void )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( m_shell.GetAssetContext().GetShownPath() );
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( path.IsNULLOrEmpty() || GUCEF_NULL == browser )
        return false;
    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString folder = slash > 0 ? "/" + path.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString( "/" );
    const CORE::CString name = slash >= 0 ? path.SubstrFromRange( (UInt32) slash + 1, path.Length() ) : path;
    if ( !browser->NavigateTo( CWorkbenchShell::GetVfsRootNameOfPath( folder ), folder ) )
        return false;
    CORE::CString::StringVector names;
    names.push_back( name );
    browser->SelectNames( names );
    if ( STATE_VIEWER == m_state )
        ShowGrid();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCatalogWorkspace::GetSubjectPath( void ) const
{GUCEF_TRACE;

    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( STATE_GRID == m_state && GUCEF_NULL != browser && CWorkbenchShell::IsVfsRootName( browser->GetCurrentRootName() ) )
    {
        // a file that is selected is the subject, also one that has no view (it has no handoffs then); a folder is not
        const CORE::CString::StringVector selected = browser->GetSelectedPaths();
        if ( 1 == selected.size() && ASSETKIND_FOLDER != CAssetTypeResolver::GetKind( selected[ 0 ] ) && !CWorkbenchShell::IsPackageFile( selected[ 0 ] ) &&
             !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( CAssetMounter::NormalizePath( selected[ 0 ] ) ) )
            return CAssetMounter::NormalizePath( selected[ 0 ] );
    }
    return m_shell.GetAssetContext().GetShownPath();
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CCatalogWorkspace::GetSelectedPhotoPaths( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( STATE_GRID != m_state || GUCEF_NULL == browser || !CWorkbenchShell::IsVfsRootName( browser->GetCurrentRootName() ) )
        return paths;
    const CORE::CString::StringVector selected = browser->GetSelectedPaths();
    for ( size_t i=0; i<selected.size(); ++i )
    {
        const CORE::CString path = CAssetMounter::NormalizePath( selected[ i ] );
        if ( IsHandoffFor( HANDOFF_PHOTOBOOTH, CAssetTypeResolver::GetKind( path ) ) && !CWorkbenchShell::IsPackageFile( selected[ i ] ) )
            paths.push_back( path );
    }
    return paths;
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::IsHandoffShown( EHandoff handoff ) const
{GUCEF_TRACE;

    return handoff >= 0 && handoff < HANDOFF_COUNT && GUCEF_NULL != m_handoffButtons[ handoff ] && m_handoffButtons[ handoff ]->IsVisible();
}

/*-------------------------------------------------------------------------*/

GUI::CSplitter* CCatalogWorkspace::GetSplitter( void ) const { return m_split; }
GUI::CFoldablePanel* CCatalogWorkspace::GetRightPanel( void ) const { return m_right; }
GUI::CWidget* CCatalogWorkspace::GetPreviewHost( void ) const { return m_previewHost; }
GUI::CWidget* CCatalogWorkspace::GetViewerHost( void ) const { return m_viewerPages[ ViewerPage3D ]; }
GUI::CWidget* CCatalogWorkspace::GetViewerPageHost( EViewerPage page ) const { return page >= 0 && page < VIEWERPAGE_COUNT ? m_viewerPages[ page ] : GUCEF_NULL; }

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::ShowViewerPage( EViewerPage page )
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_viewerTabs );
    if ( GUCEF_NULL == tabs || page < 0 || page >= VIEWERPAGE_COUNT )
        return false;
    tabs->SetActiveTab( (UInt32) page );
    return true;
}

/*-------------------------------------------------------------------------*/

CCatalogWorkspace::EViewerPage
CCatalogWorkspace::GetViewerPage( void ) const
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_viewerTabs );
    if ( GUCEF_NULL == tabs || tabs->GetActiveTab() < 0 || tabs->GetActiveTab() >= (Int32) VIEWERPAGE_COUNT )
        return VIEWERPAGE_COUNT;
    return (EViewerPage) tabs->GetActiveTab();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CCatalogWorkspace::GetHandoffButton( EHandoff handoff ) const
{GUCEF_TRACE;

    return handoff >= 0 && handoff < HANDOFF_COUNT ? m_handoffButtons[ handoff ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::Borrow( GUI::CWidget* widget, GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || GUCEF_NULL == host || GUCEF_NULL == widget->GetParentWidget() )
        return;
    SBorrowed borrowed;
    borrowed.widget = widget;
    borrowed.home = widget->GetParentWidget();
    if ( widget->SetParentWidget( host ) )
        m_borrowed.push_back( borrowed );
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::GiveBack( void )
{GUCEF_TRACE;

    // the last borrowed first: each goes back below the widget it came from
    while ( !m_borrowed.empty() )
    {
        const SBorrowed borrowed = m_borrowed.back();
        m_borrowed.pop_back();
        borrowed.widget->SetParentWidget( borrowed.home );
    }
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::ApplyState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_grid || GUCEF_NULL == m_viewer )
        return;
    const bool viewer = STATE_VIEWER == m_state;
    m_grid->SetVisibility( !viewer );
    m_viewer->SetVisibility( viewer );
    // the preview is the grid's; in the viewer the handoffs and the inspector take the height of the right panel
    m_previewHost->SetVisibility( !viewer );
    m_handoffRow->SetProperty( GUI::EWidgetProperty_Position, viewer ? "0,0 0,0" : HandoffsBelowPreview );
    m_inspectorHost->SetProperty( GUI::EWidgetProperty_Position, viewer ? "0,0 0,32" : InspectorBelowPreview );
    m_inspectorHost->SetProperty( GUI::EWidgetProperty_Size, viewer ? "1,0 1,-32" : InspectorBelowPreviewSize );
    // Esc goes back to the grid in the viewer only: in the grid it is the key of what has the focus
    // and so does Backspace (as Back in a browser; in the grid it is the browser's: the folder up)
    if ( viewer )
    {
        GetShortcuts().Bind( ActionGrid, INPUT::KEYCODE_ESCAPE, 0 );
        GetShortcuts().Bind( GridByBackspace, INPUT::KEYCODE_BACK, 0 );
    }
    else
    {
        GetShortcuts().Unbind( ActionGrid );
        GetShortcuts().Unbind( GridByBackspace );
    }
    if ( m_active )
        PlaceView();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::PlaceView( void )
{GUCEF_TRACE;

    CWorkbenchStageView& stageView = m_shell.GetStageView();
    if ( STATE_VIEWER == m_state )
    {
        stageView.MoveTo( *m_viewerPages[ ViewerPage3D ] );
        stageView.SetActiveToggleSet( ViewerToggleSet );
    }
    else
    {
        stageView.MoveTo( *m_previewHost );
        stageView.SetActiveToggleSet( PreviewToggleSet );
    }
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::UpdateHandoffs( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_handoffRow )
        return;
    // only what applies to the kind is there; the buttons share the row
    const EAssetKind kind = GetSubjectKind();
    GUI::CWidget* shown[ HANDOFF_COUNT + 2 ];
    UInt32 count = 0;
    const bool canView = STATE_GRID == m_state && IsViewerKind( kind );
    m_openButton->SetVisibility( canView );
    if ( canView )
        shown[ count++ ] = m_openButton;
    for ( UInt32 i=0; i<(UInt32) HANDOFF_COUNT; ++i )
    {
        const bool applies = IsHandoffFor( static_cast< EHandoff >( i ), kind );
        m_handoffButtons[ i ]->SetVisibility( applies );
        if ( applies )
            shown[ count++ ] = m_handoffButtons[ i ];
    }
    const bool canReveal = m_shell.GetAssetContext().HasShown();
    m_revealButton->SetVisibility( canReveal );
    if ( canReveal )
        shown[ count++ ] = m_revealButton;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString position = CORE::FloatToString( (Float32) i / (Float32) count ) + ",4 0,4";
        const CORE::CString size = CORE::FloatToString( 1.0f / (Float32) count ) + ",-6 0,24";
        shown[ i ]->SetProperty( GUI::EWidgetProperty_Position, position );
        shown[ i ]->SetProperty( GUI::EWidgetProperty_Size, size );
    }
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::UpdateItemActions( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    // the context menu of the browser: the handoffs that apply to the selected file, and Reveal of what is shown
    GUI::TContextMenuItemVector actions;
    GUI::CContentBrowserForm* browser = m_shell.GetBrowser();
    if ( GUCEF_NULL != browser && CWorkbenchShell::IsVfsRootName( browser->GetCurrentRootName() ) )
    {
        const CORE::CString::StringVector selected = browser->GetSelectedPaths();
        const EAssetKind kind = 1 == selected.size() ? CAssetTypeResolver::GetKind( selected[ 0 ] ) : ASSETKIND_OTHER;
        if ( IsViewerKind( kind ) )
            actions.push_back( GUI::CContextMenuItem( ActionViewer, "Open", "Enter", true ) );
        const CORE::CString::StringVector photos = GetSelectedPhotoPaths();
        if ( photos.size() > 1 )
            actions.push_back( GUI::CContextMenuItem( ActionPhotobooth, "Open " + CORE::UInt32ToString( (UInt32) photos.size() ) + " in Photobooth (queue)", "Ctrl+P", true ) );
        else
        if ( IsHandoffFor( HANDOFF_PHOTOBOOTH, kind ) )
            actions.push_back( GUI::CContextMenuItem( ActionPhotobooth, "Open in Photobooth", "Ctrl+P", true ) );
        if ( IsHandoffFor( HANDOFF_ANIMATOR, kind ) )
            actions.push_back( GUI::CContextMenuItem( ActionAnimator, "Open in Animator", "Ctrl+Shift+A", true ) );
        if ( IsHandoffFor( HANDOFF_RIGGING, kind ) )
            actions.push_back( GUI::CContextMenuItem( ActionRigging, "Open in Rigging", "Ctrl+Shift+R", true ) );
    }
    if ( m_shell.GetAssetContext().HasShown() )
    {
        if ( !actions.empty() )
            actions.push_back( GUI::CContextMenuItem::Separator() );
        actions.push_back( GUI::CContextMenuItem( ActionReveal, "Reveal what is shown", "Ctrl+Shift+E", true ) );
    }
    m_shell.SetExtraItemActions( actions );
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::UpdateViewerTitle( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_title )
        return;
    const CWorkbenchAssetContext& context = m_shell.GetAssetContext();
    const CORE::CString path = context.HasShown() ? context.GetShownPath() : m_viewerPath;
    CORE::CString text = CORE::ExtractFilename( path );
    if ( text.IsNULLOrEmpty() )
        text = path;
    if ( CWorkbenchAssetContext::LOADSTATE_LOADING == context.GetLoadState() )
        text += "  (opening...)";
    else
    if ( !context.GetSourceDescription().IsNULLOrEmpty() )
        text += "  -  " + GetBriefSourceDescription( context.GetSourceDescription() );
    m_title->SetProperty( GUI::EWidgetProperty_Text, text );
    m_title->SetProperty( GUI::EWidgetProperty_Tooltip, context.GetSourceDescription().IsNULLOrEmpty() ? path : path + "\n" + context.GetSourceDescription() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCatalogWorkspace::GetBriefSourceDescription( const CORE::CString& description )
{GUCEF_TRACE;

    if ( description.Lowercase().HasSubstr( "quick look", true ) < 0 )
        return description;
    CORE::CString brief = "quick look, not converted";
    // the command is named after the engine of the window, which is the word behind "Convert for "
    static const CORE::CString command = "use Convert for ";
    const Int32 at = description.HasSubstr( command, true );
    if ( at >= 0 )
    {
        UInt32 end = (UInt32) at + command.Length();
        while ( end < description.Length() && ';' != description[ end ] && ',' != description[ end ] && ' ' != description[ end ] )
            ++end;
        brief += "; " + description.SubstrFromRange( (UInt32) at, end );
    }
    if ( description.HasSubstr( "Prefer cooked output is off", true ) >= 0 )
        brief += "; Prefer cooked output is off";
    return brief;
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::ShowViewerPageOfKind( EAssetKind kind )
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_viewerTabs );
    if ( GUCEF_NULL == tabs )
        return;
    tabs->SetActiveTab( ASSETKIND_TEXTURE == kind || ASSETKIND_IMAGE == kind ? ViewerPageImage : ViewerPage3D );
}

/*-------------------------------------------------------------------------*/

EAssetKind
CCatalogWorkspace::GetSubjectKind( void ) const
{GUCEF_TRACE;

    const CORE::CString path = GetSubjectPath();
    if ( path.IsNULLOrEmpty() )
        return ASSETKIND_OTHER;
    const CWorkbenchAssetContext& context = m_shell.GetAssetContext();
    return path == context.GetShownPath() ? context.GetShownKind() : CAssetTypeResolver::GetKind( path );
}

/*-------------------------------------------------------------------------*/

bool
CCatalogWorkspace::OpenSubject( const CORE::CString& path )
{GUCEF_TRACE;

    // the shell asks the documents with edits first (the asset context) and opens as the browser does
    return m_shell.OpenAssetInteractive( path ) && m_shell.GetAssetContext().GetVetoReason().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::KeepCamera( void )
{GUCEF_TRACE;

    m_shell.GetStageView().KeepCamera( WorkspaceId, m_shell.GetAssetContext().GetShownPath() );
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::RestoreCamera( void )
{GUCEF_TRACE;

    // the Catalog's own camera: as it was for this asset, else framed on the asset
    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( path.IsNULLOrEmpty() )
        return;
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    if ( !stageView.RestoreCamera( WorkspaceId, path ) )
        stageView.FrameCamera();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnBrowserItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    // the shell opened it (it subscribed first); a double click on something the viewer shows opens the viewer, in the Catalog
    const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == path || CWorkbenchShell::IsPackageFile( path->GetData() ) )
        return;
    const CORE::CString vfsPath = CAssetMounter::NormalizePath( path->GetData() );
    if ( !IsViewerKind( CAssetTypeResolver::GetKind( vfsPath ) ) )
        return;
    m_viewerPath = vfsPath;
    m_state = STATE_VIEWER;
    ApplyState();
    ShowViewerPageOfKind( CAssetTypeResolver::GetKind( vfsPath ) );
    UpdateViewerTitle();
    UpdateHandoffs();
    NotifyLocationChanged();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnBrowserSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    UpdateHandoffs();
    UpdateItemActions();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnBrowserItemAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* action = static_cast< const CORE::TCloneableString* >( eventData );
    if ( !m_active || GUCEF_NULL == action )
        return;
    const CORE::CString& id = action->GetData();
    if ( ActionViewer == id || ActionPhotobooth == id || ActionAnimator == id || ActionRigging == id || ActionReveal == id )
        HandleAction( id );
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    const CWorkbenchAssetContext& context = m_shell.GetAssetContext();
    if ( STATE_VIEWER == m_state && context.HasShown() )
    {
        m_viewerPath = context.GetShownPath();
        ShowViewerPageOfKind( context.GetShownKind() );
    }
    UpdateViewerTitle();
    UpdateHandoffs();
    UpdateItemActions();
}

/*-------------------------------------------------------------------------*/

void
CCatalogWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == m_backButton )
        ShowGrid();
    else
    if ( notifier == m_openButton )
        HandleAction( ActionViewer );
    else
    if ( notifier == m_revealButton )
        Reveal();
    else
    if ( notifier == m_handoffButtons[ HANDOFF_PHOTOBOOTH ] )
        HandleAction( ActionPhotobooth );
    else
    if ( notifier == m_handoffButtons[ HANDOFF_ANIMATOR ] )
        HandleAction( ActionAnimator );
    else
    if ( notifier == m_handoffButtons[ HANDOFF_RIGGING ] )
        HandleAction( ActionRigging );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CCatalogWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CCatalogWorkspace";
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

/*
 *  AssetWorkbenchLib: the Photobooth mode of the workbench: frame an asset, light it and take its pictures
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_GUI_CIMAGEFRAME_H
#include "gucefGUI_CImageFrame.h"
#define GUCEF_GUI_CIMAGEFRAME_H
#endif /* GUCEF_GUI_CIMAGEFRAME_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#include "AssetWorkbenchLib_CPhotoboothWorkspace.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#include "AssetWorkbenchLib_CPhotoboothMode.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */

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

const CORE::CString CPhotoboothWorkspace::WorkspaceId = "photobooth";
const CORE::CString CPhotoboothWorkspace::ActionTake = "photobooth.take";
const CORE::CString CPhotoboothWorkspace::ActionTakeAll = "photobooth.takeall";
const CORE::CString CPhotoboothWorkspace::ActionNext = "photobooth.next";
const CORE::CString CPhotoboothWorkspace::ActionPrevious = "photobooth.prev";
const CORE::CString CPhotoboothWorkspace::ActionFrame = "photobooth.frame";
const CORE::CString CPhotoboothWorkspace::ActionOpenFolder = "photobooth.folder";
const CORE::CString CPhotoboothWorkspace::ActionBack = "photobooth.back";
const CORE::CString CPhotoboothWorkspace::ToggleSet = "photobooth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The width of the right panel per resolution class */
const UInt32 RightWidthCompact = 340;
const UInt32 RightWidthStandard = 400;
const UInt32 RightWidthWide = 440;

/** The strip a folded side panel keeps */
const UInt32 FoldedStrip = 22;

/** The frames Take all lets the stage draw an asset that was opened before its picture is taken */
const UInt32 SettleFrames = 3;

/** The room of a tile of the shots strip */
const Int32 TileWidth = 104;
const Int32 TileGap = 8;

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
MakeButton( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& text, const CORE::CString& tooltip,
            const char* position, const char* size )
{
    GUI::CWidget* button = context.CreateWidget( "Button", name, parent );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Position, position );
    button->SetProperty( GUI::EWidgetProperty_Size, size );
    return button;
}

GUI::CWidget*
MakeLabel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* position, const char* size )
{
    GUI::CWidget* label = context.CreateWidget( "Label", name, parent );
    if ( GUCEF_NULL == label )
        return GUCEF_NULL;
    label->SetProperty( GUI::EWidgetProperty_Position, position );
    label->SetProperty( GUI::EWidgetProperty_Size, size );
    label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    label->SetProperty( GUI::EWidgetProperty_TextColour, "200,206,218,255" );
    label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return label;
}

CORE::CString
DescribeBytes( UInt64 bytes )
{
    if ( bytes >= 1024 * 1024 )
    {
        const UInt64 tenths = ( bytes * 10 + 512 * 1024 ) / ( 1024 * 1024 );
        return CORE::UInt64ToString( tenths / 10 ) + "." + CORE::UInt64ToString( tenths % 10 ) + " MB";
    }
    if ( bytes >= 1024 )
        return CORE::UInt64ToString( bytes / 1024 ) + " KB";
    return CORE::UInt64ToString( bytes ) + " bytes";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothWorkspace::SShot::SShot( void )
    : assetPath()
    , filePath()
    , fileName()
    , width( 0 )
    , height( 0 )
    , bytes( 0 )
    , thumbnail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::IsPhotoKind( EAssetKind kind )
{GUCEF_TRACE;

    return CCatalogWorkspace::IsHandoffFor( CCatalogWorkspace::HANDOFF_PHOTOBOOTH, kind );
}

/*-------------------------------------------------------------------------*/

CPhotoboothWorkspace::CPhotoboothWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Photobooth", "Photo" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_split( GUCEF_NULL )
    , m_queuePanel( GUCEF_NULL )
    , m_inner( GUCEF_NULL )
    , m_centreSplit( GUCEF_NULL )
    , m_viewHost( GUCEF_NULL )
    , m_emptyState( GUCEF_NULL )
    , m_shotsPanel( GUCEF_NULL )
    , m_shotsLabel( GUCEF_NULL )
    , m_right( GUCEF_NULL )
    , m_panelHost( GUCEF_NULL )
    , m_queueLabel( GUCEF_NULL )
    , m_queueList( GUCEF_NULL )
    , m_previousButton( GUCEF_NULL )
    , m_nextButton( GUCEF_NULL )
    , m_takeAllButton( GUCEF_NULL )
    , m_borrowedPanel( GUCEF_NULL )
    , m_borrowedPanelHome( GUCEF_NULL )
    , m_previousId()
    , m_framedPath()
    , m_queue()
    , m_shots()
    , m_framings()
    , m_takeAllPhase( TAKEALL_IDLE )
    , m_takeAllIndex( -1 )
    , m_takeAllActivity( 0 )
    , m_takeAllFrames( 0 )
    , m_takeAllWritten( 0 )
    , m_takeAllFailed( 0 )
    , m_active( false )
    , m_hadFirstShot( false )
{GUCEF_TRACE;

    // the keys of the mode
    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );

    for ( UInt32 i=0; i<(UInt32) MaxShots; ++i )
    {
        m_shotTiles[ i ] = GUCEF_NULL;
        m_shotImages[ i ] = GUCEF_NULL;
        m_shotNames[ i ] = GUCEF_NULL;
        m_shotTileAsset[ i ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

CPhotoboothWorkspace::~CPhotoboothWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        OnLeave();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "Take pictures of an asset: frame it, set the background, the lights, the size and the outputs, then Take picture (F12); Ctrl+F12 goes back";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothWorkspace::GetBadge( void ) const
{GUCEF_TRACE;

    // the assets of the queue, while there is more than one
    return m_queue.size() > 1 ? CORE::UInt32ToString( (UInt32) m_queue.size() ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    m_context = &context;
    root.SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicPhotobooth );

    // the queue (left, folds) | the rest; the rest: the view with the shots below it | the panel of the photobooth (right, folds)
    m_split = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", "photobooth.Split", &root ) );
    if ( GUCEF_NULL == m_split )
        return false;
    m_split->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_split->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_split->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, "0.13" );
    m_split->SetProperty( GUI::EWidgetProperty_SplitRatio, "0.13" );
    m_split->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    m_split->SetProperty( GUI::EWidgetProperty_FirstMinSize, "160" );
    m_split->SetProperty( GUI::EWidgetProperty_SecondMinSize, "480" );
    m_split->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_queuePanel = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", "photobooth.Queue", m_split ) );
    m_inner = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", "photobooth.Inner", m_split ) );
    if ( GUCEF_NULL == m_queuePanel || GUCEF_NULL == m_inner )
        return false;
    m_queuePanel->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_queuePanel->SetProperty( GUI::EWidgetProperty_Dock, "Left" );
    m_queuePanel->SetProperty( GUI::EWidgetProperty_TitleHeight, CORE::UInt32ToString( FoldedStrip ) );
    m_queuePanel->SetProperty( GUI::EWidgetProperty_Title, "Queue" );
    m_queuePanel->SetProperty( GUI::EWidgetProperty_Tooltip, "The assets sent to Photobooth together: Prev and Next (Page Up, Page Down), Take all (F9 folds it)" );
    m_inner->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_inner->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, "0.78" );
    m_inner->SetProperty( GUI::EWidgetProperty_SplitRatio, "0.78" );
    m_inner->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    m_inner->SetProperty( GUI::EWidgetProperty_FirstMinSize, "320" );
    m_inner->SetProperty( GUI::EWidgetProperty_SecondMinSize, "280" );
    m_inner->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_centreSplit = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", "photobooth.CentreSplit", m_inner ) );
    m_right = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", "photobooth.Right", m_inner ) );
    if ( GUCEF_NULL == m_centreSplit || GUCEF_NULL == m_right )
        return false;
    m_centreSplit->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_Orientation, "Vertical" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, "0.86" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_SplitRatio, "0.86" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_FirstMinSize, "200" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_SecondMinSize, "90" );
    m_centreSplit->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_right->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_right->SetProperty( GUI::EWidgetProperty_Dock, "Right" );
    m_right->SetProperty( GUI::EWidgetProperty_TitleHeight, CORE::UInt32ToString( FoldedStrip ) );
    m_right->SetProperty( GUI::EWidgetProperty_Title, "Photobooth" );
    m_right->SetProperty( GUI::EWidgetProperty_Tooltip, "Fold the photobooth panel away or bring it back (F10)" );
    m_right->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicPhotobooth );
    m_panelHost = MakePanel( context, "photobooth.PanelHost", m_right, "0,0 0,0", "1,0 1,0" );

    // the view: the shared 3D view comes here while the mode is shown; what it says while there is nothing to photograph is over it
    m_viewHost = MakePanel( context, "photobooth.ViewHost", m_centreSplit, "0,0 0,0", "1,0 1,0" );
    m_shotsPanel = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", "photobooth.Shots", m_centreSplit ) );
    if ( GUCEF_NULL == m_panelHost || GUCEF_NULL == m_viewHost || GUCEF_NULL == m_shotsPanel )
        return false;
    m_viewHost->SetProperty( GUI::EWidgetProperty_BackgroundColour, "20,22,28,255" );
    m_emptyState = context.CreateWidget( "Label", "photobooth.EmptyState", m_viewHost );
    if ( GUCEF_NULL != m_emptyState )
    {
        m_emptyState->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
        m_emptyState->SetProperty( GUI::EWidgetProperty_WordWrap, "true" );
    }

    // the shots of this session for the asset: a tile per picture, newest first; a click shows the file in the file manager
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_Dock, "Bottom" );
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_TitleHeight, CORE::UInt32ToString( FoldedStrip ) );
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_Title, "Shots" );
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_Tooltip, "The pictures taken of this asset in this session; a click on one shows its file in the file manager" );
    TEventCallback shotCallback( this, &CPhotoboothWorkspace::OnShotClicked );
    for ( UInt32 i=0; i<(UInt32) MaxShots; ++i )
    {
        const CORE::CString index = CORE::UInt32ToString( i );
        const CORE::CString position = "0," + CORE::Int32ToString( TileGap + (Int32) i * ( TileWidth + TileGap ) ) + " 0,4";
        const CORE::CString size = "0," + CORE::Int32ToString( TileWidth ) + " 1,-8";
        m_shotTiles[ i ] = MakePanel( context, "photobooth.Shot" + index, m_shotsPanel, position.C_String(), size.C_String() );
        if ( GUCEF_NULL == m_shotTiles[ i ] )
            return false;
        m_shotTiles[ i ]->SetProperty( GUI::EWidgetProperty_BackgroundColour, "32,35,44,255" );
        m_shotImages[ i ] = context.CreateWidget( "ImageFrame", "Image", m_shotTiles[ i ] );
        m_shotNames[ i ] = MakeLabel( context, "Name", m_shotTiles[ i ], "0,2 1,-18", "1,-4 0,18" );
        if ( GUCEF_NULL == m_shotImages[ i ] || GUCEF_NULL == m_shotNames[ i ] )
            return false;
        m_shotImages[ i ]->SetProperty( GUI::EWidgetProperty_Position, "0,4 0,4" );
        m_shotImages[ i ]->SetProperty( GUI::EWidgetProperty_Size, "1,-8 1,-24" );
        m_shotImages[ i ]->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        m_shotNames[ i ]->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
        m_shotTiles[ i ]->SetVisibility( false );
        SubscribeTo( m_shotTiles[ i ], GUI::CWidget::MouseClickEvent, shotCallback );
        SubscribeTo( m_shotImages[ i ], GUI::CWidget::MouseClickEvent, shotCallback );
        SubscribeTo( m_shotNames[ i ], GUI::CWidget::MouseClickEvent, shotCallback );
    }
    m_shotsLabel = MakeLabel( context, "photobooth.ShotsEmpty", m_shotsPanel, "0,8 0,0", "1,-16 1,0" );
    if ( GUCEF_NULL != m_shotsLabel )
        m_shotsLabel->SetProperty( GUI::EWidgetProperty_Text, "No pictures of this asset yet: Take picture (F12) puts them here" );

    // the queue: how many, the list, Prev, Next and Take all
    m_queueLabel = MakeLabel( context, "photobooth.QueueCount", m_queuePanel, "0,8 0,4", "1,-16 0,22" );
    m_queueList = context.CreateWidget( "Listbox", "photobooth.QueueList", m_queuePanel );
    m_previousButton = MakeButton( context, "photobooth.Prev", m_queuePanel, "Prev", "The previous asset of the queue (Page Up)", "0,8 1,-64", "0.5,-12 0,26" );
    m_nextButton = MakeButton( context, "photobooth.Next", m_queuePanel, "Next", "The next asset of the queue (Page Down)", "0.5,4 1,-64", "0.5,-12 0,26" );
    m_takeAllButton = MakeButton( context, "photobooth.TakeAll", m_queuePanel, "Take all", "Take the picture of every asset of the queue in turn, with the settings of the panel", "0,8 1,-34", "1,-16 0,26" );
    if ( GUCEF_NULL == m_queueLabel || GUCEF_NULL == m_queueList || GUCEF_NULL == m_previousButton || GUCEF_NULL == m_nextButton || GUCEF_NULL == m_takeAllButton )
        return false;
    m_queueList->SetProperty( GUI::EWidgetProperty_Position, "0,8 0,30" );
    m_queueList->SetProperty( GUI::EWidgetProperty_Size, "1,-16 1,-100" );
    m_queueList->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    TEventCallback buttonCallback( this, &CPhotoboothWorkspace::OnButtonActivated );
    SubscribeTo( m_previousButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    SubscribeTo( m_nextButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    SubscribeTo( m_takeAllButton, GUI::CWidget::ActivatedEvent, buttonCallback );
    TEventCallback queueCallback( this, &CPhotoboothWorkspace::OnQueueClicked );
    SubscribeTo( m_queueList, GUI::CListbox::ItemClickedEvent, queueCallback );

    // the tool bar of the view: the light rig, the view presets, Grid and Axes for the framing (never in the picture), and the
    // toggle of the photobooth itself (off goes back to the mode before)
    CWorkbenchStageView::TToggleSet toggles;
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleLighting );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleView );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleGrid );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleAxes );
    toggles.toggleIds.push_back( CWorkbenchStageView::TogglePhotobooth );
    m_shell.GetStageView().SetToggleSet( ToggleSet, toggles );

    // what the mode follows: the asset (its framing), the photos
    CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    TEventCallback changingCallback( this, &CPhotoboothWorkspace::OnAssetChanging );
    SubscribeTo( &assetContext, CWorkbenchAssetContext::AssetChangingEvent, changingCallback );
    TEventCallback changedCallback( this, &CPhotoboothWorkspace::OnAssetChanged );
    SubscribeTo( &assetContext, CWorkbenchAssetContext::AssetChangedEvent, changedCallback );
    TEventCallback loadCallback( this, &CPhotoboothWorkspace::OnLoadStateChanged );
    SubscribeTo( &assetContext, CWorkbenchAssetContext::LoadStateChangedEvent, loadCallback );
    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL != photobooth && GUCEF_NULL != photobooth->GetJob() )
    {
        TEventCallback takenCallback( this, &CPhotoboothWorkspace::OnPhotoTaken );
        SubscribeTo( photobooth->GetJob(), CPhotoboothJob::PhotoTakenEvent, takenCallback );
        photobooth->GetJob()->SetThumbnailSize( (UInt32) ThumbnailSize );
    }
    UpdateQueue();
    UpdateShots();
    UpdateEmptyState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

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
    // the queue folds to its strip (it opens when there is a queue); the rest is the view and the panel
    layout.SetSplitRatio( "photobooth.Split", (Float32) QueueWidth / (Float32) width );
    layout.SetFolded( "photobooth.Queue", m_queue.size() < 2 );
    const UInt32 inner = width > FoldedStrip ? width - FoldedStrip : width;
    layout.SetSplitRatio( "photobooth.Inner", 1.0f - (Float32) right / (Float32) inner );
    layout.SetFolded( "photobooth.Right", false );
    // the shots: a strip below the view, folded until the first picture (and at the compact size)
    if ( height > 0 )
        layout.SetSplitRatio( "photobooth.CentreSplit", 1.0f - (Float32) ShotsHeight / (Float32) height );
    layout.SetFolded( "photobooth.Shots", !m_hadFirstShot || GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == resolutionClass );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !previousId.IsNULLOrEmpty() && previousId != WorkspaceId )
        m_previousId = previousId;
    if ( m_active )
    {
        // entered again with an argument: the queue or the asset may have changed
        UpdateQueue();
        UpdateShots();
        UpdateEmptyState();
        return;
    }
    m_active = true;

    // the panel of the photobooth of the shell comes to the right, the shared 3D view to the centre
    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL != photobooth && GUCEF_NULL != photobooth->GetForm() && GUCEF_NULL != photobooth->GetForm()->GetRootWidget() )
    {
        GUI::CWidget* host = photobooth->GetForm()->GetRootWidget()->GetParentWidget();
        if ( GUCEF_NULL != host && GUCEF_NULL != host->GetParentWidget() && host->GetParentWidget() != m_panelHost )
        {
            m_borrowedPanelHome = host->GetParentWidget();
            if ( host->SetParentWidget( m_panelHost ) )
                m_borrowedPanel = host;
            else
                m_borrowedPanelHome = GUCEF_NULL;
        }
    }
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveTo( *m_viewHost );
    stageView.SetActiveToggleSet( ToggleSet );

    // the photobooth puts the stage in the state of the photo; the framing of this asset comes back when the mode has one
    if ( GUCEF_NULL != photobooth && !photobooth->IsOn() )
        photobooth->SetOn( true );
    RestoreFraming();
    NoteFramedAsset();
    UpdateQueue();
    UpdateShots();
    UpdateEmptyState();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    KeepFraming();
    if ( TAKEALL_IDLE != m_takeAllPhase )
        EndTakeAll( "Take all stopped: Photobooth was left" );
    m_active = false;

    // the photobooth gives the stage back as it was (a photo that still renders is cancelled), then the forms go home
    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL != photobooth && photobooth->IsOn() )
        photobooth->SetOn( false );
    if ( GUCEF_NULL != m_borrowedPanel && GUCEF_NULL != m_borrowedPanelHome )
        m_borrowedPanel->SetParentWidget( m_borrowedPanelHome );
    m_borrowedPanel = GUCEF_NULL;
    m_borrowedPanelHome = GUCEF_NULL;
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveHome();
    stageView.SetActiveToggleSet( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::GoBack( void )
{GUCEF_TRACE;

    GUI::CWorkspaceManager* manager = GetManager();
    if ( GUCEF_NULL == manager )
        return false;
    CORE::CString target = m_previousId;
    if ( target.IsNULLOrEmpty() || GUCEF_NULL == manager->Find( target ) )
        target = CCatalogWorkspace::WorkspaceId;
    return manager->SwitchTo( target ) && manager->GetActiveId() != WorkspaceId;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( ActionTake == actionId )
        return GUCEF_NULL != photobooth && photobooth->TakePicture();
    if ( ActionTakeAll == actionId )
        return TakeAll();
    if ( ActionNext == actionId )
        return Next();
    if ( ActionPrevious == actionId )
        return Previous();
    if ( ActionBack == actionId )
        return GoBack();
    if ( ActionOpenFolder == actionId )
        return GUCEF_NULL != photobooth && photobooth->OpenOutputFolder();
    if ( ActionFrame == actionId )
    {
        m_shell.GetStageView().FrameCamera();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return "Photo";
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::GetMenuItems( GUI::TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    const bool queue = m_queue.size() > 1;
    items.push_back( GUI::CContextMenuItem( ActionTake, "Take picture", "F12", true ) );
    items.push_back( GUI::CContextMenuItem( ActionTakeAll, "Take all in queue", CORE::CString::Empty, queue && TAKEALL_IDLE == m_takeAllPhase ) );
    items.push_back( GUI::CContextMenuItem( ActionPrevious, "Previous in queue", "Page Up", queue ) );
    items.push_back( GUI::CContextMenuItem( ActionNext, "Next in queue", "Page Down", queue ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionFrame, "Frame the asset", CORE::CString::Empty, m_shell.GetAssetContext().HasShown() ) );
    items.push_back( GUI::CContextMenuItem( ActionOpenFolder, "Open photo output directory", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionBack, "Back to the previous mode", "Ctrl+F12", true ) );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNode* framings = node.AddChild( "Framings" );
    if ( GUCEF_NULL == framings )
        return true;
    for ( size_t i=0; i<m_framings.size(); ++i )
    {
        const SFraming& framing = m_framings[ i ];
        CORE::CDataNode* entry = framings->AddChild( "Framing" );
        if ( GUCEF_NULL == entry )
            continue;
        entry->SetAttribute( "Asset", framing.assetPath );
        entry->SetAttribute( "TargetX", framing.state.target.x );
        entry->SetAttribute( "TargetY", framing.state.target.y );
        entry->SetAttribute( "TargetZ", framing.state.target.z );
        entry->SetAttribute( "Yaw", framing.state.yaw );
        entry->SetAttribute( "Pitch", framing.state.pitch );
        entry->SetAttribute( "Distance", framing.state.distance );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_framings.clear();
    const CORE::CDataNode* framings = node.FindChild( "Framings" );
    if ( GUCEF_NULL == framings )
        return true;
    for ( UInt32 i=0; i<framings->GetNrOfDirectChildNodes() && m_framings.size() < (size_t) MaxFramings; ++i )
    {
        const CORE::CDataNode* entry = framings->GetChildAtIndex( i );
        if ( GUCEF_NULL == entry )
            continue;
        SFraming framing;
        framing.assetPath = entry->GetAttributeValueOrChildValueByName( "Asset" ).AsString();
        if ( framing.assetPath.IsNULLOrEmpty() )
            continue;
        framing.state.target.x = entry->GetAttributeValueOrChildValueByName( "TargetX" ).AsFloat32( 0.0f, true );
        framing.state.target.y = entry->GetAttributeValueOrChildValueByName( "TargetY" ).AsFloat32( 0.0f, true );
        framing.state.target.z = entry->GetAttributeValueOrChildValueByName( "TargetZ" ).AsFloat32( 0.0f, true );
        framing.state.yaw = entry->GetAttributeValueOrChildValueByName( "Yaw" ).AsFloat32( 0.0f, true );
        framing.state.pitch = entry->GetAttributeValueOrChildValueByName( "Pitch" ).AsFloat32( 0.0f, true );
        framing.state.distance = entry->GetAttributeValueOrChildValueByName( "Distance" ).AsFloat32( 1.0f, true );
        if ( framing.state.distance <= 0.0f )
            continue;
        m_framings.push_back( framing );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::Update( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;

    // the tiles of the shots that fit the strip follow its width
    if ( GUCEF_NULL != m_shotsPanel && !m_shotsPanel->IsFolded() )
    {
        const Int32 width = m_shotsPanel->GetRect().width;
        bool changed = false;
        for ( UInt32 i=0; i<(UInt32) MaxShots && !changed; ++i )
        {
            const bool fits = TileGap + (Int32) ( i + 1 ) * ( TileWidth + TileGap ) <= width;
            if ( m_shotTiles[ i ]->IsVisible() && !fits )
                changed = true;
        }
        if ( changed )
            UpdateShots();
    }

    // Take all: open, let it settle, take, next
    if ( TAKEALL_IDLE == m_takeAllPhase )
        return;
    if ( 0 != m_takeAllActivity && m_shell.GetActivityService().IsCancelRequested( m_takeAllActivity ) )
    {
        EndTakeAll( "Take all was cancelled" );
        return;
    }
    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL == photobooth || GUCEF_NULL == photobooth->GetJob() )
    {
        EndTakeAll( "There is no photobooth" );
        return;
    }
    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    if ( TAKEALL_OPENING == m_takeAllPhase )
    {
        if ( m_shell.IsOpening() )
            return;
        if ( CWorkbenchAssetContext::LOADSTATE_FAILED == assetContext.GetLoadState() || assetContext.GetShownPath() != m_queue[ (UInt32) m_takeAllIndex ] )
        {
            StepTakeAll( true );
            return;
        }
        m_takeAllPhase = TAKEALL_SETTLING;
        m_takeAllFrames = 0;
        return;
    }
    if ( TAKEALL_SETTLING == m_takeAllPhase )
    {
        if ( ++m_takeAllFrames < SettleFrames )
            return;
        if ( !photobooth->TakePicture() )
        {
            StepTakeAll( true );
            return;
        }
        m_takeAllPhase = TAKEALL_SHOOTING;
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::SetQueue( const CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    if ( TAKEALL_IDLE != m_takeAllPhase )
        EndTakeAll( "Take all stopped: another queue was sent" );
    m_queue.clear();
    for ( size_t i=0; i<paths.size(); ++i )
    {
        const CORE::CString path = CAssetMounter::NormalizePath( paths[ i ] );
        if ( path.IsNULLOrEmpty() || !IsPhotoKind( CAssetTypeResolver::GetKind( path ) ) )
            continue;
        bool known = false;
        for ( size_t q=0; q<m_queue.size() && !known; ++q )
            known = m_queue[ q ] == path;
        if ( !known )
            m_queue.push_back( path );
    }
    if ( GUCEF_NULL != m_queuePanel )
        m_queuePanel->SetFolded( m_queue.size() < 2 );
    UpdateQueue();
    NotifyBadgeChanged();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CPhotoboothWorkspace::GetQueue( void ) const
{GUCEF_TRACE;

    return m_queue;
}

/*-------------------------------------------------------------------------*/

Int32
CPhotoboothWorkspace::GetQueueIndex( void ) const
{GUCEF_TRACE;

    const CORE::CString& shown = m_shell.GetAssetContext().GetShownPath();
    for ( size_t i=0; i<m_queue.size(); ++i )
        if ( m_queue[ i ] == shown )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::GoToQueueIndex( UInt32 index )
{GUCEF_TRACE;

    if ( index >= m_queue.size() )
        return false;
    if ( m_queue[ index ] == m_shell.GetAssetContext().GetShownPath() )
        return true;
    return m_shell.OpenAssetInteractive( m_queue[ index ] ) && m_shell.GetAssetContext().GetVetoReason().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::Next( void )
{GUCEF_TRACE;

    if ( m_queue.empty() || TAKEALL_IDLE != m_takeAllPhase )
        return false;
    const Int32 index = GetQueueIndex();
    return GoToQueueIndex( index < 0 ? 0 : (UInt32) ( index + 1 ) % (UInt32) m_queue.size() );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::Previous( void )
{GUCEF_TRACE;

    if ( m_queue.empty() || TAKEALL_IDLE != m_takeAllPhase )
        return false;
    const Int32 index = GetQueueIndex();
    return GoToQueueIndex( index <= 0 ? (UInt32) m_queue.size() - 1 : (UInt32) ( index - 1 ) );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::TakeAll( void )
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( m_queue.empty() || TAKEALL_IDLE != m_takeAllPhase || GUCEF_NULL == photobooth || GUCEF_NULL == photobooth->GetJob() || photobooth->GetJob()->IsBusy() )
        return false;
    if ( !m_active && ( GUCEF_NULL == GetManager() || !GetManager()->SwitchTo( WorkspaceId ) || !m_active ) )
        return false;
    m_takeAllWritten = 0;
    m_takeAllFailed = 0;
    m_takeAllIndex = -1;
    m_takeAllActivity = m_shell.GetActivityService().Begin( "Take all: " + CORE::UInt32ToString( (UInt32) m_queue.size() ) + " assets", 0, true, true );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothWorkspace: Take all of " << (UInt32) m_queue.size() << " assets" );
    StepTakeAll( false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::IsTakingAll( void ) const
{GUCEF_TRACE;

    return TAKEALL_IDLE != m_takeAllPhase;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::CancelTakeAll( void )
{GUCEF_TRACE;

    if ( TAKEALL_IDLE != m_takeAllPhase )
        EndTakeAll( "Take all was cancelled" );
}

/*-------------------------------------------------------------------------*/

UInt32 CPhotoboothWorkspace::GetTakeAllWritten( void ) const { return m_takeAllWritten; }
UInt32 CPhotoboothWorkspace::GetTakeAllFailed( void ) const { return m_takeAllFailed; }
const CPhotoboothWorkspace::TShotVector& CPhotoboothWorkspace::GetShots( void ) const { return m_shots; }
GUI::CWidget* CPhotoboothWorkspace::GetViewHost( void ) const { return m_viewHost; }
GUI::CFoldablePanel* CPhotoboothWorkspace::GetQueuePanel( void ) const { return m_queuePanel; }
GUI::CFoldablePanel* CPhotoboothWorkspace::GetShotsPanel( void ) const { return m_shotsPanel; }
GUI::CFoldablePanel* CPhotoboothWorkspace::GetRightPanel( void ) const { return m_right; }
GUI::CWidget* CPhotoboothWorkspace::GetEmptyState( void ) const { return m_emptyState; }

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::StepTakeAll( bool failed )
{GUCEF_TRACE;

    if ( failed )
    {
        ++m_takeAllFailed;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothWorkspace: Take all: no picture of " << m_queue[ (UInt32) m_takeAllIndex ] );
    }
    ++m_takeAllIndex;
    if ( 0 != m_takeAllActivity )
        m_shell.GetActivityService().SetProgress( m_takeAllActivity, (Float32) m_takeAllIndex / (Float32) m_queue.size() );
    if ( m_takeAllIndex >= (Int32) m_queue.size() )
    {
        EndTakeAll( CORE::CString::Empty );
        return;
    }
    if ( 0 != m_takeAllActivity )
        m_shell.GetActivityService().SetLabel( m_takeAllActivity, "Take all: " + CORE::UInt32ToString( (UInt32) m_takeAllIndex + 1 ) + " of " +
                                                                  CORE::UInt32ToString( (UInt32) m_queue.size() ) + ", " + CORE::ExtractFilename( m_queue[ (UInt32) m_takeAllIndex ] ) );
    m_takeAllPhase = TAKEALL_OPENING;
    if ( !GoToQueueIndex( (UInt32) m_takeAllIndex ) )
        StepTakeAll( true );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::EndTakeAll( const CORE::CString& reason )
{GUCEF_TRACE;

    m_takeAllPhase = TAKEALL_IDLE;
    if ( 0 != m_takeAllActivity )
        m_shell.GetActivityService().End( m_takeAllActivity );
    m_takeAllActivity = 0;
    const CORE::CString outcome = reason.IsNULLOrEmpty() ? CORE::CString( "Take all is done" ) : reason;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothWorkspace: " << outcome << ": " << m_takeAllWritten << " pictures, " << m_takeAllFailed << " failed" );
    UpdateQueue();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::BindQueueKeys( void )
{GUCEF_TRACE;

    // Page Up and Page Down (the table of the keys of the mode) step through the queue while there is one; they are bound for good, so a chord
    // the user gave them stays
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::UpdateQueue( void )
{GUCEF_TRACE;

    BindQueueKeys();
    if ( GUCEF_NULL == m_queueList )
        return;
    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_queueList );
    const Int32 index = GetQueueIndex();
    if ( GUCEF_NULL != list )
    {
        GUI::CListbox::TStringVector names;
        for ( size_t i=0; i<m_queue.size(); ++i )
            names.push_back( CORE::ExtractFilename( m_queue[ i ] ) );
        list->SetItems( names );
        list->SetSelectedIndex( index );
    }
    CORE::CString text;
    if ( m_queue.empty() )
        text = "No queue: select several assets in the Catalog and Open in Photobooth";
    else
    if ( TAKEALL_IDLE != m_takeAllPhase )
        text = "Taking " + CORE::UInt32ToString( (UInt32) m_takeAllIndex + 1 ) + " of " + CORE::UInt32ToString( (UInt32) m_queue.size() );
    else
    if ( index >= 0 )
        text = CORE::UInt32ToString( (UInt32) index + 1 ) + " of " + CORE::UInt32ToString( (UInt32) m_queue.size() ) + " assets";
    else
        text = CORE::UInt32ToString( (UInt32) m_queue.size() ) + " assets";
    m_queueLabel->SetProperty( GUI::EWidgetProperty_Text, text );
    m_queuePanel->SetProperty( GUI::EWidgetProperty_Title, m_queue.size() > 1 ? "Queue (" + CORE::UInt32ToString( (UInt32) m_queue.size() ) + ")" : CORE::CString( "Queue" ) );
    const bool idle = TAKEALL_IDLE == m_takeAllPhase;
    m_previousButton->SetProperty( GUI::EWidgetProperty_Enabled, idle && m_queue.size() > 1 ? "true" : "false" );
    m_nextButton->SetProperty( GUI::EWidgetProperty_Enabled, idle && m_queue.size() > 1 ? "true" : "false" );
    m_takeAllButton->SetProperty( GUI::EWidgetProperty_Text, idle ? "Take all" : "Cancel Take all" );
    m_takeAllButton->SetProperty( GUI::EWidgetProperty_Enabled, !m_queue.empty() ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothWorkspace::GetShownShotCount( void ) const
{GUCEF_TRACE;

    const CORE::CString& shown = m_shell.GetAssetContext().GetShownPath();
    UInt32 count = 0;
    for ( size_t i=0; i<m_shots.size(); ++i )
        if ( m_shots[ i ].assetPath == shown )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::UpdateShots( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shotsPanel )
        return;
    // the newest shots of the asset shown, as many as fit the strip
    const CORE::CString& shown = m_shell.GetAssetContext().GetShownPath();
    const Int32 width = m_shotsPanel->GetRect().width;
    UInt32 tile = 0;
    const SShot* newest = GUCEF_NULL;
    for ( Int32 i=(Int32) m_shots.size()-1; i>=0 && tile<(UInt32) MaxShots; --i )
    {
        const SShot& shot = m_shots[ (UInt32) i ];
        if ( shot.assetPath != shown )
            continue;
        if ( GUCEF_NULL == newest )
            newest = &shot;
        if ( width > 0 && TileGap + (Int32) ( tile + 1 ) * ( TileWidth + TileGap ) > width )
            break;
        GUI::CImageFrame* image = m_shotImages[ tile ]->IsRegisteredAs( "ImageFrame" ) ? static_cast< GUI::CImageFrame* >( m_shotImages[ tile ] ) : GUCEF_NULL;
        if ( GUCEF_NULL != image && !shot.thumbnail.IsNULL() )
            image->SetImage( shot.thumbnail );
        m_shotNames[ tile ]->SetProperty( GUI::EWidgetProperty_Text, shot.fileName );
        m_shotTiles[ tile ]->SetProperty( GUI::EWidgetProperty_Tooltip, shot.fileName + "  " + CORE::UInt32ToString( shot.width ) + " x " + CORE::UInt32ToString( shot.height ) +
                                                                         "  " + DescribeBytes( shot.bytes ) + "\n" + shot.filePath + "\nA click shows it in the file manager" );
        m_shotTiles[ tile ]->SetVisibility( true );
        m_shotTileAsset[ tile ] = (UInt32) i;
        ++tile;
    }
    for ( UInt32 i=tile; i<(UInt32) MaxShots; ++i )
        m_shotTiles[ i ]->SetVisibility( false );
    if ( GUCEF_NULL != m_shotsLabel )
        m_shotsLabel->SetVisibility( 0 == tile );
    CORE::CString title = "Shots";
    if ( GUCEF_NULL != newest )
        title += ": " + newest->fileName + "  " + CORE::UInt32ToString( newest->width ) + " x " + CORE::UInt32ToString( newest->height ) + "  " + DescribeBytes( newest->bytes ) +
                 "  (" + CORE::UInt32ToString( GetShownShotCount() ) + " of this asset)";
    m_shotsPanel->SetProperty( GUI::EWidgetProperty_Title, title );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::UpdateEmptyState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_emptyState )
        return;
    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    CORE::CString text;
    if ( !assetContext.HasShown() && !m_shell.HasPackPresentation() )
        text = "Choose an asset in the Catalog (Ctrl+1) and Open in Photobooth (Ctrl+P)";
    else
    if ( assetContext.HasShown() && !IsPhotoKind( assetContext.GetShownKind() ) && !m_shell.HasPackPresentation() )
        text = "Photobooth takes pictures of models, scenes, materials and effects: " + CORE::ExtractFilename( assetContext.GetShownPath() ) + " is a " +
               CAssetTypeResolver::GetKindName( assetContext.GetShownKind() );
    m_emptyState->SetProperty( GUI::EWidgetProperty_Text, text );
    m_emptyState->SetVisibility( !text.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

Int32
CPhotoboothWorkspace::FindFraming( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_framings.size(); ++i )
        if ( m_framings[ i ].assetPath == assetPath )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::HasFraming( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    return FindFraming( CAssetMounter::NormalizePath( assetPath ) ) >= 0 || FindFraming( assetPath ) >= 0;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::KeepFraming( void )
{GUCEF_TRACE;

    // the framing of the asset the camera is on (not of one that is being opened); the newest first, the oldest goes past the limit
    if ( !m_active || m_framedPath.IsNULLOrEmpty() )
        return;
    SFraming framing;
    framing.assetPath = m_framedPath;
    framing.state = m_shell.GetController().GetState();
    const Int32 index = FindFraming( framing.assetPath );
    if ( index >= 0 )
        m_framings.erase( m_framings.begin() + index );
    m_framings.insert( m_framings.begin(), framing );
    if ( m_framings.size() > (size_t) MaxFramings )
        m_framings.resize( (size_t) MaxFramings );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothWorkspace::RestoreFraming( void )
{GUCEF_TRACE;

    // the asset context says what is shown once the presenter framed it
    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    if ( !assetContext.HasShown() )
        return false;
    const Int32 index = FindFraming( assetContext.GetShownPath() );
    if ( index < 0 )
        return false;
    const COrbitController::SCameraState& state = m_framings[ (UInt32) index ].state;
    COrbitController& controller = m_shell.GetController();
    controller.SetTarget( state.target );
    controller.SetAngles( state.yaw, state.pitch );
    controller.SetDistance( state.distance );
    m_shell.GetStage().ApplyController( controller );
    m_shell.GetStage().MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::NoteFramedAsset( void )
{GUCEF_TRACE;

    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    if ( assetContext.HasShown() )
        m_framedPath = assetContext.GetShownPath();
    else
        m_framedPath.Clear();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::AddShot( void )
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL == photobooth || GUCEF_NULL == photobooth->GetJob() )
        return;
    const CPhotoboothResult& result = photobooth->GetJob()->GetLastResult();
    if ( !result.success )
        return;
    SShot shot;
    shot.assetPath = m_shell.GetAssetContext().GetShownPath();
    shot.fileName = result.mainFile;
    shot.filePath = CORE::CombinePath( result.outputFolder, result.mainFile );
    for ( size_t i=0; i<result.files.size(); ++i )
        shot.bytes += result.files[ i ].size;
    // the job made the thumbnail on its thread while the picture was there (SetThumbnailSize())
    shot.width = result.width;
    shot.height = result.height;
    shot.thumbnail = result.thumbnail;
    m_shots.push_back( shot );
    // the session keeps a bounded number of shots with their thumbnails
    while ( m_shots.size() > (size_t) MaxShots * 4 )
        m_shots.erase( m_shots.begin() );
    if ( !m_hadFirstShot )
    {
        m_hadFirstShot = true;
        // the strip opens after the first picture, unless the window is compact (the layout of the mode keeps what the user does after)
        GUI::CWorkspaceManager* manager = GetManager();
        const bool compact = GUCEF_NULL != manager && GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == manager->GetCurrentResolutionClass();
        if ( !compact && GUCEF_NULL != m_shotsPanel )
            m_shotsPanel->SetFolded( false );
    }
    UpdateShots();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnAssetChanging( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the framing of the asset that goes is kept for when it comes back; the camera is no asset's until the next is shown
    if ( m_active )
        KeepFraming();
    m_framedPath.Clear();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    // the asset is shown (the presenter framed it): one this mode framed before comes back with that framing
    RestoreFraming();
    NoteFramedAsset();
    UpdateQueue();
    UpdateShots();
    UpdateEmptyState();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnLoadStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    UpdateEmptyState();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnPhotoTaken( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    const bool written = GUCEF_NULL != photobooth && GUCEF_NULL != photobooth->GetJob() && photobooth->GetJob()->GetLastResult().success;
    if ( written )
    {
        // the framing is part of the shot: it is kept with the asset
        KeepFraming();
        AddShot();
    }
    if ( TAKEALL_SHOOTING == m_takeAllPhase )
    {
        if ( written )
            ++m_takeAllWritten;
        StepTakeAll( !written );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == m_previousButton )
        Previous();
    else
    if ( notifier == m_nextButton )
        Next();
    else
    if ( notifier == m_takeAllButton )
    {
        if ( TAKEALL_IDLE == m_takeAllPhase )
            TakeAll();
        else
            CancelTakeAll();
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnQueueClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_queueList );
    if ( GUCEF_NULL == list || TAKEALL_IDLE != m_takeAllPhase )
        return;
    const Int32 index = list->GetSelectedIndex();
    if ( index >= 0 )
        GoToQueueIndex( (UInt32) index );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothWorkspace::OnShotClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) MaxShots; ++i )
    {
        if ( notifier != m_shotTiles[ i ] && notifier != m_shotImages[ i ] && notifier != m_shotNames[ i ] )
            continue;
        if ( m_shotTileAsset[ i ] < m_shots.size() && !CORE::ShowPathInFileManager( m_shots[ m_shotTileAsset[ i ] ].filePath ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothWorkspace: The file " << m_shots[ m_shotTileAsset[ i ] ].filePath << " cannot be shown in a file manager" );
        return;
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPhotoboothWorkspace";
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

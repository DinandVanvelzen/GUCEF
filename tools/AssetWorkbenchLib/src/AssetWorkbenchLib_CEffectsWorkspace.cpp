/*
 *  AssetWorkbenchLib: the Effects mode of the workbench: effect definitions on the stage, on nothing or on a character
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#include "AssetWorkbenchLib_CEffectLayerForm.h"
#include "AssetWorkbenchLib_CSocketEditorForm.h"
#include "AssetWorkbenchLib_CEffectsWorkspace.h"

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

const CORE::CString CEffectsWorkspace::WorkspaceId = "effects";
const CORE::CString CEffectsWorkspace::ToggleSet = "effects";
const CORE::CString CEffectsWorkspace::ActionPlay = "effects.play";
const CORE::CString CEffectsWorkspace::ActionRestart = "effects.restart";
const CORE::CString CEffectsWorkspace::ActionReload = "effects.reload";
const CORE::CString CEffectsWorkspace::ActionStacksUp = "effects.stacksup";
const CORE::CString CEffectsWorkspace::ActionStacksDown = "effects.stacksdown";
const CORE::CString CEffectsWorkspace::ActionRadiusUp = "effects.radiusup";
const CORE::CString CEffectsWorkspace::ActionRadiusDown = "effects.radiusdown";
const CORE::CString CEffectsWorkspace::ActionParameter = "effects.parameter";
const CORE::CString CEffectsWorkspace::ActionValueUp = "effects.valueup";
const CORE::CString CEffectsWorkspace::ActionValueDown = "effects.valuedown";
const CORE::CString CEffectsWorkspace::ActionQuality = "effects.quality";
const Float32 CEffectsWorkspace::ParameterStep = 0.1f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 ToolbarHeight = 30;
const Int32 StatsHeight = 22;
const Int32 SectionTitleHeight = 22;
const Int32 ButtonRowHeight = 32;

/** The most files the host list looks at per mount, and the most models it lists */
const UInt32 MaxHostScanFiles = 20000;
const UInt32 MaxHostModels = 400;

const UInt32 MaxStacks = 9;
const Float32 RadiusStep = 0.5f;
const Float32 MinimumRadius = 0.5f;

GUI::CWidget*
MakePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size )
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
MakeLabel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text )
{
    GUI::CWidget* label = context.CreateWidget( "Label", name, parent );
    if ( GUCEF_NULL == label )
        return GUCEF_NULL;
    label->SetProperty( GUI::EWidgetProperty_Position, position );
    label->SetProperty( GUI::EWidgetProperty_Size, size );
    label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    label->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
    label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    label->SetProperty( GUI::EWidgetProperty_Text, text );
    return label;
}

GUI::CWidget*
MakeList( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{
    GUI::CWidget* list = context.CreateWidget( "Listbox", name, parent );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    list->SetProperty( GUI::EWidgetProperty_Position, position );
    list->SetProperty( GUI::EWidgetProperty_Size, size );
    list->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    list->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return list;
}

GUI::CSplitter*
MakeSplitter( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, bool vertical, const char* ratio, const char* firstMin, const char* secondMin )
{
    GUI::CSplitter* split = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", name, parent ) );
    if ( GUCEF_NULL == split )
        return GUCEF_NULL;
    split->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    split->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    if ( vertical )
        split->SetProperty( GUI::EWidgetProperty_Orientation, "Vertical" );
    split->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, ratio );
    split->SetProperty( GUI::EWidgetProperty_SplitRatio, ratio );
    split->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    split->SetProperty( GUI::EWidgetProperty_FirstMinSize, firstMin );
    split->SetProperty( GUI::EWidgetProperty_SecondMinSize, secondMin );
    split->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return split;
}

GUI::CFoldablePanel*
MakeFoldable( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* dock, const CORE::CString& title, const CORE::CString& tooltip )
{
    GUI::CFoldablePanel* panel = GUI::CWidget::As< GUI::CFoldablePanel >( context.CreateWidget( "FoldablePanel", name, parent ) );
    if ( GUCEF_NULL == panel )
        return GUCEF_NULL;
    panel->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    panel->SetProperty( GUI::EWidgetProperty_Dock, dock );
    panel->SetProperty( GUI::EWidgetProperty_TitleHeight, "22" );
    panel->SetProperty( GUI::EWidgetProperty_Title, title );
    panel->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return panel;
}

/** "fx/burn.gupvfx" of "mount/fx/burn.gupvfx": the name a list shows for a file */
CORE::CString
ShortName( const CORE::CString& vfsPath )
{
    const Int32 slash = vfsPath.HasChar( '/', true );
    return slash >= 0 ? vfsPath.SubstrFromRange( (UInt32) slash + 1, vfsPath.Length() ) : vfsPath;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectsWorkspace::CEffectsWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Effects", "Effects" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_effectList( GUCEF_NULL )
    , m_hostList( GUCEF_NULL )
    , m_toolbar( GUCEF_NULL )
    , m_viewHost( GUCEF_NULL )
    , m_timelineHost( GUCEF_NULL )
    , m_stats( GUCEF_NULL )
    , m_status( GUCEF_NULL )
    , m_parameterIndex( 0 )
    , m_tabs( GUCEF_NULL )
    , m_layerPanel( GUCEF_NULL )
    , m_socketPanel( GUCEF_NULL )
    , m_layerForm( GUCEF_NULL )
    , m_socketForm( GUCEF_NULL )
    , m_buttons()
    , m_borrowed()
    , m_listedEffects()
    , m_hostModels()
    , m_shownStats()
    , m_hostEntry( HOSTENTRY_NONE )
    , m_effectsRead( false )
    , m_hostsRead( false )
    , m_active( false )
{GUCEF_TRACE;

    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );
}

/*-------------------------------------------------------------------------*/

CEffectsWorkspace::~CEffectsWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        OnLeave();
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_layerForm;
    m_layerForm = GUCEF_NULL;
    GUCEF_DELETE m_socketForm;
    m_socketForm = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectsWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "See the effect definitions (.gupvfx) of the packs play: on the ground or on a character, with its clip, stacks, radius and the statistics of the effect player";
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CEffectsWorkspace::AddButton( GUI::CGUIContext& context, GUI::CWidget* parent, const CORE::CString& actionId, const CORE::CString& text,
                              const CORE::CString& tooltip, const CORE::CString& position, const CORE::CString& size )
{GUCEF_TRACE;

    GUI::CWidget* button = context.CreateWidget( "Button", "effects.Button." + actionId.SubstrToIndex( 8, false ), parent );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Position, position );
    button->SetProperty( GUI::EWidgetProperty_Size, size );
    SButton entry;
    entry.actionId = actionId;
    entry.widget = button;
    m_buttons.push_back( entry );
    TEventCallback callback( this, &CEffectsWorkspace::OnButtonActivated );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    return button;
}

/*-------------------------------------------------------------------------*/

bool
CEffectsWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_context )
        return false;
    m_context = &context;

    // the effects and hosts (left, folds) | the centre | the editors (right, folds)
    GUI::CSplitter* split = MakeSplitter( context, "effects.Split", &root, false, "0.18", "180", "560" );
    if ( GUCEF_NULL == split )
        return false;
    GUI::CFoldablePanel* left = MakeFoldable( context, "effects.Left", split, "Left", "Effects", "The effect definitions of the mounted packs, and what they play on" );
    GUI::CSplitter* inner = MakeSplitter( context, "effects.Inner", split, false, "0.75", "400", "260" );
    if ( GUCEF_NULL == left || GUCEF_NULL == inner )
        return false;
    GUI::CWidget* centre = MakePanel( context, "effects.Centre", inner, "0,0 0,0", "1,0 1,0" );
    GUI::CFoldablePanel* right = MakeFoldable( context, "effects.Right", inner, "Right", "Effect", "The layers of the selected effect and the sockets of the character" );
    if ( GUCEF_NULL == centre || GUCEF_NULL == right )
        return false;

    // left: the effects above, the hosts below
    GUI::CSplitter* leftSplit = MakeSplitter( context, "effects.LeftSplit", left, true, "0.6", "140", "120" );
    if ( GUCEF_NULL == leftSplit )
        return false;
    GUI::CWidget* effectsPane = MakePanel( context, "effects.EffectsPane", leftSplit, "0,0 0,0", "1,0 1,0" );
    GUI::CWidget* hostsPane = MakePanel( context, "effects.HostsPane", leftSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == effectsPane || GUCEF_NULL == hostsPane )
        return false;
    const CORE::CString titleHeight = CORE::Int32ToString( SectionTitleHeight );
    const CORE::CString buttonRow = CORE::Int32ToString( ButtonRowHeight );
    if ( GUCEF_NULL == MakeLabel( context, "effects.EffectsTitle", effectsPane, "0,8 0,0", "1,-16 0," + titleHeight, "Effects" ) )
        return false;
    m_effectList = MakeList( context, "effects.Effects", effectsPane, "0,8 0," + titleHeight, "1,-16 1,-" + CORE::Int32ToString( SectionTitleHeight + ButtonRowHeight ),
                             "The effect definitions (.gupvfx) of the mounted packs; a click plays one on the host" );
    if ( GUCEF_NULL == m_effectList )
        return false;
    AddButton( context, effectsPane, ActionReload, "Reload", "Read the effect files of the mounts again", "0,8 1,-" + CORE::Int32ToString( ButtonRowHeight - 4 ), "1,-16 0,26" );
    if ( GUCEF_NULL == MakeLabel( context, "effects.HostsTitle", hostsPane, "0,8 0,0", "1,-16 0," + titleHeight, "Plays on" ) )
        return false;
    m_hostList = MakeList( context, "effects.Hosts", hostsPane, "0,8 0," + titleHeight, "1,-16 1,-" + titleHeight,
                           "Nothing (the ground at the origin), the model that is shown, or a model of the packs (it is opened)" );
    if ( GUCEF_NULL == m_hostList )
        return false;

    // centre: the tool bar, then the 3D view over the time line, the statistics at the bottom
    m_toolbar = MakePanel( context, "effects.Toolbar", centre, "0,0 0,0", "1,0 0," + CORE::Int32ToString( ToolbarHeight ) );
    if ( GUCEF_NULL == m_toolbar )
        return false;
    m_toolbar->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,33,40,255" );
    AddButton( context, m_toolbar, ActionPlay, "Play", "Play or stop the selected effect (Space)", "0,4 0,2", "0,64 0,26" );
    AddButton( context, m_toolbar, ActionRestart, "Restart", "Play the selected effect from its start (Home)", "0,72 0,2", "0,72 0,26" );
    AddButton( context, m_toolbar, ActionStacksDown, "Stacks -", "One stack less (ICON layers show the stacks)", "0,156 0,2", "0,70 0,26" );
    AddButton( context, m_toolbar, ActionStacksUp, "Stacks +", "One stack more", "0,230 0,2", "0,70 0,26" );
    AddButton( context, m_toolbar, ActionRadiusDown, "Radius -", "A smaller play radius (GROUNDDECAL layers that use the play radius)", "0,312 0,2", "0,70 0,26" );
    AddButton( context, m_toolbar, ActionRadiusUp, "Radius +", "A larger play radius", "0,386 0,2", "0,70 0,26" );
    AddButton( context, m_toolbar, ActionParameter, "Param", "The next game parameter of the audio of the effect", "0,466 0,2", "0,60 0,26" );
    AddButton( context, m_toolbar, ActionValueDown, "Value -", "The game parameter down (a bool off)", "0,530 0,2", "0,64 0,26" );
    AddButton( context, m_toolbar, ActionValueUp, "Value +", "The game parameter up (a bool on)", "0,598 0,2", "0,64 0,26" );
    AddButton( context, m_toolbar, ActionQuality, "Quality", "The next quality level of the audio (quality level nodes)", "0,666 0,2", "0,64 0,26" );
    m_status = MakeLabel( context, "effects.Status", m_toolbar, "0,736 0,0", "1,-740 1,0", CORE::CString::Empty );
    if ( GUCEF_NULL == m_status )
        return false;
    const CORE::CString below = CORE::Int32ToString( ToolbarHeight );
    GUI::CWidget* body = MakePanel( context, "effects.Body", centre, "0,0 0," + below, "1,0 1,-" + CORE::Int32ToString( ToolbarHeight + StatsHeight ) );
    m_stats = MakeLabel( context, "effects.Stats", centre, "0,8 1,-" + CORE::Int32ToString( StatsHeight ), "1,-16 0," + CORE::Int32ToString( StatsHeight ), CORE::CString::Empty );
    if ( GUCEF_NULL == body || GUCEF_NULL == m_stats )
        return false;
    m_stats->SetProperty( GUI::EWidgetProperty_Tooltip, "The effect player: what plays, the Ogre objects it made and pooled, tint material clones and lights" );
    GUI::CSplitter* viewSplit = MakeSplitter( context, "effects.ViewSplit", body, true, "0.75", "160", "60" );
    if ( GUCEF_NULL == viewSplit )
        return false;
    m_viewHost = MakePanel( context, "effects.ViewHost", viewSplit, "0,0 0,0", "1,0 1,0" );
    m_timelineHost = MakePanel( context, "effects.TimelineHost", viewSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_viewHost || GUCEF_NULL == m_timelineHost )
        return false;

    // right: the tabs Layers and Sockets with the panels of their editors
    m_tabs = context.CreateWidget( "TabControl", "effects.Tabs", right );
    if ( GUCEF_NULL == m_tabs )
        return false;
    m_tabs->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Tabs, "Layers\nSockets" );
    m_tabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    GUI::CWidget* layersPage = context.CreateWidget( "TabContentPane", "effects.LayersPage", m_tabs );
    GUI::CWidget* socketsPage = context.CreateWidget( "TabContentPane", "effects.SocketsPage", m_tabs );
    if ( GUCEF_NULL == layersPage || GUCEF_NULL == socketsPage )
        return false;
    m_layerPanel = MakePanel( context, "effects.LayerPanel", layersPage, "0,0 0,0", "1,0 1,0" );
    m_socketPanel = MakePanel( context, "effects.SocketPanel", socketsPage, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_layerPanel || GUCEF_NULL == m_socketPanel )
        return false;
    m_layerForm = GUCEF_NEW CEffectLayerForm( m_shell );
    m_socketForm = GUCEF_NEW CSocketEditorForm( m_shell );
    if ( !m_layerForm->Build( m_layerPanel ) || !m_socketForm->Build( m_socketPanel ) )
        return false;
    TEventCallback listCallback( this, &CEffectsWorkspace::OnEffectListChanged );
    SubscribeTo( m_layerForm, CEffectLayerForm::EffectListChangedEvent, listCallback );

    // the tool bar of the shared 3D view: the look of the scene
    CWorkbenchStageView::TToggleSet toggles;
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleDisplay );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleLighting );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleView );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleGrid );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleAxes );
    m_shell.GetStageView().SetToggleSet( ToggleSet, toggles );

    TEventCallback effectCallback( this, &CEffectsWorkspace::OnEffectClicked );
    SubscribeTo( m_effectList, GUI::CListbox::ItemClickedEvent, effectCallback );
    TEventCallback hostCallback( this, &CEffectsWorkspace::OnHostClicked );
    SubscribeTo( m_hostList, GUI::CListbox::ItemClickedEvent, hostCallback );
    for ( size_t i=0; i<m_buttons.size(); ++i )
        if ( GUCEF_NULL == m_buttons[ i ].widget )
            return false;
    ShowHosts();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

    layout.Clear();
    if ( 0 == width )
        return;
    UInt32 left = width / 6 < 220 ? 220 : width / 6;
    UInt32 right = width / 4 < 280 ? 280 : width / 4;
    if ( left + right > width / 2 )
    {
        left = width / 5;
        right = width / 4;
    }
    layout.SetSplitRatio( "effects.Split", (Float32) left / (Float32) width );
    layout.SetFolded( "effects.Left", false );
    const UInt32 inner = width > left ? width - left : width;
    layout.SetSplitRatio( "effects.Inner", 1.0f - (Float32) right / (Float32) inner );
    layout.SetFolded( "effects.Right", false );
    layout.SetSplitRatio( "effects.ViewSplit", 0.75f );
    layout.SetSplitRatio( "effects.LeftSplit", 0.6f );
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !m_active )
    {
        m_active = true;
        GUI::CTimelineForm* timeline = m_shell.GetTimeline();
        if ( GUCEF_NULL != timeline )
            Borrow( timeline->GetRootWidget(), m_timelineHost );
    }
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveTo( *m_viewHost );
    stageView.SetActiveToggleSet( ToggleSet );

    // the effects of the packs once; an effect that was opened is in the library already
    if ( !m_effectsRead )
        ReloadEffects();
    else
        ShowEffects();
    if ( !m_hostsRead )
        RefreshHosts();

    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    // the host follows what is shown: a model that is shown is the character
    if ( HOSTENTRY_NONE == m_hostEntry && ASSETKIND_MODEL == m_shell.GetShownKind() )
        m_hostEntry = HOSTENTRY_SHOWN;
    preview.SetHost( HOSTENTRY_NONE == m_hostEntry ? CIStageEffectPreview::HOST_NONE : CIStageEffectPreview::HOST_CHARACTER );
    ShowHosts();
    if ( !argument.IsNULLOrEmpty() && preview.HasEffect() )
        OnEffectOpened( preview.GetEffectId() );
    else
    if ( preview.HasEffect() )
        preview.Play();
    if ( !m_shell.HasModelClips() )
        m_shell.StartEffectClip();
    FrameStage();
    if ( GUCEF_NULL != m_layerForm )
        m_layerForm->Sync();
    if ( GUCEF_NULL != m_socketForm )
    {
        m_socketForm->Sync();
        m_socketForm->SetGizmosVisible( true );
    }
    Update();
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    m_active = false;
    if ( GUCEF_NULL != m_socketForm )
        m_socketForm->SetGizmosVisible( false );
    // the selected effect stays selected for the next visit; it does not play in the other modes
    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    preview.Stop( true );
    m_shell.StopEffectClip();
    preview.SetHost( CIStageEffectPreview::HOST_NONE );
    GiveBack();
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveHome();
    stageView.SetActiveToggleSet( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CEffectsWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    if ( ActionReload == actionId )
    {
        ReloadEffects();
        RefreshHosts();
        return true;
    }
    if ( ActionPlay == actionId )
    {
        if ( !preview.HasEffect() )
            return false;
        if ( preview.IsPlaying() )
        {
            preview.Stop( false );
            if ( GUCEF_NULL != m_shell.GetTimeline() && preview.HasOwnClip() )
                m_shell.GetTimeline()->Pause();
        }
        else
        {
            preview.Play();
            if ( GUCEF_NULL != m_shell.GetTimeline() )
                m_shell.GetTimeline()->Play();
        }
        m_shell.GetStage().MarkDirty();
        UpdateButtons();
        return true;
    }
    if ( ActionRestart == actionId )
    {
        if ( !preview.HasEffect() )
            return false;
        // from the start of the time line: the effect clip, or the clip of the character
        GUI::CTimelineForm* timeline = m_shell.GetTimeline();
        if ( GUCEF_NULL != timeline && ( preview.HasOwnClip() || m_shell.HasModelClips() ) )
        {
            timeline->SetTime( 0 );
            timeline->Play();
        }
        preview.Restart();
        m_shell.GetStage().MarkDirty();
        return true;
    }
    if ( ActionStacksUp == actionId || ActionStacksDown == actionId )
    {
        const UInt32 stacks = preview.GetStacks();
        preview.SetStacks( ActionStacksUp == actionId ? ( stacks < MaxStacks ? stacks + 1 : stacks ) : ( stacks > 1 ? stacks - 1 : 1 ) );
        m_shell.GetStage().MarkDirty();
        UpdateButtons();
        return true;
    }
    if ( ActionParameter == actionId || ActionValueUp == actionId || ActionValueDown == actionId )
    {
        AUDIO::CAudioFxDefinition::TParameterVector parameters;
        preview.GetParameters( parameters );
        if ( parameters.empty() )
            return false;
        if ( ActionParameter == actionId )
            ++m_parameterIndex;
        m_parameterIndex %= (UInt32) parameters.size();
        if ( ActionParameter != actionId )
        {
            const AUDIO::SAudioFxParameter& parameter = parameters[ m_parameterIndex ];
            Float32 value = 0.0f;
            preview.GetParameter( parameter.name, value );
            const bool up = ActionValueUp == actionId;
            switch ( parameter.type )
            {
                case AUDIO::AUDIOFXPARAMETER_BOOL: value = up ? 1.0f : 0.0f; break;
                case AUDIO::AUDIOFXPARAMETER_INT: value = floorf( value + 0.5f ) + ( up ? 1.0f : -1.0f ); break;
                default: value = floorf( ( value + ( up ? ParameterStep : -ParameterStep ) ) / ParameterStep + 0.5f ) * ParameterStep; break;
            }
            preview.SetParameter( parameter.name, value );
        }
        UpdateButtons();
        return true;
    }
    if ( ActionQuality == actionId )
    {
        const UInt32 level = preview.GetQualityLevel();
        preview.SetQualityLevel( level >= MaxQualityLevel ? 0 : level + 1 );
        UpdateButtons();
        return true;
    }
    if ( ActionRadiusUp == actionId || ActionRadiusDown == actionId )
    {
        const Float32 radius = preview.GetRadius() + ( ActionRadiusUp == actionId ? RadiusStep : -RadiusStep );
        preview.SetRadius( radius < MinimumRadius ? MinimumRadius : radius );
        m_shell.GetStage().MarkDirty();
        UpdateButtons();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEffectsWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CEffectsWorkspace";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CEffectsWorkspace::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::Update( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    // the effect has the time line where nothing else does (an asset that was opened took it, a model without clips gave it back)
    if ( preview.HasEffect() && !preview.HasOwnClip() && !m_shell.HasModelClips() )
        m_shell.StartEffectClip();
    // a model was opened from the host list, or the shown one went
    if ( HOSTENTRY_SHOWN <= m_hostEntry && CIStageEffectPreview::HOST_CHARACTER != preview.GetHost() )
        preview.SetHost( CIStageEffectPreview::HOST_CHARACTER );
    if ( GUCEF_NULL != m_layerForm )
        m_layerForm->Sync();
    if ( GUCEF_NULL != m_socketForm )
        m_socketForm->Update();
    const CORE::CString stats = preview.DescribeStats();
    if ( stats != m_shownStats && GUCEF_NULL != m_stats )
    {
        m_shownStats = stats;
        m_stats->SetProperty( GUI::EWidgetProperty_Text, stats );
    }
    UpdateButtons();
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnEffectOpened( const CORE::CString& effectId )
{GUCEF_TRACE;

    if ( m_listedEffects.end() == std::find( m_listedEffects.begin(), m_listedEffects.end(), effectId ) )
        ShowEffects();
    else
    {
        GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_effectList );
        const Int32 index = (Int32) ( std::find( m_listedEffects.begin(), m_listedEffects.end(), effectId ) - m_listedEffects.begin() );
        if ( GUCEF_NULL != list && list->GetSelectedIndex() != index )
            list->SetSelectedIndex( index );
    }
    if ( GUCEF_NULL != m_layerForm )
        m_layerForm->Sync();
    if ( m_active && !m_shell.HasModelClips() )
    {
        // the clip of the effect it is now
        m_shell.StopEffectClip();
        m_shell.StartEffectClip();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectsWorkspace::ReloadEffects( void )
{GUCEF_TRACE;

    const UInt32 read = m_shell.GetEffectPreview().LoadMountedEffects( m_shell.GetMounter() );
    m_effectsRead = true;
    ShowEffects();
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CEffectsWorkspace: " << read << " effect files read from the mounts" );
    return read;
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::ShowEffects( void )
{GUCEF_TRACE;

    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    // the visual, special and audio effects: a special effect is named by its file (.gupsfx), as the others are
    CORE::CString::StringVector ids;
    preview.GetEffectIds( ids );
    m_listedEffects.clear();
    CORE::CString::StringVector lines;
    for ( size_t i=0; i<ids.size(); ++i )
    {
        m_listedEffects.push_back( ids[ i ] );
        const CORE::CString path = preview.GetPathOf( ids[ i ] );
        lines.push_back( path.IsNULLOrEmpty() ? ids[ i ] + "  (not saved)" : ids[ i ] + "  (" + ShortName( path ) + ")" );
    }
    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_effectList );
    if ( GUCEF_NULL == list )
        return;
    list->SetItems( lines );
    const CORE::CString selected = preview.GetEffectId();
    Int32 index = -1;
    for ( size_t i=0; i<m_listedEffects.size(); ++i )
        if ( m_listedEffects[ i ] == selected )
            index = (Int32) i;
    list->SetSelectedIndex( index );
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::RefreshHosts( void )
{GUCEF_TRACE;

    m_hostModels.clear();
    m_hostsRead = true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CAssetMounter& mounter = m_shell.GetMounter();
    for ( UInt32 m=0; m<mounter.GetMountCount() && (UInt32) m_hostModels.size() < MaxHostModels; ++m )
    {
        const CAssetMounter::SMount& mount = mounter.GetMount( m );
        // a store location or a remote share as a whole is not looked through: its packs are mounted of their own
        if ( mount.storeLocation || mount.remote )
            continue;
        CORE::CString::StringVector files;
        vfs.GetFileList( files, mount.mountPoint, true, true, CORE::CString::Empty, MaxHostScanFiles );
        for ( size_t f=0; f<files.size() && (UInt32) m_hostModels.size() < MaxHostModels; ++f )
        {
            const CORE::CString path = CAssetMounter::NormalizePath( files[ f ] );
            if ( ASSETKIND_MODEL == CAssetTypeResolver::GetKind( path ) && CAssetTypeResolver::HasView( path ) )
                m_hostModels.push_back( path );
        }
    }
    std::sort( m_hostModels.begin(), m_hostModels.end() );
    m_hostModels.erase( std::unique( m_hostModels.begin(), m_hostModels.end() ), m_hostModels.end() );
    ShowHosts();
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::ShowHosts( void )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_hostList );
    if ( GUCEF_NULL == list )
        return;
    CORE::CString::StringVector lines;
    lines.push_back( "Nothing (on the ground)" );
    lines.push_back( "The model that is shown" );
    for ( size_t i=0; i<m_hostModels.size(); ++i )
        lines.push_back( ShortName( m_hostModels[ i ] ) );
    if ( list->GetItems() != lines )
        list->SetItems( lines );
    if ( list->GetSelectedIndex() != (Int32) m_hostEntry )
        list->SetSelectedIndex( (Int32) m_hostEntry );
}

/*-------------------------------------------------------------------------*/

bool
CEffectsWorkspace::SelectEffect( const CORE::CString& effectId )
{GUCEF_TRACE;

    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    if ( !preview.SetEffect( effectId ) )
        return false;
    OnEffectOpened( effectId );
    m_shell.GetStage().MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectsWorkspace::SelectHost( UInt32 entry )
{GUCEF_TRACE;

    if ( entry >= (UInt32) HOSTENTRY_COUNT + (UInt32) m_hostModels.size() )
        return false;
    m_hostEntry = entry;
    CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    if ( HOSTENTRY_NONE == entry )
    {
        preview.SetHost( CIStageEffectPreview::HOST_NONE );
    }
    else
    {
        preview.SetHost( CIStageEffectPreview::HOST_CHARACTER );
        // a model of the packs becomes the shown asset; the effect moves to it when it is there (CIStageEffectPreview::Update())
        if ( entry >= (UInt32) HOSTENTRY_COUNT )
        {
            const CORE::CString& path = m_hostModels[ entry - (UInt32) HOSTENTRY_COUNT ];
            if ( path != m_shell.GetAssetContext().GetShownPath() )
                m_shell.OpenAssetInteractive( path );
        }
    }
    ShowHosts();
    FrameStage();
    if ( GUCEF_NULL != m_socketForm )
        m_socketForm->Sync();
    m_shell.GetStage().MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CEffectsWorkspace::GetListedEffects( void ) const
{GUCEF_TRACE;

    return m_listedEffects;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CEffectsWorkspace::GetHostModels( void ) const
{GUCEF_TRACE;

    return m_hostModels;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget* CEffectsWorkspace::GetLayerPanel( void ) const { return m_layerPanel; }
GUI::CWidget* CEffectsWorkspace::GetSocketPanel( void ) const { return m_socketPanel; }
GUI::CWidget* CEffectsWorkspace::GetStatsLabel( void ) const { return m_stats; }
CEffectLayerForm* CEffectsWorkspace::GetLayerForm( void ) const { return m_layerForm; }
CSocketEditorForm* CEffectsWorkspace::GetSocketForm( void ) const { return m_socketForm; }

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::UpdateButtons( void )
{GUCEF_TRACE;

    const CIStageEffectPreview& preview = m_shell.GetEffectPreview();
    const bool hasEffect = preview.HasEffect();
    AUDIO::CAudioFxDefinition::TParameterVector parameters;
    preview.GetParameters( parameters );
    const bool hasAudio = CIStageEffectPreview::EFFECTKIND_AUDIO == preview.GetEffectKind() || CIStageEffectPreview::EFFECTKIND_SPECIAL == preview.GetEffectKind();
    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        SButton& button = m_buttons[ i ];
        bool enabled = ActionReload == button.actionId || hasEffect;
        if ( ActionParameter == button.actionId || ActionValueUp == button.actionId || ActionValueDown == button.actionId )
            enabled = !parameters.empty();
        if ( ActionQuality == button.actionId )
            enabled = hasAudio;
        const CORE::CString enabledText = enabled ? "true" : "false";
        if ( button.widget->GetProperty( GUI::EWidgetProperty_Enabled ) != enabledText )
            button.widget->SetProperty( GUI::EWidgetProperty_Enabled, enabledText );
        if ( ActionPlay == button.actionId )
        {
            const CORE::CString text = preview.IsPlaying() ? "Stop" : "Play";
            if ( button.widget->GetProperty( GUI::EWidgetProperty_Text ) != text )
                button.widget->SetProperty( GUI::EWidgetProperty_Text, text );
        }
    }
    if ( GUCEF_NULL != m_status )
    {
        CORE::CString status = hasEffect ? preview.GetEffectId() + ": stacks " + CORE::UInt32ToString( preview.GetStacks() ) + ", radius " + CORE::FloatToString( preview.GetRadius() ) +
                                           ( CIStageEffectPreview::HOST_CHARACTER == preview.GetHost() ? ( 0 != preview.GetCharacterTarget() ? ", on the character" : ", waiting for a character" ) : ", on the ground" )
                                         : CORE::CString( "No effect selected" );
        if ( hasEffect && hasAudio )
            status += ", quality " + CORE::UInt32ToString( preview.GetQualityLevel() );
        if ( !parameters.empty() )
        {
            const AUDIO::SAudioFxParameter& parameter = parameters[ m_parameterIndex % (UInt32) parameters.size() ];
            Float32 value = 0.0f;
            status += ", " + parameter.name + " = " + ( preview.GetParameter( parameter.name, value ) ? CORE::FloatToString( value ) : CORE::CString( "not set" ) ) +
                      " (" + CORE::UInt32ToString( m_parameterIndex % (UInt32) parameters.size() + 1 ) + "/" + CORE::UInt32ToString( (UInt32) parameters.size() ) + ")";
        }
        if ( m_status->GetProperty( GUI::EWidgetProperty_Text ) != status )
            m_status->SetProperty( GUI::EWidgetProperty_Text, status );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::FrameStage( void )
{GUCEF_TRACE;

    // what is shown framed itself; with nothing shown the effect gets the space around the origin
    if ( ASSETKIND_OTHER != m_shell.GetShownKind() )
        return;
    COrbitController& controller = m_shell.GetController();
    controller.SetBounds( COrbitController::SVector3( 0.0f, 1.0f, 0.0f ), 3.0f );
    m_shell.GetStageView().FrameCamera();
    m_shell.GetStage().MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::Borrow( GUI::CWidget* widget, GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || GUCEF_NULL == host || GUCEF_NULL == widget->GetParentWidget() || widget->GetParentWidget() == host )
        return;
    SBorrowed borrowed;
    borrowed.widget = widget;
    borrowed.home = widget->GetParentWidget();
    borrowed.wasVisible = widget->IsVisible();
    borrowed.position = widget->GetProperty( GUI::EWidgetProperty_Position );
    borrowed.size = widget->GetProperty( GUI::EWidgetProperty_Size );
    if ( !widget->SetParentWidget( host ) )
        return;
    widget->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    widget->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    widget->SetVisibility( true );
    m_borrowed.push_back( borrowed );
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::GiveBack( void )
{GUCEF_TRACE;

    while ( !m_borrowed.empty() )
    {
        const SBorrowed borrowed = m_borrowed.back();
        m_borrowed.pop_back();
        borrowed.widget->SetParentWidget( borrowed.home );
        borrowed.widget->SetProperty( GUI::EWidgetProperty_Position, borrowed.position );
        borrowed.widget->SetProperty( GUI::EWidgetProperty_Size, borrowed.size );
        borrowed.widget->SetVisibility( borrowed.wasVisible );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        if ( notifier == m_buttons[ i ].widget )
        {
            HandleAction( m_buttons[ i ].actionId );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnEffectClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_effectList );
    if ( GUCEF_NULL == list || !m_active )
        return;
    const Int32 index = list->GetSelectedIndex();
    if ( index >= 0 && index < (Int32) m_listedEffects.size() && m_listedEffects[ index ] != m_shell.GetEffectPreview().GetEffectId() )
        SelectEffect( m_listedEffects[ index ] );
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnHostClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_hostList );
    if ( GUCEF_NULL == list || !m_active )
        return;
    const Int32 index = list->GetSelectedIndex();
    if ( index >= 0 && (UInt32) index != m_hostEntry )
        SelectHost( (UInt32) index );
}

/*-------------------------------------------------------------------------*/

void
CEffectsWorkspace::OnEffectListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ShowEffects();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

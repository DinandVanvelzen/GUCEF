/*
 *  AssetWorkbenchLib: the Rigging mode of the workbench: the skeleton and the skin of a model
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

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#ifndef GUCEF_GUI_CCONTENTBROWSERFORM_H
#include "gucefGUI_CContentBrowserForm.h"
#define GUCEF_GUI_CCONTENTBROWSERFORM_H
#endif /* GUCEF_GUI_CCONTENTBROWSERFORM_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#include "AssetWorkbenchLib_CRiggingWorkspace.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#include "AssetWorkbenchLib_CWorkbenchWeightPaint.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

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

const CORE::CString CRiggingWorkspace::WorkspaceId = "rigging";
const CORE::CString CRiggingWorkspace::ToggleSet = "rigging";
const CORE::CString CRiggingWorkspace::ActionBind = "rigging.bind";
const CORE::CString CRiggingWorkspace::ActionPose = "rigging.pose";
const CORE::CString CRiggingWorkspace::ActionSelect = "rigging.select";
const CORE::CString CRiggingWorkspace::ActionAddBone = "rigging.addbone";
const CORE::CString CRiggingWorkspace::ActionAddChain = "rigging.addchain";
const CORE::CString CRiggingWorkspace::ActionInsert = "rigging.insert";
const CORE::CString CRiggingWorkspace::ActionPaint = "rigging.paint";
const CORE::CString CRiggingWorkspace::ActionXRay = "rigging.xray";
const CORE::CString CRiggingWorkspace::ActionNames = "rigging.names";
const CORE::CString CRiggingWorkspace::ActionDelete = "rigging.delete";
const CORE::CString CRiggingWorkspace::ActionRename = "rigging.rename";
const CORE::CString CRiggingWorkspace::ActionReparent = "rigging.reparent";
const CORE::CString CRiggingWorkspace::ActionMirror = "rigging.mirror";
const CORE::CString CRiggingWorkspace::ActionAutoWeights = "rigging.autoweights";
const CORE::CString CRiggingWorkspace::ActionHeatMap = "rigging.heatmap";
const CORE::CString CRiggingWorkspace::ActionChildren = "rigging.children";
const CORE::CString CRiggingWorkspace::ActionResetPose = "rigging.resetpose";
const CORE::CString CRiggingWorkspace::ActionCook = "rigging.cook";
const CORE::CString CRiggingWorkspace::ActionExport = "rigging.export";
const CORE::CString CRiggingWorkspace::ActionNoSkeletonBone = "rigging.rootbone";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The widths of the bones (left) and of the right panel per resolution class */
const UInt32 BonesWidth[ 3 ] = { 280, 340, 400 };
const UInt32 RightWidth[ 3 ] = { 340, 380, 440 };

const char* const TabNames[ CRiggingWorkspace::TAB_COUNT ] = { "joint", "tool", "weights", "mapping" };
const char* const ToolNames[ CRiggingWorkspace::TOOL_COUNT ] = { "select", "addbone", "addchain", "paint" };

/** The room of the edit mode control (Bind | Pose test) at the start of the tool bar */
const Int32 EditModeWidth = 168;

/** The part of the bones panel the tree of the joints takes beside the list of the joint folder (the joints below the one that is open, by name) */
const Float32 TreeFolderShare = 0.5f;
const Int32 ToolbarGap = 4;
const Int32 GroupGap = 14;

/** The rows of buttons above the docked forms on the pages Tool and Weights */
const Int32 PageButtonHeight = 26;
const Int32 PageRowStep = 30;
const Int32 ToolButtonsTop = 50;
const Int32 ToolButtonRows = 4;
const Int32 WeightsButtonsTop = 6;
const Int32 WeightsInfoHeight = 48;      /**< two lines of the hint */

/** The actions of the shell the mode does through CWorkbenchShell::ExecuteAction() */
const char* const ShellRigBind = "RigEdit:bind";
const char* const ShellRigPose = "RigEdit:pose";
const char* const ShellAddBone = "RigAddBone";
const char* const ShellAddChain = "RigAddChain";
const char* const ShellInsert = "RigInsertBone";
const char* const ShellPaint = "RigPaint";
const char* const ShellDelete = "RigDeleteBone";
const char* const ShellRename = "RigRenameBone";
const char* const ShellReparent = "RigReparentBone";
const char* const ShellMirror = "RigMirrorBones";
const char* const ShellAutoWeights = "RigAutoWeights";
const char* const ShellHeatMap = "RigHeatMap";
const char* const ShellChildren = "RigChildren";
const char* const ShellResetPose = "RigResetPose";
const char* const ShellCook = "RigCook";
const char* const ShellExport = "RigExport";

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
MakeLabel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, bool wrap )
{
    GUI::CWidget* label = context.CreateWidget( "Label", name, parent );
    if ( GUCEF_NULL == label )
        return GUCEF_NULL;
    label->SetProperty( GUI::EWidgetProperty_Position, position );
    label->SetProperty( GUI::EWidgetProperty_Size, size );
    label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    label->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
    label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    if ( wrap )
    {
        label->SetProperty( GUI::EWidgetProperty_WordWrap, "true" );
        label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Top" );
    }
    else
        label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    return label;
}

GUI::CSplitter*
MakeSplitter( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* ratio, const char* firstMin, const char* secondMin )
{
    GUI::CSplitter* split = GUI::CWidget::As< GUI::CSplitter >( context.CreateWidget( "Splitter", name, parent ) );
    if ( GUCEF_NULL == split )
        return GUCEF_NULL;
    split->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    split->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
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

/** The part of a widget name for an action: "rigging.addchain" gives "addchain", "RigUndo" stays */
CORE::CString
WidgetNameOf( const CORE::CString& actionId )
{
    return 0 == actionId.HasSubstr( "rigging." ) ? actionId.SubstrToIndex( 8, false ) : actionId;
}

UInt32
ResolutionIndex( UInt32 width )
{
    const GUI::CWorkspaceManager::EResolutionClass resolutionClass = GUI::CWorkspaceManager::GetResolutionClass( width );
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == resolutionClass )
        return 0;
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == resolutionClass )
        return 2;
    return 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CRiggingWorkspace::GetTabName( ETab tab )
{GUCEF_TRACE;

    return tab >= 0 && tab < TAB_COUNT ? TabNames[ tab ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::ParseTab( const CORE::CString& name, ETab& tab )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
    {
        if ( name.Equals( TabNames[ i ], false ) )
        {
            tab = static_cast< ETab >( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CRiggingWorkspace::GetToolName( ETool tool )
{GUCEF_TRACE;

    return tool >= 0 && tool < TOOL_COUNT ? ToolNames[ tool ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::ParseTool( const CORE::CString& name, ETool& tool )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TOOL_COUNT; ++i )
    {
        if ( name.Equals( ToolNames[ i ], false ) )
        {
            tool = static_cast< ETool >( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CRiggingWorkspace::CRiggingWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Rigging", "Rig" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_split( GUCEF_NULL )
    , m_bones( GUCEF_NULL )
    , m_inner( GUCEF_NULL )
    , m_centre( GUCEF_NULL )
    , m_toolbar( GUCEF_NULL )
    , m_editMode( GUCEF_NULL )
    , m_viewHost( GUCEF_NULL )
    , m_emptyState( GUCEF_NULL )
    , m_status( GUCEF_NULL )
    , m_right( GUCEF_NULL )
    , m_tabs( GUCEF_NULL )
    , m_treeHost( GUCEF_NULL )
    , m_noSkeleton( GUCEF_NULL )
    , m_jointHost( GUCEF_NULL )
    , m_toolInfo( GUCEF_NULL )
    , m_chainHost( GUCEF_NULL )
    , m_weightsInfo( GUCEF_NULL )
    , m_weightsHost( GUCEF_NULL )
    , m_legendHost( GUCEF_NULL )
    , m_mappingHost( GUCEF_NULL )
    , m_toolbarButtons()
    , m_borrowed()
    , m_treeRootBefore()
    , m_treeFolderBefore()
    , m_lastBadge()
    , m_lastStatus()
    , m_startTriedFor()
    , m_toolbarWidth( -1 )
    , m_tab( TAB_JOINT )
    , m_lastTool( TOOL_SELECT )
    , m_tabByTool( false )
    , m_editModeWanted( CRigEditSession::MODE_BIND )
    , m_active( false )
    , m_syncing( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
        m_tabHosts[ i ] = GUCEF_NULL;

    // the keys of the mode; the document keys (Ctrl+Z, Ctrl+Y, Ctrl+S) are the shell's and come here while the mode is shown
    // the tools have a letter: it is not taken while a text field has the focus (CWorkspaceManager::HandleKey())
    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );
}

/*-------------------------------------------------------------------------*/

CRiggingWorkspace::~CRiggingWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        OnLeave();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "Make and fix the skeleton and the skin of a model: joints, bones, chains, weights and the rig mapping; then apply and cook (Ctrl+Shift+R from the Catalog)";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::GetBadge( void ) const
{GUCEF_TRACE;

    return m_shell.GetRigEditSession().IsModified() ? CORE::CString( "*" ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CRiggingWorkspace::AddToolbarButton( GUI::CGUIContext& context, const CORE::CString& actionId, const CORE::CString& text, const CORE::CString& shortText,
                                     const CORE::CString& tooltip, Int32 width, Int32 shortWidth, Int32 group )
{GUCEF_TRACE;

    GUI::CWidget* button = context.CreateWidget( "Button", "rigging.Tool." + WidgetNameOf( actionId ), m_toolbar );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( width ) + " 0,26" );
    button->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,2" );
    SToolbarButton entry;
    entry.actionId = actionId;
    entry.widget = button;
    entry.text = text;
    entry.shortText = shortText;
    entry.width = width;
    entry.shortWidth = shortWidth;
    entry.group = group;
    m_toolbarButtons.push_back( entry );
    TEventCallback callback( this, &CRiggingWorkspace::OnButtonActivated );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    return button;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::PageNameOf( const GUI::CWidget* page ) const
{GUCEF_TRACE;

    if ( page == m_noSkeleton )
        return "NoSkeleton";
    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
        if ( page == m_tabHosts[ i ] )
            return "Page" + CORE::UInt32ToString( i );
    return "Page";
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CRiggingWorkspace::AddPageButton( GUI::CGUIContext& context, GUI::CWidget* page, const CORE::CString& actionId, const CORE::CString& text,
                                  const CORE::CString& tooltip, UInt32 column, UInt32 columns, Int32 y )
{GUCEF_TRACE;

    GUI::CWidget* button = context.CreateWidget( "Button", "rigging." + PageNameOf( page ) + "." + WidgetNameOf( actionId ), page );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    // columns of equal width with 6 pixels at the sides and 4 between them
    const Float32 share = 1.0f / (Float32) columns;
    const Int32 inset = 0 == column ? 6 : 2;
    const Int32 less = 1 == columns ? 12 : 8;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Position, CORE::FloatToString( share * (Float32) column ) + "," + CORE::Int32ToString( inset ) + " 0," + CORE::Int32ToString( y ) );
    button->SetProperty( GUI::EWidgetProperty_Size, CORE::FloatToString( share ) + "," + CORE::Int32ToString( -less ) + " 0," + CORE::Int32ToString( PageButtonHeight ) );
    TEventCallback callback( this, &CRiggingWorkspace::OnButtonActivated );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    m_toolbarButtons.push_back( SToolbarButton() );
    SToolbarButton& entry = m_toolbarButtons.back();
    entry.actionId = actionId;
    entry.widget = button;
    entry.text = text;
    entry.width = 0;
    entry.shortWidth = 0;
    entry.group = -1;           // a button of a page: not placed by the tool bar
    return button;
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    m_context = &context;
    root.SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicRigging );

    // the bones (left, folds) | the centre | the tabs (right, folds)
    m_split = MakeSplitter( context, "rigging.Split", &root, "0.16", "160", "500" );
    if ( GUCEF_NULL == m_split )
        return false;
    m_bones = MakeFoldable( context, "rigging.Bones", m_split, "Left", "Bones", "The joints of the skeleton with their roles; a click selects a joint, as in the view (F9 folds it)" );
    m_inner = MakeSplitter( context, "rigging.Inner", m_split, "0.75", "360", "260" );
    if ( GUCEF_NULL == m_bones || GUCEF_NULL == m_inner )
        return false;
    m_centre = MakePanel( context, "rigging.Centre", m_inner, "0,0 0,0", "1,0 1,0" );
    m_right = MakeFoldable( context, "rigging.Right", m_inner, "Right", "Rig", "The selected joint, the options of the tool, the skin weights and the rig mapping (F10 folds it)" );
    if ( GUCEF_NULL == m_centre || GUCEF_NULL == m_right )
        return false;

    // left: the tree of the joints (the scene browser of the shell on its root Skeleton), or the state of a model without a skeleton
    m_treeHost = MakePanel( context, "rigging.TreeHost", m_bones, "0,0 0,0", "1,0 1,0" );
    m_noSkeleton = MakePanel( context, "rigging.NoSkeleton", m_bones, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_treeHost || GUCEF_NULL == m_noSkeleton )
        return false;
    GUI::CWidget* noSkeletonText = MakeLabel( context, "rigging.NoSkeletonText", m_noSkeleton, "0,8 0,8", "1,-16 0,64", true );
    if ( GUCEF_NULL == noSkeletonText )
        return false;
    noSkeletonText->SetProperty( GUI::EWidgetProperty_Text, "No skeleton. Add a root bone (click the model where it goes), or a chain fitted from the root to a tip you click." );
    AddPageButton( context, m_noSkeleton, ActionNoSkeletonBone, "Add root bone", "Click the model: a root bone is placed in the volume under the click", 0, 1, 80 );
    AddPageButton( context, m_noSkeleton, ActionAddChain, "Add chain from a tip", "Click the tip of the chain on the model: a chain is fitted along its centre line", 0, 1, 80 + PageRowStep );
    m_noSkeleton->SetVisibility( false );

    // centre: the tool bar of the mode, the 3D view, the status line
    const CORE::CString viewPosition = "0,0 0," + CORE::Int32ToString( ToolbarHeight );
    const CORE::CString viewSize = "1,0 1,-" + CORE::Int32ToString( ToolbarHeight + StatusHeight );
    m_toolbar = MakePanel( context, "rigging.Toolbar", m_centre, "0,0 0,0", "1,0 0," + CORE::Int32ToString( ToolbarHeight ) );
    m_viewHost = MakePanel( context, "rigging.ViewHost", m_centre, viewPosition, viewSize );
    m_emptyState = MakeLabel( context, "rigging.EmptyState", m_centre, viewPosition, viewSize, true );
    m_status = MakeLabel( context, "rigging.Status", m_centre, "0,0 1,-" + CORE::Int32ToString( StatusHeight ), "1,0 0," + CORE::Int32ToString( StatusHeight ), false );
    if ( GUCEF_NULL == m_toolbar || GUCEF_NULL == m_viewHost || GUCEF_NULL == m_emptyState || GUCEF_NULL == m_status )
        return false;
    m_toolbar->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,33,40,255" );
    m_status->SetProperty( GUI::EWidgetProperty_BackgroundColour, "20,22,28,255" );
    m_status->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    m_emptyState->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
    m_emptyState->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    m_emptyState->SetVisibility( false );

    // the edit mode as a control of two states, then the tools, the view aids and the document actions
    m_editMode = context.CreateWidget( "TabControl", "rigging.EditMode", m_toolbar );
    if ( GUCEF_NULL == m_editMode )
        return false;
    m_editMode->SetProperty( GUI::EWidgetProperty_Position, "0,4 0,0" );
    m_editMode->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( EditModeWidth ) + " 1,0" );
    m_editMode->SetProperty( GUI::EWidgetProperty_TabHeight, CORE::Int32ToString( ToolbarHeight ) );
    m_editMode->SetProperty( GUI::EWidgetProperty_Tabs, "Bind\nPose test" );
    m_editMode->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    m_editMode->SetProperty( GUI::EWidgetProperty_Tooltip, "Bind edits the rig (the rest pose, saved as rig edits); Pose test moves the joints to test the skin and saves nothing" );
    AddToolbarButton( context, ActionSelect, "Select", "Sel", "No tool: a click selects joints (Esc ends a tool)", 64, 36, 0 );
    AddToolbarButton( context, ActionAddBone, "Add bone", "Bone", "Add a bone: click the model where it goes, a child of the selected joint or a root bone", 84, 48, 0 );
    AddToolbarButton( context, ActionAddChain, "Add chain", "Chain", "Add a chain fitted from the selected joint to a tip you click; its options are on the tab Tool", 84, 56, 0 );
    AddToolbarButton( context, ActionInsert, "Insert", "Ins", "Insert a bone: split the selected bone at its middle", 60, 36, 0 );
    AddToolbarButton( context, ActionPaint, "Paint", "Paint", "Paint the skin weights of the selected bone (Ctrl+Shift+P); the brush is on the tab Weights", 60, 52, 0 );
    AddToolbarButton( context, ActionXRay, "X-ray", "X-ray", "See the skeleton through the model, or hidden by it", 60, 60, 1 );
    AddToolbarButton( context, ActionNames, "Names: sel.", "Names", "The names of the joints: none, the selected ones, all", 104, 60, 1 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentUndo, "Undo", "Undo", "Undo the last rig edit (Ctrl+Z)", 56, 52, 2 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentRedo, "Redo", "Redo", "Redo the rig edit that was undone (Ctrl+Y)", 56, 46, 2 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentSave, "Save", "Save", "Save the rig edit document (Ctrl+S)", 56, 46, 2 );
    AddToolbarButton( context, ActionCook, "Cook", "Cook", "Apply and cook: save the rig edits and convert the model with them (Ctrl+Shift+K)", 60, 48, 2 );

    // right: the tabs Joint, Tool, Weights, Mapping
    m_tabs = context.CreateWidget( "TabControl", "rigging.Tabs", m_right );
    if ( GUCEF_NULL == m_tabs )
        return false;
    m_tabs->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Tabs, "Joint\nTool\nWeights\nMapping" );
    m_tabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
    {
        m_tabHosts[ i ] = context.CreateWidget( "TabContentPane", "rigging.Page" + CORE::UInt32ToString( i ), m_tabs );
        if ( GUCEF_NULL == m_tabHosts[ i ] )
            return false;
    }

    // Joint: the inspector
    m_jointHost = MakePanel( context, "rigging.JointHost", m_tabHosts[ TAB_JOINT ], "0,0 0,0", "1,0 1,0" );

    // Tool: what the tool does, the bone actions, then the chain options of Add chain
    GUI::CWidget* toolPage = m_tabHosts[ TAB_TOOL ];
    m_toolInfo = MakeLabel( context, "rigging.ToolInfo", toolPage, "0,6 0,2", "1,-12 0,48", true );
    const Int32 y0 = ToolButtonsTop;
    AddPageButton( context, toolPage, ActionDelete, "Delete", "Delete the selected bones: the children go to the parent, the weights too", 0, 2, y0 );
    AddPageButton( context, toolPage, ActionRename, "Rename... (F2)", "Rename the selected bone", 1, 2, y0 );
    AddPageButton( context, toolPage, ActionReparent, "Re-parent", "The selected bones go below the bone selected last", 0, 2, y0 + PageRowStep );
    AddPageButton( context, toolPage, ActionMirror, "Mirror (x = 0)", "Mirror the selected bones with their weights over the plane x = 0", 1, 2, y0 + PageRowStep );
    AddPageButton( context, toolPage, ActionChildren, "Children follow", "Whether the children of a moved joint follow it or keep their place", 0, 2, y0 + 2 * PageRowStep );
    AddPageButton( context, toolPage, ActionResetPose, "Reset pose", "Put the test pose back to the rest pose", 1, 2, y0 + 2 * PageRowStep );
    AddPageButton( context, toolPage, ActionAutoWeights, "Automatic weights", "Compute the skin weights of the region of the selected bones", 0, 2, y0 + 3 * PageRowStep );
    AddPageButton( context, toolPage, ActionExport, "Export glTF...", "Export the model with its rig edits as a rigged glTF into a folder", 1, 2, y0 + 3 * PageRowStep );
    const Int32 chainTop = y0 + ToolButtonRows * PageRowStep + 4;
    m_chainHost = MakePanel( context, "rigging.ChainHost", toolPage, "0,0 0," + CORE::Int32ToString( chainTop ), "1,0 1,-" + CORE::Int32ToString( chainTop ) );

    // Weights: paint, automatic weights and the heat map, what to do, then the brush with the test strip, and the legend
    GUI::CWidget* weightsPage = m_tabHosts[ TAB_WEIGHTS ];
    AddPageButton( context, weightsPage, ActionPaint, "Paint", "Paint the skin weights of the selected bone, or stop painting (Ctrl+Shift+P)", 0, 3, WeightsButtonsTop );
    AddPageButton( context, weightsPage, ActionAutoWeights, "Automatic", "Automatic weights for the selected bones", 1, 3, WeightsButtonsTop );
    AddPageButton( context, weightsPage, ActionHeatMap, "Heat map", "The weights of the selected bones as colours on the model, on or off", 2, 3, WeightsButtonsTop );
    const Int32 infoTop = WeightsButtonsTop + PageRowStep;
    m_weightsInfo = MakeLabel( context, "rigging.WeightsInfo", weightsPage, "0,6 0," + CORE::Int32ToString( infoTop ), "1,-12 0," + CORE::Int32ToString( WeightsInfoHeight ), true );
    const Int32 brushTop = infoTop + WeightsInfoHeight + 4;
    const Int32 legendHeight = (Int32) CWeightLegendForm::Height;
    m_weightsHost = MakePanel( context, "rigging.WeightsHost", weightsPage, "0,0 0," + CORE::Int32ToString( brushTop ), "1,0 1,-" + CORE::Int32ToString( brushTop + legendHeight + 8 ) );
    m_legendHost = MakePanel( context, "rigging.LegendHost", weightsPage, "0,6 1,-" + CORE::Int32ToString( legendHeight + 4 ), "0," + CORE::Int32ToString( (Int32) CWeightLegendForm::Width ) + " 0," + CORE::Int32ToString( legendHeight ) );

    // Mapping: the rig mapping form
    m_mappingHost = MakePanel( context, "rigging.MappingHost", m_tabHosts[ TAB_MAPPING ], "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_jointHost || GUCEF_NULL == m_toolInfo || GUCEF_NULL == m_chainHost || GUCEF_NULL == m_weightsInfo || GUCEF_NULL == m_weightsHost ||
         GUCEF_NULL == m_legendHost || GUCEF_NULL == m_mappingHost )
        return false;
    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
        if ( GUCEF_NULL == m_toolbarButtons[ i ].widget )
            return false;

    // the tool bar of the shared 3D view: the look of the model; the skeleton aids are the mode's own buttons (the Skeleton toggle
    // of the full tool bar would end the joint edit)
    CWorkbenchStageView::TToggleSet toggles;
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleDisplay );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleLighting );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleView );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleGrid );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleAxes );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleCloth );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleHair );
    toggles.toggleIds.push_back( CWorkbenchStageView::ToggleRigLogic );
    m_shell.GetStageView().SetToggleSet( ToggleSet, toggles );

    TEventCallback tabCallback( this, &CRiggingWorkspace::OnTabChanged );
    SubscribeTo( m_tabs, GUI::CTabControl::ActiveTabChangedEvent, tabCallback );
    TEventCallback modeCallback( this, &CRiggingWorkspace::OnEditModeChanged );
    SubscribeTo( m_editMode, GUI::CTabControl::ActiveTabChangedEvent, modeCallback );
    TEventCallback changedCallback( this, &CRiggingWorkspace::OnAssetChanged );
    SubscribeTo( &m_shell.GetAssetContext(), CWorkbenchAssetContext::AssetChangedEvent, changedCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

    layout.Clear();
    if ( 0 == width )
        return;
    const UInt32 index = ResolutionIndex( width );
    UInt32 bones = BonesWidth[ index ];
    UInt32 right = RightWidth[ index ];
    if ( bones + right > width / 2 )
    {
        bones = width / 5;
        right = width * 3 / 10;
    }
    layout.SetSplitRatio( "rigging.Split", (Float32) bones / (Float32) width );
    layout.SetFolded( "rigging.Bones", false );
    const UInt32 inner = width > bones ? width - bones : width;
    layout.SetSplitRatio( "rigging.Inner", 1.0f - (Float32) right / (Float32) inner );
    layout.SetFolded( "rigging.Right", false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::GetLocation( void ) const
{GUCEF_TRACE;

    return GetTabName( m_tab );
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::RestoreLocation( const CORE::CString& location )
{GUCEF_TRACE;

    ETab tab = TAB_JOINT;
    return ParseTab( location, tab ) && ShowTab( tab );
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !m_active )
    {
        m_active = true;

        // the forms of the shell: the bone tree, the inspector, the chain options, the brush with the test strip, the legend, the
        // mapping; those whose owner shows and hides them (the chain options while Add chain runs, the brush while painting) keep that
        GUI::CContentBrowserForm* tree = m_shell.GetSceneBrowser();
        if ( GUCEF_NULL != tree && GUCEF_NULL != tree->GetRootWidget() )
        {
            m_treeRootBefore = tree->GetCurrentRootName();
            m_treeFolderBefore = tree->GetCurrentDirectory();
            Borrow( tree->GetRootWidget()->GetParentWidget(), m_treeHost, false );
            // the joints are the folders of the tree: it gets most of the narrow panel
            tree->SetFolderShare( TreeFolderShare );
        }
        if ( GUCEF_NULL != m_shell.GetInspector() )
            Borrow( m_shell.GetInspector()->GetRootWidget(), m_jointHost, false );
        Borrow( m_shell.GetChainFormHost(), m_chainHost, true );
        CWorkbenchWeightPaint* weightPaint = m_shell.GetWeightPaint();
        if ( GUCEF_NULL != weightPaint )
        {
            Borrow( weightPaint->GetPanelHost(), m_weightsHost, true );
            Borrow( weightPaint->GetLegendHost(), m_legendHost, true );
        }
        CWorkbenchAnimation* animation = m_shell.GetAnimation();
        if ( GUCEF_NULL != animation )
            Borrow( animation->GetMappingHost(), m_mappingHost, true );
        m_toolbarWidth = -1;
    }

    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveTo( *m_viewHost );
    stageView.SetActiveToggleSet( ToggleSet );

    // the camera: a handoff continues the view of the mode it came from (adopt); else the camera this mode kept for the asset,
    // or the one shown when it kept none
    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( "handoff" != argument && !path.IsNULLOrEmpty() )
        stageView.RestoreCamera( WorkspaceId, path );

    // the joint edit starts (once per asset on entry) in the edit mode of the mode, as soon as the model with its skeleton is there
    m_startTriedFor.Clear();
    TryStartJointEdit();
    ShowSkeletonTree();
    ShowTab( m_tab );
    Update();
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    KeepCamera();
    // the tools of the mode end; the rig edit session and its edits stay (they are asked about when the asset changes)
    m_shell.CancelBoneTool();
    if ( GUCEF_NULL != m_shell.GetWeightPaint() && m_shell.GetWeightPaint()->IsOn() )
        m_shell.StopWeightPaint();
    m_active = false;
    GiveBack();
    GUI::CContentBrowserForm* tree = m_shell.GetSceneBrowser();
    if ( GUCEF_NULL != tree )
        tree->SetFolderShare( 0.0f );
    if ( GUCEF_NULL != tree && !m_treeRootBefore.IsNULLOrEmpty() && tree->GetCurrentRootName() != m_treeRootBefore )
        tree->NavigateTo( m_treeRootBefore, m_treeFolderBefore );
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveHome();
    stageView.SetActiveToggleSet( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::Borrow( GUI::CWidget* widget, GUI::CWidget* host, bool keepVisibility )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || GUCEF_NULL == host || GUCEF_NULL == widget->GetParentWidget() || widget->GetParentWidget() == host )
        return;
    SBorrowed borrowed;
    borrowed.widget = widget;
    borrowed.home = widget->GetParentWidget();
    borrowed.wasVisible = widget->IsVisible();
    borrowed.keepVisibility = keepVisibility;
    borrowed.position = widget->GetProperty( GUI::EWidgetProperty_Position );
    borrowed.size = widget->GetProperty( GUI::EWidgetProperty_Size );
    if ( !widget->SetParentWidget( host ) )
        return;
    // it fills the host; the forms over the 3D view lose their place over it
    widget->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    widget->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    if ( !keepVisibility )
        widget->SetVisibility( true );
    m_borrowed.push_back( borrowed );
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::GiveBack( void )
{GUCEF_TRACE;

    while ( !m_borrowed.empty() )
    {
        const SBorrowed borrowed = m_borrowed.back();
        m_borrowed.pop_back();
        borrowed.widget->SetParentWidget( borrowed.home );
        borrowed.widget->SetProperty( GUI::EWidgetProperty_Position, borrowed.position );
        borrowed.widget->SetProperty( GUI::EWidgetProperty_Size, borrowed.size );
        if ( !borrowed.keepVisibility )
            borrowed.widget->SetVisibility( borrowed.wasVisible );
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::KeepCamera( void )
{GUCEF_TRACE;

    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( !path.IsNULLOrEmpty() )
        m_shell.GetStageView().KeepCamera( WorkspaceId, path );
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::IsModelShown( void ) const
{GUCEF_TRACE;

    return ASSETKIND_MODEL == m_shell.GetAssetContext().GetShownKind();
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::HasSkeleton( void ) const
{GUCEF_TRACE;

    return IsModelShown() && m_shell.GetModelView().GetSkeletonOverlay().IsAttached();
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::TryStartJointEdit( void )
{GUCEF_TRACE;

    if ( !m_active || m_shell.IsBusy() || !HasSkeleton() )
        return;
    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( m_startTriedFor == path )
        return;
    m_startTriedFor = path;
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( session.IsLoading() )
        return;
    if ( session.IsActive() )
    {
        // the session that runs keeps its mode: Rigging shows it
        m_editModeWanted = session.GetMode();
        return;
    }
    m_shell.StartJointEdit( m_editModeWanted );
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::ShowSkeletonTree( void )
{GUCEF_TRACE;

    GUI::CContentBrowserForm* tree = m_shell.GetSceneBrowser();
    if ( GUCEF_NULL == tree || !HasSkeleton() )
        return;
    if ( tree->GetCurrentRootName() != CWorkbenchShell::SkeletonRootName )
        tree->NavigateTo( CWorkbenchShell::SkeletonRootName, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::ShowTab( ETab tab )
{GUCEF_TRACE;

    if ( tab < 0 || tab >= TAB_COUNT )
        return false;
    m_tab = tab;
    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_tabs );
    if ( GUCEF_NULL == tabs )
        return false;
    if ( tabs->GetActiveTab() != (Int32) tab )
    {
        m_syncing = true;
        tabs->SetActiveTab( (UInt32) tab );
        m_syncing = false;
    }
    // the mapping of the model that is shown fills its page
    if ( TAB_MAPPING == tab && m_active && HasSkeleton() )
    {
        CWorkbenchAnimation* animation = m_shell.GetAnimation();
        CORE::CString problem;
        if ( GUCEF_NULL != animation && !animation->IsMappingFormShown() )
            animation->OpenMappingForm( problem );
    }
    NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

CRiggingWorkspace::ETab
CRiggingWorkspace::GetTab( void ) const
{GUCEF_TRACE;

    return m_tab;
}

/*-------------------------------------------------------------------------*/

CRiggingWorkspace::ETool
CRiggingWorkspace::GetActiveTool( void ) const
{GUCEF_TRACE;

    const CWorkbenchWeightPaint* weightPaint = m_shell.GetWeightPaint();
    if ( GUCEF_NULL != weightPaint && weightPaint->IsOn() )
        return TOOL_PAINT;
    switch ( m_shell.GetActiveBoneTool() )
    {
        case CWorkbenchShell::BONETOOL_ADD_BONE: return TOOL_ADDBONE;
        case CWorkbenchShell::BONETOOL_ADD_CHAIN: return TOOL_ADDCHAIN;
        default: return TOOL_SELECT;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::StartTool( ETool tool )
{GUCEF_TRACE;

    const ETool active = GetActiveTool();
    if ( tool == active && TOOL_SELECT != tool )
        return true;
    // one tool at a time: the tool that runs ends first
    if ( TOOL_PAINT == active )
        m_shell.StopWeightPaint();
    else
    if ( TOOL_ADDBONE == active || TOOL_ADDCHAIN == active )
        m_shell.CancelBoneTool();
    bool done = true;
    switch ( tool )
    {
        case TOOL_ADDBONE: done = m_shell.StartBoneTool( CWorkbenchShell::BONETOOL_ADD_BONE ); break;
        case TOOL_ADDCHAIN: done = m_shell.StartBoneTool( CWorkbenchShell::BONETOOL_ADD_CHAIN ); break;
        case TOOL_PAINT: done = m_shell.StartWeightPaint(); break;
        default:
        {
            // Select: a click picks joints (once there is a skeleton)
            if ( HasSkeleton() )
                m_shell.SetJointSelectMode( true );
            break;
        }
    }
    UpdateTabOfTool();
    UpdateToolbar();
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::SetEditMode( CRigEditSession::EMode mode )
{GUCEF_TRACE;

    m_editModeWanted = mode;
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( ( session.IsActive() || session.IsLoading() ) && session.GetMode() == mode )
        return true;
    const bool done = m_shell.ExecuteAction( CRigEditSession::MODE_BIND == mode ? ShellRigBind : ShellRigPose ) &&
                      ( session.IsActive() || session.IsLoading() );
    UpdateToolbar();
    return done;
}

/*-------------------------------------------------------------------------*/

CRigEditSession::EMode
CRiggingWorkspace::GetEditMode( void ) const
{GUCEF_TRACE;

    const CRigEditSession& session = m_shell.GetRigEditSession();
    return session.IsActive() || session.IsLoading() ? session.GetMode() : m_editModeWanted;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::GetStatusText( void ) const
{GUCEF_TRACE;

    // the banner of the joint edit of the shell (the mode, the changes, the document, the instruction of a tool), else a hint
    GUI::CWidget* banner = m_shell.GetRigBanner();
    if ( GUCEF_NULL != banner && banner->IsVisible() )
    {
        const CORE::CString text = banner->GetProperty( GUI::EWidgetProperty_Text );
        if ( !text.IsNULLOrEmpty() )
            return text;
    }
    if ( !IsModelShown() )
        return "No model";
    if ( m_shell.IsBusy() )
        return "Reading the rig...";
    if ( !HasSkeleton() )
        return "No skeleton: Add bone places a root bone, Add chain fits a chain to a tip you click";
    const CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !session.GetProblem().IsNULLOrEmpty() && !session.IsActive() )
        return "Joint edit is not possible: " + session.GetProblem();
    return "Select a joint in the tree or the view";
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    // the document actions of the shell (Ctrl+Z, Ctrl+Y, Ctrl+S) are the rig's in this mode
    if ( CWorkbenchShell::ActionDocumentUndo == actionId || CWorkbenchShell::ActionDocumentRedo == actionId || CWorkbenchShell::ActionDocumentSave == actionId )
    {
        const bool done = m_shell.ExecuteAction( actionId );
        UpdateToolbar();
        return done;
    }
    if ( ActionBind == actionId )
        return SetEditMode( CRigEditSession::MODE_BIND );
    if ( ActionPose == actionId )
        return SetEditMode( CRigEditSession::MODE_POSE );
    if ( ActionSelect == actionId )
        return StartTool( TOOL_SELECT );
    if ( ActionAddBone == actionId || ActionNoSkeletonBone == actionId )
        return StartTool( TOOL_ADDBONE );
    if ( ActionAddChain == actionId )
        return StartTool( TOOL_ADDCHAIN );
    if ( ActionPaint == actionId )
        return TOOL_PAINT == GetActiveTool() ? StartTool( TOOL_SELECT ) : StartTool( TOOL_PAINT );
    if ( ActionXRay == actionId || ActionNames == actionId )
    {
        CModelView& model = m_shell.GetModelView();
        CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
        if ( !overlay.IsAttached() )
            return false;
        if ( ActionXRay == actionId )
            overlay.SetXRay( !overlay.GetXRay() );
        else
            overlay.SetNamesMode( static_cast< CSkeletonOverlay::ENamesMode >( ( (UInt32) overlay.GetNamesMode() + 1 ) % (UInt32) CSkeletonOverlay::NAMES_COUNT ) );
        model.SetSkeletonVisible( true );
        UpdateToolbar();
        return true;
    }
    const char* shellAction = GUCEF_NULL;
    if ( ActionInsert == actionId )
        shellAction = ShellInsert;
    else if ( ActionDelete == actionId )
        shellAction = ShellDelete;
    else if ( ActionRename == actionId )
        shellAction = ShellRename;
    else if ( ActionReparent == actionId )
        shellAction = ShellReparent;
    else if ( ActionMirror == actionId )
        shellAction = ShellMirror;
    else if ( ActionAutoWeights == actionId )
        shellAction = ShellAutoWeights;
    else if ( ActionHeatMap == actionId )
        shellAction = ShellHeatMap;
    else if ( ActionChildren == actionId )
        shellAction = ShellChildren;
    else if ( ActionResetPose == actionId )
        shellAction = ShellResetPose;
    else if ( ActionCook == actionId )
        shellAction = ShellCook;
    else if ( ActionExport == actionId )
        shellAction = ShellExport;
    if ( GUCEF_NULL == shellAction )
        return false;
    const bool done = m_shell.ExecuteAction( shellAction );
    UpdateToolbar();
    return done;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRiggingWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return "Rig";
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::GetMenuItems( GUI::TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    const bool model = IsModelShown();
    const bool skeleton = HasSkeleton();
    const CRigEditSession& session = m_shell.GetRigEditSession();
    items.push_back( GUI::CContextMenuItem( ActionBind, "Bind (edit the rig)", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionPose, "Pose test", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionResetPose, "Reset pose", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionSelect, "Select", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionAddBone, "Add bone", CORE::CString::Empty, model ) );
    items.push_back( GUI::CContextMenuItem( ActionAddChain, "Add chain", CORE::CString::Empty, model ) );
    items.push_back( GUI::CContextMenuItem( ActionInsert, "Insert bone", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionPaint, "Paint weights", "Ctrl+Shift+P", skeleton ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionDelete, "Delete selected bones", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionRename, "Rename bone...", "F2", skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionReparent, "Re-parent", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionMirror, "Mirror", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionAutoWeights, "Automatic weights", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentUndo, "Undo", "Ctrl+Z", session.CanUndo() ) );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentRedo, "Redo", "Ctrl+Y", session.CanRedo() ) );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentSave, "Save", "Ctrl+S", session.IsModified() ) );
    items.push_back( GUI::CContextMenuItem( ActionCook, "Apply and cook", "Ctrl+Shift+K", session.IsActive() ) );
    items.push_back( GUI::CContextMenuItem( ActionExport, "Export rigged glTF...", CORE::CString::Empty, session.IsActive() ) );
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "Tab", GetTabName( m_tab ) );
    node.SetAttribute( "EditMode", CRigEditSession::MODE_BIND == m_editModeWanted ? "bind" : "pose" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRiggingWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    ETab tab = TAB_JOINT;
    if ( ParseTab( node.GetAttributeValue( "Tab" ).AsString(), tab ) )
        m_tab = tab;
    m_editModeWanted = "pose" == node.GetAttributeValue( "EditMode" ).AsString() ? CRigEditSession::MODE_POSE : CRigEditSession::MODE_BIND;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::Update( void )
{GUCEF_TRACE;

    // the badge follows the rig edits also while another mode is shown
    const CORE::CString badge = GetBadge();
    if ( badge != m_lastBadge )
    {
        m_lastBadge = badge;
        NotifyBadgeChanged();
    }
    if ( !m_active || GUCEF_NULL == m_toolbar )
        return;
    TryStartJointEdit();
    ShowSkeletonTree();
    UpdateTabOfTool();
    UpdateStates();
    UpdateToolbar();
    PlaceToolbar();
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::UpdateTabOfTool( void )
{GUCEF_TRACE;

    // a tool shows the tab of its options, and Joint comes back when it ends (unless the user chose another tab meanwhile)
    const ETool tool = GetActiveTool();
    if ( tool == m_lastTool )
        return;
    m_lastTool = tool;
    if ( TOOL_ADDCHAIN == tool || TOOL_ADDBONE == tool )
    {
        ShowTab( TAB_TOOL );
        m_tabByTool = true;
    }
    else
    if ( TOOL_PAINT == tool )
    {
        ShowTab( TAB_WEIGHTS );
        m_tabByTool = true;
    }
    else
    if ( m_tabByTool )
    {
        ShowTab( TAB_JOINT );
        m_tabByTool = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::UpdateStates( void )
{GUCEF_TRACE;

    // the empty state over the view: no asset, or an asset that is no model
    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    CORE::CString empty;
    if ( !assetContext.HasShown() && !m_shell.IsBusy() )
        empty = "No model is open. Open one in the Catalog and choose Rig (Ctrl+Shift+R), or open a file (Ctrl+O).";
    else
    if ( assetContext.HasShown() && !IsModelShown() && !m_shell.IsBusy() )
        empty = "Rigging works on models: " + CORE::ExtractFilename( assetContext.GetShownPath() ) + " is a " + CAssetTypeResolver::GetKindName( assetContext.GetShownKind() ) + ".";
    const bool showEmpty = !empty.IsNULLOrEmpty();
    if ( m_emptyState->IsVisible() != showEmpty )
        m_emptyState->SetVisibility( showEmpty );
    if ( m_viewHost->IsVisible() == showEmpty )
        m_viewHost->SetVisibility( !showEmpty );
    if ( showEmpty && m_emptyState->GetProperty( GUI::EWidgetProperty_Text ) != empty )
        m_emptyState->SetProperty( GUI::EWidgetProperty_Text, empty );

    // the bones: the tree, or "No skeleton" for a model without one
    const bool noSkeleton = IsModelShown() && !HasSkeleton() && !m_shell.IsBusy();
    if ( m_noSkeleton->IsVisible() != noSkeleton )
        m_noSkeleton->SetVisibility( noSkeleton );
    if ( m_treeHost->IsVisible() == noSkeleton )
        m_treeHost->SetVisibility( !noSkeleton );

    // the status line and the texts of the pages
    const CORE::CString status = GetStatusText();
    if ( status != m_lastStatus )
    {
        m_lastStatus = status;
        m_status->SetProperty( GUI::EWidgetProperty_Text, " " + status );
        m_status->SetProperty( GUI::EWidgetProperty_Tooltip, status );
    }
    const ETool tool = GetActiveTool();
    CORE::CString toolText;
    if ( TOOL_ADDCHAIN == tool )
        toolText = "Add chain: click the tip of the chain on the model (Esc cancels).";
    else
    if ( TOOL_ADDBONE == tool )
        toolText = "Add bone: click the model where the bone goes (Esc cancels).";
    else
        toolText = "Select joints in the tree or view; the actions below work on them.";
    // two lines of a narrow panel hold the text; the tooltip says the rest
    if ( m_toolInfo->GetProperty( GUI::EWidgetProperty_Text ) != toolText )
    {
        m_toolInfo->SetProperty( GUI::EWidgetProperty_Text, toolText );
        m_toolInfo->SetProperty( GUI::EWidgetProperty_Tooltip, TOOL_ADDCHAIN == tool ? "The options below fit the chain to the tip you click, Create adds it" :
                                                               ( TOOL_ADDBONE == tool ? "The bone is a child of the selected joint, or a root bone without one" : "Add chain shows its options here" ) );
    }
    const CORE::CString weightsText = TOOL_PAINT == tool ? CORE::CString( "Painting: drag over the model; brush and deform test below." )
                                                         : CORE::CString( "Select a joint, then Paint weights, or use Automatic weights." );
    if ( m_weightsInfo->GetProperty( GUI::EWidgetProperty_Text ) != weightsText )
    {
        m_weightsInfo->SetProperty( GUI::EWidgetProperty_Text, weightsText );
        m_weightsInfo->SetProperty( GUI::EWidgetProperty_Tooltip, "While painting, the brush and the deform test show on this page" );
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::UpdateToolbar( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_editMode )
        return;
    // the edit mode control says the mode of the session (or the one the mode starts in)
    GUI::CTabControl* editMode = GUI::CWidget::As< GUI::CTabControl >( m_editMode );
    const Int32 modeIndex = CRigEditSession::MODE_BIND == GetEditMode() ? 0 : 1;
    if ( GUCEF_NULL != editMode && editMode->GetActiveTab() != modeIndex )
    {
        m_syncing = true;
        editMode->SetActiveTab( (UInt32) modeIndex );
        m_syncing = false;
    }
    const CRigEditSession& session = m_shell.GetRigEditSession();
    const bool model = IsModelShown();
    const bool skeleton = HasSkeleton();
    const bool free = !session.IsBusy();
    const ETool tool = GetActiveTool();
    const CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
    {
        SToolbarButton& button = m_toolbarButtons[ i ];
        const CORE::CString& id = button.actionId;
        bool enabled = skeleton && free;
        if ( ActionAddBone == id || ActionAddChain == id || ActionNoSkeletonBone == id )
            enabled = model && free;
        else
        if ( CWorkbenchShell::ActionDocumentUndo == id )
            enabled = free && session.CanUndo();
        else
        if ( CWorkbenchShell::ActionDocumentRedo == id )
            enabled = free && session.CanRedo();
        else
        if ( CWorkbenchShell::ActionDocumentSave == id )
            enabled = free && session.IsModified();
        else
        if ( ActionCook == id || ActionExport == id )
            enabled = free && session.IsActive();
        const CORE::CString enabledText = enabled ? "true" : "false";
        if ( button.widget->GetProperty( GUI::EWidgetProperty_Enabled ) != enabledText )
            button.widget->SetProperty( GUI::EWidgetProperty_Enabled, enabledText );
        // the tool that runs is marked
        if ( 0 == button.group )
        {
            const bool on = ( ActionSelect == id && TOOL_SELECT == tool ) || ( ActionAddBone == id && TOOL_ADDBONE == tool ) ||
                            ( ActionAddChain == id && TOOL_ADDCHAIN == tool ) || ( ActionPaint == id && TOOL_PAINT == tool );
            const CORE::CString style = on ? "Primary" : CORE::CString::Empty;
            if ( button.widget->GetProperty( GUI::EWidgetProperty_StyleClass ) != style )
                button.widget->SetProperty( GUI::EWidgetProperty_StyleClass, style );
        }
        if ( ActionNames == id && overlay.IsAttached() )
        {
            const CORE::CString names = CORE::CString( "Names: " ) + ( CSkeletonOverlay::NAMES_NONE == overlay.GetNamesMode() ? "none" : ( CSkeletonOverlay::NAMES_ALL == overlay.GetNamesMode() ? "all" : "sel." ) );
            if ( button.text != names )
            {
                button.text = names;
                m_toolbarWidth = -1;
            }
        }
        if ( CWorkbenchShell::ActionDocumentSave == id )
        {
            const CORE::CString save = session.IsModified() ? "Save*" : "Save";
            if ( button.text != save )
            {
                button.text = save;
                m_toolbarWidth = -1;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::PlaceToolbar( void )
{GUCEF_TRACE;

    const Int32 width = m_toolbar->GetRect().width;
    if ( width <= 0 || width == m_toolbarWidth )
        return;
    m_toolbarWidth = width;

    // the tools from the left after the edit mode, the document actions at the right; the view aids between them while there is
    // room, else they go (the console and the menu have them); in a narrow bar the short texts
    Int32 full[ 3 ] = { 0, 0, 0 };
    Int32 brief[ 3 ] = { 0, 0, 0 };
    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
    {
        const SToolbarButton& button = m_toolbarButtons[ i ];
        if ( button.group < 0 )
            continue;
        full[ button.group ] += button.width + ToolbarGap;
        brief[ button.group ] += button.shortWidth + ToolbarGap;
    }
    const Int32 fixed = 4 + EditModeWidth + GroupGap;
    const bool aids = fixed + full[ 0 ] + GroupGap + full[ 1 ] + GroupGap + full[ 2 ] <= width;
    const bool longTexts = fixed + full[ 0 ] + GroupGap + full[ 2 ] <= width;
    Int32 left = fixed;
    Int32 right = width - 4;
    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
    {
        SToolbarButton& button = m_toolbarButtons[ i ];
        if ( button.group < 0 )
            continue;
        const Int32 w = longTexts ? button.width : button.shortWidth;
        const CORE::CString& text = longTexts ? button.text : ( button.shortText.IsNULLOrEmpty() ? button.text : button.shortText );
        button.widget->SetProperty( GUI::EWidgetProperty_Text, text );
        button.widget->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( w ) + " 0,26" );
        if ( 1 == button.group )
        {
            button.widget->SetVisibility( aids );
            if ( !aids )
                continue;
        }
        if ( 2 == button.group )
            continue;
        if ( 1 == button.group && left == fixed + ( longTexts ? full[ 0 ] : brief[ 0 ] ) )
            left += GroupGap;
        button.widget->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::Int32ToString( left ) + " 0,2" );
        left += w + ToolbarGap;
    }
    // the document actions from the right edge, in their order
    Int32 x = right - ( longTexts ? full[ 2 ] : brief[ 2 ] ) + ToolbarGap;
    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
    {
        SToolbarButton& button = m_toolbarButtons[ i ];
        if ( 2 != button.group )
            continue;
        const Int32 w = longTexts ? button.width : button.shortWidth;
        button.widget->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::Int32ToString( x ) + " 0,2" );
        x += w + ToolbarGap;
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
    {
        if ( notifier == m_toolbarButtons[ i ].widget )
        {
            const CORE::CString actionId = m_toolbarButtons[ i ].actionId;
            HandleAction( actionId );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_syncing )
        return;
    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_tabs );
    if ( GUCEF_NULL == tabs || tabs->GetActiveTab() < 0 )
        return;
    // a tab the user chose stays when the tool ends
    m_tabByTool = false;
    ShowTab( static_cast< ETab >( tabs->GetActiveTab() ) );
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnEditModeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_syncing )
        return;
    GUI::CTabControl* editMode = GUI::CWidget::As< GUI::CTabControl >( m_editMode );
    if ( GUCEF_NULL == editMode )
        return;
    SetEditMode( 0 == editMode->GetActiveTab() ? CRigEditSession::MODE_BIND : CRigEditSession::MODE_POSE );
}

/*-------------------------------------------------------------------------*/

void
CRiggingWorkspace::OnAssetChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // another asset: the joint edit starts for it once it is shown (while the mode is shown)
    m_startTriedFor.Clear();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget* CRiggingWorkspace::GetViewHost( void ) const { return m_viewHost; }
GUI::CFoldablePanel* CRiggingWorkspace::GetBonesPanel( void ) const { return m_bones; }
GUI::CFoldablePanel* CRiggingWorkspace::GetRightPanel( void ) const { return m_right; }
GUI::CWidget* CRiggingWorkspace::GetTabHost( ETab tab ) const { return tab >= 0 && tab < TAB_COUNT ? m_tabHosts[ tab ] : GUCEF_NULL; }
GUI::CWidget* CRiggingWorkspace::GetToolbar( void ) const { return m_toolbar; }
GUI::CWidget* CRiggingWorkspace::GetEditModeControl( void ) const { return m_editMode; }
GUI::CWidget* CRiggingWorkspace::GetStatusLine( void ) const { return m_status; }
GUI::CWidget* CRiggingWorkspace::GetEmptyState( void ) const { return m_emptyState; }
GUI::CWidget* CRiggingWorkspace::GetNoSkeletonState( void ) const { return m_noSkeleton; }

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CRiggingWorkspace::GetToolbarButton( const CORE::CString& actionId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_toolbarButtons.size(); ++i )
        if ( m_toolbarButtons[ i ].group >= 0 && m_toolbarButtons[ i ].actionId == actionId )
            return m_toolbarButtons[ i ].widget;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRiggingWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CRiggingWorkspace";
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

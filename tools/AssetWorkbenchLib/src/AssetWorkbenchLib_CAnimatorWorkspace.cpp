/*
 *  AssetWorkbenchLib: the Animator mode of the workbench: see and make the motion of a model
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#include "AssetWorkbenchLib_CRigTemplatesForm.h"
#include "AssetWorkbenchLib_CAssetSourcesPane.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#include "AssetWorkbenchLib_CRiggingWorkspace.h"
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */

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

const CORE::CString CAnimatorWorkspace::WorkspaceId = "animator";
const CORE::CString CAnimatorWorkspace::ToggleSet = "animator";
const CORE::CString CAnimatorWorkspace::ActionPose = "animator.pose";
const CORE::CString CAnimatorWorkspace::ActionGizmo = "animator.gizmo";
const CORE::CString CAnimatorWorkspace::ActionSkeleton = "animator.skeleton";
const CORE::CString CAnimatorWorkspace::ActionEffects = "animator.effects";
const CORE::CString CAnimatorWorkspace::ActionKey = "animator.key";
const CORE::CString CAnimatorWorkspace::ActionKeyAll = "animator.keyall";
const CORE::CString CAnimatorWorkspace::ActionDeleteKeys = "animator.deletekeys";
const CORE::CString CAnimatorWorkspace::ActionNewClip = "animator.newclip";
const CORE::CString CAnimatorWorkspace::ActionEditCopy = "animator.editcopy";
const CORE::CString CAnimatorWorkspace::ActionCloseClip = "animator.closeclip";
const CORE::CString CAnimatorWorkspace::ActionPlay = "animator.play";
const CORE::CString CAnimatorWorkspace::ActionStepBack = "animator.stepback";
const CORE::CString CAnimatorWorkspace::ActionStepForward = "animator.stepforward";
const CORE::CString CAnimatorWorkspace::ActionFirst = "animator.first";
const CORE::CString CAnimatorWorkspace::ActionLast = "animator.last";
const CORE::CString CAnimatorWorkspace::ActionLoop = "animator.loop";
const CORE::CString CAnimatorWorkspace::ActionMirrorPose = "animator.mirrorpose";
const CORE::CString CAnimatorWorkspace::ActionMirrorClip = "animator.mirrorclip";
const CORE::CString CAnimatorWorkspace::ActionCopyPose = "animator.copypose";
const CORE::CString CAnimatorWorkspace::ActionPastePose = "animator.pastepose";
const CORE::CString CAnimatorWorkspace::ActionPlaceholders = "animator.placeholders";
const CORE::CString CAnimatorWorkspace::ActionRescan = "animator.rescan";
const CORE::CString CAnimatorWorkspace::ActionFixMapping = "animator.fixmapping";
const CORE::CString CAnimatorWorkspace::ActionEditRig = "animator.editrig";
const CORE::CString CAnimatorWorkspace::ActionSaveRig = "animator.saverig";
const CORE::CString CAnimatorWorkspace::ActionLibrary = "animator.library";
const CORE::CString CAnimatorWorkspace::ActionTemplates = "animator.templates";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The columns of the clip library (Profile, Tags, Root motion) the narrow Clips panel leaves out */
const UInt32 NarrowLibraryHiddenColumns[] = { 1, 2, 5 };

/** The widths of the clips (left), of the right panel and the height of the time line per resolution class */
const UInt32 ClipsWidth[ 3 ] = { 260, 320, 360 };
const UInt32 RightWidth[ 3 ] = { 320, 360, 420 };
const UInt32 TimelineHeight[ 3 ] = { 300, 380, 460 };

/** The time line never takes more than this part of the height of the centre, so the 3D view keeps room on a low window */
const Float32 TimelineMaxShare = 0.42f;

/** The top bar and the status strip of the frame: the height the mode root does not get */
const UInt32 FrameChromeHeight = 56;

/** How much farther the camera stands than the framing of the model, so that what the model does stays in view */
const Float32 MotionFramingMargin = 1.25f;

const char* const TabNames[ CAnimatorWorkspace::TAB_COUNT ] = { "clip", "graph", "rig" };

const Int32 ToolbarGap = 4;
const Int32 GroupGap = 14;
const Int32 SectionTitleHeight = 22;
const Int32 SourcesButtonsHeight = 34;
const Int32 NoteHeight = 40;

/** A time line at most this much higher than its transport counts as compact */
const Int32 CompactSlack = 24;

/** The actions of the clip authoring form the mode does through CWorkbenchAnimation::RunAuthoringAction() */
const char* const AuthoringKey = "key";
const char* const AuthoringKeyAll = "keyall";
const char* const AuthoringDeleteKeys = "deletekeys";
const char* const AuthoringNew = "new";
const char* const AuthoringCopy = "copy";
const char* const AuthoringClose = "close";
const char* const AuthoringUndo = "undo";
const char* const AuthoringRedo = "redo";
const char* const AuthoringSave = "save";
const char* const AuthoringMirrorPose = "mirrorpose";
const char* const AuthoringMirrorClip = "mirrorclip";
const char* const AuthoringCopyPose = "copypose";
const char* const AuthoringPastePose = "pastepose";

/** Whether two VFS paths name the same file: a leading '/' says nothing */
bool
IsSameVfsPath( const CORE::CString& a, const CORE::CString& b )
{
    const CORE::CString left = a.StartsWith( "/" ) ? a.CutChars( 1, true, 0 ) : a;
    const CORE::CString right = b.StartsWith( "/" ) ? b.CutChars( 1, true, 0 ) : b;
    return left == right;
}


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

/** The part of a widget name for an action: "animator.key" gives "key", "RigUndo" stays */
CORE::CString
WidgetNameOf( const CORE::CString& actionId )
{
    return 0 == actionId.HasSubstr( "animator." ) ? actionId.SubstrToIndex( 9, false ) : actionId;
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

/** What a source is, as the Clips panel says it after its name */
const char*
KindLabel( CModelAnimator::ESourceKind kind )
{
    switch ( kind )
    {
        case CModelAnimator::SOURCEKIND_MODEL_CLIP: return "clip";
        case CModelAnimator::SOURCEKIND_PROCEDURAL: return "motion";
        case CModelAnimator::SOURCEKIND_GRAPH: return "graph";
        case CModelAnimator::SOURCEKIND_PLACEHOLDER: return "placeholder";
        case CModelAnimator::SOURCEKIND_LIBRARY_CLIP: return "library";
        case CModelAnimator::SOURCEKIND_AUTHORED: return "authoring";
        default: return "";
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CAnimatorWorkspace::GetTabName( ETab tab )
{GUCEF_TRACE;

    return tab >= 0 && tab < TAB_COUNT ? TabNames[ tab ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::ParseTab( const CORE::CString& name, ETab& tab )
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

CAnimatorWorkspace::CAnimatorWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Animator", "Animate" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_leaveDialog( GUCEF_NULL )
    , m_libraryColumnsHidden( 0 )
    , m_split( GUCEF_NULL )
    , m_clips( GUCEF_NULL )
    , m_clipsSplit( GUCEF_NULL )
    , m_sourcesPane( GUCEF_NULL )
    , m_sources( GUCEF_NULL )
    , m_sourcesNote( GUCEF_NULL )
    , m_libraryPane( GUCEF_NULL )
    , m_libraryNote( GUCEF_NULL )
    , m_libraryHost( GUCEF_NULL )
    , m_libraryTabs( GUCEF_NULL )
    , m_templatesHost( GUCEF_NULL )
    , m_templatesForm( GUCEF_NULL )
    , m_harvest()
    , m_templatesRead( false )
    , m_sourcesExtent( -1 )
    , m_previewModel()
    , m_previewClip()
    , m_inner( GUCEF_NULL )
    , m_centre( GUCEF_NULL )
    , m_toolbar( GUCEF_NULL )
    , m_viewSplit( GUCEF_NULL )
    , m_viewArea( GUCEF_NULL )
    , m_viewHost( GUCEF_NULL )
    , m_banner( GUCEF_NULL )
    , m_bannerText( GUCEF_NULL )
    , m_bannerButton( GUCEF_NULL )
    , m_emptyState( GUCEF_NULL )
    , m_timelineHost( GUCEF_NULL )
    , m_right( GUCEF_NULL )
    , m_tabs( GUCEF_NULL )
    , m_rigSummary( GUCEF_NULL )
    , m_buttons()
    , m_borrowed()
    , m_adjusted()
    , m_compactHeight( -1 )
    , m_openHeight( -1 )
    , m_timelinePixels( -1 )
    , m_shownSources()
    , m_shownSelection()
    , m_shownTrackCount( 0 )
    , m_lastBadge()
    , m_lastBanner()
    , m_lastSummary()
    , m_cameraFor()
    , m_trackFilterText()
    , m_trackFilter( GUI::CTimelineForm::TRACKFILTER_KEYED )
    , m_timelineClipList( true )
    , m_timelineFilterShown( false )
    , m_timelineMaxRows( (UInt32) GUI::CTimelineForm::MaxShownTrackRows )
    , m_toolbarWidth( -1 )
    , m_tab( TAB_CLIP )
    , m_active( false )
    , m_syncing( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
        m_tabHosts[ i ] = GUCEF_NULL;
    m_libraryPages[ 0 ] = m_libraryPages[ 1 ] = GUCEF_NULL;

    // the keys of the mode; the document keys (Ctrl+Z, Ctrl+Y, Ctrl+S) are the shell's and come here while the mode is shown. The
    // keys without Ctrl or Alt are not taken while a text field has the focus (CWorkspaceManager::HandleKey())
    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );
}

/*-------------------------------------------------------------------------*/

CAnimatorWorkspace::~CAnimatorWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        OnLeave();
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_leaveDialog;
    m_leaveDialog = GUCEF_NULL;
    GUCEF_DELETE m_templatesForm;
    m_templatesForm = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "See and make the motion of a model: its clips, procedural motion and graphs, the clip library retargeted, the parameters of graphs, and clip authoring with key tracks (Ctrl+Shift+A from the Catalog)";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetBadge( void ) const
{GUCEF_TRACE;

    const CWorkbenchAnimation* animation = m_shell.GetAnimation();
    return GUCEF_NULL != animation && animation->IsClipModified() ? CORE::CString( "*" ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CAnimatorWorkspace::AddToolbarButton( GUI::CGUIContext& context, const CORE::CString& actionId, const CORE::CString& text, const CORE::CString& shortText,
                                      const CORE::CString& tooltip, Int32 width, Int32 shortWidth, Int32 group )
{GUCEF_TRACE;

    GUI::CWidget* button = context.CreateWidget( "Button", "animator.Tool." + WidgetNameOf( actionId ), m_toolbar );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( width ) + " 0,26" );
    button->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,2" );
    SButton entry;
    entry.actionId = actionId;
    entry.widget = button;
    entry.text = text;
    entry.shortText = shortText;
    entry.width = width;
    entry.shortWidth = shortWidth;
    entry.group = group;
    m_buttons.push_back( entry );
    TEventCallback callback( this, &CAnimatorWorkspace::OnButtonActivated );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    return button;
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CAnimatorWorkspace::AddPageButton( GUI::CGUIContext& context, GUI::CWidget* page, const CORE::CString& name, const CORE::CString& actionId, const CORE::CString& text,
                                   const CORE::CString& tooltip, const CORE::CString& position, const CORE::CString& size )
{GUCEF_TRACE;

    GUI::CWidget* button = context.CreateWidget( "Button", name, page );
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
    entry.text = text;
    entry.width = 0;
    entry.shortWidth = 0;
    entry.group = -1;           // a button of a page: not placed by the tool bar
    m_buttons.push_back( entry );
    TEventCallback callback( this, &CAnimatorWorkspace::OnButtonActivated );
    SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
    return button;
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    // built already, or partly
    if ( GUCEF_NULL != m_templatesForm )
        return false;

    m_context = &context;
    root.SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicAnimator );

    // the clips (left, folds) | the centre | the tabs (right, folds)
    m_split = MakeSplitter( context, "animator.Split", &root, false, "0.17", "180", "560" );
    if ( GUCEF_NULL == m_split )
        return false;
    m_clips = MakeFoldable( context, "animator.Clips", m_split, "Left", "Clips", "The clips, motion and graphs of the model, and the clip library; a click plays one (F9 folds it)" );
    m_inner = MakeSplitter( context, "animator.Inner", m_split, false, "0.78", "400", "260" );
    if ( GUCEF_NULL == m_clips || GUCEF_NULL == m_inner )
        return false;
    m_centre = MakePanel( context, "animator.Centre", m_inner, "0,0 0,0", "1,0 1,0" );
    m_right = MakeFoldable( context, "animator.Right", m_inner, "Right", "Clip", "The clip being authored, the parameters of a graph and the rig of the model (F10 folds it)" );
    if ( GUCEF_NULL == m_centre || GUCEF_NULL == m_right )
        return false;

    // left: the sources of the model above, the clip library below
    m_clipsSplit = MakeSplitter( context, "animator.ClipsSplit", m_clips, true, "0.38", "120", "200" );
    if ( GUCEF_NULL == m_clipsSplit )
        return false;
    m_sourcesPane = MakePanel( context, "animator.SourcesPane", m_clipsSplit, "0,0 0,0", "1,0 1,0" );
    m_libraryPane = MakePanel( context, "animator.LibraryPane", m_clipsSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_sourcesPane || GUCEF_NULL == m_libraryPane )
        return false;
    GUI::CWidget* modelTitle = MakeLabel( context, "animator.ModelTitle", m_sourcesPane, "0,8 0,0", "1,-16 0," + CORE::Int32ToString( SectionTitleHeight ), false );
    m_sources = context.CreateWidget( "Listbox", "animator.Sources", m_sourcesPane );
    m_sourcesNote = MakeLabel( context, "animator.SourcesNote", m_sourcesPane, "0,8 0," + CORE::Int32ToString( SectionTitleHeight ), "1,-16 0," + CORE::Int32ToString( NoteHeight ), true );
    if ( GUCEF_NULL == modelTitle || GUCEF_NULL == m_sources || GUCEF_NULL == m_sourcesNote )
        return false;
    modelTitle->SetProperty( GUI::EWidgetProperty_Text, "Model" );
    modelTitle->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    m_sources->SetProperty( GUI::EWidgetProperty_Position, "0,8 0," + CORE::Int32ToString( SectionTitleHeight ) );
    m_sources->SetProperty( GUI::EWidgetProperty_Size, "1,-16 1,-" + CORE::Int32ToString( SectionTitleHeight + SourcesButtonsHeight ) );
    m_sources->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    m_sources->SetProperty( GUI::EWidgetProperty_Tooltip, "The clips, procedural motion, graphs and placeholders of the model; a click plays one" );
    m_sourcesNote->SetVisibility( false );
    const CORE::CString buttonsTop = "1,-" + CORE::Int32ToString( SourcesButtonsHeight - 4 );
    AddPageButton( context, m_sourcesPane, "animator.EditCopy", ActionEditCopy, "Edit copy", "Author a copy of the selected clip under a new name", "0,8 " + buttonsTop, "0.5,-12 0,26" );
    AddPageButton( context, m_sourcesPane, "animator.NewClip", ActionNewClip, "New clip", "A new clip on this model, nothing keyed yet (Ctrl+N)", "0.5,4 " + buttonsTop, "0.5,-12 0,26" );

    // the clip library side: the page Library (the clip library form, with a note above it while the rig has no mapping) and the
    // page Templates (the rig templates and clip candidates of the clip harvest)
    m_libraryTabs = context.CreateWidget( "TabControl", "animator.LibraryTabs", m_libraryPane );
    if ( GUCEF_NULL == m_libraryTabs )
        return false;
    m_libraryTabs->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_libraryTabs->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_libraryTabs->SetProperty( GUI::EWidgetProperty_Tabs, "Library\nTemplates" );
    m_libraryTabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    m_libraryTabs->SetProperty( GUI::EWidgetProperty_Tooltip, "Library: the clips of the clip library. Templates: the rig templates of the clip harvest and their clip candidates to accept into the library" );
    for ( UInt32 i=0; i<2; ++i )
    {
        m_libraryPages[ i ] = context.CreateWidget( "TabContentPane", "animator.LibraryPage" + CORE::UInt32ToString( i ), m_libraryTabs );
        if ( GUCEF_NULL == m_libraryPages[ i ] )
            return false;
    }
    m_libraryNote = MakeLabel( context, "animator.LibraryNote", m_libraryPages[ 0 ], "0,8 0,0", "1,-16 0," + CORE::Int32ToString( NoteHeight ), true );
    m_libraryHost = MakePanel( context, "animator.LibraryHost", m_libraryPages[ 0 ], "0,0 0,0", "1,0 1,0" );
    m_templatesHost = MakePanel( context, "animator.TemplatesHost", m_libraryPages[ 1 ], "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_libraryNote || GUCEF_NULL == m_libraryHost || GUCEF_NULL == m_templatesHost )
        return false;
    m_libraryNote->SetVisibility( false );
    m_templatesForm = GUCEF_NEW CRigTemplatesForm( &context );
    if ( !m_templatesForm->Build( m_templatesHost ) )
        return false;
    m_templatesForm->Show( m_harvest );
    TEventCallback templatesCallback( this, &CAnimatorWorkspace::OnTemplatesFormEvent );
    SubscribeTo( m_templatesForm, CRigTemplatesForm::TemplateSelectedEvent, templatesCallback );
    SubscribeTo( m_templatesForm, CRigTemplatesForm::CandidateSelectedEvent, templatesCallback );
    SubscribeTo( m_templatesForm, CRigTemplatesForm::ActionRequestedEvent, templatesCallback );
    TEventCallback harvestCallback( this, &CAnimatorWorkspace::OnHarvestChanged );
    SubscribeTo( &m_harvest, CRigTemplateHarvest::ChangedEvent, harvestCallback );
    SubscribeTo( &m_harvest, CRigTemplateHarvest::DecidedEvent, harvestCallback );
    TEventCallback libraryTabCallback( this, &CAnimatorWorkspace::OnLibraryTabChanged );
    SubscribeTo( m_libraryTabs, GUI::CTabControl::ActiveTabChangedEvent, libraryTabCallback );

    // centre: the tool bar of the mode, then the 3D view with its banner over the time line in a splitter
    m_toolbar = MakePanel( context, "animator.Toolbar", m_centre, "0,0 0,0", "1,0 0," + CORE::Int32ToString( ToolbarHeight ) );
    GUI::CWidget* below = MakePanel( context, "animator.Below", m_centre, "0,0 0," + CORE::Int32ToString( ToolbarHeight ), "1,0 1,-" + CORE::Int32ToString( ToolbarHeight ) );
    if ( GUCEF_NULL == m_toolbar || GUCEF_NULL == below )
        return false;
    m_toolbar->SetProperty( GUI::EWidgetProperty_BackgroundColour, "30,33,40,255" );
    m_viewSplit = MakeSplitter( context, "animator.ViewSplit", below, true, "0.6", "160", "60" );
    if ( GUCEF_NULL == m_viewSplit )
        return false;
    m_viewArea = MakePanel( context, "animator.ViewArea", m_viewSplit, "0,0 0,0", "1,0 1,0" );
    m_timelineHost = MakePanel( context, "animator.TimelineHost", m_viewSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_viewArea || GUCEF_NULL == m_timelineHost )
        return false;
    m_viewHost = MakePanel( context, "animator.ViewHost", m_viewArea, "0,0 0,0", "1,0 1,0" );
    m_emptyState = MakeLabel( context, "animator.EmptyState", m_viewArea, "0,0 0,0", "1,0 1,0", true );
    m_banner = MakePanel( context, "animator.Banner", m_viewArea, "0,0 1,-" + CORE::Int32ToString( BannerHeight ), "1,0 0," + CORE::Int32ToString( BannerHeight ) );
    if ( GUCEF_NULL == m_viewHost || GUCEF_NULL == m_emptyState || GUCEF_NULL == m_banner )
        return false;
    m_emptyState->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
    m_emptyState->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    m_emptyState->SetVisibility( false );
    m_banner->SetProperty( GUI::EWidgetProperty_BackgroundColour, "64,48,24,255" );
    m_bannerText = MakeLabel( context, "animator.BannerText", m_banner, "0,8 0,0", "1,-170 1,0", false );
    if ( GUCEF_NULL == m_bannerText )
        return false;
    m_bannerText->SetProperty( GUI::EWidgetProperty_TextColour, "240,226,200,255" );
    m_bannerButton = AddPageButton( context, m_banner, "animator.BannerAction", ActionSaveRig, "Save rig edits", "Save the rig edits of the model", "1,-156 0,1", "0,150 1,-2" );
    if ( GUCEF_NULL == m_bannerButton )
        return false;
    m_banner->SetVisibility( false );

    // the posing aids, the keys and the document actions
    AddToolbarButton( context, ActionPose, "Pose", "Pose", "Pose the joints with the gizmo to key them (the pose is a test: it changes no rig)", 60, 48, 0 );
    AddToolbarButton( context, ActionGizmo, "Gizmo: rotate", "Rotate", "The gizmo of the pose rotates or moves the selected joint", 112, 64, 0 );
    AddToolbarButton( context, ActionSkeleton, "Skeleton: on", "Skel.", "The skeleton on, seen through the model, or off", 116, 52, 0 );
    AddToolbarButton( context, ActionEffects, "Effects: off", "FX", "The effects of the \"fx.play\" and \"fx.stop\" events of the clip play on the model (payload \"<effect id>[@<socket>]\"), or not", 96, 40, 0 );
    AddToolbarButton( context, ActionKey, "Key", "Key", "Key the posed and selected joints at the time of the time line (K)", 52, 40, 1 );
    AddToolbarButton( context, ActionKeyAll, "Key all", "All", "Key every bone at the time of the time line (Shift+K)", 70, 40, 1 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentUndo, "Undo", "Undo", "Undo the last change of the clip (Ctrl+Z)", 56, 46, 2 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentRedo, "Redo", "Redo", "Redo the change of the clip that was undone (Ctrl+Y)", 56, 46, 2 );
    AddToolbarButton( context, CWorkbenchShell::ActionDocumentSave, "Save", "Save", "Save the clip into the clip library (Ctrl+S)", 56, 46, 2 );

    // right: the tabs Clip, Graph, Rig
    m_tabs = context.CreateWidget( "TabControl", "animator.Tabs", m_right );
    if ( GUCEF_NULL == m_tabs )
        return false;
    m_tabs->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_tabs->SetProperty( GUI::EWidgetProperty_Tabs, "Clip\nGraph\nRig" );
    m_tabs->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<(UInt32) TAB_COUNT; ++i )
    {
        m_tabHosts[ i ] = context.CreateWidget( "TabContentPane", "animator.Page" + CORE::UInt32ToString( i ), m_tabs );
        if ( GUCEF_NULL == m_tabHosts[ i ] )
            return false;
    }

    // Rig: what the mapping is, the rig edits, the links to Rigging
    GUI::CWidget* rigPage = m_tabHosts[ TAB_RIG ];
    m_rigSummary = MakeLabel( context, "animator.RigSummary", rigPage, "0,8 0,8", "1,-16 0,150", true );
    if ( GUCEF_NULL == m_rigSummary )
        return false;
    m_rigSummary->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    AddPageButton( context, rigPage, "animator.FixMapping", ActionFixMapping, "Fix mapping in Rigging", "Rigging on its tab Mapping, with this model and the selected joints", "0,8 0,166", "1,-16 0,26" );
    AddPageButton( context, rigPage, "animator.EditRig", ActionEditRig, "Edit rig in Rigging", "Rigging, joint edit of the rest pose, with this model and the selected joints", "0,8 0,196", "1,-16 0,26" );
    AddPageButton( context, rigPage, "animator.SaveRig", ActionSaveRig, "Save rig edits", "Save the rig edits of the model", "0,8 0,226", "1,-16 0,26" );
    for ( size_t i=0; i<m_buttons.size(); ++i )
        if ( GUCEF_NULL == m_buttons[ i ].widget )
            return false;

    // the tool bar of the shared 3D view: the look of the model; the skeleton is the mode's own button (the Skeleton toggle of the
    // full tool bar would end the joint edit that poses)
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

    TEventCallback tabCallback( this, &CAnimatorWorkspace::OnTabChanged );
    SubscribeTo( m_tabs, GUI::CTabControl::ActiveTabChangedEvent, tabCallback );
    TEventCallback sourceCallback( this, &CAnimatorWorkspace::OnSourceClicked );
    SubscribeTo( m_sources, GUI::CListbox::ItemClickedEvent, sourceCallback );
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        TEventCallback filterCallback( this, &CAnimatorWorkspace::OnTrackFilterChanged );
        SubscribeTo( timeline, GUI::CTimelineForm::TrackFilterChangedEvent, filterCallback );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

    layout.Clear();
    if ( 0 == width )
        return;
    const UInt32 index = ResolutionIndex( width );
    UInt32 clips = ClipsWidth[ index ];
    UInt32 right = RightWidth[ index ];
    if ( clips + right > width / 2 )
    {
        clips = width / 5;
        right = width / 4;
    }
    layout.SetSplitRatio( "animator.Split", (Float32) clips / (Float32) width );
    layout.SetFolded( "animator.Clips", false );
    const UInt32 inner = width > clips ? width - clips : width;
    layout.SetSplitRatio( "animator.Inner", 1.0f - (Float32) right / (Float32) inner );
    layout.SetFolded( "animator.Right", false );
    // the time line below the view: its height of the class, never more than its share of a low centre
    if ( height > FrameChromeHeight + (UInt32) ToolbarHeight + 200 )
    {
        const UInt32 centre = height - FrameChromeHeight - (UInt32) ToolbarHeight;
        UInt32 timeline = TimelineHeight[ index ];
        if ( (Float32) timeline > TimelineMaxShare * (Float32) centre )
            timeline = (UInt32) ( TimelineMaxShare * (Float32) centre );
        layout.SetSplitRatio( "animator.ViewSplit", 1.0f - (Float32) timeline / (Float32) centre );
    }
    layout.SetSplitRatio( "animator.ClipsSplit", 0.38f );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetLocation( void ) const
{GUCEF_TRACE;

    return GetTabName( m_tab );
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::RestoreLocation( const CORE::CString& location )
{GUCEF_TRACE;

    ETab tab = TAB_CLIP;
    return ParseTab( location, tab ) && ShowTab( tab );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !m_active )
    {
        m_active = true;

        // the forms of the shell: the time line below the view, the library in the Clips panel, the authoring form and the animation
        // panel on their tabs; nothing stays over the 3D view
        GUI::CTimelineForm* timeline = m_shell.GetTimeline();
        if ( GUCEF_NULL != timeline && GUCEF_NULL != timeline->GetRootWidget() )
        {
            m_timelineClipList = timeline->IsClipListShown();
            m_timelineFilterShown = timeline->IsTrackFilterShown();
            m_timelineMaxRows = timeline->GetMaxShownTrackRows();
            Borrow( timeline->GetRootWidget(), m_timelineHost );
            timeline->SetClipListShown( false );
            timeline->SetTrackFilterShown( true );
            timeline->SetMaxShownTrackRows( 0 );
            timeline->SetTrackFilter( m_trackFilter, m_trackFilterText );
            m_shownTrackCount = (UInt32) -1;
        }
        CWorkbenchAnimation* animation = m_shell.GetAnimation();
        if ( GUCEF_NULL != animation )
        {
            Borrow( animation->GetLibraryHost(), m_libraryHost );
            Borrow( animation->GetAuthoringHost(), m_tabHosts[ TAB_CLIP ] );
            Borrow( animation->GetPanelHost(), m_tabHosts[ TAB_GRAPH ] );
            // docked, the library needs no Close and the panel no buttons that open forms over the 3D view (the Rig tab and the
            // Clips panel have them)
            if ( GUCEF_NULL != animation->GetLibraryForm() )
            {
                CClipLibraryForm* library = animation->GetLibraryForm();
                Adjust( library->GetWidget( "Preview" ), "0,8 1,-36", "0.333,-11 0,30", true );
                Adjust( library->GetWidget( "Edit" ), "0.333,3 1,-36", "0.333,-6 0,30", true );
                Adjust( library->GetWidget( "Rescan" ), "0.667,3 1,-36", "0.333,-12 0,30", true );
                Adjust( library->GetWidget( "Close" ), CORE::CString::Empty, CORE::CString::Empty, false );
                // the narrow panel shows the clip, its length and whether it loops; the profile, the tags and the root motion come back
                // when the library leaves the mode (the window of the library has the room for them)
                GUI::CGridView* grid = library->GetWidgetAs< GUI::CGridView >( "Clips" );
                m_libraryColumnsHidden = 0;
                for ( UInt32 c=0; GUCEF_NULL != grid && c<(UInt32) ( sizeof( NarrowLibraryHiddenColumns ) / sizeof( NarrowLibraryHiddenColumns[ 0 ] ) ); ++c )
                    if ( !grid->IsColumnHidden( NarrowLibraryHiddenColumns[ c ] ) && grid->SetColumnHidden( NarrowLibraryHiddenColumns[ c ], true ) )
                        m_libraryColumnsHidden |= ( 1u << c );
            }
            if ( GUCEF_NULL != animation->GetPanel() )
            {
                Adjust( animation->GetPanel()->GetWidget( "MapRig" ), CORE::CString::Empty, CORE::CString::Empty, false );
                Adjust( animation->GetPanel()->GetWidget( "Library" ), CORE::CString::Empty, CORE::CString::Empty, false );
            }
            CORE::CString problem;
            if ( !animation->OpenLibraryForm( problem ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAnimatorWorkspace: The clip library cannot be shown: " << problem );
            }
        }
        m_shownSources.clear();
        m_shownSelection.clear();
        m_toolbarWidth = -1;
    }

    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveTo( *m_viewHost );
    stageView.SetActiveToggleSet( ToggleSet );

    // the camera is the mode's own (also on a handoff): as it was for the asset, else framed on the whole motion
    m_cameraFor.Clear();
    UpdateCamera();
    ShowTab( m_tab );
    Update();
}

/*-------------------------------------------------------------------------*/

GUI::CWorkspace::ELeaveAnswer
CAnimatorWorkspace::OnLeaveRequested( const CORE::CString& nextId )
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    const UInt32 posed = m_shell.GetJointEditTool().GetPosedBoneCount();
    if ( !m_active || 0 == posed || GUCEF_NULL == animation || !animation->GetAuthoring().IsOpen() || GUCEF_NULL == m_context )
        return LEAVE_NOW;
    if ( GUCEF_NULL == m_leaveDialog )
    {
        m_leaveDialog = GUCEF_NEW GUI::CMessageBoxForm( m_context );
        if ( !m_leaveDialog->Build() )
        {
            GUCEF_DELETE m_leaveDialog;
            m_leaveDialog = GUCEF_NULL;
            return LEAVE_NOW;
        }
        TEventCallback callback( this, &CAnimatorWorkspace::OnLeaveDialogClosed );
        SubscribeTo( m_leaveDialog, GUI::CMessageBoxForm::ClosedEvent, callback );
    }
    m_leaveDialog->Open( "Pose not keyed",
                         CORE::UInt32ToString( posed ) + ( 1 == posed ? " joint is" : " joints are" ) + " posed and not keyed in the clip.\n"
                         "Discard the pose that is not keyed?\n\nYes puts the joints back to the clip and leaves Animator, No stays to key them (K).",
                         GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO );
    return LEAVE_ASKING;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnLeaveDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const bool discard = GUCEF_NULL != m_leaveDialog && GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == m_leaveDialog->GetResult();
    // the posed joints go back to what the clip says; the switch goes on, or the mode stays to key them
    if ( discard )
        m_shell.GetJointEditTool().ResetPose();
    AnswerLeave( discard );
}

/*-------------------------------------------------------------------------*/

GUI::CMessageBoxForm* CAnimatorWorkspace::GetLeaveDialog( void ) const { return m_leaveDialog; }

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    KeepCamera();
    m_active = false;
    // the layout that is kept has the time line of the class, not the compact one of a moment without key tracks
    if ( m_compactHeight >= 0 )
        OpenTimeline();
    m_compactHeight = -1;
    GiveBack();
    // the time line as the other workspaces have it
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        timeline->SetClipListShown( m_timelineClipList );
        timeline->SetTrackFilterShown( m_timelineFilterShown );
        timeline->SetMaxShownTrackRows( m_timelineMaxRows );
        timeline->SetTrackFilter( GUI::CTimelineForm::TRACKFILTER_ALL, CORE::CString::Empty );
    }
    // the forms over the 3D view of the other workspace: the library and the authoring form as the user opens them there
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL != animation )
    {
        animation->CloseLibraryForm();
        if ( !animation->GetAuthoring().IsOpen() )
            animation->CloseAuthoringForm();
    }
    CWorkbenchStageView& stageView = m_shell.GetStageView();
    stageView.MoveHome();
    stageView.SetActiveToggleSet( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::Borrow( GUI::CWidget* widget, GUI::CWidget* host )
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
    // it fills the host; the forms over the 3D view lose their place over it
    widget->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    widget->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    widget->SetVisibility( true );
    m_borrowed.push_back( borrowed );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::Adjust( GUI::CWidget* widget, const CORE::CString& position, const CORE::CString& size, bool visible )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget )
        return;
    SBorrowed adjusted;
    adjusted.widget = widget;
    adjusted.home = GUCEF_NULL;
    adjusted.wasVisible = widget->IsVisible();
    adjusted.position = widget->GetProperty( GUI::EWidgetProperty_Position );
    adjusted.size = widget->GetProperty( GUI::EWidgetProperty_Size );
    if ( !position.IsNULLOrEmpty() )
        widget->SetProperty( GUI::EWidgetProperty_Position, position );
    if ( !size.IsNULLOrEmpty() )
        widget->SetProperty( GUI::EWidgetProperty_Size, size );
    widget->SetVisibility( visible );
    m_adjusted.push_back( adjusted );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::GiveBack( void )
{GUCEF_TRACE;

    // the columns of the clip library the narrow panel left out
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    GUI::CGridView* grid = GUCEF_NULL != animation && GUCEF_NULL != animation->GetLibraryForm() ? animation->GetLibraryForm()->GetWidgetAs< GUI::CGridView >( "Clips" ) : GUCEF_NULL;
    for ( UInt32 c=0; GUCEF_NULL != grid && c<(UInt32) ( sizeof( NarrowLibraryHiddenColumns ) / sizeof( NarrowLibraryHiddenColumns[ 0 ] ) ); ++c )
        if ( 0 != ( m_libraryColumnsHidden & ( 1u << c ) ) )
            grid->SetColumnHidden( NarrowLibraryHiddenColumns[ c ], false );
    m_libraryColumnsHidden = 0;

    while ( !m_adjusted.empty() )
    {
        const SBorrowed adjusted = m_adjusted.back();
        m_adjusted.pop_back();
        adjusted.widget->SetProperty( GUI::EWidgetProperty_Position, adjusted.position );
        adjusted.widget->SetProperty( GUI::EWidgetProperty_Size, adjusted.size );
        adjusted.widget->SetVisibility( adjusted.wasVisible );
    }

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
CAnimatorWorkspace::KeepCamera( void )
{GUCEF_TRACE;

    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( !path.IsNULLOrEmpty() && path == m_cameraFor )
        m_shell.GetStageView().KeepCamera( WorkspaceId, path );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateCamera( void )
{GUCEF_TRACE;

    // once per asset while the mode is shown, when the model is there: the camera the mode kept for it, else framed on the motion
    if ( !m_active || m_shell.IsBusy() || !IsModelShown() )
        return;
    const CORE::CString& path = m_shell.GetAssetContext().GetShownPath();
    if ( path.IsNULLOrEmpty() || path == m_cameraFor )
        return;
    m_cameraFor = path;
    if ( !m_shell.GetStageView().RestoreCamera( WorkspaceId, path ) )
        FrameMotion();
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::FrameMotion( void )
{GUCEF_TRACE;

    // the model framed, then the camera a step back: a motion reaches out of the rest pose (a tail that sways, arms that rise)
    m_shell.GetStageView().FrameCamera();
    COrbitController& controller = m_shell.GetController();
    controller.SetDistance( controller.GetDistance() * MotionFramingMargin );
    m_shell.GetStage().ApplyController( controller );
    m_shell.GetStage().MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::IsModelShown( void ) const
{GUCEF_TRACE;

    return ASSETKIND_MODEL == m_shell.GetAssetContext().GetShownKind();
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::HasSkeleton( void ) const
{GUCEF_TRACE;

    return IsModelShown() && m_shell.GetModelView().GetAnimator().IsAttached();
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::ShowTab( ETab tab )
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
    // the title of the panel (also its folded strip) names the tab
    static const char* const titles[ TAB_COUNT ] = { "Clip", "Graph", "Rig" };
    if ( GUCEF_NULL != m_right && m_right->GetProperty( GUI::EWidgetProperty_Title ) != titles[ tab ] )
        m_right->SetProperty( GUI::EWidgetProperty_Title, titles[ tab ] );
    NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

CAnimatorWorkspace::ETab
CAnimatorWorkspace::GetTab( void ) const
{GUCEF_TRACE;

    return m_tab;
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::PlaySource( Int32 index )
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
        return false;
    const CModelAnimator::TSourceVector& sources = m_shell.GetModelView().GetAnimator().GetSources();
    if ( index >= (Int32) sources.size() || index < -1 )
        return false;
    CORE::CString problem;
    const bool done = animation->Play( index < 0 ? CORE::CString( "none" ) : sources[ index ].name, problem );
    if ( !done )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAnimatorWorkspace: " << ( index < 0 ? CORE::CString( "The bind pose" ) : sources[ index ].name ) << " cannot be played: " << problem );
    }
    // a graph shows its parameters
    if ( done && index >= 0 && ( CModelAnimator::SOURCEKIND_GRAPH == sources[ index ].kind || CModelAnimator::SOURCEKIND_PROCEDURAL == sources[ index ].kind ) &&
         !animation->GetAuthoring().IsOpen() )
        ShowTab( TAB_GRAPH );
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::SetTrackFilter( GUI::CTimelineForm::ETrackFilter filter, const CORE::CString& text )
{GUCEF_TRACE;

    m_trackFilter = filter;
    m_trackFilterText = text;
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( m_active && GUCEF_NULL != timeline )
    {
        m_syncing = true;
        timeline->SetTrackFilter( filter, text );
        m_syncing = false;
    }
    m_shownSelection.clear();
    m_shownTrackCount = (UInt32) -1;
    UpdateSelectedTracks();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetRigSummary( void ) const
{GUCEF_TRACE;

    if ( !IsModelShown() )
        return "No model is shown.";
    if ( !HasSkeleton() )
        return "This model has no skeleton: rig it in Rigging (Ctrl+5).";
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    CORE::CString summary;
    if ( animator.GetMapping().IsNULL() || animator.GetMapping()->bindings.empty() )
        summary = "Mapping: none. Library clips in role space need a rig mapping: map the rig in Rigging.";
    else
    {
        const ANIMATION::CRigMappingProposal& proposal = animator.GetProposal();
        summary = "Mapping: " + animator.DescribeMapping() + "; fit " + CORE::Int32ToString( (Int32) ( proposal.fit * 100.0f + 0.5f ) ) + "%";
        if ( !proposal.unassignedBones.empty() )
            summary += "; " + CORE::UInt32ToString( (UInt32) proposal.unassignedBones.size() ) + " bones without a role";
        summary += ".";
    }
    const CWorkbenchAnimation* animation = m_shell.GetAnimation();
    CORE::CString vfsPath, location;
    if ( GUCEF_NULL != animation && animation->GetMappingDocument( vfsPath, location ) )
        summary += "\nDocument: " + location;
    const CRigEditSession& session = m_shell.GetRigEditSession();
    if ( session.IsModified() )
        summary += "\nThe rig has edits that are not saved: a clip keyed now is keyed on the edited rig.";
    else
    if ( session.IsActive() )
        summary += CRigEditSession::MODE_POSE == session.GetMode() ? "\nPosing: the pose is a test, keyed into the clip only." : "\nThe rig is open for edits (Bind).";
    return summary;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetBannerText( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_banner || !m_banner->IsVisible() )
        return CORE::CString::Empty;
    return m_bannerText->GetProperty( GUI::EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::SwitchToRigging( bool mapping )
{GUCEF_TRACE;

    // the same asset and the joints selected (the selection is the shell's); Rigging adopts the view on a handoff
    CRiggingWorkspace* rigging = m_shell.GetRiggingWorkspace();
    GUI::CWorkspaceManager* manager = GetManager();
    if ( GUCEF_NULL == rigging || GUCEF_NULL == manager || !manager->SwitchTo( CRiggingWorkspace::WorkspaceId, "handoff" ) || !rigging->IsActive() )
        return false;
    if ( mapping )
        return rigging->ShowTab( CRiggingWorkspace::TAB_MAPPING );
    rigging->ShowTab( CRiggingWorkspace::TAB_JOINT );
    return rigging->SetEditMode( CRigEditSession::MODE_BIND ) || !HasSkeleton();
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    if ( ActionLibrary == actionId || ActionTemplates == actionId )
        return ShowLibraryPage( ActionTemplates == actionId );
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == animation || GUCEF_NULL == timeline )
        return false;
    const bool authoring = animation->GetAuthoring().IsOpen();

    // the document actions of the shell (Ctrl+Z, Ctrl+Y, Ctrl+S) are the clip's in this mode; without a clip they are nobody's
    if ( CWorkbenchShell::ActionDocumentUndo == actionId || CWorkbenchShell::ActionDocumentRedo == actionId || CWorkbenchShell::ActionDocumentSave == actionId )
    {
        if ( !authoring )
            return false;
        const bool done = animation->RunAuthoringAction( CWorkbenchShell::ActionDocumentUndo == actionId ? AuthoringUndo :
                                                         ( CWorkbenchShell::ActionDocumentRedo == actionId ? AuthoringRedo : AuthoringSave ) );
        UpdateToolbar();
        return done;
    }

    // the clip
    const char* authoringAction = GUCEF_NULL;
    if ( ActionKey == actionId )
        authoringAction = AuthoringKey;
    else if ( ActionKeyAll == actionId )
        authoringAction = AuthoringKeyAll;
    else if ( ActionDeleteKeys == actionId )
        authoringAction = AuthoringDeleteKeys;
    else if ( ActionMirrorPose == actionId )
        authoringAction = AuthoringMirrorPose;
    else if ( ActionMirrorClip == actionId )
        authoringAction = AuthoringMirrorClip;
    else if ( ActionCopyPose == actionId )
        authoringAction = AuthoringCopyPose;
    else if ( ActionPastePose == actionId )
        authoringAction = AuthoringPastePose;
    else if ( ActionCloseClip == actionId )
        authoringAction = AuthoringClose;
    if ( GUCEF_NULL != authoringAction )
    {
        if ( !authoring )
            return false;
        const bool done = animation->RunAuthoringAction( authoringAction );
        UpdateToolbar();
        return done;
    }
    if ( ActionNewClip == actionId || ActionEditCopy == actionId )
    {
        if ( !HasSkeleton() )
            return false;
        if ( ActionEditCopy == actionId )
        {
            // the source selected in the Clips panel is the one that plays
            GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_sources );
            const Int32 index = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
            if ( index >= 0 && index != m_shell.GetModelView().GetAnimator().GetSelected() )
                PlaySource( index );
        }
        const bool done = animation->RunAuthoringAction( ActionNewClip == actionId ? AuthoringNew : AuthoringCopy );
        ShowTab( TAB_CLIP );
        UpdateToolbar();
        return done;
    }

    // the time line
    if ( ActionPlay == actionId )
    {
        if ( timeline->IsPlaying() )
        {
            timeline->Pause();
            return true;
        }
        return timeline->Play();
    }
    if ( ActionStepBack == actionId )
        return timeline->StepBack();
    if ( ActionStepForward == actionId )
        return timeline->StepForward();
    if ( ActionFirst == actionId )
        return timeline->SetTime( 0 );
    if ( ActionLast == actionId )
        return timeline->SetTime( timeline->GetClipLength() );
    if ( ActionLoop == actionId )
    {
        timeline->SetLooping( !timeline->IsLooping() );
        return true;
    }

    // posing
    if ( ActionPose == actionId )
    {
        if ( !HasSkeleton() )
            return false;
        CRigEditSession& session = m_shell.GetRigEditSession();
        bool done = false;
        if ( ( session.IsActive() || session.IsLoading() ) && CRigEditSession::MODE_POSE == session.GetMode() )
            done = m_shell.StopJointEdit( true );
        else
            done = m_shell.StartJointEdit( CRigEditSession::MODE_POSE );
        UpdateToolbar();
        return done;
    }
    if ( ActionGizmo == actionId )
    {
        GUI::CTransformGizmoController& gizmo = m_shell.GetJointEditTool().GetGizmo();
        gizmo.SetMode( GUI::CTransformGizmoController::TGizmo::GIZMOMODE_ROTATE == gizmo.GetMode() ? GUI::CTransformGizmoController::TGizmo::GIZMOMODE_TRANSLATE
                                                                                                    : GUI::CTransformGizmoController::TGizmo::GIZMOMODE_ROTATE );
        m_shell.GetStage().MarkDirty();
        UpdateToolbar();
        return true;
    }
    if ( ActionEffects == actionId )
    {
        if ( !m_shell.HasEffectPreview() )
            return false;
        CIStageEffectPreview& effects = m_shell.GetEffectPreview();
        if ( !effects.IsInitialized() )
            return false;
        // the effect files of the packs, for the ids the events name
        if ( !effects.IsAnimatorEffects() && 0 == effects.GetLibrary().GetCount() )
            effects.LoadMountedEffects( m_shell.GetMounter() );
        effects.SetAnimatorEffects( !effects.IsAnimatorEffects() );
        m_shell.GetStage().MarkDirty();
        UpdateToolbar();
        return true;
    }
    if ( ActionSkeleton == actionId )
    {
        CModelView& model = m_shell.GetModelView();
        CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
        if ( !overlay.IsAttached() )
            return false;
        // on, through the model, off
        if ( !model.IsSkeletonVisible() )
        {
            overlay.SetXRay( false );
            model.SetSkeletonVisible( true );
        }
        else
        if ( !overlay.GetXRay() )
            overlay.SetXRay( true );
        else
            model.SetSkeletonVisible( false );
        UpdateToolbar();
        return true;
    }

    // the library
    if ( ActionRescan == actionId )
    {
        CORE::CString report;
        return animation->RescanLibrary( report );
    }
    if ( ActionPlaceholders == actionId )
    {
        CORE::CString::StringVector written;
        CORE::CString problem, report;
        const bool done = animation->WritePlaceholders( CORE::CString::Empty, written, problem ) && animation->RescanLibrary( report );
        if ( !done )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAnimatorWorkspace: The placeholder clips cannot be written: " << problem );
        }
        return done;
    }

    // the rig
    if ( ActionFixMapping == actionId || ActionEditRig == actionId )
        return SwitchToRigging( ActionFixMapping == actionId );
    if ( ActionSaveRig == actionId )
        return m_shell.GetRigEditSession().IsModified() && m_shell.SaveRigEdits();
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimatorWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return "Clip";
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::GetMenuItems( GUI::TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    const bool skeleton = HasSkeleton();
    const CWorkbenchAnimation* animation = m_shell.GetAnimation();
    const bool authoring = GUCEF_NULL != animation && const_cast< CWorkbenchAnimation* >( animation )->GetAuthoring().IsOpen();
    const bool modified = GUCEF_NULL != animation && animation->IsClipModified();
    items.push_back( GUI::CContextMenuItem( ActionNewClip, "New clip", "Ctrl+N", skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionEditCopy, "Edit copy", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentSave, "Save", "Ctrl+S", modified ) );
    items.push_back( GUI::CContextMenuItem( ActionCloseClip, "Close clip", CORE::CString::Empty, authoring ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionKey, "Key posed", "K", authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionKeyAll, "Key all", "Shift+K", authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionDeleteKeys, "Delete keys", "Delete", authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionMirrorPose, "Mirror pose", CORE::CString::Empty, authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionMirrorClip, "Mirror clip", CORE::CString::Empty, authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionCopyPose, "Copy pose", CORE::CString::Empty, authoring ) );
    items.push_back( GUI::CContextMenuItem( ActionPastePose, "Paste pose", CORE::CString::Empty, authoring ) );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentUndo, "Undo", "Ctrl+Z", authoring ) );
    items.push_back( GUI::CContextMenuItem( CWorkbenchShell::ActionDocumentRedo, "Redo", "Ctrl+Y", authoring ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionPlaceholders, "Write placeholder clips", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionRescan, "Rescan library", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionTemplates, "Rig templates and clip candidates", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionFixMapping, "Fix mapping in Rigging", CORE::CString::Empty, skeleton ) );
    items.push_back( GUI::CContextMenuItem( ActionEditRig, "Edit rig in Rigging", CORE::CString::Empty, IsModelShown() ) );
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "Tab", GetTabName( m_tab ) );
    node.SetAttribute( "TrackFilter", GUI::CTimelineForm::TrackFilterToString( m_trackFilter ) );
    node.SetAttribute( "TrackFilterText", m_trackFilterText );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    ETab tab = TAB_CLIP;
    if ( ParseTab( node.GetAttributeValue( "Tab" ).AsString(), tab ) )
        m_tab = tab;
    GUI::CTimelineForm::ETrackFilter filter = GUI::CTimelineForm::TRACKFILTER_KEYED;
    if ( GUI::CTimelineForm::StringToTrackFilter( node.GetAttributeValue( "TrackFilter" ).AsString(), filter ) )
        m_trackFilter = filter;
    m_trackFilterText = node.GetAttributeValue( "TrackFilterText" ).AsString();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::Update( void )
{GUCEF_TRACE;

    // the badge follows the clip also while another mode is shown
    const CORE::CString badge = GetBadge();
    if ( badge != m_lastBadge )
    {
        m_lastBadge = badge;
        NotifyBadgeChanged();
    }
    UpdateHarvest();
    if ( !m_active || GUCEF_NULL == m_toolbar )
        return;
    // the docked forms stay shown here (the forms close themselves when the model goes, and on their Close button)
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL != animation )
    {
        GUI::CWidget* hosts[] = { animation->GetLibraryHost(), animation->GetAuthoringHost() };
        for ( UInt32 i=0; i<2; ++i )
            if ( GUCEF_NULL != hosts[ i ] && !hosts[ i ]->IsVisible() )
                hosts[ i ]->SetVisibility( true );
    }
    UpdateCamera();
    UpdateSources();
    UpdateSelectedTracks();
    UpdateTimelineRoom();
    UpdateStates();
    UpdateToolbar();
    PlaceToolbar();
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateSources( void )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_sources );
    if ( GUCEF_NULL == list )
        return;
    // the lines change only when the sources do (another model, the mapping, a library clip, the clip being authored)
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    static const CModelAnimator::TSourceVector noSources;
    const CModelAnimator::TSourceVector& sources = HasSkeleton() ? animator.GetSources() : noSources;
    bool same = sources.size() == m_shownSources.size();
    for ( size_t i=0; same && i<sources.size(); ++i )
        same = m_shownSources[ i ] == sources[ i ].name;
    if ( !same )
    {
        // a line per source: its name and what it is ("breathing  (motion)")
        m_shownSources.clear();
        CORE::CString::StringVector lines;
        for ( size_t i=0; i<sources.size(); ++i )
        {
            m_shownSources.push_back( sources[ i ].name );
            lines.push_back( sources[ i ].name + "  (" + KindLabel( sources[ i ].kind ) + ")" );
        }
        list->SetItems( lines );
    }
    const Int32 selected = HasSkeleton() ? animator.GetSelected() : -1;
    if ( list->GetSelectedIndex() != selected )
        list->SetSelectedIndex( selected );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateTimelineRoom( void )
{GUCEF_TRACE;

    // without key tracks (nothing is authored) the time line keeps only the room of its transport and the 3D view gets the rest;
    // with them it gets the height of the resolution class back, and keeps what the user drags it to. A split that the layout of
    // the mode brings back compact (kept while nothing was authored) is opened again as well
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline || GUCEF_NULL == m_viewSplit || m_viewSplit->IsDragging() )
        return;
    const Int32 height = m_viewSplit->GetRect().height;
    if ( height <= 0 )
        return;
    const bool tracks = timeline->AreKeyTracksShown() && !timeline->GetKeyTracks().empty();
    const Int32 compact = (Int32) timeline->GetPreferredHeight();
    const Int32 second = m_viewSplit->GetSecondPaneExtent();
    const bool looksCompact = second <= compact + CompactSlack;
    if ( tracks )
    {
        if ( m_compactHeight < 0 && !looksCompact )
        {
            // the window changed size: the time line keeps its height in pixels (a split ratio would grow it with the window),
            // never more than its share; else what the user dragged it to is kept
            if ( m_openHeight > 0 && height != m_openHeight && m_timelinePixels > 0 )
            {
                Int32 wanted = m_timelinePixels;
                if ( (Float32) wanted > TimelineMaxShare * (Float32) height )
                    wanted = (Int32) ( TimelineMaxShare * (Float32) height );
                m_viewSplit->SetFirstPaneExtent( height - wanted - m_viewSplit->GetHandleExtent() );
            }
            else
                m_timelinePixels = second;
            m_openHeight = height;
            return;
        }
        m_compactHeight = -1;
        OpenTimeline();
        return;
    }
    if ( height == m_compactHeight && looksCompact )
        return;
    m_compactHeight = height;
    m_viewSplit->SetFirstPaneExtent( height - compact - m_viewSplit->GetHandleExtent() );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OpenTimeline( void )
{GUCEF_TRACE;

    // the height of the time line of the resolution class, never more than its share of the height
    const Int32 height = GUCEF_NULL != m_viewSplit ? m_viewSplit->GetRect().height : 0;
    if ( height <= 0 )
        return;
    const UInt32 index = ResolutionIndex( GUCEF_NULL != m_context ? m_context->GetLogicalWidth() : 1920 );
    Int32 wanted = (Int32) TimelineHeight[ index ];
    if ( (Float32) wanted > TimelineMaxShare * (Float32) height )
        wanted = (Int32) ( TimelineMaxShare * (Float32) height );
    m_viewSplit->SetFirstPaneExtent( height - wanted - m_viewSplit->GetHandleExtent() );
    m_timelinePixels = wanted;
    m_openHeight = height;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateSelectedTracks( void )
{GUCEF_TRACE;

    // the filter Selected shows the tracks of the joints selected in the view or the tree ("<joint> <channel>")
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline )
        return;
    const CORE::CString::StringVector& selection = m_shell.GetRigSelection().GetSelected();
    const GUI::CTimelineForm::TKeyTrackVector& tracks = timeline->GetKeyTracks();
    if ( selection == m_shownSelection && (UInt32) tracks.size() == m_shownTrackCount )
        return;
    m_shownSelection = selection;
    m_shownTrackCount = (UInt32) tracks.size();
    CORE::CString::StringVector names;
    for ( size_t t=0; t<tracks.size(); ++t )
    {
        const CORE::CString& name = tracks[ t ].name;
        const Int32 space = name.HasChar( ' ', false );
        const CORE::CString joint = space > 0 ? name.SubstrToIndex( (UInt32) space, true ) : name;
        for ( size_t s=0; s<selection.size(); ++s )
        {
            if ( selection[ s ] == joint )
            {
                names.push_back( name );
                break;
            }
        }
    }
    timeline->SetSelectedTracks( names );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateStates( void )
{GUCEF_TRACE;

    // the empty state over the view: no asset, or an asset that is no model
    const CWorkbenchAssetContext& assetContext = m_shell.GetAssetContext();
    const bool busy = m_shell.IsBusy();
    CORE::CString empty;
    if ( !assetContext.HasShown() && !busy )
        empty = "No model is open. Open one in the Catalog and choose Animator (Ctrl+Shift+A), or open a file (Ctrl+O).";
    else
    if ( assetContext.HasShown() && !IsModelShown() && !busy )
        empty = "The Animator works on models: " + CORE::ExtractFilename( assetContext.GetShownPath() ) + " is a " + CAssetTypeResolver::GetKindName( assetContext.GetShownKind() ) + ".";
    const bool showEmpty = !empty.IsNULLOrEmpty();
    if ( m_emptyState->IsVisible() != showEmpty )
        m_emptyState->SetVisibility( showEmpty );
    if ( m_viewHost->IsVisible() == showEmpty )
        m_viewHost->SetVisibility( !showEmpty );
    if ( showEmpty && m_emptyState->GetProperty( GUI::EWidgetProperty_Text ) != empty )
        m_emptyState->SetProperty( GUI::EWidgetProperty_Text, empty );

    // the banner below the view: a model without a skeleton, or a clip keyed on a rig with edits that are not saved
    const CWorkbenchAnimation* animation = m_shell.GetAnimation();
    const bool authoring = GUCEF_NULL != animation && const_cast< CWorkbenchAnimation* >( animation )->GetAuthoring().IsOpen();
    const bool rigModified = m_shell.GetRigEditSession().IsModified();
    CORE::CString banner;
    CORE::CString bannerAction;
    if ( IsModelShown() && !busy && !HasSkeleton() )
    {
        banner = "This model has no skeleton: rig it in Rigging (Ctrl+5)";
        bannerAction = "Rigging";
    }
    else
    if ( authoring && rigModified )
    {
        banner = "This clip is keyed on a rig with unsaved edits";
        bannerAction = "Save rig edits";
    }
    if ( banner != m_lastBanner )
    {
        m_lastBanner = banner;
        const bool shown = !banner.IsNULLOrEmpty();
        m_banner->SetVisibility( shown );
        m_viewHost->SetProperty( GUI::EWidgetProperty_Size, shown ? "1,0 1,-" + CORE::Int32ToString( BannerHeight ) : CORE::CString( "1,0 1,0" ) );
        if ( shown )
        {
            m_bannerText->SetProperty( GUI::EWidgetProperty_Text, banner );
            m_bannerText->SetProperty( GUI::EWidgetProperty_Tooltip, banner );
            m_bannerButton->SetProperty( GUI::EWidgetProperty_Text, bannerAction );
            for ( size_t i=0; i<m_buttons.size(); ++i )
                if ( m_buttons[ i ].widget == m_bannerButton )
                    m_buttons[ i ].actionId = "Rigging" == bannerAction ? ActionEditRig : ActionSaveRig;
        }
    }

    // the notes of the Clips panel
    CORE::CString sourcesNote;
    if ( !IsModelShown() )
        sourcesNote = "Open a model to see its clips.";
    else
    if ( !busy && !HasSkeleton() )
        sourcesNote = "No skeleton: rig the model in Rigging (Ctrl+5).";
    else
    if ( HasSkeleton() && m_shell.GetModelView().GetAnimator().GetSources().empty() )
        sourcesNote = "No clips yet: New clip (Ctrl+N), or write the humanoid placeholders (menu Clip).";
    const bool showSourcesNote = !sourcesNote.IsNULLOrEmpty();
    if ( m_sourcesNote->IsVisible() != showSourcesNote )
        m_sourcesNote->SetVisibility( showSourcesNote );
    if ( m_sources->IsVisible() == showSourcesNote )
        m_sources->SetVisibility( !showSourcesNote );
    if ( showSourcesNote && m_sourcesNote->GetProperty( GUI::EWidgetProperty_Text ) != sourcesNote )
        m_sourcesNote->SetProperty( GUI::EWidgetProperty_Text, sourcesNote );

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const bool unmapped = HasSkeleton() && ( animator.GetMapping().IsNULL() || animator.GetMapping()->bindings.empty() );
    if ( m_libraryNote->IsVisible() != unmapped )
    {
        m_libraryNote->SetVisibility( unmapped );
        m_libraryNote->SetProperty( GUI::EWidgetProperty_Text, "Library clips need a rig mapping: map the rig in Rigging (Rig tab, Fix mapping)." );
        const Int32 top = unmapped ? NoteHeight : 0;
        m_libraryHost->SetProperty( GUI::EWidgetProperty_Position, "0,0 0," + CORE::Int32ToString( top ) );
        m_libraryHost->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,-" + CORE::Int32ToString( top ) );
    }

    // the Rig tab
    const CORE::CString summary = GetRigSummary();
    if ( summary != m_lastSummary )
    {
        m_lastSummary = summary;
        m_rigSummary->SetProperty( GUI::EWidgetProperty_Text, summary );
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateToolbar( void )
{GUCEF_TRACE;

    const CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation || GUCEF_NULL == m_toolbar )
        return;
    CClipAuthoring& clip = const_cast< CWorkbenchAnimation* >( animation )->GetAuthoring();
    const bool authoring = clip.IsOpen();
    const bool skeleton = HasSkeleton();
    const CRigEditSession& session = m_shell.GetRigEditSession();
    const bool posing = ( session.IsActive() || session.IsLoading() ) && CRigEditSession::MODE_POSE == session.GetMode();
    CModelView& model = m_shell.GetModelView();
    const CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
    GUI::CTransformGizmoController& gizmo = m_shell.GetJointEditTool().GetGizmo();
    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        SButton& button = m_buttons[ i ];
        const CORE::CString& id = button.actionId;
        bool enabled = true;
        if ( ActionKey == id || ActionKeyAll == id )
            enabled = authoring;
        else
        if ( CWorkbenchShell::ActionDocumentUndo == id )
            enabled = authoring && clip.CanUndo();
        else
        if ( CWorkbenchShell::ActionDocumentRedo == id )
            enabled = authoring && clip.CanRedo();
        else
        if ( CWorkbenchShell::ActionDocumentSave == id )
            enabled = authoring && clip.IsModified();
        else
        if ( ActionPose == id || ActionSkeleton == id || ActionNewClip == id || ActionFixMapping == id )
            enabled = skeleton;
        else
        if ( ActionEffects == id )
            enabled = skeleton && m_shell.HasEffectPreview() && m_shell.GetEffectPreview().IsInitialized();
        else
        if ( ActionEditCopy == id )
            enabled = skeleton && !m_shell.GetModelView().GetAnimator().GetSources().empty();
        else
        if ( ActionSaveRig == id )
            enabled = session.IsModified();
        else
        if ( ActionEditRig == id )
            enabled = IsModelShown();
        const CORE::CString enabledText = enabled ? "true" : "false";
        if ( button.widget->GetProperty( GUI::EWidgetProperty_Enabled ) != enabledText )
            button.widget->SetProperty( GUI::EWidgetProperty_Enabled, enabledText );
        CORE::CString text = button.text;
        if ( ActionPose == id )
        {
            const CORE::CString style = posing ? "Primary" : CORE::CString::Empty;
            if ( button.widget->GetProperty( GUI::EWidgetProperty_StyleClass ) != style )
                button.widget->SetProperty( GUI::EWidgetProperty_StyleClass, style );
        }
        else
        if ( ActionGizmo == id )
            text = GUI::CTransformGizmoController::TGizmo::GIZMOMODE_ROTATE == gizmo.GetMode() ? "Gizmo: rotate" : "Gizmo: move";
        else
        if ( ActionSkeleton == id )
            text = !model.IsSkeletonVisible() ? "Skeleton: off" : ( overlay.GetXRay() ? "Skeleton: X-ray" : "Skeleton: on" );
        else
        if ( ActionEffects == id )
            text = m_shell.HasEffectPreview() && m_shell.GetEffectPreview().IsAnimatorEffects() ? "Effects: on" : "Effects: off";
        else
        if ( CWorkbenchShell::ActionDocumentSave == id )
            text = authoring && clip.IsModified() ? "Save*" : "Save";
        if ( button.group >= 0 && text != button.text )
        {
            button.text = text;
            m_toolbarWidth = -1;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::PlaceToolbar( void )
{GUCEF_TRACE;

    const Int32 width = m_toolbar->GetRect().width;
    if ( width <= 0 || width == m_toolbarWidth )
        return;
    m_toolbarWidth = width;

    // the posing aids and the keys from the left, the document actions at the right; in a narrow bar the short texts
    Int32 full = 4;
    for ( size_t i=0; i<m_buttons.size(); ++i )
        if ( m_buttons[ i ].group >= 0 )
            full += m_buttons[ i ].width + ToolbarGap;
    const bool longTexts = full + 2 * GroupGap <= width;
    Int32 left = 4;
    Int32 rightWidth = 0;
    for ( size_t i=0; i<m_buttons.size(); ++i )
        if ( 2 == m_buttons[ i ].group )
            rightWidth += ( longTexts ? m_buttons[ i ].width : m_buttons[ i ].shortWidth ) + ToolbarGap;
    Int32 x = width - 4 - rightWidth + ToolbarGap;
    Int32 lastGroup = 0;
    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        SButton& button = m_buttons[ i ];
        if ( button.group < 0 )
            continue;
        const Int32 w = longTexts ? button.width : button.shortWidth;
        const CORE::CString& text = longTexts ? button.text : ( button.shortText.IsNULLOrEmpty() ? button.text : button.shortText );
        button.widget->SetProperty( GUI::EWidgetProperty_Text, text );
        button.widget->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( w ) + " 0,26" );
        if ( 2 == button.group )
        {
            button.widget->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::Int32ToString( x ) + " 0,2" );
            x += w + ToolbarGap;
            continue;
        }
        if ( button.group != lastGroup )
        {
            left += GroupGap;
            lastGroup = button.group;
        }
        button.widget->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::Int32ToString( left ) + " 0,2" );
        left += w + ToolbarGap;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_buttons.size(); ++i )
    {
        if ( notifier == m_buttons[ i ].widget )
        {
            const CORE::CString actionId = m_buttons[ i ].actionId;
            HandleAction( actionId );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_syncing )
        return;
    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_tabs );
    if ( GUCEF_NULL == tabs || tabs->GetActiveTab() < 0 )
        return;
    ShowTab( static_cast< ETab >( tabs->GetActiveTab() ) );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnSourceClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_sources );
    if ( GUCEF_NULL == list || !m_active )
        return;
    const Int32 index = list->GetSelectedIndex();
    if ( index >= 0 && index != m_shell.GetModelView().GetAnimator().GetSelected() )
        PlaySource( index );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnTrackFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the filter the user chose on the time line is the mode's: it comes back on the next entry and with the settings
    if ( m_syncing || !m_active )
        return;
    const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline )
        return;
    m_trackFilter = timeline->GetTrackFilter();
    m_trackFilterText = timeline->GetTrackFilterText();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget* CAnimatorWorkspace::GetViewHost( void ) const { return m_viewHost; }
GUI::CWidget* CAnimatorWorkspace::GetTimelineHost( void ) const { return m_timelineHost; }
GUI::CFoldablePanel* CAnimatorWorkspace::GetClipsPanel( void ) const { return m_clips; }
GUI::CFoldablePanel* CAnimatorWorkspace::GetRightPanel( void ) const { return m_right; }
GUI::CWidget* CAnimatorWorkspace::GetSourcesList( void ) const { return m_sources; }
GUI::CWidget* CAnimatorWorkspace::GetLibraryHost( void ) const { return m_libraryHost; }
GUI::CWidget* CAnimatorWorkspace::GetLibraryTabs( void ) const { return m_libraryTabs; }
GUI::CWidget* CAnimatorWorkspace::GetTemplatesHost( void ) const { return m_templatesHost; }
CRigTemplateHarvest& CAnimatorWorkspace::GetHarvest( void ) { return m_harvest; }
CRigTemplatesForm* CAnimatorWorkspace::GetTemplatesForm( void ) const { return m_templatesForm; }
const CORE::CString& CAnimatorWorkspace::GetPendingPreview( void ) const { return m_previewClip; }

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::IsTemplatesPageShown( void ) const
{GUCEF_TRACE;

    const GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_libraryTabs );
    return GUCEF_NULL != tabs && 1 == tabs->GetActiveTab();
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::ShowLibraryPage( bool templates )
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_libraryTabs );
    if ( GUCEF_NULL == tabs )
        return false;
    if ( GUCEF_NULL != m_clips && m_clips->IsFolded() )
        m_clips->SetFolded( false );
    if ( tabs->GetActiveTab() != ( templates ? 1 : 0 ) )
        tabs->SetActiveTab( templates ? 1u : 0u );
    FitLibraryPage( templates );
    if ( templates && !m_templatesRead )
    {
        UpdateHarvest();
        CORE::CString problem;
        m_templatesRead = m_harvest.Refresh( problem ) || m_harvest.IsBusy();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::UpdateHarvest( void )
{GUCEF_TRACE;

    CAssetSourcesPane* sources = m_shell.GetSources();
    m_harvest.SetService( GUCEF_NULL != sources ? sources->GetService() : GUCEF_NULL );
    m_harvest.Update();

    // a preview whose model is being opened plays once the model is there
    if ( m_previewClip.IsNULLOrEmpty() || m_shell.IsBusy() )
        return;
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation || !IsSameVfsPath( m_shell.GetShownPath(), m_previewModel ) )
        return;
    const CORE::CString clip = m_previewClip;
    m_previewClip.Clear();
    m_previewModel.Clear();
    CORE::CString problem;
    if ( !animation->PreviewLibraryClip( clip, problem ) && GUCEF_NULL != m_templatesForm )
        m_templatesForm->SetStatus( "The preview cannot play: " + problem );
    else
    if ( GUCEF_NULL != m_templatesForm )
        m_templatesForm->SetStatus( "Plays " + clip );
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::PreviewCandidate( CORE::CString& problem )
{GUCEF_TRACE;

    const CRigTemplateHarvest::STemplate* entry = m_harvest.GetSelectedTemplateData();
    const CRigTemplateHarvest::SCandidate* candidate = m_harvest.GetSelectedCandidateData();
    const CRigTemplateHarvest::SSource* source = GUCEF_NULL != candidate ? candidate->GetPreviewSource() : GUCEF_NULL;
    if ( GUCEF_NULL == entry || GUCEF_NULL == source )
    {
        problem = "No candidate is selected";
        return false;
    }
    if ( entry->representativeModel.IsNULLOrEmpty() )
    {
        problem = "The template has no representative model";
        return false;
    }
    m_previewModel = entry->representativeModel;
    m_previewClip = source->clip;
    if ( !IsSameVfsPath( m_shell.GetShownPath(), m_previewModel ) && !m_shell.OpenAssetInteractive( m_previewModel ) )
    {
        m_previewModel.Clear();
        m_previewClip.Clear();
        problem = "The representative model " + entry->representativeModel + " cannot be opened";
        return false;
    }
    if ( GUCEF_NULL != m_templatesForm )
        m_templatesForm->SetStatus( "Preview of " + candidate->name + " on " + entry->representativePack + " " + entry->representativeResource );
    UpdateHarvest();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimatorWorkspace::DecideCandidate( const CORE::CString& action, const CORE::CString::StringVector& tags, Int32 source, Float32 mappingThreshold, CORE::CString& message )
{GUCEF_TRACE;

    UpdateHarvest();
    return m_harvest.Decide( action, tags, source, mappingThreshold, message );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnTemplatesFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
    const CORE::CString value = GUCEF_NULL != text ? text->GetData() : CORE::CString::Empty;
    UpdateHarvest();
    if ( CRigTemplatesForm::TemplateSelectedEvent == eventId )
        m_harvest.SelectTemplate( CORE::StringToUInt32( value, 0 ) );
    else
    if ( CRigTemplatesForm::CandidateSelectedEvent == eventId )
        m_harvest.SelectCandidate( CORE::StringToUInt32( value, 0 ) );
    else
    if ( CRigTemplatesForm::ActionRequestedEvent == eventId )
    {
        CORE::CString problem;
        bool done = true;
        if ( "refresh" == value )
            done = m_harvest.Refresh( problem );
        else
        if ( "preview" == value )
            done = PreviewCandidate( problem );
        else
            done = DecideCandidate( value, GUCEF_NULL != m_templatesForm ? m_templatesForm->GetTags() : CORE::CString::StringVector(), -1, -1.0f, problem );
        if ( !done && GUCEF_NULL != m_templatesForm )
            m_templatesForm->SetStatus( problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnHarvestChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CRigTemplateHarvest::DecidedEvent == eventId )
    {
        // an accepted clip is a clip of the library: its folder of the store is a root of the library (a store of this process)
        CWorkbenchAnimation* animation = m_shell.GetAnimation();
        const CORE::CString& folder = m_harvest.GetClipsFolder();
        if ( GUCEF_NULL != animation && !m_harvest.GetLastClip().IsNULLOrEmpty() && !folder.IsNULLOrEmpty() &&
             VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
        {
            animation->GetLibrary().AddRoot( folder );
            CORE::CString report;
            animation->RescanLibrary( report );
        }
        return;
    }
    if ( GUCEF_NULL != m_templatesForm )
        m_templatesForm->Show( m_harvest );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::OnLibraryTabChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    FitLibraryPage( IsTemplatesPageShown() );
    if ( IsTemplatesPageShown() && !m_templatesRead )
        ShowLibraryPage( true );
}

/*-------------------------------------------------------------------------*/

void
CAnimatorWorkspace::FitLibraryPage( bool templates )
{GUCEF_TRACE;

    // the templates need the height of the Clips panel: the model's sources get their least while the page is shown, and their
    // height back after it
    if ( GUCEF_NULL == m_clipsSplit )
        return;
    if ( templates && m_sourcesExtent < 0 )
    {
        m_sourcesExtent = m_clipsSplit->GetFirstPaneExtent();
        m_clipsSplit->SetFirstPaneExtent( 120 );
    }
    else
    if ( !templates && m_sourcesExtent >= 0 )
    {
        m_clipsSplit->SetFirstPaneExtent( m_sourcesExtent );
        m_sourcesExtent = -1;
    }
}
GUI::CWidget* CAnimatorWorkspace::GetTabHost( ETab tab ) const { return tab >= 0 && tab < TAB_COUNT ? m_tabHosts[ tab ] : GUCEF_NULL; }
GUI::CWidget* CAnimatorWorkspace::GetToolbar( void ) const { return m_toolbar; }
GUI::CWidget* CAnimatorWorkspace::GetBanner( void ) const { return m_banner; }
GUI::CWidget* CAnimatorWorkspace::GetEmptyState( void ) const { return m_emptyState; }

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CAnimatorWorkspace::GetToolbarButton( const CORE::CString& actionId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_buttons.size(); ++i )
        if ( m_buttons[ i ].group >= 0 && m_buttons[ i ].actionId == actionId )
            return m_buttons[ i ].widget;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimatorWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAnimatorWorkspace";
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

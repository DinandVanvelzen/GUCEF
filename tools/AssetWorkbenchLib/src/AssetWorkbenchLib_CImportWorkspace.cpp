/*
 *  AssetWorkbenchLib: the Import and Conversion mode of the workbench: get assets into the primary store and make them usable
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CPOPUPMENU_H
#include "gucefGUI_CPopupMenu.h"
#define GUCEF_GUI_CPOPUPMENU_H
#endif /* GUCEF_GUI_CPOPUPMENU_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef GUCEF_GUI_CWORKSPACEMANAGER_H
#include "gucefGUI_CWorkspaceManager.h"
#define GUCEF_GUI_CWORKSPACEMANAGER_H
#endif /* GUCEF_GUI_CWORKSPACEMANAGER_H ? */

#include "AssetWorkbenchLib_CImportWorkspace.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESPANE_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSTORETRANSFERMODEL_H
#include "AssetWorkbenchLib_CAssetStoreTransferModel.h"
#define ASSETWORKBENCHLIB_CASSETSTORETRANSFERMODEL_H
#endif /* ASSETWORKBENCHLIB_CASSETSTORETRANSFERMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H
#include "AssetWorkbenchLib_CWorkbenchJobsForm.h"
#define ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHJOBSFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchJobRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H
#include "AssetWorkbenchLib_CBulkConversionForm.h"
#define ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H
#endif /* ASSETWORKBENCHLIB_CBULKCONVERSIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H
#include "AssetWorkbenchLib_CLibrarySyncForm.h"
#define ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H
#endif /* ASSETWORKBENCHLIB_CLIBRARYSYNCFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H
#include "AssetWorkbenchLib_CWorkbenchReprocessActions.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREPROCESSACTIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H
#include "AssetWorkbenchLib_CWorkbenchRedoActions.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDOACTIONS_H ? */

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

const CORE::CString CImportWorkspace::WorkspaceId = "import";
const CORE::CString CImportWorkspace::ActionBrowse = "import.browse";
const CORE::CString CImportWorkspace::ActionJobs = "import.jobs";
const CORE::CString CImportWorkspace::ActionReports = "import.reports";
const CORE::CString CImportWorkspace::ActionBulk = "import.bulk";
const CORE::CString CImportWorkspace::ActionImport = "import.import";
const CORE::CString CImportWorkspace::ActionConvert = "import.convert";
const CORE::CString CImportWorkspace::ActionReprocess = "import.reprocess";
const CORE::CString CImportWorkspace::ActionShowReport = "import.report";
const CORE::CString CImportWorkspace::ActionCatalog = "import.catalog";
const CORE::CString CImportWorkspace::ActionAddFolder = "import.addfolder";
const CORE::CString CImportWorkspace::ActionRefresh = "import.refresh";
const CORE::CString CImportWorkspace::ActionHarvest = "import.harvest";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The widths of the sources (left) and of the details (right) per resolution class */
const UInt32 SourcesWidth[ 3 ] = { 260, 300, 360 };
const UInt32 DetailsWidth[ 3 ] = { 360, 440, 480 };

/** The room of the actions below the inspector of the details */
const Int32 DetailsActionsHeight = 132;

const char* const PageNames[ CImportWorkspace::PAGE_COUNT ] = { "browse", "jobs", "reports", "bulk" };

/** The default of the Reprocess split button */
const char* const ReprocessDefault = "Reprocess:reprocess";

UInt64
NowInMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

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
MakeList( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* position, const char* size )
{
    GUI::CWidget* list = context.CreateWidget( "Listbox", name, parent );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    list->SetProperty( GUI::EWidgetProperty_Position, position );
    list->SetProperty( GUI::EWidgetProperty_Size, size );
    list->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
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

void
SetListItems( GUI::CWidget* widget, const CORE::CString::StringVector& lines, Int32 selected )
{
    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( widget );
    if ( GUCEF_NULL == list )
        return;
    // the same rows: only the selection; a list that is read again keeps its scroll position that way
    const GUI::CListbox::TStringVector shown = list->GetItems();
    bool same = shown.size() == lines.size();
    for ( size_t i=0; i<lines.size() && same; ++i )
        same = shown[ i ] == lines[ i ];
    if ( !same )
    {
        GUI::CListbox::TStringVector items;
        for ( size_t i=0; i<lines.size(); ++i )
            items.push_back( lines[ i ] );
        list->SetItems( items );
    }
    if ( list->GetSelectedIndex() != selected )
        list->SetSelectedIndex( selected );
}

CORE::CString
DescribeJob( const ASSETSTORE::CAssetJobEntry& job )
{
    CORE::CString line = job.kind;
    if ( !job.subKind.IsNULLOrEmpty() )
        line += " " + job.subKind;
    line += "  " + ( job.scope.IsNULLOrEmpty() ? job.name : job.scope );
    line += "  " + ( job.stateText.IsNULLOrEmpty() ? ASSETSTORE::AssetJobStateToString( job.state ) : job.stateText );
    if ( !job.IsEnded() && job.fraction >= 0.0f )
        line += "  " + CORE::UInt32ToString( (UInt32) ( job.fraction * 100.0f + 0.5f ) ) + " %";
    if ( job.IsEnded() && !job.resultText.IsNULLOrEmpty() )
        line += "  " + job.resultText;
    return line;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::PageToString( EPage page )
{GUCEF_TRACE;

    return page >= 0 && page < PAGE_COUNT ? CORE::CString( PageNames[ page ] ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::StringToPage( const CORE::CString& text, EPage& page )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    for ( UInt32 i=0; i<(UInt32) PAGE_COUNT; ++i )
    {
        if ( lower == PageNames[ i ] )
        {
            page = static_cast< EPage >( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CImportWorkspace::CImportWorkspace( CWorkbenchShell& shell )
    : GUI::CWorkspace( WorkspaceId, "Import and Conversion", "Import" )
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_split( GUCEF_NULL )
    , m_sources( GUCEF_NULL )
    , m_inner( GUCEF_NULL )
    , m_pages( GUCEF_NULL )
    , m_details( GUCEF_NULL )
    , m_sourceList( GUCEF_NULL )
    , m_sourcesHint( GUCEF_NULL )
    , m_addFolderButton( GUCEF_NULL )
    , m_serverButton( GUCEF_NULL )
    , m_harvestButton( GUCEF_NULL )
    , m_browseHost( GUCEF_NULL )
    , m_queue( GUCEF_NULL )
    , m_queueList( GUCEF_NULL )
    , m_queueCancel( GUCEF_NULL )
    , m_reportList( GUCEF_NULL )
    , m_reportHost( GUCEF_NULL )
    , m_bulkHost( GUCEF_NULL )
    , m_syncHost( GUCEF_NULL )
    , m_jobsHost( GUCEF_NULL )
    , m_inspectorHost( GUCEF_NULL )
    , m_detailsTitle( GUCEF_NULL )
    , m_convertButton( GUCEF_NULL )
    , m_reprocessButton( GUCEF_NULL )
    , m_reprocessMenuButton( GUCEF_NULL )
    , m_reportButton( GUCEF_NULL )
    , m_catalogButton( GUCEF_NULL )
    , m_reprocessMenu( GUCEF_NULL )
    , m_jobsForm( GUCEF_NULL )
    , m_reportForm( GUCEF_NULL )
    , m_bulkForm( GUCEF_NULL )
    , m_syncForm( GUCEF_NULL )
    , m_borrowed()
    , m_sourceIds()
    , m_sourceLines()
    , m_queueIds()
    , m_queueLines()
    , m_reportIds()
    , m_reportLines()
    , m_page( PAGE_BROWSE )
    , m_lastRefreshMs( 0 )
    , m_sourcesRevision( 0 )
    , m_runningJobs( 0 )
    , m_active( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) PAGE_COUNT; ++i )
        m_pageHosts[ i ] = GUCEF_NULL;
    for ( UInt32 i=0; i<4; ++i )
        m_formsWereOpen[ i ] = false;

    // the keys of the mode, asked only while it is active (after the global keys of the window)
    CWorkbenchShell::BindModeActions( WorkspaceId, GetShortcuts() );
}

/*-------------------------------------------------------------------------*/

CImportWorkspace::~CImportWorkspace()
{GUCEF_TRACE;

    if ( m_active )
        OnLeave();
    if ( GUCEF_NULL != m_reprocessMenu && GUCEF_NULL != m_context )
        m_context->DestroyWidget( m_reprocessMenu );
    m_reprocessMenu = GUCEF_NULL;
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return "Bring assets into the primary store and make them usable: the online stores, add a folder or archive, convert, reprocess, the jobs and their reports";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetBadge( void ) const
{GUCEF_TRACE;

    return m_runningJobs > 0 ? CORE::UInt32ToString( m_runningJobs ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::Build( GUI::CGUIContext& context, GUI::CWidget& root )
{GUCEF_TRACE;

    m_context = &context;
    root.SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );

    // the sources (left, folds) | the pages (centre) | the details (right, folds)
    m_split = MakeSplitter( context, "import.Split", &root, false, "0.16", "160", "560" );
    if ( GUCEF_NULL == m_split )
        return false;
    m_sources = MakeFoldable( context, "import.Sources", m_split, "Left", "Sources", "The primary store, the online stores and the remote service; a click chooses the source Browse shows (F9 folds it)" );
    m_inner = MakeSplitter( context, "import.Inner", m_split, false, "0.72", "360", "260" );
    if ( GUCEF_NULL == m_sources || GUCEF_NULL == m_inner )
        return false;
    m_inner->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    GUI::CWidget* centre = MakePanel( context, "import.Centre", m_inner, "0,0 0,0", "1,0 1,0" );
    m_details = MakeFoldable( context, "import.Details", m_inner, "Right", "Details", "The selected item or pack and what can be done with it (F10 folds it)" );
    if ( GUCEF_NULL == centre || GUCEF_NULL == m_details )
        return false;

    // left: the lines of the sources, then the ways in
    m_sourceList = MakeList( context, "import.SourceList", m_sources, "0,6 0,6", "1,-12 1,-172" );
    m_sourcesHint = context.CreateWidget( "Label", "import.SourcesHint", m_sources );
    m_addFolderButton = MakeButton( context, "import.AddFolder", m_sources, "Add folder or archive...", "Add a folder or an archive of this computer to the primary store: the primary store is chosen and its ingest row is below the results",
                                    "0,6 1,-118", "1,-12 0,26" );
    m_serverButton = MakeButton( context, "import.Server", m_sources, "Server settings...", "The settings of the remote asset store service and the scan of its storage", "0,6 1,-88", "1,-12 0,26" );
    m_harvestButton = MakeButton( context, "import.Harvest", m_sources, "Harvest clips", "Groups the skeletons of the packs of the store into rig templates with their clips as candidates for the clip library (a job; "
                                  "only changed packs are read again); review and accept the candidates in Animator, page Templates", "0,6 1,-58", "1,-12 0,26" );
    if ( GUCEF_NULL == m_sourceList || GUCEF_NULL == m_sourcesHint || GUCEF_NULL == m_addFolderButton || GUCEF_NULL == m_serverButton || GUCEF_NULL == m_harvestButton )
        return false;
    // two lines: the hints of the online stores say where to go
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_Position, "0,6 1,-162" );
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_Size, "1,-12 0,42" );
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_WordWrap, "true" );

    // centre: Browse, Jobs, Reports, Bulk
    m_pages = context.CreateWidget( "TabControl", "import.Pages", centre );
    if ( GUCEF_NULL == m_pages )
        return false;
    m_pages->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    m_pages->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    m_pages->SetProperty( GUI::EWidgetProperty_Tabs, "Browse\nJobs\nReports\nBulk" );
    m_pages->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    for ( UInt32 i=0; i<(UInt32) PAGE_COUNT; ++i )
    {
        m_pageHosts[ i ] = context.CreateWidget( "TabContentPane", "import.Page" + CORE::UInt32ToString( i ), m_pages );
        if ( GUCEF_NULL == m_pageHosts[ i ] )
            return false;
    }
    m_pageHosts[ PAGE_JOBS ]->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicImporting );

    // Browse: the page of the sources with the queue of the chosen source below it (folds)
    GUI::CSplitter* browseSplit = MakeSplitter( context, "import.BrowseSplit", m_pageHosts[ PAGE_BROWSE ], true, "0.78", "200", "80" );
    if ( GUCEF_NULL == browseSplit )
        return false;
    m_browseHost = MakePanel( context, "import.BrowseHost", browseSplit, "0,0 0,0", "1,0 1,0" );
    m_queue = MakeFoldable( context, "import.Queue", browseSplit, "Bottom", "Queue", "The jobs of the chosen source: downloads, ingests and conversions" );
    if ( GUCEF_NULL == m_browseHost || GUCEF_NULL == m_queue )
        return false;
    m_queueList = MakeList( context, "import.QueueList", m_queue, "0,6 0,4", "1,-112 1,-8" );
    m_queueCancel = MakeButton( context, "import.QueueCancel", m_queue, "Cancel", "Cancel the selected job of the queue", "1,-100 0,4", "0,94 0,26" );
    if ( GUCEF_NULL == m_queueList || GUCEF_NULL == m_queueCancel )
        return false;

    // Jobs: the jobs form at full size
    m_jobsHost = MakePanel( context, "import.JobsHost", m_pageHosts[ PAGE_JOBS ], "0,0 0,0", "1,0 1,0" );
    // Reports: the finished jobs with a report | the report of the chosen one
    GUI::CSplitter* reportsSplit = MakeSplitter( context, "import.ReportsSplit", m_pageHosts[ PAGE_REPORTS ], false, "0.32", "180", "300" );
    if ( GUCEF_NULL == m_jobsHost || GUCEF_NULL == reportsSplit )
        return false;
    GUI::CWidget* reportListHost = MakePanel( context, "import.ReportListHost", reportsSplit, "0,0 0,0", "1,0 1,0" );
    m_reportHost = MakePanel( context, "import.ReportHost", reportsSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == reportListHost || GUCEF_NULL == m_reportHost )
        return false;
    m_reportList = MakeList( context, "import.ReportList", reportListHost, "0,4 0,4", "1,-8 1,-8" );
    // Bulk: bulk conversion above library sync
    GUI::CSplitter* bulkSplit = MakeSplitter( context, "import.BulkSplit", m_pageHosts[ PAGE_BULK ], true, "0.55", "220", "180" );
    if ( GUCEF_NULL == m_reportList || GUCEF_NULL == bulkSplit )
        return false;
    m_bulkHost = MakePanel( context, "import.BulkHost", bulkSplit, "0,0 0,0", "1,0 1,0" );
    m_syncHost = MakePanel( context, "import.SyncHost", bulkSplit, "0,0 0,0", "1,0 1,0" );
    if ( GUCEF_NULL == m_bulkHost || GUCEF_NULL == m_syncHost )
        return false;

    // right: the inspector of the selection and its actions
    const CORE::CString inspectorSize = "1,0 1,-" + CORE::Int32ToString( DetailsActionsHeight );
    m_inspectorHost = MakePanel( context, "import.InspectorHost", m_details, "0,0 0,0", inspectorSize.C_String() );
    const CORE::CString actionsPosition = "0,0 1,-" + CORE::Int32ToString( DetailsActionsHeight );
    const CORE::CString actionsSize = "1,0 0," + CORE::Int32ToString( DetailsActionsHeight );
    GUI::CWidget* actions = MakePanel( context, "import.Actions", m_details, actionsPosition.C_String(), actionsSize.C_String() );
    if ( GUCEF_NULL == m_inspectorHost || GUCEF_NULL == actions )
        return false;
    m_detailsTitle = context.CreateWidget( "Label", "import.Selection", actions );
    m_convertButton = MakeButton( context, "import.Convert", actions, "Convert", "Convert the selected pack with the converter of the store (Ctrl+Shift+C)", "0,6 0,30", "0.5,-9 0,26" );
    m_reportButton = MakeButton( context, "import.ShowReport", actions, "Show report", "The conversion report of the selected pack on the page Reports", "0.5,3 0,30", "0.5,-9 0,26" );
    m_reprocessButton = MakeButton( context, "import.Reprocess", actions, "Reprocess: all steps", "Reprocess the selected pack: download the original again where needed, regenerate the intermediate and the target resources", "0,6 0,62", "1,-46 0,26" );
    m_reprocessMenuButton = MakeButton( context, "import.ReprocessMenu", actions, "v", "The other ways to reprocess or redo the selected pack: plan, one step, roll back, re-index, re-analyse, re-import, re-convert, re-thumbnail", "1,-38 0,62", "0,32 0,26" );
    m_catalogButton = MakeButton( context, "import.OpenInCatalog", actions, "Open in Catalog", "Show the selected pack in the Asset Catalog: its presentation, its files, the preview", "0,6 0,94", "1,-12 0,26" );
    if ( GUCEF_NULL == m_detailsTitle || GUCEF_NULL == m_convertButton || GUCEF_NULL == m_reportButton || GUCEF_NULL == m_reprocessButton || GUCEF_NULL == m_reprocessMenuButton ||
         GUCEF_NULL == m_catalogButton )
        return false;
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_Position, "0,6 0,2" );
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_Size, "1,-12 0,24" );
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );

    TEventCallback buttonCallback( this, &CImportWorkspace::OnButtonActivated );
    GUI::CWidget* buttons[] = { m_addFolderButton, m_serverButton, m_harvestButton, m_queueCancel, m_convertButton, m_reportButton, m_reprocessButton, m_reprocessMenuButton, m_catalogButton };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( buttons ) / sizeof( buttons[ 0 ] ) ); ++i )
        SubscribeTo( buttons[ i ], GUI::CWidget::ActivatedEvent, buttonCallback );
    TEventCallback sourceCallback( this, &CImportWorkspace::OnSourceClicked );
    SubscribeTo( m_sourceList, GUI::CListbox::ItemClickedEvent, sourceCallback );
    TEventCallback reportCallback( this, &CImportWorkspace::OnReportClicked );
    SubscribeTo( m_reportList, GUI::CListbox::ItemClickedEvent, reportCallback );
    TEventCallback pageCallback( this, &CImportWorkspace::OnPageChanged );
    SubscribeTo( m_pages, GUI::CTabControl::ActiveTabChangedEvent, pageCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const
{GUCEF_TRACE;

    layout.Clear();
    if ( 0 == width )
        return;
    const GUI::CWorkspaceManager::EResolutionClass resolutionClass = GUI::CWorkspaceManager::GetResolutionClass( width );
    UInt32 index = 1;
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_COMPACT == resolutionClass )
        index = 0;
    else
    if ( GUI::CWorkspaceManager::RESOLUTIONCLASS_WIDE == resolutionClass )
        index = 2;
    const UInt32 sources = SourcesWidth[ index ];
    const UInt32 details = DetailsWidth[ index ];
    layout.SetSplitRatio( "import.Split", (Float32) sources / (Float32) width );
    layout.SetFolded( "import.Sources", false );
    const UInt32 inner = width > sources ? width - sources : width;
    layout.SetSplitRatio( "import.Inner", 1.0f - (Float32) details / (Float32) inner );
    layout.SetFolded( "import.Details", false );
    // the queue below Browse: folded at the compact size (its count is in the badge of the mode)
    if ( height > 120 )
        layout.SetSplitRatio( "import.BrowseSplit", 1.0f - (Float32) QueueHeight / (Float32) ( height - 120 ) );
    layout.SetFolded( "import.Queue", 0 == index );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetLocation( void ) const
{GUCEF_TRACE;

    const CORE::CString source = GetSelectedSource();
    return PageToString( m_page ) + ( PAGE_BROWSE == m_page && !source.IsNULLOrEmpty() ? ":" + source : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::RestoreLocation( const CORE::CString& location )
{GUCEF_TRACE;

    const Int32 colon = location.HasChar( ':' );
    EPage page = PAGE_BROWSE;
    if ( !StringToPage( colon >= 0 ? location.SubstrToIndex( (UInt32) colon, true ) : location, page ) )
        return false;
    if ( colon >= 0 )
        SelectSource( location.CutChars( (UInt32) colon + 1, true ) );
    return ShowPage( page );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnEnter( const CORE::CString& previousId, const CORE::CString& argument )
{GUCEF_TRACE;

    if ( !m_active )
    {
        m_active = true;

        // the page of the sources without its list (the list is at the left), the inspector, and the windows of the jobs, the
        // job report, the bulk conversion and the library sync as pages
        CAssetSourcesPane* pane = m_shell.GetSources();
        if ( GUCEF_NULL != pane && GUCEF_NULL != pane->GetHost() )
        {
            Borrow( pane->GetHost(), m_browseHost );
            pane->SetStoreListShown( false );
        }
        // the details of the asset: the inspector and the History tab
        if ( GUCEF_NULL != m_shell.GetAssetDetails() )
            Borrow( m_shell.GetAssetDetails(), m_inspectorHost );
        CWorkbenchJobsForm* jobs = m_shell.GetJobsForm();
        m_jobsForm = jobs;
        if ( GUCEF_NULL != jobs )
        {
            m_formsWereOpen[ 0 ] = jobs->IsOpen();
            BorrowWindow( jobs->GetRootWidget(), m_jobsHost );
            jobs->Open();
            GUI::CReportViewForm* report = jobs->GetReportForm();
            m_reportForm = report;
            if ( GUCEF_NULL != report )
            {
                m_formsWereOpen[ 3 ] = GUCEF_NULL != report->GetRootWidget() && report->GetRootWidget()->IsVisible();
                BorrowWindow( report->GetRootWidget(), m_reportHost );
                report->Show();
            }
        }
        CBulkConversionForm* bulk = m_shell.GetBulkConversionForm();
        m_bulkForm = bulk;
        if ( GUCEF_NULL != bulk )
        {
            m_formsWereOpen[ 1 ] = bulk->IsOpen();
            BorrowWindow( bulk->GetRootWidget(), m_bulkHost );
            bulk->Open();
        }
        CLibrarySyncForm* sync = m_shell.GetLibrarySyncForm();
        m_syncForm = sync;
        if ( GUCEF_NULL != sync )
        {
            m_formsWereOpen[ 2 ] = sync->IsOpen();
            BorrowWindow( sync->GetRootWidget(), m_syncHost );
            sync->Open();
        }
        // no 3D view in this mode
        m_shell.GetStageView().Park();
        m_shell.GetStageView().SetActiveToggleSet( CORE::CString::Empty );
    }
    EPage page = m_page;
    if ( !argument.IsNULLOrEmpty() && StringToPage( argument, page ) )
        m_page = page;
    ShowPage( m_page );
    Refresh( true );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnLeave( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    m_active = false;
    if ( GUCEF_NULL != m_reprocessMenu )
    {
        GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( m_reprocessMenu );
        if ( GUCEF_NULL != menu )
            menu->Close();
    }
    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL != pane )
        pane->SetStoreListShown( true );
    GiveBack();
    // the windows that were not open before go back closed
    if ( GUCEF_NULL != m_reportForm && !m_formsWereOpen[ 3 ] )
        m_reportForm->Hide();
    if ( GUCEF_NULL != m_jobsForm && !m_formsWereOpen[ 0 ] )
        m_jobsForm->Close();
    if ( GUCEF_NULL != m_bulkForm && !m_formsWereOpen[ 1 ] )
        m_bulkForm->Close();
    if ( GUCEF_NULL != m_syncForm && !m_formsWereOpen[ 2 ] )
        m_syncForm->Close();
    m_jobsForm = GUCEF_NULL;
    m_reportForm = GUCEF_NULL;
    m_bulkForm = GUCEF_NULL;
    m_syncForm = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::Borrow( GUI::CWidget* widget, GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || GUCEF_NULL == host || GUCEF_NULL == widget->GetParentWidget() )
        return;
    SBorrowed borrowed;
    borrowed.widget = widget;
    borrowed.home = widget->GetParentWidget();
    borrowed.window = false;
    borrowed.wasVisible = widget->IsVisible();
    if ( widget->SetParentWidget( host ) )
    {
        widget->SetVisibility( true );
        m_borrowed.push_back( borrowed );
    }
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::BorrowWindow( GUI::CWidget* window, GUI::CWidget* host )
{GUCEF_TRACE;

    if ( GUCEF_NULL == window || GUCEF_NULL == host )
        return;
    // a window of a form fills the page without its title bar; its own Close button has no meaning there
    SBorrowed borrowed;
    borrowed.widget = window;
    borrowed.home = window->GetParentWidget();
    borrowed.window = true;
    borrowed.wasVisible = window->IsVisible();
    borrowed.position = window->GetProperty( GUI::EWidgetProperty_Position );
    borrowed.size = window->GetProperty( GUI::EWidgetProperty_Size );
    borrowed.titleVisible = window->GetProperty( GUI::EWidgetProperty_TitleVisible );
    borrowed.movable = window->GetProperty( GUI::EWidgetProperty_Movable );
    borrowed.collapsible = window->GetProperty( GUI::EWidgetProperty_Collapsible );
    borrowed.minSize = window->GetProperty( GUI::EWidgetProperty_MinSize );
    borrowed.maxSize = window->GetProperty( GUI::EWidgetProperty_MaxSize );
    GUI::CWidget* content = window->GetChildWidget( "Content" );
    if ( GUCEF_NULL != content )
    {
        borrowed.contentPosition = content->GetProperty( GUI::EWidgetProperty_Position );
        borrowed.contentSize = content->GetProperty( GUI::EWidgetProperty_Size );
    }
    GUI::CWidget* close = GUCEF_NULL != content ? content->GetChildWidget( "Close" ) : window->GetChildWidget( "Close" );
    if ( GUCEF_NULL != close )
        borrowed.closeVisible = close->GetProperty( GUI::EWidgetProperty_Visible );
    if ( !window->SetParentWidget( host ) )
        return;
    window->SetProperty( GUI::EWidgetProperty_TitleVisible, "false" );
    window->SetProperty( GUI::EWidgetProperty_Movable, "false" );
    window->SetProperty( GUI::EWidgetProperty_Collapsible, "false" );
    window->SetProperty( GUI::EWidgetProperty_Collapsed, "false" );
    window->SetProperty( GUI::EWidgetProperty_MinSize, CORE::CString::Empty );
    window->SetProperty( GUI::EWidgetProperty_MaxSize, CORE::CString::Empty );
    window->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    window->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    if ( GUCEF_NULL != content )
    {
        content->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        content->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    }
    if ( GUCEF_NULL != close )
        close->SetVisibility( false );
    m_borrowed.push_back( borrowed );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::GiveBack( void )
{GUCEF_TRACE;

    // the last borrowed first: each goes back below the widget it came from, as it was
    while ( !m_borrowed.empty() )
    {
        const SBorrowed borrowed = m_borrowed.back();
        m_borrowed.pop_back();
        GUI::CWidget* widget = borrowed.widget;
        widget->SetParentWidget( borrowed.home );
        if ( !borrowed.window )
        {
            widget->SetVisibility( borrowed.wasVisible );
            continue;
        }
        widget->SetProperty( GUI::EWidgetProperty_TitleVisible, borrowed.titleVisible );
        widget->SetProperty( GUI::EWidgetProperty_Movable, borrowed.movable );
        widget->SetProperty( GUI::EWidgetProperty_Collapsible, borrowed.collapsible );
        widget->SetProperty( GUI::EWidgetProperty_MinSize, borrowed.minSize );
        widget->SetProperty( GUI::EWidgetProperty_MaxSize, borrowed.maxSize );
        widget->SetProperty( GUI::EWidgetProperty_Position, borrowed.position );
        widget->SetProperty( GUI::EWidgetProperty_Size, borrowed.size );
        GUI::CWidget* content = widget->GetChildWidget( "Content" );
        if ( GUCEF_NULL != content )
        {
            content->SetProperty( GUI::EWidgetProperty_Position, borrowed.contentPosition );
            content->SetProperty( GUI::EWidgetProperty_Size, borrowed.contentSize );
        }
        GUI::CWidget* close = GUCEF_NULL != content ? content->GetChildWidget( "Close" ) : widget->GetChildWidget( "Close" );
        if ( GUCEF_NULL != close )
            close->SetProperty( GUI::EWidgetProperty_Visible, borrowed.closeVisible.IsNULLOrEmpty() ? CORE::CString( "true" ) : borrowed.closeVisible );
    }
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::HandleAction( const CORE::CString& actionId )
{GUCEF_TRACE;

    CORE::CString problem;
    bool done = false;
    if ( ActionBrowse == actionId )
        return ShowPage( PAGE_BROWSE );
    if ( ActionJobs == actionId )
        return ShowPage( PAGE_JOBS );
    if ( ActionReports == actionId )
        return ShowPage( PAGE_REPORTS );
    if ( ActionBulk == actionId )
        return ShowPage( PAGE_BULK );
    if ( ActionRefresh == actionId )
    {
        CAssetSourcesPane* pane = m_shell.GetSources();
        if ( GUCEF_NULL != pane )
            pane->RefreshStores();
        Refresh( true );
        return true;
    }
    if ( ActionAddFolder == actionId )
        return SelectSource( CAssetSourcesPane::PrimaryStoreId );
    if ( ActionHarvest == actionId )
    {
        CORE::CString message;
        return StartHarvest( message );
    }
    if ( ActionShowReport == actionId )
        return ShowReport();
    if ( ActionImport == actionId )
    {
        CAssetSourcesPane* pane = m_shell.GetSources();
        CORE::CString jobId;
        done = GUCEF_NULL != pane && pane->ImportSelected( jobId );
        if ( !done )
            problem = "Nothing of an online store is selected to import";
    }
    else
    if ( ActionConvert == actionId )
        done = ConvertSelected( problem );
    else
    if ( ActionReprocess == actionId )
        done = ReprocessSelected( ReprocessDefault, problem );
    else
    if ( ActionCatalog == actionId )
        done = OpenSelectedInCatalog( problem );
    else
    if ( 0 == actionId.HasSubstr( "Reprocess:" ) || 0 == actionId.HasSubstr( "Redo:" ) )
        done = ReprocessSelected( actionId, problem );
    else
        return false;
    if ( !done && !problem.IsNULLOrEmpty() )
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Import and Conversion: " << problem );
    return done;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return "Jobs";
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::GetMenuItems( GUI::TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    const bool pack = !GetSelectedPack().IsNULLOrEmpty();
    items.push_back( GUI::CContextMenuItem( ActionImport, "Import selected", "Ctrl+I", true ) );
    items.push_back( GUI::CContextMenuItem( ActionConvert, "Convert selected pack", "Ctrl+Shift+C", pack ) );
    items.push_back( GUI::CContextMenuItem( ActionReprocess, "Reprocess selected pack: all steps", CORE::CString::Empty, pack ) );
    items.push_back( GUI::CContextMenuItem( ActionShowReport, "Show report", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionCatalog, "Open in Catalog", CORE::CString::Empty, pack ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionAddFolder, "Add folder or archive...", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionRefresh, "Rescan the sources", "F5", true ) );
    items.push_back( GUI::CContextMenuItem( ActionHarvest, "Harvest clips of the store", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem::Separator() );
    items.push_back( GUI::CContextMenuItem( ActionBrowse, "Browse", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionJobs, "Jobs", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionReports, "Reports", CORE::CString::Empty, true ) );
    items.push_back( GUI::CContextMenuItem( ActionBulk, "Bulk conversion and library sync", CORE::CString::Empty, true ) );
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "Page", PageToString( m_page ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    EPage page = PAGE_BROWSE;
    if ( StringToPage( node.GetAttributeValueOrChildValueByName( "Page" ).AsString(), page ) )
        m_page = page;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::Update( void )
{GUCEF_TRACE;

    Refresh( false );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::Refresh( bool force )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    const UInt32 sourcesRevision = GUCEF_NULL != pane ? pane->GetStoreListRevision() : 0;
    const UInt64 now = NowInMs();
    if ( !force && sourcesRevision == m_sourcesRevision && now - m_lastRefreshMs < (UInt64) RefreshIntervalInMs )
        return;
    m_lastRefreshMs = now;
    m_sourcesRevision = sourcesRevision;

    // the count of the running jobs is the badge of the mode, also while it is not shown
    UInt32 running = 0;
    CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
    if ( GUCEF_NULL != model )
    {
        ASSETSTORE::TAssetJobEntryVector jobs;
        model->GetJobs( jobs );
        for ( size_t i=0; i<jobs.size(); ++i )
            if ( !jobs[ i ].IsEnded() )
                ++running;
    }
    if ( running != m_runningJobs )
    {
        m_runningJobs = running;
        NotifyBadgeChanged();
    }
    if ( !m_active )
        return;
    UpdateSources();
    UpdateQueue();
    UpdateReports();
    UpdateDetails();
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::UpdateSources( void )
{GUCEF_TRACE;

    m_sourceIds.clear();
    m_sourceLines.clear();
    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL != pane )
    {
        for ( UInt32 i=0; i<pane->GetStoreCount(); ++i )
        {
            m_sourceIds.push_back( pane->GetStoreId( i ) );
            m_sourceLines.push_back( pane->GetStoreLine( i ) );
        }
    }
    // the remote service, when one is used: its state in a line of its own (its settings with the button below)
    const bool remote = GUCEF_NULL != pane && pane->IsUsingRemoteService();
    if ( remote )
    {
        m_sourceIds.push_back( CORE::CString::Empty );
        m_sourceLines.push_back( "Remote service: " + pane->GetServiceStateText() );
    }
    Int32 selected = -1;
    const CORE::CString source = GetSelectedSource();
    for ( size_t i=0; i<m_sourceIds.size(); ++i )
        if ( !source.IsNULLOrEmpty() && m_sourceIds[ i ] == source )
            selected = (Int32) i;
    SetListItems( m_sourceList, m_sourceLines, selected );
    CORE::CString hint;
    if ( GUCEF_NULL == pane )
        hint = "The asset sources are not open: see the messages";
    else
    if ( !remote )
        hint = pane->GetOnlineHintText();       // none installed, switched off, or a service of the settings that cannot be reached
    m_sourcesHint->SetProperty( GUI::EWidgetProperty_Text, hint );
    m_sourcesHint->SetVisibility( !hint.IsNULLOrEmpty() );
    m_serverButton->SetVisibility( remote );
    // the harvest takes the place of the server settings where there is no remote service
    const CORE::CString harvestPosition = remote ? "0,6 1,-58" : "0,6 1,-88";
    if ( m_harvestButton->GetProperty( GUI::EWidgetProperty_Position ) != harvestPosition )
        m_harvestButton->SetProperty( GUI::EWidgetProperty_Position, harvestPosition );
    m_addFolderButton->SetProperty( GUI::EWidgetProperty_Enabled, GUCEF_NULL != pane && !remote ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::UpdateQueue( void )
{GUCEF_TRACE;

    // the jobs of the chosen source: of its store, or of the primary store (ingests, conversions and pipelines), newest last
    m_queueIds.clear();
    m_queueLines.clear();
    CAssetSourcesPane* pane = m_shell.GetSources();
    CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
    const CORE::CString source = GetSelectedSource();
    if ( GUCEF_NULL != model )
    {
        ASSETSTORE::TAssetJobEntryVector jobs;
        model->GetJobs( jobs );
        for ( size_t i=0; i<jobs.size(); ++i )
        {
            const ASSETSTORE::CAssetJobEntry& job = jobs[ i ];
            const bool primaryJob = "ingest" == job.kind || "conversion" == job.kind || "pipeline" == job.kind || "verification" == job.kind || job.forIngest;
            const bool inScope = source.IsNULLOrEmpty() || job.providerId == source || ( CAssetSourcesPane::PrimaryStoreId == source && primaryJob );
            if ( !inScope )
                continue;
            m_queueIds.push_back( job.jobId );
            m_queueLines.push_back( DescribeJob( job ) );
        }
    }
    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_queueList );
    const Int32 selected = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
    SetListItems( m_queueList, m_queueLines, selected < (Int32) m_queueLines.size() ? selected : -1 );
    UInt32 running = 0;
    if ( GUCEF_NULL != model )
    {
        for ( size_t i=0; i<m_queueIds.size(); ++i )
        {
            ASSETSTORE::CAssetJobEntry job;
            if ( model->GetJob( m_queueIds[ i ], job ) && !job.IsEnded() )
                ++running;
        }
    }
    m_queue->SetProperty( GUI::EWidgetProperty_Title, m_queueIds.empty() ? CORE::CString( "Queue: nothing for this source" ) :
                          "Queue: " + CORE::UInt32ToString( (UInt32) m_queueIds.size() ) + " jobs, " + CORE::UInt32ToString( running ) + " running" );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::UpdateReports( void )
{GUCEF_TRACE;

    // the finished pipeline jobs of the service: they have a conversion report
    m_reportIds.clear();
    m_reportLines.clear();
    CAssetSourcesPane* pane = m_shell.GetSources();
    CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
    if ( GUCEF_NULL != model )
    {
        ASSETSTORE::TAssetJobEntryVector jobs;
        model->GetJobs( jobs );
        for ( Int32 i=(Int32) jobs.size()-1; i>=0; --i )
        {
            const ASSETSTORE::CAssetJobEntry& job = jobs[ (UInt32) i ];
            if ( !job.IsEnded() || "pipeline" != job.kind || CWorkbenchJobRegistry::IsLocalId( job.jobId ) )
                continue;
            m_reportIds.push_back( job.jobId );
            m_reportLines.push_back( DescribeJob( job ) );
        }
    }
    CWorkbenchJobsForm* jobs = m_shell.GetJobsForm();
    Int32 selected = -1;
    for ( size_t i=0; GUCEF_NULL != jobs && i<m_reportIds.size(); ++i )
        if ( m_reportIds[ i ] == jobs->GetReportJobId() )
            selected = (Int32) i;
    if ( m_reportLines.empty() )
        m_reportLines.push_back( "No conversion reports yet: a conversion, a reprocess or a redo of a pack makes one" );
    SetListItems( m_reportList, m_reportLines, selected );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::UpdateDetails( void )
{GUCEF_TRACE;

    const CORE::CString pack = GetSelectedPack();
    const bool hasPack = !pack.IsNULLOrEmpty();
    m_detailsTitle->SetProperty( GUI::EWidgetProperty_Text, hasPack ? "Pack " + pack : CORE::CString( "Select a pack or an item of a store" ) );
    const char* enabled = hasPack ? "true" : "false";
    m_convertButton->SetProperty( GUI::EWidgetProperty_Enabled, enabled );
    m_reprocessButton->SetProperty( GUI::EWidgetProperty_Enabled, enabled );
    m_reprocessMenuButton->SetProperty( GUI::EWidgetProperty_Enabled, enabled );
    m_catalogButton->SetProperty( GUI::EWidgetProperty_Enabled, enabled );
}

/*-------------------------------------------------------------------------*/

CImportWorkspace::EPage
CImportWorkspace::GetPage( void ) const
{GUCEF_TRACE;

    return m_page;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::ShowPage( EPage page )
{GUCEF_TRACE;

    if ( page < 0 || page >= PAGE_COUNT )
        return false;
    const bool changed = page != m_page;
    m_page = page;
    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_pages );
    if ( GUCEF_NULL != tabs && tabs->GetActiveTab() != (Int32) page )
        tabs->SetActiveTab( (UInt32) page );
    if ( m_active && PAGE_JOBS == page )
    {
        CWorkbenchJobsForm* jobs = m_shell.GetJobsForm();
        if ( GUCEF_NULL != jobs )
            jobs->Refresh();
    }
    if ( changed )
        NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::SelectSource( const CORE::CString& sourceId )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL == pane || !pane->SelectStore( sourceId ) )
        return false;
    ShowPage( PAGE_BROWSE );
    Refresh( true );
    NotifyLocationChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetSelectedSource( void ) const
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    return GUCEF_NULL != pane ? pane->GetSelectedStoreId() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImportWorkspace::GetSelectedPack( void ) const
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    return GUCEF_NULL != pane ? pane->GetSelectedPackId() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector& CImportWorkspace::GetSourceLines( void ) const { return m_sourceLines; }
const CORE::CString::StringVector& CImportWorkspace::GetQueueLines( void ) const { return m_queueLines; }
const CORE::CString::StringVector& CImportWorkspace::GetReportJobs( void ) const { return m_reportIds; }
GUI::CFoldablePanel* CImportWorkspace::GetSourcesPanel( void ) const { return m_sources; }
GUI::CFoldablePanel* CImportWorkspace::GetDetailsPanel( void ) const { return m_details; }
GUI::CFoldablePanel* CImportWorkspace::GetQueuePanel( void ) const { return m_queue; }
GUI::CWidget* CImportWorkspace::GetReprocessButton( void ) const { return m_reprocessButton; }
GUI::CWidget* CImportWorkspace::GetReprocessMenuButton( void ) const { return m_reprocessMenuButton; }

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CImportWorkspace::GetPageHost( EPage page ) const
{GUCEF_TRACE;

    return page >= 0 && page < PAGE_COUNT ? m_pageHosts[ page ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::ShowReport( const CORE::CString& jobId )
{GUCEF_TRACE;

    CWorkbenchJobsForm* jobs = m_shell.GetJobsForm();
    if ( GUCEF_NULL == jobs )
        return false;
    Refresh( true );
    // the job asked for, else the newest report of the selected pack, else the newest report
    CORE::CString id = jobId;
    if ( id.IsNULLOrEmpty() && !m_reportIds.empty() )
    {
        id = m_reportIds[ 0 ];
        const CORE::CString pack = GetSelectedPack();
        CAssetSourcesPane* pane = m_shell.GetSources();
        CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
        for ( size_t i=0; GUCEF_NULL != model && !pack.IsNULLOrEmpty() && i<m_reportIds.size(); ++i )
        {
            ASSETSTORE::CAssetJobEntry job;
            if ( model->GetJob( m_reportIds[ i ], job ) && job.packId == pack )
            {
                id = m_reportIds[ i ];
                break;
            }
        }
    }
    ShowPage( PAGE_REPORTS );
    if ( id.IsNULLOrEmpty() )
        return false;
    jobs->Refresh();
    return jobs->SelectJob( id ) && jobs->ShowReport();
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::ConvertSelected( CORE::CString& problem )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL == pane || GetSelectedPack().IsNULLOrEmpty() )
    {
        problem = "Select a pack of the primary store to convert";
        return false;
    }
    if ( !pane->ConvertSelectedPack() )
    {
        problem = "The pack " + GetSelectedPack() + " cannot be converted now";
        return false;
    }
    Refresh( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::ReprocessSelected( const CORE::CString& actionId, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GetSelectedPack().IsNULLOrEmpty() )
    {
        problem = "Select a pack of the primary store to reprocess";
        return false;
    }
    // the shell does it with the pack selected in the sources, as the Jobs menu and the console do
    if ( !m_shell.ExecuteAction( actionId ) )
    {
        problem = "The pack " + GetSelectedPack() + " was not reprocessed (" + actionId + "): the messages say why";
        return false;
    }
    Refresh( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::OpenSelectedInCatalog( CORE::CString& problem )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    const CORE::CString pack = GetSelectedPack();
    if ( GUCEF_NULL == pane || pack.IsNULLOrEmpty() )
    {
        problem = "Select a pack of the primary store to show in the Catalog";
        return false;
    }
    if ( !pane->OpenPack( pack, pack ) )
    {
        problem = "The pack " + pack + " cannot be opened: " + pane->GetOpenProblem();
        return false;
    }
    GUI::CWorkspaceManager* manager = GetManager();
    return GUCEF_NULL != manager && manager->SwitchTo( CCatalogWorkspace::WorkspaceId );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::GetReprocessItems( GUI::TContextMenuItemVector& items )
{GUCEF_TRACE;

    items.clear();
    for ( UInt32 i=0; i<(UInt32) CWorkbenchReprocessActions::REPROCESS_COUNT; ++i )
    {
        const CWorkbenchReprocessActions::EReprocessAction action = static_cast< CWorkbenchReprocessActions::EReprocessAction >( i );
        items.push_back( GUI::CContextMenuItem( CWorkbenchReprocessActions::GetActionId( action ), CWorkbenchReprocessActions::GetInfo( action ).menuText, CORE::CString::Empty, true ) );
    }
    items.push_back( GUI::CContextMenuItem::Separator() );
    for ( UInt32 i=0; i<(UInt32) CWorkbenchRedoActions::REDO_COUNT; ++i )
    {
        const CWorkbenchRedoActions::ERedoAction action = static_cast< CWorkbenchRedoActions::ERedoAction >( i );
        items.push_back( GUI::CContextMenuItem( CWorkbenchRedoActions::GetActionId( action ), CWorkbenchRedoActions::GetInfo( action ).menuText, CORE::CString::Empty, true ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::ShowReprocessMenu( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;
    if ( GUCEF_NULL == m_reprocessMenu )
    {
        m_reprocessMenu = m_context->CreateWidget( "PopupMenu", "import#Reprocess", GUCEF_NULL );
        if ( GUCEF_NULL == m_reprocessMenu )
            return;
        TEventCallback callback( this, &CImportWorkspace::OnReprocessChosen );
        SubscribeTo( m_reprocessMenu, GUI::CWidget::ItemActivatedEvent, callback );
    }
    GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( m_reprocessMenu );
    if ( GUCEF_NULL == menu )
        return;
    GUI::TContextMenuItemVector actions;
    GetReprocessItems( actions );
    GUI::CPopupMenu::TStringVector texts;
    for ( size_t i=0; i<actions.size(); ++i )
        texts.push_back( actions[ i ].separator ? CORE::CString( "-" ) : actions[ i ].text );
    menu->SetItems( texts );
    const GUI::CRect& button = m_reprocessButton->GetRect();
    menu->ShowAt( button.left, button.Bottom() );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnReprocessChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CItemEventData* item = CORE::CICloneable::CloneableAs< GUI::CItemEventData >( eventData );
    GUI::TContextMenuItemVector actions;
    GetReprocessItems( actions );
    if ( GUCEF_NULL == item || item->index < 0 || (size_t) item->index >= actions.size() || actions[ (size_t) item->index ].separator )
        return;
    HandleAction( actions[ (size_t) item->index ].id );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == m_addFolderButton )
        HandleAction( ActionAddFolder );
    else
    if ( notifier == m_serverButton )
        m_shell.ShowServerSettings();
    else
    if ( notifier == m_harvestButton )
        HandleAction( ActionHarvest );
    else
    if ( notifier == m_convertButton )
        HandleAction( ActionConvert );
    else
    if ( notifier == m_reportButton )
        HandleAction( ActionShowReport );
    else
    if ( notifier == m_reprocessButton )
        HandleAction( ActionReprocess );
    else
    if ( notifier == m_reprocessMenuButton )
        ShowReprocessMenu();
    else
    if ( notifier == m_catalogButton )
        HandleAction( ActionCatalog );
    else
    if ( notifier == m_queueCancel )
    {
        GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_queueList );
        CAssetSourcesPane* pane = m_shell.GetSources();
        CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
        const Int32 index = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
        if ( GUCEF_NULL != model && index >= 0 && index < (Int32) m_queueIds.size() )
            model->ControlJob( m_queueIds[ (UInt32) index ], ASSETSTORE::ASSETJOB_ACTION_CANCEL );
        Refresh( true );
    }
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnSourceClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_sourceList );
    const Int32 index = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
    if ( index < 0 || index >= (Int32) m_sourceIds.size() )
        return;
    // the line of the remote service has no store: its settings
    if ( m_sourceIds[ (UInt32) index ].IsNULLOrEmpty() )
        m_shell.ShowServerSettings();
    else
        SelectSource( m_sourceIds[ (UInt32) index ] );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnReportClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( m_reportList );
    const Int32 index = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
    if ( index >= 0 && index < (Int32) m_reportIds.size() )
        ShowReport( m_reportIds[ (UInt32) index ] );
}

/*-------------------------------------------------------------------------*/

void
CImportWorkspace::OnPageChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CTabControl* tabs = GUI::CWidget::As< GUI::CTabControl >( m_pages );
    if ( GUCEF_NULL == tabs || tabs->GetActiveTab() < 0 )
        return;
    ShowPage( static_cast< EPage >( tabs->GetActiveTab() ) );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImportWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CImportWorkspace";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CImportWorkspace::StartHarvest( CORE::CString& message )
{GUCEF_TRACE;

    CAnimatorWorkspace* animator = m_shell.GetAnimatorWorkspace();
    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL == animator || GUCEF_NULL == pane || GUCEF_NULL == pane->GetService() )
    {
        message = "The asset store service is not there";
        return false;
    }
    CRigTemplateHarvest& harvest = animator->GetHarvest();
    harvest.SetService( pane->GetService() );
    const bool started = harvest.StartHarvest( message );
    if ( started )
        ShowPage( PAGE_JOBS );
    return started;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#ifndef ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#define ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CWORKSPACE_H
#include "gucefGUI_CWorkspace.h"
#define GUCEF_GUI_CWORKSPACE_H
#endif /* GUCEF_GUI_CWORKSPACE_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchShell;
class CWorkbenchJobsForm;
class CBulkConversionForm;
class CLibrarySyncForm;

/**
 *  The Import and Conversion mode: bring assets into the primary store and make them usable:
 *  acquire, ingest, convert, repair, and follow the work. The online store libraries are only here.
 *
 *  Left: the sources, a line each with its state (the primary store, the online stores with their sign in, the remote service), and
 *  "Add folder or archive...". Centre: the pages Browse (the page of the sources, CAssetSourcesPane, without its own list of the
 *  stores, with the queue of the jobs of the chosen source below it), Jobs (the jobs form with the local and the service jobs, at full
 *  size), Reports (the finished jobs with a report, and the report of the chosen one) and Bulk (bulk conversion above library sync).
 *  Right: the details of the selection (the inspector) and its actions: Convert, Reprocess (a split button: all steps, or a variant or
 *  a redo from its menu), Show report and Open in Catalog.
 *
 *  The mode borrows the forms of the shell while it is shown (the page of the sources, the inspector, the windows of the jobs, the job
 *  report, the bulk conversion and the library sync, which are hosted without their title bar) and gives them back when it is left.
 *  It has no 3D view: the shared view is parked by the workspace it goes back to.
 *
 *  Widgets (below the root "import.Root"): import.Split (the sources | the rest), import.Sources (foldable, left), import.Inner (the
 *  centre | the details), import.Pages (the tabs), import.BrowseSplit (the page | import.Queue, foldable), import.ReportsSplit,
 *  import.BulkSplit, import.Details (foldable, right).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CImportWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "import" */

    /** The actions of the mode (its keys, its menu, the console command import) */
    static const CORE::CString ActionBrowse;        /**< "import.browse" */
    static const CORE::CString ActionJobs;          /**< "import.jobs" */
    static const CORE::CString ActionReports;       /**< "import.reports" */
    static const CORE::CString ActionBulk;          /**< "import.bulk" */
    static const CORE::CString ActionImport;        /**< "import.import": Import the selected item of an online store (Ctrl+I) */
    static const CORE::CString ActionConvert;       /**< "import.convert": the selected pack (Ctrl+Shift+C) */
    static const CORE::CString ActionReprocess;     /**< "import.reprocess": all steps on the selected pack */
    static const CORE::CString ActionShowReport;    /**< "import.report" */
    static const CORE::CString ActionCatalog;       /**< "import.catalog": the selected pack in the Catalog */
    static const CORE::CString ActionAddFolder;     /**< "import.addfolder" */
    static const CORE::CString ActionRefresh;       /**< "import.refresh" (F5) */
    static const CORE::CString ActionHarvest;       /**< "import.harvest": starts the clip harvest of the store (a job), its templates are reviewed in Animator */

    enum EPage
    {
        PAGE_BROWSE = 0 ,
        PAGE_JOBS       ,
        PAGE_REPORTS    ,
        PAGE_BULK       ,

        PAGE_COUNT
    };

    enum EDefaults
    {
        QueueHeight = 180           ,   /**< the queue below Browse */
        RefreshIntervalInMs = 500       /**< the queue and the reports are read again at most this often; a change of the sources is shown in the next frame */
    };

    static CORE::CString PageToString( EPage page );
    static bool StringToPage( const CORE::CString& text, EPage& page );

    explicit CImportWorkspace( CWorkbenchShell& shell );

    virtual ~CImportWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The jobs that run, when there are any */
    virtual CORE::CString GetBadge( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    /** The sources and the details per resolution class (compact 260 and 360, standard 300 and 440, wide 360 and 480), the queue folded when compact */
    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "<page>" or "<page>:<source id>" */
    virtual CORE::CString GetLocation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RestoreLocation( const CORE::CString& location ) GUCEF_VIRTUAL_OVERRIDE;

    /** The argument may name a page ("jobs", "reports", ...) */
    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetMenuTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMenuItems( GUI::TContextMenuItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The page that was shown */
    virtual bool SaveState( CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadState( const CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Every pulse of the application: the lines of the sources, the queue and the reports follow the service */
    void Update( void );

    EPage GetPage( void ) const;

    bool ShowPage( EPage page );

    /** Chooses a source (a store id of CAssetSourcesPane, "primary" for the primary store) and shows Browse */
    bool SelectSource( const CORE::CString& sourceId );

    /** The source chosen, empty without the page of the sources */
    CORE::CString GetSelectedSource( void ) const;

    /** The lines of the sources as the left panel shows them */
    const CORE::CString::StringVector& GetSourceLines( void ) const;

    /** The jobs of the queue (of the chosen source), a line each */
    const CORE::CString::StringVector& GetQueueLines( void ) const;

    /** The finished jobs with a report, newest first (ids) */
    const CORE::CString::StringVector& GetReportJobs( void ) const;

    /** Shows the report of the job on the page Reports; empty: the newest report of the selected pack, else the newest */
    bool ShowReport( const CORE::CString& jobId = CORE::CString::Empty );

    /** The actions of the selection; false with the reason */
    bool ConvertSelected( CORE::CString& problem );
    bool ReprocessSelected( const CORE::CString& actionId, CORE::CString& problem );
    bool OpenSelectedInCatalog( CORE::CString& problem );

    /** Starts the job harvest-clips of the asset store service and shows the page Jobs */
    bool StartHarvest( CORE::CString& message );

    /** The menu of the Reprocess split button: the reprocess variants, then the redo actions (shell action ids) */
    static void GetReprocessItems( GUI::TContextMenuItemVector& items );

    /*
     *  The widgets, for the tests and the lint
     */

    GUI::CFoldablePanel* GetSourcesPanel( void ) const;
    GUI::CFoldablePanel* GetDetailsPanel( void ) const;
    GUI::CFoldablePanel* GetQueuePanel( void ) const;
    GUI::CWidget* GetPageHost( EPage page ) const;
    GUI::CWidget* GetReprocessButton( void ) const;
    GUI::CWidget* GetReprocessMenuButton( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CImportWorkspace > TEventCallback;

    /** A form of the shell the mode shows while it is active: where it was and what it looked like, to give it back */
    class SBorrowed
    {
        public:

        GUI::CWidget* widget;
        GUI::CWidget* home;
        bool window;                    /**< a window hosted without its title bar: the properties below come back */
        bool wasVisible;
        CORE::CString position;
        CORE::CString size;
        CORE::CString titleVisible;
        CORE::CString movable;
        CORE::CString collapsible;
        CORE::CString minSize;
        CORE::CString maxSize;
        CORE::CString contentPosition;
        CORE::CString contentSize;
        CORE::CString closeVisible;
    
        SBorrowed( void ) : widget( GUCEF_NULL ), home( GUCEF_NULL ), window( false ), wasVisible( false ), position(), size(), titleVisible(), movable(), collapsible(), minSize(), maxSize(), contentPosition(), contentSize(), closeVisible() {}
    };
    typedef GUCEF::vector< SBorrowed > TBorrowedVector;

    void Borrow( GUI::CWidget* widget, GUI::CWidget* host );
    void BorrowWindow( GUI::CWidget* window, GUI::CWidget* host );
    void GiveBack( void );
    void UpdateSources( void );
    void UpdateQueue( void );
    void UpdateReports( void );
    void UpdateDetails( void );
    void Refresh( bool force );
    CORE::CString GetSelectedPack( void ) const;
    void ShowReprocessMenu( void );

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourceClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnReportClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnReprocessChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPageChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CImportWorkspace( void );
    CImportWorkspace( const CImportWorkspace& src );
    CImportWorkspace& operator=( const CImportWorkspace& src );

    private:

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CSplitter* m_split;
    GUI::CFoldablePanel* m_sources;
    GUI::CSplitter* m_inner;
    GUI::CWidget* m_pages;
    GUI::CWidget* m_pageHosts[ PAGE_COUNT ];
    GUI::CFoldablePanel* m_details;
    GUI::CWidget* m_sourceList;
    GUI::CWidget* m_sourcesHint;
    GUI::CWidget* m_addFolderButton;
    GUI::CWidget* m_serverButton;
    GUI::CWidget* m_harvestButton;
    GUI::CWidget* m_browseHost;
    GUI::CFoldablePanel* m_queue;
    GUI::CWidget* m_queueList;
    GUI::CWidget* m_queueCancel;
    GUI::CWidget* m_reportList;
    GUI::CWidget* m_reportHost;
    GUI::CWidget* m_bulkHost;
    GUI::CWidget* m_syncHost;
    GUI::CWidget* m_jobsHost;
    GUI::CWidget* m_inspectorHost;
    GUI::CWidget* m_detailsTitle;
    GUI::CWidget* m_convertButton;
    GUI::CWidget* m_reprocessButton;
    GUI::CWidget* m_reprocessMenuButton;
    GUI::CWidget* m_reportButton;
    GUI::CWidget* m_catalogButton;
    GUI::CWidget* m_reprocessMenu;
    CWorkbenchJobsForm* m_jobsForm;         /**< the forms borrowed while the mode is shown */
    GUI::CReportViewForm* m_reportForm;
    CBulkConversionForm* m_bulkForm;
    CLibrarySyncForm* m_syncForm;
    TBorrowedVector m_borrowed;
    CORE::CString::StringVector m_sourceIds;
    CORE::CString::StringVector m_sourceLines;
    CORE::CString::StringVector m_queueIds;
    CORE::CString::StringVector m_queueLines;
    CORE::CString::StringVector m_reportIds;
    CORE::CString::StringVector m_reportLines;
    EPage m_page;
    UInt64 m_lastRefreshMs;
    UInt32 m_sourcesRevision;               /**< the revision of the store list of the sources page that is shown */
    UInt32 m_runningJobs;
    bool m_active;
    bool m_formsWereOpen[ 4 ];              /**< the jobs, the bulk conversion, the library sync and the report window were open before the mode borrowed them */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H ? */

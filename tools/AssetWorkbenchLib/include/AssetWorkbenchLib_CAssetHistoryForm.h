/*
 *  AssetWorkbenchLib: the History tab of the asset inspector: the revisions of a store asset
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

#ifndef ASSETWORKBENCHLIB_CASSETHISTORYFORM_H
#define ASSETWORKBENCHLIB_CASSETHISTORYFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H
#include "AssetWorkbenchLib_CWorkbenchChangesController.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESCONTROLLER_H ? */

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

/**
 *  The History tab of the asset inspector: the revisions of the store asset shown or selected, newest first, with their
 *  state, author ("you" for the owner, the client name of an agent), date, notes (shown as text) and files. Open fetches the
 *  files of the selected revision (GetRevisionFile) into a folder of their own and shows them: text in the details, a file the
 *  viewer can show by OpenRequestedEvent. Compare fetches the selected revision and the current revision and shows per file a
 *  line diff of text (JSON documents) or the sizes and SHA-256 of other content; a file of the revision the viewer can show is
 *  shown by OpenRequestedEvent. Make current asks for notes (several lines) and a confirmation, then makes the revision current
 *  again as a new revision. Edit from this revision puts the files of the revision into the working copy of the asset with the
 *  current revision as its base, so its publication is a new revision checked against the current one; pending changes of the
 *  copy are replaced after a confirmation. An asset named by its path in the store is resolved to its id through the service;
 *  every request goes through the controller or an asynchronous form of the service.
 *
 *  Widgets (names): Summary, Revisions, Details, MakeCurrentNotes (a TextEditor), Open, Compare, MakeCurrent, EditFrom.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAssetHistoryForm : public GUI::CFormEx
{
    public:

    typedef CORE::CTEventHandlerFunctor< CAssetHistoryForm > TEventCallback;

    static const CORE::CEvent OpenRequestedEvent;   /**< TCloneableString: the VFS path of a fetched file the viewer can show */

    static void RegisterEvents( void );

    enum EColumn
    {
        COLUMN_REVISION = 0 ,
        COLUMN_STATE        ,
        COLUMN_AUTHOR       ,
        COLUMN_NOTES        ,
        COLUMN_COUNT
    };

    CAssetHistoryForm( void );

    virtual ~CAssetHistoryForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the widgets in the host, filling it */
    bool Build( GUI::CWidget* host );

    /** Not owned; GUCEF_NULL to let go of it */
    void SetController( CWorkbenchChangesController* controller );

    /** The VFS folder Open fetches revisions into, writable */
    void SetFetchFolder( const CORE::CString& vfsFolder );

    /** Shows the history of the asset with the id; an empty id shows that nothing is chosen */
    void SetAsset( const CORE::CString& assetId, const CORE::CString& title );

    /** Shows the history of the asset at the path of the service (resolved through the service), its path in its pack and a title */
    void SetAssetPath( const CORE::CString& servicePath, const CORE::CString& assetPath, const CORE::CString& title );

    /** Says why there is no history to show (a pack, a file outside the store); clears the asset */
    void SetNoAsset( const CORE::CString& reason );

    const CORE::CString& GetAssetId( void ) const;

    /** Takes the answers that are ready and asks what is due; call it between two frames */
    void Update( void );

    /** Reads the history again */
    bool Refresh( void );

    UInt32 GetRowCount( void ) const;

    CORE::CString GetCellText( UInt32 row, EColumn column ) const;

    /** The revision number of a row, -1 when there is no such row */
    Int64 GetRowRevision( UInt32 row ) const;

    bool SelectRevision( Int64 revision );

    Int64 GetSelectedRevision( void ) const;

    CORE::CString GetSummaryText( void ) const;

    CORE::CString GetDetailsText( void ) const;

    /** Fetches the files of the selected revision and shows them */
    bool OpenSelected( void );

    void SetMakeCurrentNotes( const CORE::CString& notes );

    /** Fetches the selected revision and the current revision and shows what differs */
    bool CompareSelected( void );

    /** The comparison of the selected revision with the current revision, empty while there is none */
    const CORE::CString& GetComparisonText( void ) const;

    /** The comparison for people: per file a line diff of text or the sizes and SHA-256 of other content */
    static CORE::CString DescribeComparison( const CWorkbenchChangesController::SRevisionComparison& comparison );

    /** The VFS folder a comparison of the asset is fetched into, below the fetch folder */
    static CORE::CString MakeComparisonFolder( const CORE::CString& fetchFolder, const CORE::CString& assetId );

    /**
     *  First step of Edit from this revision: starts at once when the working copy of the asset has no pending changes, else
     *  asks to confirm replacing them (IsConfirmingEdit()). False without a selection or when the asset is not known by its path
     */
    bool RequestEditFromRevision( void );

    bool IsConfirmingEdit( void ) const;

    /** Second step: replaces the pending changes with the files of the revision */
    bool ConfirmEditFromRevision( void );

    /** Ends a confirmation of either action without doing it */
    void CancelConfirmation( void );

    /** The service path and the path in its pack of the working copy of the asset: of the asset shown, else of an existing copy */
    bool GetEditPlace( CORE::CString& servicePath, CORE::CString& assetPath ) const;

    /** The pending changes of the working copy of the asset, 0 without one */
    UInt32 CountPendingChanges( void ) const;

    /** First step: asks to confirm making the selected revision current again; false without notes or selection */
    bool RequestMakeCurrent( void );

    bool IsConfirming( void ) const;

    /** Second step: sends it */
    bool ConfirmMakeCurrent( void );

    void CancelMakeCurrent( void );

    /** What the last action did, for people */
    const CORE::CString& GetOutcome( void ) const;

    bool IsActionEnabled( const CORE::CString& buttonName ) const;

    /** "you" for the owner, the client name of an agent, with the device when it is known */
    static CORE::CString DescribeAuthor( const CORE::CDataNode& revision );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAssetHistoryForm( const CAssetHistoryForm& src );
    CAssetHistoryForm& operator=( const CAssetHistoryForm& src );

    void OnControllerEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnNotesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ShowHistory( void );
    bool StartEditFromRevision( bool replacePending );
    void ShowState( void );
    const CORE::CDataNode* FindRevision( Int64 revision ) const;
    bool IsVisibleNow( void );
    void TakeResolve( void );

    private:

    CWorkbenchChangesController* m_controller;
    CORE::CString m_fetchFolder;
    CORE::CString m_assetId;
    CORE::CString m_title;
    CORE::CString m_servicePath;
    CORE::CString m_assetPath;
    CORE::CString m_placedServicePath;      /**< of an asset chosen by its id, as an edit from a revision found it */
    CORE::CString m_placedAssetPath;
    CORE::CString m_noAssetReason;
    CORE::CFutureResult m_resolveFuture;
    bool m_resolving;
    bool m_requested;
    CORE::CDataNode m_history;
    bool m_hasHistory;
    GUCEF::vector< Int64 > m_rowRevisions;
    Int64 m_selected;
    bool m_confirming;
    Int64 m_confirmRevision;
    CORE::CString m_outcome;
    CORE::CString m_fetchedText;
    Int64 m_fetchedRevision;
    CORE::CString m_comparisonText;
    Int64 m_comparedRevision;
    bool m_confirmingEdit;
    Int64 m_editRevision;
    bool m_updatingWidgets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CASSETHISTORYFORM_H ? */

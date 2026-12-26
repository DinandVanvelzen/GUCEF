/*
 *  AssetWorkbenchLib: the dialog that publishes the changes of working copies of store assets as new revisions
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

#ifndef ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H
#define ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H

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
 *  The Publish revision dialog: the assets with changes (each can be left out), the notes (required, several lines, at most
 *  ASSETSTORE::CAssetRevisionSet::MaxNotesBytes bytes of UTF-8),
 *  Preview (what the service would do: the revisions, the files, the job, the bytes to send, conflicts, licence refusals,
 *  the overlays that are checked against the cooked base), Publish (the progress, then the job of each change set until its
 *  assets read "adjusted rN"), and the states that stop it: a conflict (Rebase takes the current revisions as the bases), a
 *  service that is too old for revisions, a licence that refuses the change, no service or no sign in. All requests go
 *  through the controller (CWorkbenchChangesController), so nothing waits on the thread of the interface.
 *
 *  Widgets (names): PublishRevisionForm (the window), Assets, Include, LeaveOut, Notes (a TextEditor), Preview, Publish, Rebase,
 *  Discard, Close, State, Result.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPublishRevisionForm : public GUI::CFormEx
{
    public:

    typedef CORE::CTEventHandlerFunctor< CPublishRevisionForm > TEventCallback;

    static const CORE::CEvent ClosedEvent;          /**< no data */

    static void RegisterEvents( void );

    enum EState
    {
        STATE_EDITING = 0       ,   /**< notes and assets are chosen */
        STATE_PREVIEWING        ,
        STATE_PREVIEWED         ,   /**< the plan of the service is shown */
        STATE_PUBLISHING        ,   /**< the change sets are sent */
        STATE_WAITING           ,   /**< the service has the change sets, their jobs run */
        STATE_PUBLISHED         ,   /**< every asset is at its new revision */
        STATE_CONFLICT          ,   /**< a base is not the current revision any more: Rebase */
        STATE_REBASING          ,
        STATE_TOO_OLD           ,   /**< the service has no revisions, or does not publish for this device */
        STATE_LICENCE_REFUSED   ,
        STATE_UNAVAILABLE       ,   /**< no service, it cannot be reached, or this device is not signed in */
        STATE_NO_CHANGES        ,
        STATE_FAILED
    };

    enum EColumn
    {
        COLUMN_PUBLISH = 0  ,
        COLUMN_ASSET        ,
        COLUMN_PACK         ,
        COLUMN_BASE         ,
        COLUMN_CHANGES      ,
        COLUMN_STATE        ,
        COLUMN_COUNT
    };

    CPublishRevisionForm( void );

    explicit CPublishRevisionForm( GUI::CIGUIContext* context );

    virtual ~CPublishRevisionForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the window, hidden */
    bool Build( void );

    /** Shows the window with the copies that have changes, every one included, the notes empty */
    bool Open( void );

    void Close( void );

    bool IsOpen( void ) const;

    /** Not owned; GUCEF_NULL to let go of it */
    void SetController( CWorkbenchChangesController* controller );

    /*
     *  What the person does
     */

    /** Puts the text into the notes editor */
    void SetNotes( const CORE::CString& notes );

    /** The text of the notes editor without the lines at its end that hold no text */
    CORE::CString GetNotes( void ) const;

    /** Whether the notes are longer than the service takes (ASSETSTORE::CAssetRevisionSet::MaxNotesBytes bytes) */
    bool AreNotesTooLong( void ) const;

    /** Whether the asset of the row goes with the publication */
    bool SetIncluded( UInt32 row, bool included );

    bool SelectRow( UInt32 row );

    bool Preview( void );

    bool Publish( void );

    /** Takes the current revisions as the bases of the assets in conflict, one after the other */
    bool Rebase( void );

    /** First call: asks to confirm; second call: discards every change of the included assets */
    bool Discard( void );

    /*
     *  What it shows
     */

    EState GetState( void ) const;

    static const char* GetStateName( EState state );

    /** The line that says the state, with what to do */
    CORE::CString GetStateText( void ) const;

    /** The preview, the progress or the result */
    const CORE::CString& GetResultText( void ) const;

    UInt32 GetRowCount( void ) const;

    CORE::CString GetCellText( UInt32 row, EColumn column ) const;

    bool IsActionEnabled( const CORE::CString& buttonName ) const;

    /** The words for a preview or a refusal of the service: per pack the assets, files, job and bytes; conflicts and refusals */
    static CORE::CString DescribePublication( const CWorkbenchChangeSet::SPublishResult& result, bool apply );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class SRow
    {
        public:

        CORE::CString servicePath;
        CORE::CString assetPath;
        CORE::CString assetId;
        CORE::CString packId;
        Int64 baseRevision;
        UInt32 changes;
        bool included;
        bool publishing;
        CORE::CString outcome;

        SRow( void );
    };
    typedef GUCEF::vector< SRow > TRowVector;

    CPublishRevisionForm( const CPublishRevisionForm& src );
    CPublishRevisionForm& operator=( const CPublishRevisionForm& src );

    void BuildLayout( CORE::CDataNode& layout );
    void OnControllerEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnNotesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ReadRows( void );
    void ShowRows( void );
    void ShowState( void );
    void TakePublication( void );
    void FollowPublished( void );
    void ContinueRebase( void );
    bool Start( bool apply );
    EState StateOfCode( const CORE::CString& code ) const;
    CORE::CString::StringVector GetIncludedPaths( void ) const;

    private:

    CWorkbenchChangesController* m_controller;
    TRowVector m_rows;
    EState m_state;
    CORE::CString m_resultText;
    CORE::CString m_message;
    CORE::CString::StringMap m_previewDigests;
    CORE::CString m_applyRefused;                   /**< why the previewed publication would be refused now */
    CORE::CString::StringVector m_published;        /**< the service paths whose change sets are with the service */
    CORE::CString::StringVector m_rebaseQueue;      /**< the service paths still to rebase */
    Int32 m_selected;
    bool m_open;
    bool m_confirmingDiscard;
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

#endif /* ASSETWORKBENCHLIB_CPUBLISHREVISIONFORM_H ? */

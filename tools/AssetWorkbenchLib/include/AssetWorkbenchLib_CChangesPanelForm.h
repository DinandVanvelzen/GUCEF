/*
 *  AssetWorkbenchLib: the page Changes of the drawer: the changes of the working copies of store assets that are not published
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

#ifndef ASSETWORKBENCHLIB_CCHANGESPANELFORM_H
#define ASSETWORKBENCHLIB_CCHANGESPANELFORM_H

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
 *  The Changes page of the drawer: one row per changed entry of the working copies (asset, pack, base revision, kind, tier and
 *  target, change, size, state), the diff of the selected entry beside them (a line diff for text, sizes and digests for other
 *  content), and the actions Discard file, Discard asset (both confirmed in the bar above the list), Rebase and Publish revision
 *  (PublishRequestedEvent: the owner opens the Publish dialog). The rows follow the controller (CWorkbenchChangesController).
 *
 *  Widgets (names): Changes (the grid), Diff, Status, ViewDiff, DiscardFile, DiscardAsset, Rebase, Publish, ConfirmBar,
 *  ConfirmText, Confirm, CancelConfirm.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CChangesPanelForm : public GUI::CFormEx
{
    public:

    typedef CORE::CTEventHandlerFunctor< CChangesPanelForm > TEventCallback;

    static const CORE::CEvent PublishRequestedEvent;    /**< no data */

    static void RegisterEvents( void );

    enum EColumn
    {
        COLUMN_ASSET = 0    ,
        COLUMN_PACK         ,
        COLUMN_BASE         ,
        COLUMN_KIND         ,
        COLUMN_TIER         ,
        COLUMN_CHANGE       ,
        COLUMN_SIZE         ,
        COLUMN_STATE        ,
        COLUMN_COUNT
    };

    /** The most lines a text diff shows */
    static const UInt32 MaxDiffLines = 400;

    CChangesPanelForm( void );

    virtual ~CChangesPanelForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the widgets in the host, filling it */
    bool Build( GUI::CWidget* host );

    /** Not owned; GUCEF_NULL to let go of it */
    void SetController( CWorkbenchChangesController* controller );

    /** Reads the rows from the controller and shows them */
    void Refresh( void );

    UInt32 GetRowCount( void ) const;

    CORE::CString GetCellText( UInt32 row, EColumn column ) const;

    bool SelectRow( UInt32 row );

    Int32 GetSelectedRow( void ) const;

    /** The service path and the entry key of a row */
    bool GetRowEntry( UInt32 row, CORE::CString& servicePath, CORE::CString& entryKey ) const;

    /** Shows the diff of the selected entry; false without a selection */
    bool ViewDiff( void );

    const CORE::CString& GetDiffText( void ) const;

    /** Asks to discard the selected entry, or every change of its asset: the bar above the list asks to confirm */
    bool RequestDiscard( bool wholeAsset );

    bool IsConfirming( void ) const;

    CORE::CString GetConfirmText( void ) const;

    bool ConfirmDiscard( void );

    void CancelConfirm( void );

    /** Takes the current revision as the base of the asset of the selected row */
    bool Rebase( void );

    /** Raises PublishRequestedEvent */
    void RequestPublish( void );

    CORE::CString GetStatusText( void ) const;

    /** Whether the action of a button is possible now */
    bool IsActionEnabled( const CORE::CString& buttonName ) const;

    /**
     *  The diff of an entry for people: a unified line diff when both sides are text, else the sizes and the SHA-256 of both sides.
     *  'hasBase' and 'hasWorking' say whether the side exists (a new or a removed entry)
     */
    static CORE::CString MakeDiffText( const CORE::CString& entryKey, Int64 baseRevision, bool hasBase, const CORE::CDynamicBuffer& base,
                                       bool hasWorking, const CORE::CDynamicBuffer& working );

    /** One side of a comparison: the name in the diff header, the title of its line for binary content, the line when it does not exist */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SDiffSide
    {
        public:

        CORE::CString name;
        CORE::CString title;
        CORE::CString missing;
        bool exists;
        const CORE::CDynamicBuffer* content;    /**< not owned */

        SDiffSide( void );
    };

    /**
     *  The comparison of two versions of an entry for people: a unified line diff when both sides are text ('sameText' when
     *  they are equal), else the sizes and the SHA-256 of both sides
     */
    static CORE::CString MakeComparisonText( const CORE::CString& entryKey, const SDiffSide& left, const SDiffSide& right, const CORE::CString& sameText );

    /** Whether content reads as text: no NUL byte and no control characters but tab and line ends in its first bytes */
    static bool IsText( const CORE::CDynamicBuffer& content );

    static CORE::CString GetColumnTitle( EColumn column );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class SRow
    {
        public:

        CORE::CString servicePath;
        CORE::CString entryKey;
        CORE::CString cells[ COLUMN_COUNT ];
        Int64 baseRevision;
        bool publishing;

        SRow( void );
    };
    typedef GUCEF::vector< SRow > TRowVector;

    CChangesPanelForm( const CChangesPanelForm& src );
    CChangesPanelForm& operator=( const CChangesPanelForm& src );

    void OnControllerChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ShowRows( void );
    void ShowState( void );
    void ShowConfirmBar( bool shown );

    private:

    CWorkbenchChangesController* m_controller;
    TRowVector m_rows;
    CORE::CString m_selectedPath;
    CORE::CString m_selectedEntry;
    CORE::CString m_diffText;
    CORE::CString m_outcome;
    bool m_confirming;
    bool m_confirmWholeAsset;
    CORE::CString m_confirmPath;
    CORE::CString m_confirmEntry;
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

#endif /* ASSETWORKBENCHLIB_CCHANGESPANELFORM_H ? */

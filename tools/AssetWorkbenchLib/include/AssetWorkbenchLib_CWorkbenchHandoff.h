/*
 *  AssetWorkbenchLib: the handoff of an asset to a mode when the asset is not ready for it (not imported, its original gone)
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHANDOFF_H
#define ASSETWORKBENCHLIB_CWORKBENCHHANDOFF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CSTOREITEMOPENLOOKUP_H
#include "AssetWorkbenchLib_CStoreItemOpenLookup.h"
#define ASSETWORKBENCHLIB_CSTOREITEMOPENLOOKUP_H
#endif /* ASSETWORKBENCHLIB_CSTOREITEMOPENLOOKUP_H ? */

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

/**
 *  Hands an asset to a mode (Photobooth, Animator, Rigging, the Catalog) when it may not be ready for it:
 *
 *  - an item of an online store: the item is looked up in the library (CStoreItemOpenLookup, without waiting). An item that is there opens and
 *    the mode is shown. One that is not asks "<item> is not in the primary store. Import it and continue in <mode>?" with Import and continue
 *    (the download into the library with its ingest and conversion; the mode is shown at once with "Importing <item>: n %" as an activity, and
 *    the item opens in it when the import ended), Open in Import and Conversion (the item selected there) and Cancel;
 *  - a VFS path: a file that is there opens and the mode is shown. One that is not there (its original is gone and it has no converted file) asks
 *    "<asset> has no converted file and its original is not kept. Download the original again and convert?" with Reprocess and continue (the
 *    reprocessing of the pack as a job of the service; the asset opens in the mode as soon as it is there again) and Cancel.
 *
 *  A continuation that waits is an operation of the activity service: its cancel drops it. Update() is called every frame by the shell.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchHandoff : public CORE::CObserver
{
    public:

    enum EQuestion
    {
        QUESTION_NONE = 0       ,
        QUESTION_NOT_IMPORTED   ,   /**< an item of an online store that is not in the primary store */
        QUESTION_ORIGINAL_GONE      /**< an asset without its file and without a converted file */
    };
    typedef enum EQuestion TQuestion;

    enum EAnswer
    {
        ANSWER_CONTINUE = 0     ,   /**< Import and continue, Reprocess and continue */
        ANSWER_SHOW_IMPORT      ,   /**< Open in Import and Conversion */
        ANSWER_CANCEL
    };
    typedef enum EAnswer TAnswer;

    enum EWait
    {
        WAIT_NONE = 0           ,
        WAIT_LOOKUP             ,   /**< the library is asked whether it has the item */
        WAIT_IMPORT             ,   /**< the import of the item runs */
        WAIT_FILE                   /**< the reprocessing runs: the file of the asset is waited for */
    };
    typedef enum EWait TWait;

    explicit CWorkbenchHandoff( CWorkbenchShell& shell );

    virtual ~CWorkbenchHandoff() GUCEF_VIRTUAL_OVERRIDE;

    /** An item of an online store to the mode; false when there is no store service or the arguments are empty */
    bool HandOffStoreItem( const CORE::CString& modeId, const CORE::CString& storeId, const CORE::CString& itemId, const CORE::CString& itemTitle );

    /** A VFS path (or a file of the disk) to the mode: opened and shown, or the question of a file that is gone; 'packId' is the pack of a reprocessing (empty: the pack selected in Import and Conversion) */
    bool HandOff( const CORE::CString& modeId, const CORE::CString& path, const CORE::CString& packId = CORE::CString::Empty );

    /** Whether the asset of the path is not there to open: no file in the VFS and none of the disk */
    static bool IsOriginalGone( const CORE::CString& path );

    TQuestion GetQuestion( void ) const;

    /** The text of the question that is asked, empty when none is */
    const CORE::CString& GetQuestionText( void ) const;

    /** Answers the question that is asked, as its buttons do; false when none is asked */
    bool Answer( TAnswer answer );

    TWait GetWait( void ) const;

    /** "Importing <item>: 61 %" while an import is waited for; empty when nothing is waited for */
    const CORE::CString& GetProgressText( void ) const;

    /** Why the last handoff did not end in the mode, empty when it did */
    const CORE::CString& GetProblem( void ) const;

    const CORE::CString& GetModeId( void ) const;

    /** The dialog of the questions, NULL before the first one */
    GUI::CMessageBoxForm* GetDialog( void ) const;

    /** Drops what is waited for and closes the question */
    void Cancel( void );

    /** Follows the lookup, the import or the reprocessing; the shell calls it every frame */
    void Update( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchHandoff > TEventCallback;

    CWorkbenchHandoff( void );
    CWorkbenchHandoff( const CWorkbenchHandoff& src );
    CWorkbenchHandoff& operator=( const CWorkbenchHandoff& src );

    bool Ask( TQuestion question );
    bool ShowMode( void );
    bool OpenItemInMode( void );
    void BeginWait( TWait wait, const CORE::CString& label );
    void EndWait( const CORE::CString& problem );
    void UpdateImport( void );
    void UpdateFile( void );
    CORE::CString GetModeTitle( void ) const;
    void OnDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    private:

    CWorkbenchShell& m_shell;
    GUI::CMessageBoxForm* m_dialog;
    CStoreItemOpenLookup m_lookup;
    TQuestion m_question;
    CORE::CString m_questionText;
    TWait m_wait;
    CORE::CString m_modeId;
    CORE::CString m_storeId;
    CORE::CString m_itemId;
    CORE::CString m_itemTitle;
    CORE::CString m_path;
    CORE::CString m_packId;
    CORE::CString m_progressText;
    CORE::CString m_problem;
    UInt32 m_activityId;            /**< the operation of the activity service of what is waited for, 0 for none */
    UInt64 m_lastCheckMs;
    bool m_sawImportJob;            /**< a job of the item was seen while the import is waited for */
    UInt32 m_lookupsAfterImport;    /**< the lookups of the item after its jobs ended (the ingest registers the pack a moment later) */
    bool m_answering;               /**< Answer() runs: the dialog closing is not an answer of its own */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHHANDOFF_H ? */

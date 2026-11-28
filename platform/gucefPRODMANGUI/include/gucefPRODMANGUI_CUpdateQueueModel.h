/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H
#define GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CITRANSFERQUEUEMODEL_H
#include "gucefGUI_CITransferQueueModel.h"
#define GUCEF_GUI_CITRANSFERQUEUEMODEL_H
#endif /* GUCEF_GUI_CITRANSFERQUEUEMODEL_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#include "gucefPRODMANGUI_CProductManagerActionSink.h"
#define GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The queue of installs and updates of a CProductManager as the model of the CTransferQueueForm of gucefGUI: one entry per
 *  product that is installing, updating, repairing, waiting for its turn or paused, and one per product whose work has ended
 *  (done, failed, cancelled) until the player removes it. It has no visual of its own.
 *
 *  The state of an entry follows the status of the product:
 *
 *  | status of the product                          | entry                                              |
 *  | queued                                         | Queued                                             |
 *  | downloading                                    | Running                                            |
 *  | verifying, applying                            | Finishing, with the word of the phase              |
 *  | repairing                                      | Running, with the word "Repairing"                 |
 *  | paused with a transfer started or known        | Paused                                             |
 *  | unavailable (no source) while an entry exists  | Queued, "Waiting for a source", the retry time     |
 *  | failed                                         | Failed with the reason                             |
 *  | the work ended, the product ready or running   | Done                                               |
 *
 *  The actions map to the calls of the product manager, through the action sink (CIProductActionSink; the one over the
 *  manager of the model unless the application gives its own): Pause to Pause(), Resume to Resume(), Retry to Retry() (to
 *  Resume() for an entry the player cancelled), Cancel to Pause() and the entry becomes Cancelled (the manager has no cancel:
 *  a pause stops the work and keeps what was fetched, the player can Retry it), Open folder to the OpenFolder() of the sink
 *  with the install folder of the product (the sink of the manager shows it in the file manager of the system, also when
 *  the model has no manager), Remove takes an entry that has ended out of the list (a failure the player
 *  removed does not come back until the product fails again). An action is offered when the status of the product offers it:
 *  no Pause for a product that is applying, which cannot be stopped.
 *
 *  Threading: the model is for the thread of the GUI, which is the pulse of the product manager. The status comes from a
 *  CProductManager (SetProductManager(): ProductStatusChangedEvent brings the status of one product, ProductListChangedEvent
 *  all of them) or from the application (SetStatuses(), UpdateStatus()); GetEntries() and IsActionAvailable() only read what the
 *  model holds and never call the manager. EntriesChangedEvent is raised when an entry changed.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CUpdateQueueModel : public GUI::CITransferQueueModel
{
    public:

    CUpdateQueueModel( void );

    virtual ~CUpdateQueueModel() GUCEF_VIRTUAL_OVERRIDE;

    /** Follows the manager (not owned, NULL for none): every status of it is read at once and the events keep the entries up to date */
    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    /** Where the actions go; NULL (the default) is the sink over the manager of the model. Not owned */
    void SetActionSink( CIProductActionSink* sink );

    CIProductActionSink* GetActionSink( void ) const;

    /** Takes the statuses of all products as they are now; the entries that are not in the list go */
    void SetStatuses( const PRODMAN::CProductStatus::TVector& statuses );

    /** Takes the status of one product; true when an entry changed, came or went */
    bool UpdateStatus( const PRODMAN::CProductStatus& status );

    /** Takes the entry of a product away whatever its state (the product left the catalogue) */
    bool RemoveProduct( const CORE::CString& productId );

    UInt32 GetEntryCount( void ) const;

    /** Whether the product has an entry */
    bool HasEntry( const CORE::CString& productId ) const;

    /** The folder that "Open folder" opens for a product, when the application knows another than the install folder the manager records; empty takes it away */
    void SetProductFolder( const CORE::CString& productId, const CORE::CString& folder );

    // CITransferQueueModel
    virtual void GetEntries( TEntryVector& entries ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool PerformAction( const CORE::CString& entryId, ETransferAction action ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsActionAvailable( const TEntry& entry, ETransferAction action ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The destruction of the manager: the model lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CUpdateQueueModel > TEventCallback;

    /** What the model keeps of one product (internal record) */
    struct SRow
    {
        PRODMAN::CProductStatus status;
        ETransferState state;
        CORE::CString stateText;
        CORE::CString message;
        CORE::CString kind;
        CORE::CString folder;
        bool ended;
        bool cancelled;

        SRow( void );
    };
    typedef GUCEF::vector< SRow > TRowVector;

    void OnProductStatusChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool ApplyStatus( const PRODMAN::CProductStatus& status );
    void Classify( SRow& row, bool active ) const;
    Int32 FindRow( const CORE::CString& productId ) const;
    void BuildEntry( const SRow& row, TEntry& entry ) const;
    void RefreshFolder( SRow& row ) const;
    CIProductActionSink* GetEffectiveSink( void );
    void NotifyChanged( void );

    CUpdateQueueModel( const CUpdateQueueModel& src );              /**< not implemented */
    CUpdateQueueModel& operator=( const CUpdateQueueModel& src );   /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    CIProductActionSink* m_sink;
    CProductManagerActionSink m_managerSink;
    TRowVector m_rows;
    CORE::CString::StringSet m_dismissed;
    CORE::CString::StringMap m_folders;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CUPDATEQUEUEMODEL_H ? */

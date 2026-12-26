/*
 *  AssetWorkbenchLib: converting one model of a pack for Ogre as a job of the asset store service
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H
#define ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_GUI_CACTIVITYSERVICE_H
#include "gucefGUI_CActivityService.h"
#define GUCEF_GUI_CACTIVITYSERVICE_H
#endif /* GUCEF_GUI_CACTIVITYSERVICE_H ? */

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

/**
 *  Converts a model that is in a pack of a store for Ogre: the operation convert_file of the asset store service for the path of the model in the
 *  VFS of the service (a member of an archive file of the pack included), which is a job of the service. A service that is not in this process
 *  runs the job on its own computer, and the job is on the jobs page like every job of the service. The conversion is an operation of the activity
 *  service while it is under way. When the job ended, ConversionEndedEvent follows with the path of the model, and GetOutcome() says how it ended and,
 *  when it failed, what the job says.
 *
 *  Nothing here waits: the start of a job of a service that is not in process is a future that Update() takes, the end comes with the events of the service.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchModelConversion : public CORE::CObservingNotifier
{
    public:

    /** TCloneableString with the path of the model of the client: its conversion ended, GetOutcome() says how */
    static const CORE::CEvent ConversionEndedEvent;

    static void RegisterEvents( void );

    enum EPhase
    {
        PHASE_NONE = 0      ,   /**< nothing is known of a conversion of the model */
        PHASE_STARTING      ,   /**< the service was asked to start the job, or the model waits for the one that is under way */
        PHASE_RUNNING       ,   /**< the job is there and not over */
        PHASE_DONE          ,   /**< the job ended well */
        PHASE_FAILED            /**< it was refused, failed or was cancelled: the message says why */
    };
    typedef enum EPhase TPhase;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SOutcome
    {
        public:

        TPhase phase;
        CORE::CString jobId;
        CORE::CString message;      /**< why it failed, in words; the result of the job when it went well */

        SOutcome( void );
    };

    /** The activity service shows a conversion as an operation (not owned, NULL for none) */
    explicit CWorkbenchModelConversion( GUI::CActivityService* activity );

    virtual ~CWorkbenchModelConversion() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Asks the service to convert one model; 'servicePath' is its path in the VFS of the service, 'clientPath' what this side calls it (the key of the
     *  events and of GetOutcome()). Every model starts at once: the service lets the jobs of one pack wait for each other (its jobs page says "waiting for pack"),
     *  so the conversions of two models of one pack never write the same folders at the same time. False when there is a conversion of the model under way
     */
    bool Begin( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& clientPath, const CORE::CString& servicePath );

    /** The cook target of the window, for what the activity says of a conversion; "ogre" when it was not set */
    void SetCookTarget( const CORE::CString& cookTarget );

    /** Takes the answers of a service that is not in process: call it between two frames */
    void Update( void );

    bool IsBusy( const CORE::CString& clientPath ) const;

    /** How the last conversion of the model stands; PHASE_NONE when there was none */
    SOutcome GetOutcome( const CORE::CString& clientPath ) const;

    /** Forgets what is known of the last conversion of the model */
    void Forget( const CORE::CString& clientPath );

    /** How many conversions were asked for, to see that a double click starts one job and not more */
    UInt32 GetStartCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchModelConversion > TEventCallback;

    class SConversion
    {
        public:

        SOutcome outcome;
        CORE::CString servicePath;
        CORE::CFutureResult startFuture;
        bool waitingForStart;
        UInt32 activityId;

        SConversion( void );
    };
    typedef GUCEF::map< CORE::CString, SConversion > TConversionMap;

    CWorkbenchModelConversion( const CWorkbenchModelConversion& src );
    CWorkbenchModelConversion& operator=( const CWorkbenchModelConversion& src );

    void OnJobChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The job got an id: it is followed, and what the service said of it before is taken */
    void TakeJobId( const CORE::CString& clientPath, const CORE::CString& jobId );

    void TakeJobState( const CORE::CString& clientPath, const ASSETSTORE::CAssetJobEntry& job );

    void Finish( const CORE::CString& clientPath, SConversion& conversion, TPhase phase, const CORE::CString& message );

    /** Sends the request of a model to the service now */
    void StartNow( const CORE::CString& clientPath );

    private:

    GUI::CActivityService* m_activity;
    ASSETSTORE::CIAssetStoreService* m_service;
    TConversionMap m_conversions;
    GUCEF::map< CORE::CString, ASSETSTORE::CAssetJobEntry > m_endedJobs;     /**< jobs that ended before their id was taken, by id */
    UInt32 m_commandCounter;
    UInt32 m_startCount;
    CORE::CString m_cookTarget;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHMODELCONVERSION_H ? */

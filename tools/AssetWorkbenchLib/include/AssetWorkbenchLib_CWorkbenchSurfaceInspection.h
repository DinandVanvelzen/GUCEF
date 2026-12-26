/*
 *  AssetWorkbenchLib: the inspection of the surface of a model and of its reduced result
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#define ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#include "AssetWorkbenchLib_CModelPartImportance.h"
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#include "AssetWorkbenchLib_CSurfaceInspectionJob.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H
#include "AssetWorkbenchLib_CSurfaceInspectionSubject.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#include "AssetWorkbenchLib_CSurfaceInspectionView.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#include "AssetConverterLib_CSurfaceComparison.h"
#define ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#endif /* ASSETCONVERTERLIB_CSURFACECOMPARISON_H ? */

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

namespace GUI { class CGUIContext; class CWidget; }

namespace ASSETWORKBENCH {

class CSurfaceInspectionForm;
class CWorkbenchJobRegistry;
class CWorkbenchShell;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Shows a model and the result of its conversion beside each other, with their materials or painted with a property of their surface
 *  (CSurfacePainter): Edit, Inspect surface..., the "surface" command, the button of the reduction and those of a pack item.
 *
 *  - The subject is the model that is shown, with the reduced model of CWorkbenchReduction or the converted model of the pack item that has it
 *    as its source.
 *  - Everything is read and painted on a thread of the pool. What was read is kept, so that another view needs no file.
 *  - LookFrom() puts the camera where the comparison of a bake looks from, with its field of view.
 *  - SetPartImportance() changes the item of the pack project, as an edit that can be undone; the next build applies it.
 *
 *  Meanwhile the model of the workbench is not drawn. It comes back when the form closes, and another asset that is shown ends the
 *  inspection. The shell owns it, calls Update() and OnCameraMoved(), and Shutdown() before the stage goes. Use it on the thread of the interface.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSurfaceInspection : public CORE::CObservingNotifier
{
    public:

    explicit CWorkbenchSurfaceInspection( CWorkbenchShell& shell );
    virtual ~CWorkbenchSurfaceInspection() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form over the 3D view; 'cacheFolder' is the cache of the workbench */
    bool Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder );
    void SetJobRegistry( CWorkbenchJobRegistry* registry );
    void Shutdown( void );
    /** Puts the form back where it was made: before the modes of the workbench go */
    void MoveHome( void );
    /** Per frame; 'top' is the room the tool bar of the view takes */
    void Update( Int32 top );
    /** Before the camera of the stage is set: the models stay side by side as the camera sees them */
    void OnCameraMoved( const COrbitController& controller );
    /** The views were unloaded or the model in them changed: what is inspected is read again when the form is open */
    void OnModelChanged( void );

    /** The views were unloaded: another file is to be shown */
    void OnViewUnloaded( void );

    bool IsBusy( void ) const;
    /** Whether models of the inspection are in the stage */
    bool IsActive( void ) const;
    bool IsFormShown( void ) const;
    CSurfaceInspectionForm* GetForm( void ) const;
    const CSurfaceInspectionView& GetStageModels( void ) const;

    /** Opens the form for the model that is shown */
    bool OpenForm( CORE::CString& problem );
    void CloseForm( void );

    /** Inspects this subject as soon as its source is the asset that is shown; the form opens then in this view */
    void OpenWhenShown( const CSurfaceInspectionSubject& subject, CSurfacePainter::EView view );

    const CSurfaceInspectionSubject& GetSubject( void ) const;

    /** Shows the view; IsBusy() until it is there */
    bool SetView( CSurfacePainter::EView view, CORE::CString& problem );
    CSurfacePainter::EView GetView( void ) const;
    void SetShown( CSurfaceInspectionView::EShown shown );

    /** The places the camera has: the distances, elevations and directions of the comparison of a bake */
    const ASSETCONVERTER::CSurfaceComparison::CSettings& GetPlaces( void ) const;
    /** By the indices of GetPlaces(); a distance of -1 frames the models from there */
    bool LookFrom( Int32 distance, UInt32 elevation, UInt32 direction, CORE::CString& problem );
    Int32 GetDistance( void ) const;
    UInt32 GetElevation( void ) const;
    UInt32 GetDirection( void ) const;

    /** What of the source can have an importance, with the one it has */
    const CModelPartImportance::TPartVector& GetParts( void ) const;
    /** The part that is shown bright in the view of the importance; -1 for none */
    bool PickPart( Int32 part, CORE::CString& problem );
    Int32 GetPickedPart( void ) const;
    /** Whether the subject is an item of the open project, which keeps the importance */
    bool CanSetParts( void ) const;
    bool SetPartImportance( CModelPartImportance::TPartKind kind, const CORE::CString& name, Float32 importance, CORE::CString& problem );
    bool RemovePartImportance( CModelPartImportance::TPartKind kind, const CORE::CString& name, CORE::CString& problem );

    /** The contact sheet of the comparison of the bake; empty when there is none */
    CORE::CString GetContactSheet( void ) const;
    /** Opens the contact sheet as a picture, which ends the inspection */
    bool ShowContactSheet( CORE::CString& problem );

    /** What was found, for people */
    CORE::CString GetReport( void ) const;
    /** What the bake of the result says; GUCEF_NULL without a result */
    const CSurfaceTransferReport* GetTransferReport( void ) const;
    /** What was found while painting the view that is shown; GUCEF_NULL when the side is not shown */
    const CSurfacePainter::CFacts* GetFacts( CSurfaceInspectionJob::ESide side ) const;
    const CORE::CString& GetProblem( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchSurfaceInspection > TEventCallback;

    CWorkbenchSurfaceInspection( const CWorkbenchSurfaceInspection& src );              /**< not implemented */
    CWorkbenchSurfaceInspection& operator=( const CWorkbenchSurfaceInspection& src );   /**< not implemented */

    void OnFormAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnJobFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProjectChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The model that is shown, with what is known of its conversion */
    bool MakeSubjectOfShown( CSurfaceInspectionSubject& subject, CORE::CString& problem ) const;
    bool Start( CORE::CString& problem );
    /** Takes the models out of the stage and shows that of the workbench */
    void Leave( void );
    void Forget( void );
    bool ShowSide( const CSurfaceInspectionJob& job, CSurfaceInspectionJob::ESide side );
    void HideShownModel( void );
    void ApplyCamera( void );
    void ReadParts( void );
    bool ChangeParts( const CModelPartImportance::TPartVector& parts, CORE::CString& problem );
    /** The folder of the cache for the files of this class, mounted; empty when it cannot be written */
    CORE::CString GetFileFolder( void );
    void RefreshForm( void );
    void FollowView( void );
    void Report( const CORE::CString& message, const CORE::CString& details );

    CWorkbenchShell& m_shell;
    CAssetLoader m_loader;
    CSurfaceInspectionView m_view;
    TAssetLoadJobPtr m_job;                     /**< under way */
    TAssetLoadJobPtr m_shownJob;                /**< made what is shown */
    TInspectedModelPtr m_models[ CSurfaceInspectionJob::SIDE_COUNT ];
    GUI::CWidget* m_host;
    CSurfaceInspectionForm* m_form;
    CORE::CString m_cacheFolder;
    CORE::CString m_fileFolder;
    CSurfaceInspectionSubject m_subject;
    CSurfaceInspectionSubject m_waiting;        /**< of OpenWhenShown(); without a source for none */
    CSurfacePainter::EView m_waitingPaint;
    CSurfacePainter::EView m_paint;
    ASSETCONVERTER::CSurfaceComparison::CSettings m_places;
    CModelPartImportance::TPartVector m_named;  /**< as the item has them */
    CModelPartImportance::TPartVector m_parts;
    Int32 m_pickedPart;
    Int32 m_distance;
    UInt32 m_elevation;
    UInt32 m_direction;
    CORE::CString m_problem;
    UInt32 m_loadSerial;                        /**< of the model of the workbench that is hidden */
    UInt32 m_fileSerial;
    UInt32 m_waitedFrames;              /**< since m_waiting was asked for and nothing is opened */
    Int32 m_top;
    bool m_isActive;
    bool m_isStale;                             /**< to be read again at the next Update() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H ? */

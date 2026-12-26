/*
 *  AssetWorkbenchLib: reducing the triangles of the model that is shown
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#include "gucefGUI_CFileSystemDialogForm.h"
#define GUCEF_GUI_CFILESYSTEMDIALOGFORM_H
#endif /* GUCEF_GUI_CFILESYSTEMDIALOGFORM_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H
#include "AssetWorkbenchLib_CMeshReductionForm.h"
#define ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H
#endif /* ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#define ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#endif /* ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#include "AssetWorkbenchLib_CSurfaceTransferReport.h"
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */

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

class CWorkbenchShell;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reduces the triangles of the model that is shown: Edit, Reduce triangles..., the "reduce" command and the tool mesh_reduce.
 *
 *  - Reduce() converts the source of the model with the "SimplifyMeshes" post-processor of the converter in a folder of the cache, on
 *    a thread of the pool, and shows the glTF that comes out in the place of the model, with the same camera. The textures go onto the
 *    reduced surface with the "TransferSurface" post-processor. The model itself is not written.
 *  - ShowReduced() switches between the two; the counts of both are those of the view.
 *  - SaveCopy() copies the reduced glTF with its textures into a new folder: a folder that exists is refused, so nothing is overwritten.
 *  - KeepForAsset() puts the reduction into the import settings of an asset of a store pack, in its working copy (published as a revision).
 *
 *  What was reduced is let go when another asset is shown, when the rig of the model is edited and when the form closes. The shell owns it,
 *  calls Update() every frame and Shutdown() before the stage goes. Use it on the thread of the interface.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchReduction : public CORE::CObservingNotifier
{
    public:

    explicit CWorkbenchReduction( CWorkbenchShell& shell );
    virtual ~CWorkbenchReduction() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form over the 3D view ('viewportHost'); 'cacheFolder' is the cache of the workbench */
    bool Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder );

    void SetJobRegistry( CWorkbenchJobRegistry* registry );

    void Shutdown( void );

    /** Puts the form back where it was made: before the modes of the workbench go */
    void MoveHome( void );

    /** Per frame; 'top' is the room the tool bar of the view takes */
    void Update( Int32 top );

    /** Ends the reduction or copy under way; what is shown stays */
    void CancelWork( void );

    /** A reduction or a copy is under way */
    bool IsBusy( void ) const;

    bool OpenForm( CORE::CString& problem );
    /** Closes the form; the original is shown and the reduction is let go */
    void CloseForm( void );
    bool IsFormShown( void ) const;
    CMeshReductionForm* GetForm( void ) const;

    /**
     *  The settings of a reduction from texts: the triangles that stay ("25%", "0.25", "4000") or empty, the largest deviation (a part of the
     *  size) or empty, and the foliage ("auto", "on", "off") or empty. False with the problem
     */
    static bool MakeSettings( const CORE::CString& target, const CORE::CString& deviation, const CORE::CString& foliage, CORE::CDataNode& settings, CORE::CString& problem );

    /**
     *  The settings of the textures of a reduction from texts: the method by its name in the settings, the side of the textures in texels, a
     *  power of two, and the side of a pixel at the nearest view in metres; what is empty follows from the model. False with the problem
     */
    static bool MakeTransferSettings( const CORE::CString& method, const CORE::CString& textureSize, const CORE::CString& pixelSize, CORE::CDataNode& settings, CORE::CString& problem );

    /** Starts the reduction of the model that is shown; IsBusy() until it is over, then HasResult() or GetProblem(). Without 'transfer' the
     *  textures follow from the model */
    bool Reduce( const CORE::CDataNode& settings, CORE::CString& problem );
    bool Reduce( const CORE::CDataNode& settings, const CORE::CDataNode& transfer, CORE::CString& problem );

    /** Whether there is a reduced model of what is shown */
    bool HasResult( void ) const;
    /** The VFS path of the reduced model, and the conversion that made it; empty without a result */
    const CORE::CString& GetResultFile( void ) const;
    const CPackAssetConverter::SRequest& GetResultRequest( void ) const;

    bool ShowReduced( bool reduced, CORE::CString& problem );
    bool IsReducedShown( void ) const;

    /** Whether ShowReduced() shows that model from memory, or from its cooked output, without reading and importing its source */
    bool IsReadAhead( bool reduced ) const;

    /** Copies the reduced model into a new folder within the folder of the disk; IsBusy() until it is over. GetSavedFile() is the glTF */
    bool SaveCopy( const CORE::CString& folder, CORE::CString& problem );
    bool ShowSaveDialog( CORE::CString& problem );
    /** The path of the disk of the copy that was saved last; empty for none */
    const CORE::CString& GetSavedFile( void ) const;
    /** The folder of the cache where copies go that name no folder */
    CORE::CString GetDefaultSaveFolder( void ) const;

    bool CanKeep( void ) const;
    bool KeepForAsset( CORE::CString& problem );

    UInt32 GetOriginalTriangles( void ) const;
    UInt32 GetReducedTriangles( void ) const;
    /** What the converter says of each mesh */
    const CORE::CString::StringVector& GetReductions( void ) const;
    /** What the bake of the textures of the result says; empty when it made none */
    const CSurfaceTransferReport& GetTransferReport( void ) const;
    /** Why the last reduction or copy failed; empty when it did not */
    const CORE::CString& GetProblem( void ) const;
    /** The counts, what each mesh lost and what is shown, for people */
    CORE::CString GetReport( void ) const;

    /** The views were unloaded or another file is to be shown: what is shown is no reduced model any more */
    void OnViewUnloaded( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchReduction > TEventCallback;

    void OnFormAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnJobFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFolderChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Whether the model that is shown can be reduced now */
    bool CanWork( CORE::CString& problem ) const;
    void Forget( void );

    /** The model as the thread of the pool read it; NULL when it did not */
    const ASSETCONVERTER::CAssetScene* GetScene( bool reduced ) const;
    void ReleaseMount( CPackAssetConverter::SRequest& request );
    void ReleaseSaveMount( void );
    void Report( bool ok, const CORE::CString& message, const CORE::CString& details );
    void RefreshForm( void );

    /** Puts the form over the 3D view, wherever the mode of the workbench has that */
    void FollowView( void );

    CWorkbenchReduction( const CWorkbenchReduction& src );
    CWorkbenchReduction& operator=( const CWorkbenchReduction& src );

    private:

    CWorkbenchShell& m_shell;
    CAssetLoader m_loader;
    TAssetLoadJobPtr m_job;
    TAssetLoadJobPtr m_resultJob;               /**< has the scene of the reduced model */
    TAssetLoadJobPtr m_originalJob;             /**< has the scene of the original, for every reduction of it */
    GUI::CGUIContext* m_context;
    GUI::CWidget* m_host;
    CMeshReductionForm* m_form;
    GUI::CFileSystemDialogForm* m_saveDialog;
    CORE::CString m_cacheFolder;
    CORE::CString m_path;                       /**< the model that is reduced, as the shell names it */
    CPackAssetConverter::SRequest m_pending;    /**< the conversion under way; no id: none */
    CPackAssetConverter::SRequest m_request;    /**< the conversion of the result; no id: none */
    CORE::CString m_mainFile;
    CORE::CString::StringVector m_reductions;
    CSurfaceTransferReport m_transferReport;
    CORE::CString m_problem;
    CORE::CString m_saveMount;
    CORE::CString m_saveFolder;
    CORE::CString m_savedFile;
    UInt32 m_originalTriangles;
    UInt32 m_reducedTriangles;
    UInt32 m_serial;
    Int32 m_top;
    bool m_showsReduced;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

/*
 *  AssetWorkbenchLib: the work of a rig edit session that runs on a thread of a pool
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

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H
#define ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#include "AssetWorkbenchLib_CIAssetLoadJob.h"
#define ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#endif /* ASSETWORKBENCHLIB_CIASSETLOADJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#define ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#endif /* ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#include "AssetConverterLib_SSkinWeightProblem.h"
#define ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#endif /* ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#include "AssetWorkbenchLib_CRigSurfaceProbe.h"
#define ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#endif /* ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#include "AssetWorkbenchLib_CRigEditHistory.h"
#define ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITHISTORY_H ? */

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
 *  What a rig edit session does on a thread of a pool, as a job of a CAssetLoader (with progress, a cancel and a place in the
 *  jobs list when it takes long):
 *
 *  - Load: imports the source with the importer that reads it, normalises it (CAssetNormaliser, as the converter does before
 *    its post-processors) and applies the rig edit document of the source to it (CRigEditHistory), or starts a new document
 *    whose base is the import. The session takes the history and the scene with TakeResult().
 *  - Cook: converts and cooks the source with the converter (CPackAssetConverter, the RigEdit post-processor applies the
 *    saved document), into the folder of the request; GetCookResult() says what it wrote.
 *  - Export: writes a document into the intermediate of an export folder, converts the source with it (the RigEdit
 *    post-processor applies it, the glTF exporter writes the rigged glTF with its textures) and copies the glTF, its buffer
 *    and its textures into a destination folder; GetExportedFiles() names them.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigEditSessionJob : public CIAssetLoadJob
{
    public:

    enum EKind
    {
        KIND_LOAD = 0   ,
        KIND_COOK       ,
        KIND_WEIGHTS    ,   /**< automatic skin weights for bones */
        KIND_EXPORT         /**< a rigged glTF of the model with the document, into a folder */
    };

    typedef GUCEF::vector< ASSETCONVERTER::CRigEditWeightSet > TWeightSetVector;
    typedef GUCEF::vector< CORE::CDataNode > TOperationVector;

    /** A load: the model at the VFS path, its path in its pack (what the document names), the VFS path of the document */
    CRigEditSessionJob( const CORE::CString& sourceVfsPath, const CORE::CString& assetPath, const CORE::CString& documentVfsPath );

    /** A cook, with a request whose folders were mounted (CPackAssetConverter::Mount()) */
    explicit CRigEditSessionJob( const CPackAssetConverter::SRequest& cookRequest );

    /**
     *  Automatic weights on a copy of the scene: for every submesh of a mesh the skin skins, new weights for the target bones in the
     *  region around them (ASSETCONVERTER::CSkinWeightSolver); a submesh that nothing skins yet gets weights for every joint of the
     *  skin. 'attach' is the joint the targets hang from (the blend band lies around it), empty for none
     */
    CRigEditSessionJob( const ASSETCONVERTER::CAssetScene& scene, Int32 skin, const CORE::CString::StringVector& targets, const CORE::CString& attach,
                        const ASSETCONVERTER::SSkinWeightProblem::SParameters& parameters );

    /** An export, with a request (no cook) whose folders were mounted, and a destination folder of the VFS that can be written */
    CRigEditSessionJob( const CPackAssetConverter::SRequest& exportRequest, const ASSETCONVERTER::CRigEditDocument& document, const CORE::CString& destinationVfsFolder );

    virtual ~CRigEditSessionJob();

    /** After an export: the files in the destination folder, relative to it; the glTF first */
    const CORE::CString::StringVector& GetExportedFiles( void ) const;
    const CORE::CString& GetExportFolder( void ) const;

    EKind GetKind( void ) const;

    virtual bool ReportsProgress( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** After a load: hands over the history and the applied scene (the caller owns them; NULL when the load failed or they were taken) */
    void TakeResult( CRigEditHistory*& history, ASSETCONVERTER::CAssetScene*& scene );

    /** After a load: hands over the surface of the model for the bone tools (the caller owns it; NULL when it could not be made) */
    CRigSurfaceProbe* TakeProbe( void );

    /** After automatic weights: a weight set and an autoWeights operation per solved submesh, and what was done in words */
    const TWeightSetVector& GetWeightSets( void ) const;
    const TOperationVector& GetWeightOperations( void ) const;
    const CORE::CString& GetWeightSummary( void ) const;

    /** The name of the importer that read the source, the SHA-256 of the source, whether the document was there */
    const CORE::CString& GetImporterName( void ) const;
    const CORE::CString& GetSourceSha256( void ) const;
    bool HasLoadedDocument( void ) const;

    const CPackAssetConverter::SRequest& GetCookRequest( void ) const;
    const CPackAssetConverter::SResult& GetCookResult( void ) const;

    private:

    bool Load( CAssetLoadControl& control );
    bool Cook( CAssetLoadControl& control );
    bool SolveWeights( CAssetLoadControl& control );
    bool Export( CAssetLoadControl& control );

    CRigEditSessionJob( const CRigEditSessionJob& src );
    CRigEditSessionJob& operator=( const CRigEditSessionJob& src );

    private:

    EKind m_kind;
    CORE::CString m_sourceVfsPath;
    CORE::CString m_assetPath;
    CORE::CString m_documentVfsPath;
    CORE::CString m_problem;
    CORE::CString m_importerName;
    CORE::CString m_sourceSha256;
    bool m_hadDocument;
    CRigEditHistory* m_history;
    ASSETCONVERTER::CAssetScene* m_scene;
    CPackAssetConverter::SRequest m_cookRequest;
    CPackAssetConverter::SResult m_cookResult;
    CRigSurfaceProbe* m_probe;
    ASSETCONVERTER::CAssetScene* m_weightScene;
    Int32 m_weightSkin;
    CORE::CString::StringVector m_weightTargets;
    CORE::CString m_weightAttach;
    ASSETCONVERTER::SSkinWeightProblem::SParameters m_weightParameters;
    TWeightSetVector m_weightSets;
    TOperationVector m_weightOperations;
    CORE::CString m_weightSummary;
    CORE::CDataNode m_exportDocument;
    CORE::CString m_exportFolder;
    CORE::CString::StringVector m_exportedFiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSIONJOB_H ? */

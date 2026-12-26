/*
 *  AssetWorkbenchLib: the conversion of a model with fewer triangles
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

#ifndef ASSETWORKBENCHLIB_CMESHREDUCTIONJOB_H
#define ASSETWORKBENCHLIB_CMESHREDUCTIONJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#include "AssetWorkbenchLib_CIAssetLoadJob.h"
#define ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#endif /* ASSETWORKBENCHLIB_CIASSETLOADJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#define ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#endif /* ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H ? */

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
 *  Work of CWorkbenchReduction on the thread pool of the loader: converts a model with the settings of the reduction into a glTF of a cache
 *  folder (CPackAssetConverter), or copies such a glTF with its files into another folder. The mounts are made before it starts.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CMeshReductionJob : public CIAssetLoadJob
{
    public:

    /** Reduces: 'request' has the settings of the reduction (SRequest::simplify); an empty converter is found by the file */
    explicit CMeshReductionJob( const CPackAssetConverter::SRequest& request );

    /** Copies the glTF of a request that was converted into a folder of the VFS that can be written */
    CMeshReductionJob( const CPackAssetConverter::SRequest& request, const CORE::CString& destinationVfsFolder );

    /** The saved rig edits of the model (a file of the VFS, empty for none): the reduced model has them, as every conversion of the model */
    void SetRigDocument( const CORE::CString& vfsPath );

    /**
     *  Also reads the reduced model for the stage of the cook target, and the original at 'originalVfsPath' (empty: not that one), so that
     *  showing either reads no file on the thread of the interface. For a backend that shows source models with CIStageModel::LoadBuilt()
     */
    void SetSceneReading( const CORE::CString& cookTarget, const CORE::CString& originalVfsPath );

    virtual ~CMeshReductionJob() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReportsProgress( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool IsCopy( void ) const;

    /** The conversion; its main file is the reduced model */
    const CPackAssetConverter::SResult& GetResult( void ) const;

    /** What SetSceneReading() asked for; NULL when it was not asked for or could not be read */
    const ASSETCONVERTER::CAssetScene* GetReducedScene( void ) const;
    const ASSETCONVERTER::CAssetScene* GetOriginalScene( void ) const;

    /** The files that were copied, relative to the folder, the model first */
    const CORE::CString::StringVector& GetCopiedFiles( void ) const;

    private:

    /** Puts the rig edits where the conversion looks for them, or takes those of an earlier conversion away */
    bool PlaceRigDocument( void );

    void ReadScenes( const CAssetLoadControl& control );

    CMeshReductionJob( const CMeshReductionJob& src );
    CMeshReductionJob& operator=( const CMeshReductionJob& src );

    CPackAssetConverter::SRequest m_request;
    CPackAssetConverter::SResult m_result;
    CORE::CString m_destination;
    CORE::CString m_rigDocument;
    CORE::CString m_cookTarget;             /**< of the scenes that are read; empty: none */
    CORE::CString m_originalPath;
    ASSETCONVERTER::CAssetScene m_reducedScene;
    ASSETCONVERTER::CAssetScene m_originalScene;
    bool m_hasReducedScene;
    bool m_hasOriginalScene;
    CORE::CString::StringVector m_copied;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMESHREDUCTIONJOB_H ? */

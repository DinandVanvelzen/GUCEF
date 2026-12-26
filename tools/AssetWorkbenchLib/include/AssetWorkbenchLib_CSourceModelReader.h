/*
 *  AssetWorkbenchLib: reads a model file into a scene of the converter, to be edited or shown without a conversion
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

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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

class CAssetLoadControl;
class CIWorkbenchStageBackend;

/*-------------------------------------------------------------------------*/

/**
 *  Reads a model file (a source or an intermediate) into a scene with the importers of the converter, without a conversion. The
 *  only files written are the pictures that are inside the model file, in a folder of this process (CSourceModelFolder): for the rig edit session, and for a stage whose engine does not load source formats itself, which shows
 *  the scene with CIStageModel::LoadBuilt(). A model view shows one mesh, so Read() gives a scene with one mesh of everything in it.
 *  The functions keep no state and may be called on any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSourceModelReader
{
    public:

    /** Whether a model file is shown with LoadBuilt() on the backend: a file that is no mesh of the engine, on a backend that imports no source formats */
    static bool IsNeeded( const CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath );

    /** What a view says of a model that is shown this way on the stage of a cook target */
    static CORE::CString GetSourceDescription( const CORE::CString& cookTarget );

    /**
     *  Imports the file with the importer that reads it (glTF with its own importer first) and normalises the scene (CAssetNormaliser).
     *  'packId' names the import in messages. 'control' may be NULL; it cancels, and gets the progress up to 0.8.
     */
    static bool Import( const CORE::CString& vfsPath, const CORE::CString& packId, CAssetLoadControl* control, ASSETCONVERTER::CAssetScene& scene, CORE::CString& importerName, CORE::CString& problem );

    /** The name of the importer that Import() reads the file with; false with the reason when there is none */
    static bool FindImporterName( const CORE::CString& vfsPath, CORE::CString& importerName, CORE::CString& problem );

    /** Imports the file and makes one mesh of it, for the cooker of the target; false with the reason, also when that cooker is not loaded */
    static bool Read( const CORE::CString& vfsPath, const CORE::CString& cookTarget, CAssetLoadControl* control, ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem );

    /**
     *  Makes one mesh on one node of all meshes the nodes show, at the places they have at rest; with groups of levels of
     *  detail one mesh per level, whose nodes are the one group of the scene afterwards. The morph targets go. With a skin the mesh is skinned by the skin that most vertices use: the vertices of other skins move
     *  with the same joints, and a mesh without a skin moves with the joint above its node. Static geometry is merged by material.
     */
    static void MakeOneMesh( ASSETCONVERTER::CAssetScene& scene );

    private:

    CSourceModelReader( void );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

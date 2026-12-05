/*
 *  AssetConverterLib: the authored replacements of parts of an asset in the intermediate of a pack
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

#ifndef ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#define ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  What people or tools replace of an asset, as files beside its intermediate. Every conversion reads them, whichever way
 *  it is started (CAuthoredInputFiles::GetDefaultPlacements()). With "<stem>" the path of the asset in the intermediate
 *  without its extension:
 *
 *  - "<stem>.replace/<name>.glb": a mesh that takes the place of what the importer of the source makes of the asset. The
 *    file named as the asset is, else the only one. Rig edits and the other post-processors run on it.
 *  - "<stem>.replace/<name>.png" (or ".ktx2"): a picture that takes the place of the texture of that name: the name of
 *    the texture, or of the file it is made from, with or without the content hash of a baked file. The picture is used
 *    as it is: the operations of the texture are not applied to it.
 *  - "<stem>.material-params.json": { "materials": [ { "name": "...", ... } ] }: per entry the members of
 *    CAssetMaterial::Serialize() that are to change: "baseColorFactor", "metallicFactor", "roughnessFactor",
 *    "emissiveFactor", "emissiveStrength", "alphaMode", "alphaCutoff", "doubleSided" and "unlit". An entry without a
 *    name, or named "*", is for every material.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAuthoredReplacements
{
    public:

    static const CORE::CString FolderSuffix;            /**< ".replace" */
    static const CORE::CString MeshSuffix;              /**< ".glb" */
    static const CORE::CString MaterialParamsSuffix;    /**< ".material-params.json" */

    /** The VFS path of the replacement mesh of the asset; false when there is none, or with a problem when it cannot be told which */
    static bool FindMesh( const CORE::CString& intermediateDir, const CORE::CString& assetPath, CORE::CString& vfsPath, CORE::CString& problem );

    /** Applies the material parameters and the replacement textures to the scene; the files used become its dependencies */
    static void Apply( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report );

    private:

    CAuthoredReplacements( void );
    ~CAuthoredReplacements();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H ? */

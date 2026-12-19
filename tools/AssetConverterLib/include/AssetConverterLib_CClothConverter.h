/*
 *  AssetConverterLib: the cloth of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#define ASSETCONVERTERLIB_CCLOTHCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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

/**
 *  Converts the cloth of a scene (CAssetCloth) into the definition the solver runs (ANIMATION::CClothDefinition) and the file
 *  form of that definition ("<name>.gupcloth.<codec>": the data node document of CClothDefinition::Serialize(), written by the
 *  data store codec that the last extension names, see CDataFileCodec).
 *
 *  The simulation mesh, the pattern, the tethers, the render mapping, the weight maps and the parameters are carried as they are.
 *  The skinning of the simulation vertices names its joints: the bones of the definition are the nodes of the skin that the cloth
 *  refers to, in the order in which the simulation vertices first use them, and the joint indices of the cloth are replaced by
 *  indices into that list. The render mesh is named (the mesh of the scene and its submeshes). A collider node of the cloth
 *  gives its colliders: a box, sphere or capsule becomes a collider in the frame of the bone with the name of the node (the
 *  height of a capsule of the scene includes its caps, the one of the definition is the cylinder between them).
 *
 *  Refused by name, with the reason in the report: a cloth that is not valid (CAssetCloth::IsValid()), a skinning that refers to
 *  a skin or a joint the scene does not have, a render mesh, submesh or collider node that the scene does not have. Left out
 *  with a warning that names the collider: a collider that is a cylinder, convex or triangle mesh shape (the solver collides with
 *  boxes, spheres and capsules), and a collider that is a trigger (it has no physical response).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CClothConverter
{
    public:

    /** The kind extension of the file form, without the dot: the file is "<name>.gupcloth.<codec>" */
    static const char* const FileExtension;

    /** Fills 'definition' from cloth 'index' of the scene; false with the reason in 'report' (subject: the name of the cloth) */
    static bool ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CClothDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The same for a cloth that is not in a scene: 'scene' is the scene whose skins, meshes and nodes the cloth refers to, NULL when the cloth refers to none */
    static bool ToDefinition( const CAssetCloth& cloth, const CAssetScene* scene, ANIMATION::CClothDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The bytes of the file 'fileName' of 'definition', appended to 'bytes': the codec of the file is the one of its last extension; false (with the reason in the report) for a codec that is not registered */
    static bool ToFile( const ANIMATION::CClothDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCLOTHCONVERTER_H ? */

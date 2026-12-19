/*
 *  AssetConverterLib: the groom of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CHAIRCONVERTER_H
#define ASSETCONVERTERLIB_CHAIRCONVERTER_H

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

#ifndef GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#include "gucefANIMATION_CHairStrandsDefinition.h"
#define GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#endif /* GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H ? */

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
 *  Converts the groom of a scene (CAssetGroom) into the definition the runtime draws (ANIMATION::CHairStrandsDefinition) and the
 *  file form of that definition ("<name>.guphair.<codec>": the data node document of CHairStrandsDefinition::Serialize(), written
 *  by the data store codec that the last extension names, see CDataFileCodec).
 *
 *  The strands, points, widths, colours, root UVs, guide flags and the binding (triangle, barycentric coordinates, joints and
 *  weights) of every group are carried as they are, the simulation and interpolation settings of a group as data. The joints of
 *  the binding name their nodes: the bones of the definition are the nodes of the skin of the groom, in the order in which the
 *  strands first use them. The mesh, node, materials and baked texture of the groom are named.
 *
 *  A level of detail that draws strands becomes a level of the definition with its fractions: 'curveDecimation' of the strands
 *  stays and 'vertexDecimation' of the points of every strand (the definition derives the strands and points of a level from them,
 *  see CHairStrandsDefinition). A level that draws cards or meshes is a mesh of the scene, not strand data: it is not part of the
 *  hair file and the report names it with a warning.
 *
 *  Refused by name, with the reason in the report: a groom that is not valid (CAssetGroom::IsValid()), binding data without a bind
 *  mesh or a skin, a skin, joint, mesh, node, material or texture that the scene does not have.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CHairConverter
{
    public:

    /** The kind extension of the file form, without the dot: the file is "<name>.guphair.<codec>" */
    static const char* const FileExtension;

    /** Fills 'definition' from groom 'index' of the scene; false with the reason in 'report' (subject: the name of the groom) */
    static bool ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CHairStrandsDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The same for a groom that is not in a scene: 'scene' is the scene whose skins, meshes, nodes, materials and textures the groom refers to, NULL when the groom refers to none */
    static bool ToDefinition( const CAssetGroom& groom, const CAssetScene* scene, ANIMATION::CHairStrandsDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The bytes of the file 'fileName' of 'definition', appended to 'bytes': the codec of the file is the one of its last extension; false (with the reason in the report) for a codec that is not registered */
    static bool ToFile( const ANIMATION::CHairStrandsDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CHAIRCONVERTER_H ? */

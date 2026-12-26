/*
 *  assetpluginUNREAL: imports the hair cards, helmet meshes, hair materials and baked textures of a groom into the intermediate scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H
#include "assetpluginUNREAL_CUnrealGroomReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parts of a groom that are not strands, for a groom that CUnrealGroomConverter::AddGroom() added to the scene:
 *  - AddMeshes(): the StaticMeshes of HairGroupsCards and HairGroupsMeshes (the cards and helmet meshes of the levels of
 *    detail) are read from the pack, converted with their materials and set in CAssetGroomLod::groupMeshes of the level and
 *    group their source names. A source whose level lies beyond the level table of the groom (the table of group 0), whose
 *    own level of that group has another geometry type, or whose mesh is not in the pack, is not imported and is reported by
 *    name. With a binding every vertex of a mesh is bound like a strand root (CHairRootBinder, with the template transfer
 *    when a source submesh is given): the submesh gets the skin influences of the surface point it was bound on (8 per
 *    vertex), its positions, normals and tangents are carried by the frame of the root triangle with a template, and the
 *    mesh nodes get the skin.
 *  - AddMaterials(): the material of each group (the entry of HairGroupsMaterials its slot names) goes through
 *    CUnrealMaterialImporter; the index is set in the extras of the group ("materialIndex").
 *  - AddTextures(): the baked groom texture is converted and set as CAssetGroom::bakedTexture, the highlights mask is
 *    converted and its index is set in the extras of the groom ("highlightsMaskTexture").
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealGroomMeshImporter
{
    public:

    /** The skinned submesh the meshes are bound to; 'mesh' -1: the meshes are not bound */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SBinding
    {
        public:

        Int32 mesh;
        Int32 subMesh;
        Int32 skin;
        const ASSETCONVERTER::CAssetSubMesh* source;       /**< the submesh of the template, NULL: none */

        SBinding( void );
    };

    /** @return the number of group and level slots that received a mesh */
    static UInt32 AddMeshes( const CUnrealGroomReader& groom                       ,
                             Int32 groomIndex                                      ,
                             const SBinding& binding                               ,
                             const CUnrealObjectPathResolver& resolver             ,
                             CIUnrealOodleProvider* provider                       ,
                             ASSETCONVERTER::CAssetScene& scene                    ,
                             ASSETCONVERTER::CConversionReport& report             );

    static void AddMaterials( Int32 groomIndex                                     ,
                              const CUnrealObjectPathResolver& resolver            ,
                              ASSETCONVERTER::CAssetScene& scene                   ,
                              ASSETCONVERTER::CConversionReport& report            );

    /** An empty path leaves the texture out; 'folder' is where the image files are written */
    static void AddTextures( Int32 groomIndex                                      ,
                             const CORE::CString& bakedTexture                     ,
                             const CORE::CString& highlightsMask                   ,
                             const CUnrealObjectPathResolver& resolver             ,
                             CIUnrealOodleProvider* provider                       ,
                             const CORE::CString& folder                           ,
                             ASSETCONVERTER::CAssetScene& scene                    ,
                             ASSETCONVERTER::CConversionReport& report             );

    private:
    CUnrealGroomMeshImporter( void );   /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H ? */

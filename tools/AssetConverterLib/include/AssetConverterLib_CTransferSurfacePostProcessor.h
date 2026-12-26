/*
 *  AssetConverterLib: a post-processor that bakes the look of the source meshes onto the reduced ones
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

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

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
 *  Gives the meshes that a reduction left one texture set for all materials of a kind, baked from the meshes as they were before
 *  (CAssetScene::surfaceTransferSource). It runs behind "SimplifyMeshes", for the assets whose effective settings have "TransferSurface".
 *
 *  Submeshes get a common texture set when their materials work in the same way: opaque or cut out, one or two sided, lit or not, and with
 *  the same extensions. Blended surfaces, the cards of foliage and materials that a bake cannot carry (a graph, clear coat, sheen,
 *  transmission and the like) stay as they are, with a line in the report.
 *
 *  A new layout gives important parts more texels (CSurfaceImportance), and the size of the textures grows and shrinks with them when it follows from the view.
 *
 *  It makes the texture coordinates (LIGHTBAKE::CUvChartPacker), the tangents that the bake uses, a material with factors of 1 and the
 *  pictures, as PNG files beside the pictures that an importer takes out of a file ("embedded" in the intermediate folder). The tangents
 *  stay in the mesh, so a cooker uses the same ones.
 *
 *  A mesh whose reduction moved the vertices has no texture coordinates (CSurfaceTransferSource::SetNeedsLayout()) and always gets a new layout. When that fails for
 *  any of its materials, it is reduced again from its source, in the way that keeps its layout and textures. A mesh that was not reduced loses the triangles that no
 *  view shows with a new layout, as a reduction leaves them out.
 *
 *  Then it compares the result with the source (CSurfaceComparison): the values go to the report and, as JSON beside a contact sheet, to
 *  the same folder. The source meshes are gone afterwards.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTransferSurfacePostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "TransferSurface" */
    static const CORE::CString ExtrasName;  /**< "transferredSurfaces": the member of the extras of the sidecar with an entry per texture set */

    CTransferSurfacePostProcessor( void );

    virtual ~CTransferSurfacePostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Transfers the surfaces of all meshes of the scene and clears the source meshes.
     *  @param folder the VFS folder for the pictures; it is made
     *  @param assetName names the textures and materials
     *  @return the number of meshes with new textures
     */
    static UInt32 TransferScene( CAssetScene& scene, const CSurfaceTransferSettings& settings, const CORE::CString& folder, const CORE::CString& assetName, CConversionReport& report );

    /** Why a submesh keeps its textures whatever the settings ask for; empty when it can be baked */
    static CORE::CString GetReasonToLeave( const CAssetScene& scene, const CAssetSubMesh& subMesh );

    /**
     *  Whether a mesh can do without its texture coordinates before the bake: all of its submeshes can be baked and have normals, no lightmap uses a set, nothing
     *  addresses its vertices by number, and the surface is small enough for a texture of its own
     */
    static bool CanReplaceLayout( const CAssetScene& scene, UInt32 mesh );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

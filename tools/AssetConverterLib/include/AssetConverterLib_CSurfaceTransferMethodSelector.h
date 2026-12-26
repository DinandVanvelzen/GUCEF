/*
 *  AssetConverterLib: chooses how the surface of a mesh goes onto the mesh that is left of it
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CAssetMesh;

/**
 *  Chooses the method of a surface transfer whose settings leave it open ("auto"), from what a reduction did to a mesh:
 *  - leave: the texture coordinates repeat the texture and the surface is larger than MaxTilingSurface. A texture for all of it would be too large;
 *  - keep: LeastTrianglePart of the triangles are left, no seam was crossed, there is one material, the islands use LeastCover of the texture, and the
 *    normals are within MaxNormalAngle degrees of those of the source for LeastNormalPart of the surface;
 *  - rebake: only the normals are too far off, and the layout neither overlaps nor repeats;
 *  - pack: only the number of materials is too high, and the layouts do not repeat;
 *  - newLayout: otherwise.
 *  A mesh without textures that was not reduced is kept, as there is nothing to bake.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceTransferMethodSelector
{
    public:

    static const Float32 MaxTilingSurface;      /**< 150 square metres */
    static const Float32 LeastTrianglePart;     /**< 0.3 */
    static const Float32 LeastCover;            /**< 0.5 */
    static const Float32 MaxNormalAngle;        /**< 8 degrees */
    static const Float32 LeastNormalPart;       /**< 0.95 */
    static const Float32 MaxCrossedPart;        /**< 0.01: less of the surface over a seam is taken for the error of the measurement */

    /** What the choice depends on */
    class ASSETCONVERTERLIB_PUBLIC_CPP CMeasures
    {
        public:

        Float32 surface;            /**< of the reduced mesh in square metres */
        bool isTiling;              /**< texture coordinates are outside 0 to 1 */
        bool hasOverlaps;           /**< parts of the surface share texels */
        bool hasTextures;
        bool isReduced;
        Float32 trianglePart;       /**< what is left of the triangles, 0 to 1 */
        Float32 crossedPart;        /**< the part of the surface that has other texture coordinates than the source has there */
        UInt32 materials;           /**< that could share a texture set */
        Float32 cover;              /**< the part of the textures that the islands use, 0 to 1 */
        Float32 normalPart;         /**< the part of the surface whose normals are within MaxNormalAngle of those of the source */

        /** Those of a mesh that is as its source, with one material and a full texture */
        CMeasures( void );
    };

    /** @param reason what decided, for a report: "2 materials" */
    static CSurfaceTransferSettings::TMethod Select( const CMeasures& measures, CORE::CString& reason );

    /**
     *  Measures everything but the surface in metres, the textures and the materials, which need the scene.
     *  @param source the mesh as it was
     *  @param reduced what is left of it
     *  @param uvSets per submesh of both meshes, by its material, the set of the texture coordinates: 'sourceSets' and 'reducedSets'
     *  @param maxDistance how far the surfaces are apart at most, as a part of the largest side of the mesh
     */
    static void Measure( const CAssetMesh& source, const GUCEF::vector< UInt32 >& sourceSets, const CAssetMesh& reduced, const GUCEF::vector< UInt32 >& reducedSets, Float32 maxDistance, CMeasures& measures );

    private:

    CSurfaceTransferMethodSelector( void );
    ~CSurfaceTransferMethodSelector();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H ? */

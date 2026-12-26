/*
 *  AssetConverterLib: makes the cluster cards of a tree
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

#ifndef ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#define ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#include "AssetConverterLib_CFoliageLevelSettings.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H ? */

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

class CAssetScene;
class CConversionReport;

/**
 *  Makes a level of detail of a tree from cluster cards. A cluster card is new geometry: a plane with a tight outline that shows a group of
 *  leaves as they look from the front of the plane, in a texture that is baked for it. No card of the tree is used again.
 *
 *  - The cards of the foliage are grouped by their place and the way they face.
 *  - The silhouette of a group is measured by rays from directions all over the upper half. Its plane is the one whose own silhouette is most like those from the
 *    directions of a camera above. A group whose leaves face too many ways for one plane is split into two by the way they face, and their planes cross.
 *  - The outline of a plane is the convex hull of what it shows, with a limited number of corners and never smaller.
 *  - All planes share one atlas with one density: colour with opacity, normal, and roughness with metalness. The opacity is the part of a texel that the leaves
 *    cover, scaled so that an alpha test keeps the covered area.
 *  - The vertices have the mean normals of the leaves around them, not those of the plane, and the normal texture has the rest: planes that cross are lit alike.
 *  - The planes at the outside of the tree come first in the triangles, so that they hide the ones behind them.
 *  - The parts that are no foliage, such as the trunk, are reduced as a surface and keep their material.
 *
 *  The same input gives the same bytes, with one thread and with many.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CFoliageClusterBuilder
{
    public:

    typedef GUCEF::vector< bool > TBoolVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static const Float32 AlphaCutoff;           /**< of the atlas: 0.5 */

    /** The level that was made */
    class ASSETCONVERTERLIB_PUBLIC_CPP CResult
    {
        public:

        CAssetMesh mesh;                        /**< the first submesh has the cards and no material yet; the others are the trunk with the materials of the source */
        IMAGE::TPixelMapPtr colour;             /**< RGBA in sRGB with the opacity */
        IMAGE::TPixelMapPtr normal;             /**< RGB, green up, for the tangents of the mesh */
        IMAGE::TPixelMapPtr surface;            /**< RGB: G roughness, B metalness */
        UInt32 sourceTriangles;
        UInt32 clusters;                        /**< the groups of leaves */
        UInt32 planes;
        UInt32 cardTriangles;                   /**< without the trunk */
        Float32 texelsPerUnit;

        CResult( void );
    };

    /**
     *  Finds the foliage of a mesh.
     *  @param isFoliage per submesh whether it is made of cards of foliage
     *  @return whether the mesh is that of a tree: it stands still, has foliage and is large enough
     */
    static bool FindFoliage( const CAssetScene& scene, const CAssetMesh& mesh, Float32 minRadius, TBoolVector& isFoliage );

    /**
     *  Makes the level.
     *  @param mesh the tree with its full detail; its materials are those of the scene
     *  @param isFoliage as FindFoliage() gives it
     *  @param threadCount at most, with the calling one; 0 for one per logical processor
     *  @return false, with the reason, when it cannot be made
     */
    static bool Build( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, const CFoliageLevelSettings& settings, CResult& result,
                       CConversionReport& report, CORE::CString& problem, UInt32 threadCount = 0 );

    /**
     *  Finds the cards that no direction from 'lowestElevation' degrees above the horizon reaches. The rays pass the holes of the textures.
     *  @param unseen per submesh the triangles of those cards; empty for a submesh without
     *  @return their number
     */
    static UInt32 FindUnseen( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, Float32 lowestElevation,
                              GUCEF::vector< TBoolVector >& unseen, CConversionReport& report );

    private:

    CFoliageClusterBuilder( void );
    ~CFoliageClusterBuilder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H ? */

/*
 *  AssetConverterLib: bakes the surface of a mesh into textures for another mesh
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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
class CMaterialSurfaceSampler;
class CSurfaceTransferCage;
class CSurfaceTransferShape;

/**
 *  Bakes what a source mesh shows into textures for a target mesh that has texture coordinates and tangents.
 *
 *  Every texel has samplesPerSide * samplesPerSide samples. A sample looks for the source along the direction of the cage, outwards and
 *  inwards, and takes the hit that is nearest to the target and faces the same way; the back of a two sided source is turned around.
 *  - The search ends half way to the other side of the target, inwards and outwards, so the two sides of a sheet, and parts that face each
 *    other, do not take the surface of the other.
 *  - A place of a cut-out surface whose opacity is below the cutoff lets the ray through. A sample that finds nothing else is transparent.
 *  - Skinned: a hit needs a joint, with a quarter of its weight or more, that is at most two steps in the skeleton from one of the target.
 *  - Without a hit the closest point of a triangle that fits is taken, and the sample counts as missed.
 *
 *  Normals are turned into the frame that the pixel shader uses (CSurfaceTransferSettings::ETangentFrame) with the inverse of its matrix, as
 *  the interpolated tangent and normal are not at right angles; with TANGENTFRAME_AUTO there is a normal map for each frame. They are averaged in that frame, so the curve of the target is no
 *  roughness; the length of their average goes into the roughness (IMAGE::CNormalVariance). Roughness is averaged as the square of alpha, colours in linear light.
 *  Occlusion is what 64 rays of a fifth of the size of the mesh find, at half the resolution, and no more than the occlusion textures of the source leave.
 *
 *  CSurfaceTuner multiplies the colours, by the strengths of the settings. An edge or a crease is what rays of 1.5 % of the size of the mesh find just below and just above the surface, so
 *  it also shows where the islands of the layout end.
 *
 *  Texels that no sample covers get the values of the nearest covered one. The same input gives the same bytes, with one thread and with many.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceTransferBaker
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< bool > TBoolVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< TBoolVector > TTrianglesVector;

    /** A further texture that is carried over as data: per submesh of the source its map (CMaterialSurfaceSampler::AddDataMap()). Without a picture it is 0 there */
    class ASSETCONVERTERLIB_PUBLIC_CPP CMask
    {
        public:

        GUCEF::vector< CMaterialSurfaceSampler::CMap > maps;
    };
    typedef GUCEF::vector< CMask > TMaskVector;

    /** What is baked */
    class ASSETCONVERTERLIB_PUBLIC_CPP CInput
    {
        public:

        const CMaterialSurfaceSampler* source;      /**< the surfaces, with their mesh */
        const CAssetMesh* target;                   /**< with normals, tangents and texture coordinates. Its submeshes share the textures */
        TUInt32Vector uvSets;                       /**< per submesh of the target the set of its texture coordinates, the first one without a value */
        bool isSameTriangles;                       /**< true: the source has the triangles of the target with the same numbers and corners, and a point takes the surface of the same point: nothing is searched */
        TTrianglesVector hiddenTriangles;           /**< per submesh of the source per triangle whether the target has none for it, as no view shows it (CHiddenTriangleFinder); empty for none */
        const CAssetMesh* occluders;                /**< a mesh that takes light away besides the source; GUCEF_NULL for none */
        TBoolVector isOccluder;                     /**< per submesh of it whether it does; empty for all */
        TInt32Vector jointParents;                  /**< per joint of both meshes the joint above it in the skeleton, -1 for none; empty: joints do not count */
        TMaskVector masks;
        MATH::TFloat32Vector3D up;                  /**< the height of a point is its product with this, for the tuning */
        Float32 lowestHeight;                       /**< of the whole model; the two heights are the same: the target is the model */
        Float32 highestHeight;
        UInt32 side;                                /**< of the textures in texels */
        UInt32 threadCount;                         /**< at most, with the calling one; 0 for one per logical processor */

        CInput( void );
    };

    /** The textures, and the values of those that would have the same one everywhere */
    class ASSETCONVERTERLIB_PUBLIC_CPP CResult
    {
        public:

        IMAGE::TPixelMapPtr colour;                 /**< sRGB; RGBA when the source is not opaque. Without data when it is even */
        IMAGE::TPixelMapPtr normal;                 /**< RGB, green up; without data when it is flat. For the frame of the settings, the interpolated one with TANGENTFRAME_AUTO */
        IMAGE::TPixelMapPtr normalisedNormal;       /**< with TANGENTFRAME_AUTO that for the normalised frame, without data when 'normal' is */
        IMAGE::TPixelMapPtr surface;                /**< R occlusion, G roughness, B metalness; without data when all three are even */
        IMAGE::TPixelMapPtr emission;               /**< sRGB, scaled by emissionFactor; without data when it is even */
        IMAGE::TPixelMapPtr missed;                 /**< grey: the part of the samples of each texel that found nothing along their ray; without data when all did */
        GUCEF::vector< IMAGE::TPixelMapPtr > masks; /**< in the order of the input: RGB, or RGBA when the fourth channel is used. Also when it is even */
        Float32 colourFactor[ 4 ];                  /**< what multiplies the texture, or the even value without one; linear */
        Float32 roughnessFactor;
        Float32 metalnessFactor;
        Float32 emissionFactor[ 3 ];
        bool hasOcclusion;                          /**< whether the occlusion in 'surface' is not 1 everywhere */
        UInt32 coveredTexels;
        Float32 missedPart;                         /**< the part of the samples, 0 to 1, that found nothing along their ray */
        Float32 largestDeviation;                   /**< as of CSurfaceTransferCage, in units of the mesh */
        Float32 partBeyond;                         /**< as of CSurfaceTransferCage */

        CResult( void );
    };

    static const UInt32 OcclusionRays = 64;
    static const Float32 OcclusionReach;            /**< the length of the rays as a part of the largest side of the target */
    static const Float32 CurvatureReach;            /**< the same for the rays that find edges and creases, which are at least 4 texels long */

    /** @return false, with the reason, when the meshes cannot be used: no triangles, no normals, tangents or texture coordinates */
    static bool Bake( const CInput& input, const CSurfaceTransferSettings& settings, CResult& result, CORE::CString& problem );

    private:

    CSurfaceTransferBaker( void );
    ~CSurfaceTransferBaker();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H ? */

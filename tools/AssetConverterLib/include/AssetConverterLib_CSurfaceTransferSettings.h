/*
 *  AssetConverterLib: how the surface of a source mesh goes onto a reduced one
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#include "AssetConverterLib_CSurfaceComparison.h"
#define ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#endif /* ASSETCONVERTERLIB_CSURFACECOMPARISON_H ? */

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
 *  How the surface of a mesh, with its textures, goes onto the mesh that is left of it after a reduction. As settings ("TransferSurface" in the rules,
 *  the presets and the overrides of a pack):
 *
 *      "TransferSurface": { "method": "auto", "quality": 1.5, "seenFrom": { "lowestElevation": 15 }, "maps": [ "colour", "normal" ] }
 *
 *  - method: what happens to the texture layout, see EMethod.
 *  - textureSize: the side of the textures in texels, a power of two; 0 takes it from the surface of the model and the view of the project.
 *  - quality: the texels per pixel at the nearest view, for a textureSize of 0.
 *  - samplesPerSide: the rays per side of a texel.
 *  - maxDistance: how far the rays reach on both sides of the reduced surface, as a part of the largest side of the mesh.
 *  - seenFrom: the lowest elevation above the horizon, in degrees, that the model is looked at from (lowestElevation, 15) and that light comes
 *    from (lowestLight, 15). What neither reaches is not needed: the reduction and a new layout leave those triangles out of a mesh that nothing moves (CHiddenTriangleFinder) unless
 *    removeHidden is false, and the reduction keeps the outlines that are seen from there (CSilhouetteFinder) unless keepOutlines is false.
 *  - maps: the textures that are made: "colour" (with the opacity), "normal", "roughness", "metalness", "occlusion", "emission".
 *  - masks: the names of further textures of the materials that are carried over as data: those of CAssetMaterial::masks, or a texture that the
 *    source material has under that name (CSourceMaterial::textures) as a path.
 *  - colourOcclusion, heightGradient, curvature: how strongly occlusion, a gradient over the height and edges go into the colour (CSurfaceTuner), 0 for not at all.
 *    Unlit materials keep their colours.
 *  - pixelSizeAtNearest: the side of a pixel at the nearest view in metres, on a surface that faces the camera, for a textureSize of 0. A pack project gives
 *    its view here; without one the size comes from the textures of the source.
 *  - comparison: how the result is compared with the source (CSurfaceComparison): enabled (true), distances, elevations, maxDifference,
 *    maxLocalDifference, maxAddedFlicker.
 *  - tangentFrame: "auto", "interpolated" or "normalised", see ETangentFrame. A normal map is only right for a renderer with the frame it was
 *    baked for. "auto" bakes one for each frame, and the cooker of the engine takes its own (CIAssetCooker::UsesNormalisedTangentFrame()):
 *    an intermediate is right for every engine then. A pack project cooks a bake for one engine and sets the frame of that one.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceTransferSettings
{
    public:

    /** What happens to the texture layout and the textures */
    enum EMethod
    {
        METHOD_AUTO = 0,        /**< "auto": the best of the others for the item */
        METHOD_LEAVE,           /**< "leave": layout, textures and materials stay as they are, for tiling surfaces and what a bake cannot carry */
        METHOD_KEEP,            /**< "keep": the layout stays, the textures are only resampled */
        METHOD_REBAKE,          /**< "rebake": the layout stays, the textures are baked from the source */
        METHOD_PACK,            /**< "pack": the islands of several materials move into one layout */
        METHOD_NEWLAYOUT        /**< "newLayout": a new layout, and textures baked from the source */
    };
    typedef enum EMethod TMethod;

    /** The textures, as bits */
    enum EMap
    {
        MAP_COLOUR = 1,
        MAP_NORMAL = 2,
        MAP_ROUGHNESS = 4,
        MAP_METALNESS = 8,
        MAP_OCCLUSION = 16,
        MAP_EMISSION = 32,
        MAP_ALL = 63
    };

    /** The frame that the pixel shader of the renderer turns a normal map with */
    enum ETangentFrame
    {
        TANGENTFRAME_INTERPOLATED = 0,  /**< normal, tangent and bitangent as they are interpolated, as MikkTSpace defines it */
        TANGENTFRAME_NORMALISED,        /**< normal and tangent are normalised per pixel, the bitangent is their normalised cross product times the sign */
        TANGENTFRAME_AUTO               /**< a normal map for each of the two */
    };
    typedef enum ETangentFrame TTangentFrame;

    TMethod m_method;
    UInt32 m_textureSize;
    Float32 m_quality;
    UInt32 m_samplesPerSide;
    Float32 m_maxDistance;
    Float32 m_lowestElevation;
    Float32 m_lowestLight;
    bool m_removesHidden;
    bool m_keepsOutlines;
    UInt32 m_maps;                            /**< bits of EMap */
    CORE::CString::StringVector m_masks;
    Float32 m_colourOcclusion;
    Float32 m_heightGradient;
    Float32 m_curvature;
    TTangentFrame m_tangentFrame;
    Float32 m_pixelSizeAtNearest;             /**< metres, 0 when it is not known */
    bool m_compares;                          /**< whether the result is compared with the source */
    CSurfaceComparison::CSettings m_comparison;

    CSurfaceTransferSettings( void );

    ~CSurfaceTransferSettings();

    bool HasMap( EMap map ) const;

    /** The lowest elevation that a side of the model is needed for: that of the eye or that of the light */
    Float32 GetLowestView( void ) const;

    void Serialize( CORE::CDataNode& node ) const;

    /** Reads what the node has over the values there are; false, with the problem, for a value that is not allowed */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    /** "auto", "interpolated" or "normalised" */
    static CORE::CString TangentFrameToString( TTangentFrame frame );

    /** False, with 'frame' unchanged, for another text */
    static bool StringToTangentFrame( const CORE::CString& text, TTangentFrame& frame );

    /** The names of the methods in the settings and in reports */
    static CORE::CString MethodToString( TMethod method );

    /** False, with 'method' unchanged, for another text */
    static bool StringToMethod( const CORE::CString& text, TMethod& method );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

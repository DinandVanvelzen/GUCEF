/*
 *  assetpluginUNREAL: Reads the layer surfaces of a landscape material: textures, tints and tiling per layer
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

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
 *  Finds what every layer of a landscape material looks like, without evaluating the material: the LandscapeLayerBlend
 *  node that feeds the base colour gives the layers, their order and blend types; for every layer input the walk follows
 *  the expressions back (at most 32 deep) to the texture sample, and collects the tint that Multiply expressions with
 *  constants or parameters apply, the channel the link takes, and the tiling of the coordinates. The blend nodes that feed
 *  Normal, Roughness and AmbientOcclusion give those inputs, matched by layer name.
 *
 *  The tiling is the number of texture repeats per landscape quad. Coordinates that depend on the world position are
 *  converted with 100 centimetres per quad and noted; coordinates that are not understood tile 1/8 and are noted. A layer
 *  whose inputs cannot be found keeps no textures and is noted by name.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeMaterialReader
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLayerSurface
    {
        public:

        CORE::CString layerName;
        CORE::CString blendType;                /**< without the LB_ prefix: WeightBlend, AlphaBlend, HeightBlend */
        CORE::CString baseColorTexture;         /**< object path, empty when none */
        UInt32 baseColorChannels;               /**< bit mask of the channels the link takes: 1 R, 2 G, 4 B, 8 A; 0: all */
        Float32 tint[ 3 ];                      /**< the constants the base colour is multiplied with, 1 when none */
        CORE::CString normalTexture;
        CORE::CString roughnessTexture;
        UInt32 roughnessChannel;                /**< 0 R, 1 G, 2 B, 3 A */
        Float32 roughnessValue;                 /**< -1 when the roughness comes from a texture or is not found */
        CORE::CString occlusionTexture;
        UInt32 occlusionChannel;
        Float32 uvPerQuad[ 2 ];                 /**< texture repeats per quad of the landscape */
        Float32 rotation;                       /**< degrees */
        Float32 pan[ 2 ];                       /**< MappingPanU and MappingPanV of the layer coordinates: an offset of the texture coordinates (texture repeats), 0 without a pan. The graph evaluator does not apply it: it is the offset of the terrain layer */
        Float32 addPan[ 2 ];                    /**< constants that the graph adds to the layer coordinates (texture repeats): a graph evaluation includes them, a texture that is sampled as it is needs them as offset */
        Int32 blendNode;                        /**< export index of the layer blend node in the material graph, -1 when the blend is not a node of that graph (a material function) */
        UInt32 layerIndex;                      /**< index of the layer in the Layers of the blend node */
        bool heightConnected;                   /**< whether Layers[layerIndex].HeightInput has a link */
        Float32 heightConstant;                 /**< ConstHeightInput, the height of the layer when HeightInput has no link (0 when the property is not stored) */

        SLayerSurface( void );
    };

    typedef GUCEF::vector< SLayerSurface > TLayerSurfaceVector;

    /**
     *  An entry of a LandscapeGrassOutput node: the grass type, the name the node gives its input, and where the weight of
     *  the grass comes from: the input "GrassTypes[<entry>].Input" of the expression 'node', or the layer whose LandscapeLayerSample
     *  feeds the input directly ('layer' not empty)
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SGrassOutput
    {
        public:

        CORE::CString grassType;                /**< object path */
        CORE::CString input;
        Int32 node;                             /**< export index of the LandscapeGrassOutput expression */
        UInt32 entry;                           /**< index in its GrassTypes */
        bool isConnected;                       /**< whether the input has a link */
        CORE::CString layer;                    /**< the layer name when the input is a plain LandscapeLayerSample, else empty */

        SGrassOutput( void );
    };

    typedef GUCEF::vector< SGrassOutput > TGrassOutputVector;

    /** Resolves the material or material instance and reads its layers; false with 'error' when there is no layer blend */
    static bool Read( const CUnrealObjectPathResolver& resolver                 ,
                      const CORE::CString& materialPath                         ,
                      TLayerSurfaceVector& layers                               ,
                      CORE::CString::StringVector& notes                        ,
                      CORE::CString& error                                      ,
                      TGrassOutputVector* grassOutputs = GUCEF_NULL             );

    /** The walk over the graph and the parameters of a resolved material */
    static bool ReadGraph( const CUnrealResolvedMaterial& material              ,
                           TLayerSurfaceVector& layers                          ,
                           CORE::CString::StringVector& notes                   ,
                           CORE::CString& error                                 ,
                           TGrassOutputVector* grassOutputs = GUCEF_NULL        );

    private:

    CUnrealLandscapeMaterialReader( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H ? */

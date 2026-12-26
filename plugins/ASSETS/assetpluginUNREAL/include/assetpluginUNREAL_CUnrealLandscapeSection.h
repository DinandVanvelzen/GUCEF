/*
 *  assetpluginUNREAL: What one package holds of one landscape: the components with their heights and layer weights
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What the package of a landscape actor (a Landscape of a level, or a LandscapeStreamingProxy of an external actor package)
 *  holds of one landscape, in the axes and centimetres of Unreal. All proxies of one landscape carry the same landscape guid.
 *
 *  A component covers (componentSizeQuads + 1) x (componentSizeQuads + 1) vertices; its first vertex is the global vertex
 *  (sectionBaseX, sectionBaseY) of the landscape grid. The heights are the 16 bit samples of the heightmap (height in landscape
 *  units = (sample - 32768) / 128, times the Z scale of the actor); a layer weight is 0..255. Both are row major, row 0 first,
 *  with the duplicated edges of the subsections removed. The root transform is that of the actor: the landscape origin.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeSection
{
    public:

    /** The weight of one layer over the vertices of a component */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLayerWeights
    {
        public:

        CORE::CString layerInfoPath;        /**< the object path of the layer info as the allocation names it; empty for none */
        GUCEF::vector< UInt8 > weights;     /**< (componentSizeQuads + 1)^2 */

        SLayerWeights( void );
    };
    typedef GUCEF::vector< SLayerWeights > TLayerWeightsVector;

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SComponent
    {
        public:

        Int32 sectionBaseX;                 /**< quads */
        Int32 sectionBaseY;
        UInt32 componentSizeQuads;
        UInt32 subsectionSizeQuads;
        UInt32 numSubsections;
        GUCEF::vector< UInt16 > heights;    /**< (componentSizeQuads + 1)^2 */
        TLayerWeightsVector layers;
        bool hasOverrideMaterial;

        SComponent( void );
    };
    typedef GUCEF::vector< SComponent > TComponentVector;

    CORE::CString landscapeGuid;            /**< in the text form of the engine */
    bool isProxy;                           /**< a LandscapeStreamingProxy or LandscapeProxy, not the Landscape itself */
    CORE::CString actorName;
    Float64 rootLocation[ 3 ];              /**< centimetres */
    Float64 rootRotation[ 4 ];              /**< quaternion x, y, z, w */
    Float64 rootScale[ 3 ];
    Int32 sectionOffset[ 2 ];               /**< quads, of a proxy */
    CORE::CString materialPath;             /**< the landscape material, empty for none */
    bool castShadows;                       /**< CastShadow and bCastDynamicShadow of the actor (true when not saved) */
    Float32 lod0ScreenSize;                 /**< LOD0ScreenSize of the actor; 0: not saved, the engine default */
    Float32 lod0Distribution;               /**< LOD0DistributionSetting; 0: not saved */
    Float32 lodDistribution;                /**< LODDistributionSetting; 0: not saved */
    UInt32 editLayerCount;                  /**< the edit layers of the actor; their content is not composited */
    CORE::CString::StringVector runtimeVirtualTextures;     /**< the object paths of the RuntimeVirtualTextures property of the actor: the virtual textures the landscape renders into */
    TComponentVector components;
    CORE::CString::StringVector notes;      /**< what was left out or approximated while reading */

    CUnrealLandscapeSection( void );

    void Clear( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H ? */

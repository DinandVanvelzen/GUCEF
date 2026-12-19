/*
 *  the baked lighting of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a LightingDataAsset of Unity (class 1120) holds about the baked lighting of a scene, in plain members: the
 *  lightmaps, which renderer uses which lightmap with which scale and offset, how the lights bake and the ambient
 *  probe. CUnityLightingDataReader fills it by the names of the fields; a field that the version of the editor does
 *  not have stays at its default.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityLightingData
{
    public:

    /** Lightmaps with a lightmap index of at least this value are not lightmapped (65534 and 65535 mean none) */
    static const Int32 FirstInvalidLightmapIndex = 65534;

    /** One lightmap: the textures of a page */
    class SLightmap
    {
        public:
        CUnityReference lightmap;           /**< m_Lightmap: the colour (EXR, HDR) */
        CUnityReference dirLightmap;        /**< m_DirLightmap: the combined directional map (null without) */
        CUnityReference shadowMask;         /**< m_ShadowMask: the light occlusion per channel (null without) */
        SLightmap( void );
    };

    /** One lightmapped renderer: the entry of m_LightmappedRendererData with the identifiers of m_LightmappedRendererDataIDs */
    class SRenderer
    {
        public:
        Int64 targetObject;                 /**< the file ID of the renderer in the scene */
        Int64 targetPrefab;                 /**< the file ID of the prefab instance that holds it; 0 when none */
        Int32 lightmapIndex;                /**< the lightmap; FirstInvalidLightmapIndex and above: none */
        Int32 lightmapIndexDynamic;
        Float32 lightmapST[ 4 ];            /**< scale xy and offset zw in Unity uv space */
        Float32 lightmapSTDynamic[ 4 ];
        SRenderer( void );
    };

    /** One light of the scene and what the bake made of it: the entries of m_Lights and m_LightBakingOutputs */
    class SLight
    {
        public:
        Int64 targetObject;                 /**< the file ID of the light in the scene */
        Int64 targetPrefab;
        Int32 probeOcclusionLightIndex;
        Int32 occlusionMaskChannel;         /**< the shadow mask channel of the light; -1: none */
        Int32 lightmapBakeType;             /**< 4 realtime, 1 mixed, 2 baked */
        Int32 mixedLightingMode;            /**< 0 indirect only, 1 subtractive, 2 shadowmask */
        bool isBaked;
        SLight( void );
    };

    typedef GUCEF::vector< SLightmap > TLightmapVector;
    typedef GUCEF::vector< SRenderer > TRendererVector;
    typedef GUCEF::vector< SLight > TLightVector;

    TLightmapVector lightmaps;
    TRendererVector renderers;
    TLightVector lights;
    Int32 lightmapsMode;                    /**< 0 non-directional, 1 combined directional */
    bool hasAmbientProbe;
    Float32 bakedAmbientProbe[ 27 ];        /**< m_BakedAmbientProbeInLinear: red 0..8, green 9..17, blue 18..26 */
    CUnityReference lightProbes;            /**< the LightProbes object (a file ID of the same file) */
    GUCEF::vector< CUnityReference > bakedReflectionProbeCubemaps;
    GUCEF::vector< Int64 > bakedReflectionProbeObjects;     /**< per cubemap the file ID of the ReflectionProbe component in the scene */
    GUCEF::vector< Int64 > bakedReflectionProbePrefabs;     /**< per cubemap the file ID of the prefab instance; 0 when none */
    CORE::CDataNode notes;                  /**< what the file has that is reported and not converted (Enlighten data) */

    CUnityLightingData( void );

    /** The number of renderers with a lightmap */
    UInt32 GetLightmappedRendererCount( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H ? */

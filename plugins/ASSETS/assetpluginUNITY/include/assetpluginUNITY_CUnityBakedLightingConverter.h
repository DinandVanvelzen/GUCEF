/*
 *  the conversion of the baked lighting of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBAKEDLIGHTINGCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBAKEDLIGHTINGCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H
#include "assetpluginUNITY_CUnityLightingData.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H
#include "assetpluginUNITY_CUnityLightProbes.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  Converts the baked lighting of a Unity scene (the LightingDataAsset and its LightProbes, read by
 *  CUnityLightingDataReader) into the baked lighting of the intermediate (CAssetBakedLighting):
 *
 *  - a page per lightmap (linear, combined directional when the lighting mode is 1 and the lightmap has a direction map) and a
 *    shadow mask page per lightmap that has one; the files are those the caller resolved for the textures;
 *  - a binding per renderer with a lightmap: the node of the renderer, the page, the scale and offset of the lightmap in
 *    the uv space of the intermediate (v flipped: scale xy stays, offset z stays, offset w becomes 1 - scale y - offset w),
 *    uv set 1 (Unity's second uv channel), the shadow mask page and the channel of every mixed light behind it;
 *  - the light probes as a tetrahedra field in the axes of Unity ("unity"), the ambient probe into the environment, and the
 *    baking mode and shadow mask channel of every light that the LightingData names.
 *
 *  - the baked reflection probes: the cube of every probe component that the lighting data names is linked to the reflection probe
 *    of the scene at the node of that component (made by CUnityReflectionProbeReader, with the box and the blending); the cubes that
 *    no probe of the scene takes are counted in 'notConverted'.
 *
 *  The textures themselves are not converted here: a page and a probe name the file of the texture of the package.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBakedLightingConverter
{
    public:

    typedef GUCEF::map< Int64, Int32 > TObjectNodeMap;

    /**
     *  Adds the baked lighting to the scene. 'objectNodes' maps the file ID of a scene object (renderer, light) to its node;
     *  'lightmapFiles', 'directionFiles' and 'shadowMaskFiles' hold per lightmap the VFS path of the texture, empty for none;
     *  'cubemapFiles' holds per baked reflection probe of the lighting data the VFS path of its cube (EXR), empty for none.
     *  Findings go in 'notes' (a renderer that is not in the scene, probes that are inconsistent); false when nothing could be
     *  converted because the lighting data is inconsistent
     */
    static bool AddScene( const CUnityLightingData& lighting, const CUnityLightProbes& probes, const TObjectNodeMap& objectNodes,
                          const CORE::CString::StringVector& lightmapFiles, const CORE::CString::StringVector& directionFiles,
                          const CORE::CString::StringVector& shadowMaskFiles, const CORE::CString::StringVector& cubemapFiles,
                          ASSETCONVERTER::CAssetScene& scene, CORE::CString::StringVector& notes );

    /** The scale and offset of Unity's uv space (v up) as scale and offset of the uv space of the intermediate (v down) */
    static void FlipScaleOffset( const Float32 unity[ 4 ], Float32 intermediate[ 4 ] );

    private:

    CUnityBakedLightingConverter( void );
    ~CUnityBakedLightingConverter();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBAKEDLIGHTINGCONVERTER_H ? */

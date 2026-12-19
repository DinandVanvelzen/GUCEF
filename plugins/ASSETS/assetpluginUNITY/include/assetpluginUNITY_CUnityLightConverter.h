/*
 *  converts the Light component of a Unity scene, with the additional light data of the render pipeline, into a light of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#include "assetpluginUNITY_CUnityPostProcessConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHT_H
#include "AssetConverterLib_CAssetLight.h"
#define ASSETCONVERTERLIB_CASSETLIGHT_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHT_H ? */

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
 *  Converts a Light component (class 108) into a CAssetLight. The additional light data of the render pipeline (a
 *  MonoBehaviour on the same GameObject) tells the units and the shape:
 *
 *   - HDRP (HDAdditionalLightData): the lights are physical. The Light of the engine holds the intensity in the native unit
 *     of the light type whatever unit the artist chose: lux for a directional light, candela for a point or spot light,
 *     nits (luminance) for an area light. That was measured for the lumen and the lux units (the lumen of a point light
 *     over 4 pi, of a spot light over the solid angle of its cone, of a rectangle over pi times its area); the other
 *     units go through the same code of the pipeline and are used the same way, reported as not measured. The dimmer of the
 *     light multiplies the intensity. An area light becomes a rectangle light whose intensity is the candela
 *     along its normal (luminance times area, the lumen over pi), a disc a rectangle of the same area, a tube is not
 *     converted. m_PointlightHDType 1 (area) with m_AreaLightShape 0, 1, 2 (rectangle, tube, disc) tells the shape.
 *   - URP and the built-in pipeline: the intensity is unitless, a scene with these lights is lit in relative units. An area
 *     light (type 3 rectangle, 4 disc: these only bake) becomes a rectangle light.
 *
 *  What the intermediate cannot carry is returned as notes for the report.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityLightConverter
{
    public:

    static const CORE::CString HdrpLightDataScriptGuid;     /**< "7a68c43fe1f2a47cfa234b5eeaa98012": HDAdditionalLightData */
    static const CORE::CString UrpLightDataScriptGuid;      /**< "474bcb49853aa07438625e644c072ee6": UniversalAdditionalLightData */

    /**
     *  The pipeline the additional light data of a MonoBehaviour body belongs to, by its script GUID or its class name:
     *  PIPELINE_HDRP, PIPELINE_URP, or PIPELINE_UNKNOWN when the body is no additional light data
     */
    static CUnityPostProcessConverter::EPipeline GetLightDataPipeline( const CORE::CDataNode& body );

    /**
     *  Converts the Light body. 'additionalData' is the additional light data of its GameObject, or GUCEF_NULL. 'pipeline' is
     *  the pipeline of the scene as far as known. False, with 'problem' set, when the light has no counterpart (a tube light).
     */
    static bool Convert( const CORE::CDataNode& light, const CORE::CDataNode* additionalData, CUnityPostProcessConverter::EPipeline pipeline,
                         ASSETCONVERTER::CAssetLight& out, CORE::CString::StringVector& notes, CORE::CString& problem );

    private:

    CUnityLightConverter( void );
    ~CUnityLightConverter();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTCONVERTER_H ? */

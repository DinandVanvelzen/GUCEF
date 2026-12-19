/*
 *  assetpluginBLEND: Reading of the light and camera objects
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the light and camera objects of a Blender file. A light or camera of Blender looks along the -Z axis of its object with
 *  +Y as up; the model looks along the forward axis of the scene (+Y, up +Z): the light or camera is a child node of the node of
 *  the object that is turned by -90 degrees about X to make the two agree.
 *
 *  Lights: point, sun, spot (the cone angles follow the glTF exporter of Blender: outer = size / 2, inner = outer * ( 1 - blend )) and
 *  area (a rectangle; the shape of a disk or ellipse is reported). The intensity of a point or spot light in watts is converted
 *  to candela as W * 683 / ( 4 pi ), the strength of a sun in W/m2 is lux as it is. Cameras: perspective and orthographic with the
 *  field of view from the lens, the sensor and the sensor fit, and the aspect of the render resolution; the panoramic type
 *  and the lens shift are reported.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendLightCameraReader
{
    public:

    /** 'aspect' is the width over the height of the render resolution of the scene */
    CBlendLightCameraReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, Float32 aspect );

    /** Adds the light of 'data' as a child node of 'node'; false when the data is not a light that can be read */
    bool AddLight( const CBlendStructView& data, UInt32 node, const CORE::CString& objectName );

    /** Adds the camera of 'data' as a child node of 'node'; false when the data is not a camera that can be read */
    bool AddCamera( const CBlendStructView& data, UInt32 node, const CORE::CString& objectName );

    /** The aspect of the render resolution of a scene: width / height, 1 for a resolution that is not usable */
    static Float32 GetAspect( const CBlendStructView& blendScene );

    private:

    CBlendLightCameraReader( const CBlendLightCameraReader& src );                /**< not implemented */
    CBlendLightCameraReader& operator=( const CBlendLightCameraReader& src );     /**< not implemented */

    UInt32 AddAimedNode( const CORE::CString& name, UInt32 node );

    private:

    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    Float32 m_aspect;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H ? */

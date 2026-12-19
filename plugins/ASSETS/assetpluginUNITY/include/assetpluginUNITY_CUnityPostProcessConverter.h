/*
 *  the converter of the post process components of a Unity volume profile into the look settings of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H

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

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#include "AssetConverterLib_CAssetLookSettings.h"
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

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
 *  Converts one post process component of a volume profile (the body of its MonoBehaviour document) into the groups of a
 *  CAssetLookSettings:
 *   - Exposure (HDRP): mode fixed (fixedExposure is the EV100), automatic and automatic histogram with limitMin and
 *     limitMax, compensation, metering centre weighted, adaptation fast (immediate) or progressive with the two speeds, the
 *     histogram percentages. The modes that need data of the camera or a curve (UsePhysicalCamera, CurveMapping) become the
 *     automatic mode and are reported.
 *   - Tonemapping: None, Neutral, ACES and, in HDRP, Custom (toeStrength, toeLength, shoulderStrength, shoulderLength,
 *     shoulderAngle, gamma in the film slots CAssetLookSettings documents). The external mode becomes none.
 *   - ColorAdjustments: postExposure is added to the exposure compensation (it is applied before the grading, as the
 *     compensation is), contrast 1 + c / 100 and saturation 1 + s / 100 as the global values, colorFilter, hueShift.
 *   - WhiteBalance: temperature and tint of the Unity model (-100..100).
 *   - ShadowsMidtonesHighlights: the three vectors as the gain of the ranges, the end of the shadows and the start and end of
 *     the highlights as the range limits; shadowsStart above 0 has no counterpart.
 *   - Bloom: intensity, threshold (linear from the gamma value), scatter, tint. Vignette: intensity, smoothness, colour.
 *   - IndirectLightingController: CUnityIndirectLightingConverter.
 *   Post Processing v2 (the component class names Bloom, Vignette, ColorGrading) is read for the parameters it shares with these.
 *  The components that nothing applies (channel mixer, curves, lift gamma gain, film grain, depth of field, ambient occlusion, ...)
 *  go in look.notConverted under their name. A group is set (look.overrides) only when the component overrides a parameter; the
 *  values of the parameters that are not overridden are those the profile stores, or the default of the pipeline. The
 *  defaults and the parameter names are those of the render pipeline packages as documented, not measured on a project.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityPostProcessConverter
{
    public:

    enum EPipeline
    {
        PIPELINE_UNKNOWN = 0,
        PIPELINE_URP,
        PIPELINE_HDRP,
        PIPELINE_POSTPROCESSING_V2
    };

    /** The pipeline a component belongs to, from the class of its m_EditorClassIdentifier ("Unity.RenderPipelines.HighDefinition.Runtime::UnityEngine.Rendering.HighDefinition.Bloom") */
    static EPipeline GetPipeline( const CORE::CDataNode& component );

    /** The name of the component class without namespace: the last part of m_EditorClassIdentifier, else m_Name; empty when neither is there */
    static CORE::CString GetComponentName( const CORE::CDataNode& component );

    /** Whether the converter knows the component class: it converts it or lists it as not converted. The sky, fog and cloud components are not look components */
    static bool IsLookComponent( const CORE::CString& name );

    /**
     *  Converts the component into 'look'. The notes say what was approximated. False when the component is no look component
     *  or not active.
     */
    static bool Convert( const CORE::CString& name, const CORE::CDataNode& component, ASSETCONVERTER::CAssetLookSettings& look, CORE::CString::StringVector& notes );

    /** Copies every group that 'higher' sets over the same group of 'target' (the group of a volume of a higher priority replaces the group below it); the not converted names are added */
    static void MergeGroups( const ASSETCONVERTER::CAssetLookSettings& higher, ASSETCONVERTER::CAssetLookSettings& target );

    private:

    CUnityPostProcessConverter( void );
    ~CUnityPostProcessConverter();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H ? */

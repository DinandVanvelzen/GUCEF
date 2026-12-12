/*
 *  AssetConverterLib: the look settings of a scene: exposure, tonemapping, grading, bloom and vignette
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

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  The settings of the look of a scene that a post process volume of the source (an Unreal PostProcessVolume, a Unity
 *  Volume profile) can override: the exposure, the tonemapper, the colour grading, the bloom and the vignette. The
 *  'overrides' bits (EOverride) say which groups the source set; a group that is not set keeps the value of the volume
 *  below it when volumes are blended. Colours are linear, exposure values are EV100, the grading values have the
 *  semantics of Unreal (a vector4 is rgb times w), values of Unity are converted by the reader. A value type; Serialize()
 *  writes only the values that differ from the defaults of the constructor.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLookSettings
{
    public:

    enum EOverride
    {
        OVERRIDE_EXPOSURE = 1,
        OVERRIDE_GRADING  = 2,
        OVERRIDE_TONEMAP  = 4,
        OVERRIDE_BLOOM    = 8,
        OVERRIDE_VIGNETTE = 16,
        OVERRIDE_FOG      = 32
    };

    enum EExposureMode
    {
        EXPOSUREMODE_FIXED = 0,
        EXPOSUREMODE_AUTO_AVERAGE,
        EXPOSUREMODE_AUTO_HISTOGRAM
    };

    enum ETonemapper
    {
        TONEMAPPER_NONE = 0,
        TONEMAPPER_UNREAL_FILMIC,
        TONEMAPPER_ACES,
        TONEMAPPER_NEUTRAL,
        TONEMAPPER_CUSTOM
    };

    /** The order of the five values per range of 'shadows', 'midtones' and 'highlights' */
    enum ERangeValue
    {
        RANGEVALUE_SATURATION = 0,
        RANGEVALUE_CONTRAST,
        RANGEVALUE_GAMMA,
        RANGEVALUE_GAIN,
        RANGEVALUE_OFFSET,
        RANGEVALUE_COUNT
    };

    UInt32 overrides;                       /**< EOverride bits */

    EExposureMode exposureMode;
    Float32 exposureEv100;                  /**< fixed mode: the exposure */
    Float32 exposureMinEv100;               /**< automatic modes: the limits */
    Float32 exposureMaxEv100;
    Float32 exposureCompensation;           /**< EV added to the exposure */
    Float32 adaptationSpeedUp;              /**< EV per second towards a brighter image; 0: immediate */
    Float32 adaptationSpeedDown;            /**< EV per second towards a darker image; 0: immediate */
    Float32 histogramLowPercent;            /**< histogram mode: the percentiles that the metering averages between */
    Float32 histogramHighPercent;
    bool centreWeighted;                    /**< average mode: the centre of the image counts more */

    ETonemapper tonemapper;
    Float32 filmSlope;                      /**< Unreal filmic; the custom tonemapper of Unity uses the same slots for its toe and shoulder values */
    Float32 filmToe;
    Float32 filmShoulder;
    Float32 filmBlackClip;
    Float32 filmWhiteClip;

    Float32 whiteTemperature;               /**< kelvin; the Unity values (-100..100) are converted to a temperature and a tint by the reader */
    Float32 whiteTint;
    Float32 saturation[ 4 ];                /**< global, rgb times w */
    Float32 contrast[ 4 ];
    Float32 gamma[ 4 ];
    Float32 gain[ 4 ];
    Float32 offset[ 4 ];
    Float32 shadows[ RANGEVALUE_COUNT ][ 4 ];       /**< per range: saturation, contrast, gamma, gain, offset (ERangeValue) */
    Float32 midtones[ RANGEVALUE_COUNT ][ 4 ];
    Float32 highlights[ RANGEVALUE_COUNT ][ 4 ];
    Float32 shadowsMax;                     /**< the luminance up to which the shadows range reaches */
    Float32 highlightsMin;                  /**< the luminance from which the highlights range starts */
    Float32 colourFilter[ 3 ];
    Float32 hueShift;                       /**< degrees */
    Int32 gradingLut;                       /**< index into CAssetScene::textures, -1: none */
    Float32 gradingLutIntensity;

    Float32 bloomIntensity;                 /**< carried for the bloom pass of the runtime */
    Float32 bloomThreshold;
    Float32 bloomScatter;
    Float32 bloomTint[ 3 ];
    Int32 bloomKernel;                      /**< 0: standard, 1: convolution with a kernel texture */

    Float32 vignetteIntensity;
    Float32 vignetteSmoothness;
    Float32 vignetteColour[ 3 ];

    CORE::CDataNode notConverted;           /**< overridden settings of the source that nothing applies (ambient occlusion, reflections, depth of field, ...) by name, for the report and the sidecar */

    CAssetLookSettings( void );

    /** Whether every value is the default: Serialize() writes nothing then */
    bool IsEmpty( void ) const;

    /** Writes the values that differ from the defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

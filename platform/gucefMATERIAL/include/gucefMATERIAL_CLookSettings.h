/*
 *  gucefMATERIAL: the look settings of a scene at run time: exposure, tonemapping, grading, bloom and vignette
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

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#define GUCEF_MATERIAL_CLOOKSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look settings that the post process volumes of the source can override, in the form the runtime reads them: the
 *  mirror of CAssetLookSettings of the asset converter, on which no runtime depends. The 'overrides' bits
 *  (EOverride) say which groups are set; a group that is not set keeps the value below it when volumes are blended.
 *  Exposure values are EV100, colours are linear, the grading values have the semantics of Unreal (a vector4 is rgb
 *  times w, for the offset rgb plus w). The grading lookup table of the source is a texture resource, named by 'gradingLutTexture'. A value type.
 *
 *  The custom tonemapper of Unity (TONEMAPPER_CUSTOM) is the piecewise power curve of Hable with a toe and a shoulder; its
 *  settings are carried in the film values: filmToe is the toe strength, filmSlope the toe length, filmShoulder the shoulder
 *  strength, filmBlackClip the shoulder length (in EV) and filmWhiteClip the shoulder angle, with 'customCurveGamma' as
 *  the gamma of the curve.
 *
 *  The white balance is in the model of 'whiteBalanceModel': Unreal takes 'whiteTemperature' in kelvin and 'whiteTint'
 *  as the tint of Unreal (the white of the light in the scene); Unity takes both as the values of its White Balance
 *  override, between -100 and +100, with zero as neutral.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CLookSettings
{
    public:

    enum EOverride
    {
        OVERRIDE_EXPOSURE = 1,
        OVERRIDE_GRADING  = 2,
        OVERRIDE_TONEMAP  = 4,
        OVERRIDE_BLOOM    = 8,
        OVERRIDE_VIGNETTE = 16,
        OVERRIDE_FOG      = 32,
        OVERRIDE_INDIRECT = 64        /**< the scale of the indirect light: baked diffuse light, sky light, reflections */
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
    /** The definition of the white balance values: the white point of the scene light (Unreal) or the offsets of the White Balance override (Unity) */
    enum EWhiteBalanceModel
    {
        WHITEBALANCE_UNREAL = 0,
        WHITEBALANCE_UNITY
    };

    enum ERangeValue
    {
        RANGEVALUE_SATURATION = 0,
        RANGEVALUE_CONTRAST,
        RANGEVALUE_GAMMA,
        RANGEVALUE_GAIN,
        RANGEVALUE_OFFSET,
        RANGEVALUE_COUNT
    };

    UInt32 m_overrides;                       /**< EOverride bits */

    EExposureMode m_exposureMode;
    Float32 m_exposureEv100;                  /**< fixed mode: the exposure */
    Float32 m_exposureMinEv100;               /**< automatic modes: the limits */
    Float32 m_exposureMaxEv100;
    Float32 m_exposureCompensation;           /**< EV added to the exposure */
    Float32 m_adaptationSpeedUp;              /**< EV per second towards a brighter image; 0: immediate */
    Float32 m_adaptationSpeedDown;            /**< EV per second towards a darker image; 0: immediate */
    Float32 m_histogramLowPercent;            /**< histogram mode: the percentiles that the metering averages between */
    Float32 m_histogramHighPercent;
    bool m_centreWeighted;                    /**< average mode: the centre of the image counts more */

    ETonemapper m_tonemapper;
    Float32 m_filmSlope;                      /**< Unreal filmic; the custom tonemapper of Unity uses the same slots for its toe and shoulder values */
    Float32 m_filmToe;
    Float32 m_filmShoulder;
    Float32 m_filmBlackClip;
    Float32 m_filmWhiteClip;
    Float32 m_customCurveGamma;               /**< the custom tonemapper of Unity: the gamma applied to the curve; 1 is the plain curve */
    Float32 m_blueCorrection;                 /**< Unreal filmic: the amount of the blue correction around the tonemapper, 0 to 1 */
    Float32 m_expandGamut;                    /**< Unreal filmic: the strength with which bright saturated colours are pushed outside the sRGB gamut, 0 and up */

    EWhiteBalanceModel m_whiteBalanceModel;
    Float32 m_whiteTemperature;               /**< Unreal: kelvin; Unity: -100 to +100 */
    Float32 m_whiteTint;                      /**< Unreal: the tint of Unreal; Unity: -100 to +100 */
    Float32 m_saturation[ 4 ];                /**< global, rgb times w */
    Float32 m_contrast[ 4 ];
    Float32 m_gamma[ 4 ];
    Float32 m_gain[ 4 ];
    Float32 m_offset[ 4 ];                    /**< global, rgb plus w */
    Float32 m_shadows[ RANGEVALUE_COUNT ][ 4 ];       /**< per range: saturation, contrast, gamma, gain, offset (ERangeValue) */
    Float32 m_midtones[ RANGEVALUE_COUNT ][ 4 ];
    Float32 m_highlights[ RANGEVALUE_COUNT ][ 4 ];
    Float32 m_shadowsMax;                     /**< the luminance up to which the shadows range reaches */
    Float32 m_highlightsMin;                  /**< the luminance from which the highlights range starts */
    Float32 m_highlightsMax;                  /**< the luminance at which the highlights range reaches its full weight */
    Float32 m_colourFilter[ 3 ];
    Float32 m_hueShift;                       /**< degrees */
    CORE::CString m_gradingLutTexture;        /**< resource name of the lookup table texture; empty: none */
    Float32 m_gradingLutIntensity;

    Float32 m_bloomIntensity;                 /**< for the bloom pass */
    Float32 m_bloomThreshold;
    Float32 m_bloomScatter;
    Float32 m_bloomTint[ 3 ];
    Int32 m_bloomKernel;                      /**< 0: standard, 1: convolution with a kernel texture */

    Float32 m_vignetteIntensity;
    Float32 m_vignetteSmoothness;
    Float32 m_vignetteColour[ 3 ];

    Float32 m_indirectDiffuseColour[ 3 ];     /**< tint of the indirect diffuse light (lightmaps, light probes, sky light); 1 1 1 */
    Float32 m_indirectDiffuseIntensity;       /**< factor of the indirect diffuse light; 1 */
    Float32 m_reflectionIntensity;            /**< factor of the reflections of the reflection probes and the sky; 1 */

    CORE::CDataNode m_notConverted;           /**< overridden settings of the source that nothing applies, by name */

    CLookSettings( void );

    /** Whether no group is set */
    bool IsEmpty( void ) const;

    /** Finite numbers, positive white balance temperature, adaptation speeds that are not negative, percentiles between 0 and 100; 'problem' says why not */
    bool Validate( CORE::CString& problem ) const;

    /** Writes the values that differ from the defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default. 'problem' says why not */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    /**
     *  Blends 'other' over this: for every group that 'other' sets, the continuous values move to those of 'other' by
     *  'weight' (0..1), the discrete ones (exposure mode, tonemapper, textures) switch to those of 'other' from a
     *  weight of one half. The groups that 'other' does not set stay.
     */
    bool Blend( const CLookSettings& other, Float32 weight, CORE::CString& problem );

    /**
     *  Whether 'other' has the same values for everything that goes into the grading table of CColourGradingLut: the
     *  tonemapper and its film values, the white balance, the grading per range, the colour filter, the hue shift and the
     *  lookup table of the source. The exposure, bloom and vignette values do not count.
     */
    bool HasSameGrading( const CLookSettings& other ) const;

    /** Shared DataNode float-array serialization helpers used by gucefMATERIAL look/lighting/fog classes */
    static bool WriteFloatArray( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count );

    /** Reads a child array (or delimited text fallback) into values[ 0 .. count - 1 ], keeping existing defaults when missing */
    static void ReadFloatArray( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

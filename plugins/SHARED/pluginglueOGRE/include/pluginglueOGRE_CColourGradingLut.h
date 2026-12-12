/*
 *  pluginglueOGRE: bakes the colour grading and tonemapping of a look into a 32x32x32 lookup table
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#define GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#include "pluginglueOGRE_CLookSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Bakes the grading and the tonemapping of a CLookSettings into a cube of 32 x 32 x 32 texels that a shader samples:
 *  the input is the scene colour (linear, exposed) through the log2 'shaper' over [-12, +12] EV around 0.18, the steps
 *  are the white balance, the grading in the model of the source engine (Unreal: global and per range saturation,
 *  contrast, gamma, gain and offset, in the ACEScg space; Unity: color adjustments, shadows midtones highlights), the
 *  tonemapper (none, Unreal filmic, ACES 1.0 RRT and sRGB ODT, neutral, custom) and the lookup table of the source
 *  when there is one. The output is display referred linear in [0, 1]. The bake is on the CPU so the curves can be
 *  tested against reference values; the shader is a lookup. Texels are stored red fastest, then green, then blue,
 *  three floats per texel.
 *
 *  The Unreal values are applied in this order: white balance (a von Kries adaptation in the Bradford cone space
 *  between the white of the temperature and tint and the white of sRGB), colour filter, hue shift, then for the Unreal
 *  filmic tonemapper the expansion of the gamut, then in ACEScg the grade of the three luminance ranges (shadows up to
 *  shadowsMax, highlights from highlightsMin to highlightsMax, the midtones the rest) each with the global saturation,
 *  contrast (a power about 0.18), gamma, gain and offset combined with its own, then the tonemapper. The Unreal filmic
 *  tonemapper is the FilmToneMap of the engine with the blue correction around it; the Unity Neutral and Custom
 *  tonemappers are the curves of the Post Processing package and the render pipelines core (the Custom curve is Hable's
 *  piecewise power curve). The white balance of Unity (whiteBalanceModel) is the LMS balance of its White Balance
 *  override. The lookup table of the source is applied last on the sRGB encoded colour, blended in by its intensity.
 *  The source of every formula is given at its function in the implementation.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CColourGradingLut
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    static const UInt32 LutSize = 32;               /**< the texels per side */
    static const Float32 ShaperMinEv;               /**< -12 */
    static const Float32 ShaperMaxEv;               /**< +12 */

    CColourGradingLut( void );

    ~CColourGradingLut();

    /** The mapping from a linear scene value to [0, 1] along one axis of the lookup table: log2( value / 0.18 ) over the shaper range */
    static Float32 ShaperEncode( Float32 linearValue );

    /** The inverse of ShaperEncode() */
    static Float32 ShaperDecode( Float32 encodedValue );

    /**
     *  Sets the lookup table of the source (the Unreal strip of 16 slices of 16 x 16 texels, the Unity 2D lookup): 'texels'
     *  holds 'size' x 'size' x 'size' RGB triples, red fastest. 'intensity' of CLookSettings blends it in.
     */
    bool SetSourceLut( const TFloatVector& texels, UInt32 size, CORE::CString& problem );

    /** Removes the lookup table of the source */
    void ClearSourceLut( void );

    /** Bakes the table of the settings */
    bool Bake( const CLookSettings& settings, CORE::CString& problem );

    /** The colour 'rgbIn' (linear, exposed) through the whole chain of the settings, without the table: the reference for the tests */
    bool Evaluate( const CLookSettings& settings, const Float32 rgbIn[ 3 ], Float32 rgbOut[ 3 ], CORE::CString& problem ) const;

    /** The baked texels: LutSize^3 x 3 floats; empty before a successful Bake() */
    const TFloatVector& GetTexels( void ) const;

    /** Whether the table was baked and holds the settings of the last Bake() */
    bool IsBaked( void ) const;

    private:

    CColourGradingLut( const CColourGradingLut& src );              /**< not implemented */
    CColourGradingLut& operator=( const CColourGradingLut& src );   /**< not implemented */

    TFloatVector m_texels;
    TFloatVector m_sourceLut;
    UInt32 m_sourceLutSize;
    bool m_baked;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H ? */

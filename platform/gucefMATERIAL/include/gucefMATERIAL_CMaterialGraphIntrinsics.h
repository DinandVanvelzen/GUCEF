/*
 *  gucefMATERIAL: the CPU twins of the intrinsics of the material graph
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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
 *  The functions behind the intrinsic ops of the material graph (CMaterialGraph): the CPU twins of the functions of
 *  the GLSL library of the runtime. Every function is defined by the formula in its comment; the GLSL library and the
 *  CPU evaluator (CMaterialGraphEvaluator) implement the same formula. All arithmetic is Float32.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialGraphIntrinsics
{
    public:

    /** The colour spaces of ConvertColourSpace(): gamma encoded sRGB, linear RGB and HSV (h, s, v in 0..1) of the gamma encoded values */
    enum EColourSpace
    {
        SPACE_RGB = 0,
        SPACE_LINEAR,
        SPACE_HSV
    };

    /** The functions of the 'noise' op */
    enum ENoiseFunction
    {
        NOISE_SIMPLEX = 0,
        NOISE_PERLINGRADIENT,
        NOISE_FASTGRADIENT,
        NOISE_GRADIENT,
        NOISE_VALUE,
        NOISE_VORONOI
    };

    /** The parameters of the 'noise' op */
    class GUCEF_MATERIAL_PUBLIC_CPP SNoiseParameters
    {
        public:

        ENoiseFunction function;
        UInt32 quality;             /**< 0: cubic interpolation, above 0: quintic; the simplex function does not interpolate */
        UInt32 levels;              /**< the number of octaves, at least 1 */
        Float32 scale;              /**< multiplies the position */
        bool turbulence;            /**< the absolute value of every octave */
        Float32 outputMin;
        Float32 outputMax;
        Float32 levelScale;         /**< the frequency factor between octaves; the amplitude factor is 0.5 */
        bool tiling;                /**< the lattice repeats every 'repeatSize' cells; not applied by the simplex function */
        Float32 repeatSize;

        SNoiseParameters( void );
    };

    /**
     *  Unity Shader Graph Gradient Noise: Perlin noise of UV * scale with the permutation hash of the Unity node,
     *  0 .. 1 around 0.5
     */
    static Float32 UnityGradientNoise( Float32 u, Float32 v, Float32 scale );

    /**
     *  The Gradient Noise with the deterministic hash of the node (Hash_Tchou_2_1: an integer hash of the cell, the hash type 0
     *  of the node; UnityGradientNoise is the hash type 1, the permutation hash)
     */
    static Float32 UnityGradientNoiseDeterministic( Float32 u, Float32 v, Float32 scale );

    /** Unity Shader Graph Simple Noise: three octaves of value noise (amplitudes 0.125, 0.25, 0.5), 0 .. 1 */
    static Float32 UnitySimpleNoise( Float32 u, Float32 v, Float32 scale );

    /** The Simple Noise with the deterministic hash of the node (Hash_Tchou_2_1; UnitySimpleNoise is the sine hash) */
    static Float32 UnitySimpleNoiseDeterministic( Float32 u, Float32 v, Float32 scale );

    /** Unity Shader Graph Voronoi: 'out' the distance to the nearest cell point, 'cells' the random value of that cell */
    static void UnityVoronoi( Float32 u, Float32 v, Float32 angleOffset, Float32 cellDensity, Float32& out, Float32& cells );

    /** The 4x4 ordered dither threshold (k / 17 for k = 1..16) of the pixel; the 'dither' op subtracts it from its value */
    static Float32 DitherThreshold( Float32 pixelX, Float32 pixelY );

    /**
     *  Linear sRGB colour of a black body at 'kelvin' (clamped to 1000 .. 15000) at luminance 1: the Planckian locus of
     *  Krystek (1985) as chromaticity, converted from XYZ with the sRGB primaries; negative components are 0
     */
    static void BlackBody( Float32 kelvin, Float32 rgb[ 3 ] );

    /** saturate( ( 1 - |a - b| / radius ) / max( 1 - hardness, 1e-5 ) ), a and b with 'width' components; hardness in 0 .. 1 */
    static Float32 SphereMask( const Float32* a, const Float32* b, UInt32 width, Float32 radius, Float32 hardness );

    /** baseReflect + ( 1 - baseReflect ) * pow( 1 - saturate( dot( normal, view ) ), max( exponent, 0 ) ); the vectors are unit length */
    static Float32 Fresnel( Float32 exponent, Float32 baseReflect, const Float32 normal[ 3 ], const Float32 view[ 3 ] );

    /** Rotates the colour about the grey axis (1,1,1) / sqrt( 3 ) by 'turns' * 360 degrees (Rodrigues' rotation) */
    static void HueShift( const Float32 rgb[ 3 ], Float32 turns, Float32 out[ 3 ] );

    /**
     *  Unity Shader Graph Colorspace Conversion. RGB to Linear: c <= 0.04045 ? c / 12.92 : pow( max( |( c + 0.055 ) / 1.055|, 1.192e-7 ), 2.4 );
     *  Linear to RGB: c <= 0.0031308 ? c * 12.92 : pow( max( |c|, 1.192e-7 ), 1 / 2.4 ) * 1.055 - 0.055; RGB to HSV and HSV to RGB as the Unity node
     */
    static void ConvertColourSpace( const Float32 in[ 3 ], EColourSpace from, EColourSpace to, Float32 out[ 3 ] );

    /**
     *  The noise of the 'noise' op. Every function gives a value in -1 .. 1 per octave; the octaves are summed with the
     *  amplitude 0.5^k and the frequency levelScale^k and divided by the sum of the amplitudes. The result t is
     *  sum * 0.5 + 0.5, or the sum itself for turbulence (the octaves are then in 0 .. 1), and the output is
     *  outputMin + t * ( outputMax - outputMin ). The lattice hash is the 3D PCG hash of Jarzynski and Olano.
     */
    static Float32 Noise( const Float32 position[ 3 ], const SNoiseParameters& parameters );

    /**
     *  The position offset of the rotation of 'position' about the axis through 'pivot' with the unit direction 'axis' by
     *  'angle' radians: rotated position - position
     */
    static void RotateAboutAxis( const Float32 axis[ 3 ], Float32 angle, const Float32 pivot[ 3 ], const Float32 position[ 3 ], Float32 out[ 3 ] );

    private:

    CMaterialGraphIntrinsics( void );
    ~CMaterialGraphIntrinsics();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

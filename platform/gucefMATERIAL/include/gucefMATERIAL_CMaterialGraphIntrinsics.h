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

    /** The most blocks of TreeWind() */
    static const UInt32 MaxTreeWindBlocks = 8;

    /**
     *  The position offset of a vertex of a tree in the wind. 'position' and the pivots are relative to the root of the tree, 'wind' is
     *  the direction the wind blows to and its strength (0 calm; 1 is the strength that the angles below are given for), 'time' is in
     *  seconds. Each block is four floats; a block that is not there is all 0, which switches its movement off:
     *  - 0, the trunk: the vector from the root to the top (xyz) and the angle of the top in radians (w);
     *  - 1, the swing of the trunk: cycles per second (x), the part of the angle that swings (y, 0 .. 1), the phase in cycles (z) and the
     *    exponent of the bend over the height (w; 2 when it is 0 or less);
     *  - 2, the branch of the vertex: its pivot (xyz) and its angle in radians (w);
     *  - 3, the swing of the branch: cycles per second (x), the part of the angle that does not swing (y, 0 .. 1), the phase in cycles (z), w is not used;
     *  - 4 and 5, the twig on the branch: as 2 and 3;
     *  - 6, the leaf: the way along the normal (x), cycles per second (y), the phase in cycles (z), cycles per unit of length along the wind (w);
     *  - 7, the air: the strength that the tree never goes beyond (x; no limit when it is 0 or less), the gusts in cycles per second (y), the part
     *    of the strength that they take and give (z, 0 .. 1), w is not used.
     *
     *  The strength: s = max( wind.w, 0 ) * max( 1 + gusts.z * W( gusts.y * time ), 0 ), and with a limit m: s = m * ( 1 - exp( -s / m ) ).
     *  The movement of a cycle: W( c ) = 0.7 * sin( 2 pi f ) + 0.3 * sin( 4 pi f + 1 ), f the fraction of c.
     *  The leaf moves by normal * x * s * W( y * time + z + w * dot( position, direction ) ). Then the twig, the branch and the trunk turn what
     *  hangs on them about the axis cross( up, direction ), up being the unit vector to the top: the twig and the branch about their pivots by
     *  w * s * ( y + ( 1 - y ) * W( x * time + z ) ), the trunk about the root by w * s * ( 1 - y + y * W( x * time + z ) ) * h ^ exponent, with
     *  h = max( dot( moved position, up ) / height, 0 ). An angle is at most 1.5 radians either way. Without a direction, an up vector or an
     *  angle between them only the leaves move.
     */
    static void TreeWind( const Float32 position[ 3 ], const Float32 normal[ 3 ], const Float32 wind[ 4 ], Float32 time, const Float32 blocks[ MaxTreeWindBlocks ][ 4 ], Float32 out[ 3 ] );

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

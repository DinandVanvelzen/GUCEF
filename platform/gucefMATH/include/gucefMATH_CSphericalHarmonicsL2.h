/*
 *  gucefMATH: GUCEF module providing math: scalar, vector, matrix and numeric classes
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

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef GUCEF_MATH_MACROS_H
#include "gucefMATH_macros.h"
#define GUCEF_MATH_MACROS_H
#endif /* GUCEF_MATH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Spherical harmonics up to band 2 (9 coefficients) for each of the colour channels red, green and blue: the
 *  representation of baked light probes and ambient probes of game engines.
 *
 *  - Layout: coefficients[ 27 ], red 0 ... 8, green 9 ... 17, blue 18 ... 26; per channel the ACN order
 *    ( l = 0 ; l = 1: y, z, x ; l = 2: xy, yz, 3zz - 1, xz, xx - yy ).
 *  - Basis: the orthonormal real spherical harmonics without Condon-Shortley phase, polar axis +Z (the basis of
 *    CTSphericalHarmonicsBasis with SHNORM_ORTHONORMAL: Y_00 = 0.282095). The coefficients hold radiance:
 *    projecting the radiance L( w ) in direction d with solid angle weight s adds L s Y( d ).
 *  - Irradiance: EvaluateIrradiance gives the diffuse lighting E( n ) / pi of a surface with normal n, the value a
 *    lightmap or probe stores for a Lambert surface: the cosine lobe convolution with the band factors
 *    A_0 = pi, A_1 = 2 pi / 3, A_2 = pi / 4 divided by pi. A constant radiance L gives L for every normal.
 *  - Axes: the frame of the basis is the frame of the directions that were given; ChangeBasis maps coefficients to
 *    another frame (axis permutation, mirroring, rotation).
 *
 *  No allocation, realtime-safe except the DataNode members.
 */
class GUCEF_MATH_PUBLIC_CPP CSphericalHarmonicsL2
{
    public:

    enum { ChannelCount = 3, CoefficientsPerChannel = 9, CoefficientCount = 27 };

    /** The red, green and blue coefficients: channel c coefficient i at c * 9 + i */
    Float32 coefficients[ CoefficientCount ];

    /** All coefficients zero */
    CSphericalHarmonicsL2( void );

    void SetZero( void );

    /**
     *  Adds the projection of the radiance 'red', 'green', 'blue' arriving from the direction (x, y, z) with the
     *  solid angle 'weight' (steradian): coefficients += radiance * weight * Y( direction ). The direction is
     *  normalised here; false and no change for a direction of length 0.
     */
    bool AddRadiance( Float32 x, Float32 y, Float32 z, Float32 red, Float32 green, Float32 blue, Float32 weight );

    /** The radiance of the function in direction (x, y, z) (normalised here) per channel; the coefficients as they are */
    void EvaluateRadiance( Float32 x, Float32 y, Float32 z, Float32 ( &rgb )[ 3 ] ) const;

    /** E( n ) / pi per channel for the surface normal (x, y, z) (normalised here), see the class description */
    void EvaluateIrradiance( Float32 x, Float32 y, Float32 z, Float32 ( &rgb )[ 3 ] ) const;

    /**
     *  EvaluateIrradiance as a polynomial for a shader: per channel, for the unit normal n = ( x, y, z )
     *  E( n ) / pi = constants[ c ] . ( x, y, z, 1 ) + constants[ 3 + c ] . ( x y, y z, z z, z x ) + constants[ 6 ][ c ] ( x x - y y )
     *  constants[ 6 ][ 3 ] is 0
     */
    void GetIrradiancePolynomial( Float32 constants[ 7 ][ 4 ] ) const;

    /**
     *  Maps the coefficients to another frame: the projection of a delta function in direction d becomes that of a
     *  delta function in direction M d. The matrix has to be orthonormal (within 1e-3): a rotation, an axis permutation
     *  or a mirroring; false and no change otherwise. A matrix with a negative determinant is applied as the rotation
     *  -M followed by the point reflection, which negates the odd band.
     */
    bool ChangeBasis( const CTMatrix3D< Float32 >& matrix );

    /** As above for a row-major 3x3 matrix m[ row * 3 + column ] */
    bool ChangeBasis( const Float32 ( &rowMajor )[ 9 ] );

    /** Coefficient-wise sum */
    void Add( const CSphericalHarmonicsL2& other );

    /** Every coefficient times 'factor' */
    void Scale( Float32 factor );

    /** Every coefficient within |a - b| <= max( absolute, relative max( |a|, |b| ) ) */
    bool Equals( const CSphericalHarmonicsL2& other, Float32 absolute, Float32 relative ) const;

    /** Writes the attributes c0 ... c26 */
    bool Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const;

    /** Reads the attributes c0 ... c26; a missing or invalid attribute fails and leaves the coefficients unchanged */
    bool Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings );

    /** Writes the 27 coefficients to 'out' as little endian IEEE floats, 108 bytes */
    void ToBytes( UInt8 ( &out )[ 108 ] ) const;

    /** Reads what ToBytes wrote */
    void FromBytes( const UInt8 ( &in )[ 108 ] );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace MATH */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

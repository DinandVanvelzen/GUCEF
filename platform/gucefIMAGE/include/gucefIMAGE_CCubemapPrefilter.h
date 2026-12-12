/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#define GUCEF_IMAGE_CCUBEMAPPREFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Prefilters an environment cube map for specular image based lighting on the CPU: the output holds the mip chain
 *  N, N/2 ... 1 in which mip m is the environment convolved with the GGX lobe of the roughness the chosen convention
 *  assigns to that mip (mip 0 is the input).
 *
 *  - Input: 6 faces of N x N texels, 4 floats per texel (red, green, blue, alpha), rows top to bottom, the faces in the
 *    order +X, -X, +Y, -Y, +Z, -Z of the usual cube map layout: for u and v in -1 ... 1 (u to the right, v down) the
 *    face directions are +X ( 1, -v, -u ), -X ( -1, -v, u ), +Y ( u, 1, v ), -Y ( u, -1, -v ), +Z ( u, -v, 1 ) and
 *    -Z ( -u, -v, -1 ). Callers with another axis convention reorder the faces before and after.
 *  - Convolution: GGX importance sampling with the sample count of the settings (128 by default, a Hammersley
 *    sequence), N = V = R, the samples weighted by N.L, with filtered importance sampling: every sample reads the
 *    mip of the source pyramid that matches the solid angle the sample stands for, interpolated between mips and
 *    bilinear within a face. All four channels are filtered alike.
 *  - Roughness: the perceptual roughness r of a mip comes from the convention, the GGX alpha is r^2.
 *      CONVENTION_UNREAL: the inverse of ComputeReflectionCaptureMipFromRoughness, mip = mipCount - 2 + 1.2 log2( r ),
 *        r = 2^( ( mip - ( mipCount - 2 ) ) / 1.2 ) clamped to 1: the mip before the last is roughness 1;
 *      CONVENTION_UNITY: mip = r ( 1.7 - 0.7 r ) 6 (UNITY_SPECCUBE_LOD_STEPS 6), the mips from 6 up are roughness 1;
 *      CONVENTION_FILAMENT: mip = ( mipCount - 1 ) r ( 2 - r ), the last mip is roughness 1.
 *    Mip 0 is always roughness 0.
 *  - Deterministic: no threads, the same input and settings give the same output on the same build.
 */
class GUCEF_IMAGE_EXPORT_CPP CCubemapPrefilter
{
    public:

    enum EConvention
    {
        CONVENTION_UNREAL = 0 ,
        CONVENTION_UNITY      ,
        CONVENTION_FILAMENT
    };
    typedef enum EConvention TConvention;

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** One mip: the 6 faces of size x size texels with 4 floats each */
    struct SLevel
    {
        UInt32 size;
        TFloatVector faces[ 6 ];

        SLevel( void ) : size( 0 ) {}
    };
    typedef struct SLevel TLevel;
    typedef GUCEF::vector< TLevel > TLevelVector;

    explicit CCubemapPrefilter( TConvention convention = CONVENTION_UNREAL ,
                                UInt32 sampleCount = 128                   );

    ~CCubemapPrefilter();

    void SetConvention( TConvention convention );
    TConvention GetConvention( void ) const;

    /** The samples per texel, at least 1 */
    void SetSampleCount( UInt32 sampleCount );
    UInt32 GetSampleCount( void ) const;

    /** The mips of a cube of this size: floor( log2( size ) ) + 1, 0 for size 0 */
    static UInt32 GetMipCount( UInt32 size );

    /** The perceptual roughness of mip 'mip' of a chain with 'mipCount' mips under the convention, 0 for mip 0 */
    static Float32 GetRoughnessOfMip( TConvention convention, UInt32 mip, UInt32 mipCount );

    /** The direction (not normalised) of the texel centre ( x, y ) of a face of a cube with 'size' texels per side */
    static void GetTexelDirection( UInt32 face, UInt32 x, UInt32 y, UInt32 size, Float32 ( &direction )[ 3 ] );

    /**
     *  Filters the cube. 'faces' are the 6 pointers to size * size * 4 floats each, 'size' >= 1. 'levels' receives
     *  GetMipCount( size ) levels. False for a null face or size 0 (levels unchanged).
     */
    bool Prefilter( const Float32* const ( &faces )[ 6 ] ,
                    UInt32 size                          ,
                    TLevelVector& levels                 ) const;

    private:

    TConvention m_convention;
    UInt32 m_sampleCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CCUBEMAPPREFILTER_H ? */

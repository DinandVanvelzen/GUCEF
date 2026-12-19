/*
 *  gucefMATERIAL: the linearly transformed cosines (LTC) table of the GGX BRDF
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

#ifndef GUCEF_MATERIAL_CLTCTABLE_H
#define GUCEF_MATERIAL_CLTCTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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
 *  The linearly transformed cosines (LTC) fit of the GGX BRDF of Heitz, Dupuy, Hill and Neubelt 2016 ("Real-Time
 *  Polygonal-Light Shading with Linearly Transformed Cosines"): for a roughness and a view angle the BRDF times the cosine
 *  of the light direction (the GGX distribution of Filament with the height correlated Smith visibility, Fresnel 1) is
 *  normalised and fitted by the distribution D( w ) = D_o( M^-1 w / | M^-1 w | ) | det M^-1 | / | M^-1 w |^3 of a clamped
 *  cosine D_o( w ) = max( 0, w.z ) / pi that a matrix M^-1 transforms. The frame is that of the shading point: z along the
 *  normal, x towards the view direction projected on the surface, and the matrix has the form [ a 0 b; 0 1 0; c 0 d ]
 *  (the BRDF is symmetric about the plane of the view and the normal). The matrix is parametrised in a frame whose z axis is the
 *  mean direction of the BRDF times the cosine, rotated by a fourth parameter: ( m11 0 m13; 0 m22 0; 0 0 1 ) in that frame
 *  as the reference fit of Heitz et al. does, and found by the Nelder-Mead method. The sweep runs roughness first, from the
 *  roughest row down, each entry starting from the solution of the next smaller view angle of its row ( and from that of the
 *  next higher roughness at the same view angle: the better result is kept ). Each start is refined by simplex restarts on the squared
 *  difference of the normalised BRDF and the fit and then on its absolute value ( the total variation distance, which is what
 *  the entry reports ), over the hemisphere, integrated by the samples of the GGX distribution mixed with cosine samples (balance
 *  heuristic). Each entry also holds the magnitude ( the integral of the BRDF times the cosine, the directional albedo for
 *  Fresnel 1 ) and the Fresnel term ( the same integral weighted by ( 1 - V.H )^5, of Hill's separation of the Schlick
 *  Fresnel: F = f0 ( 1 - w ) + w with w = ( 1 - V.H )^5 gives f0 ( magnitude - fresnel ) + fresnel ). A second table
 *  ( SphereSize x SphereSize ) holds the form factor of a sphere clipped by the horizon (the clipless approximation of the polygon integral): the
 *  value for the cosine z of the direction of the sphere centre and the length of its vector form factor, divided by that
 *  length.
 *
 *  The table coordinates are ( perceptual roughness - MinPerceptualRoughness ) / ( 1 - MinPerceptualRoughness ) and
 *  sqrt( ( 1 - N.V ) / ( 1 - MinNormalDotView ) ), each over N entries, from the first entry on the grid point 0 to the last on the grid point 1 ( bilinear lookups ). The table is built once:
 *  GetShared() holds the table of the shared size.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CLtcTable
{
    public:

    /** One entry: the matrix [ a 0 b; 0 1 0; c 0 d ] as ( a, b, c, d ), the magnitude and the Fresnel term, and the error of the fit */
    struct SEntry
    {
        Float32 matrix[ 4 ];
        Float32 magnitude;
        Float32 fresnel;
        Float32 error;          /**< the total variation distance between the normalised BRDF and the fit: half of the integral of | difference | over the hemisphere */
    };

    static const UInt32 SharedSize = 32;                    /**< the size of GetShared() */
    static const UInt32 SphereSize = 64;                    /**< the size of the clipped sphere table */
    static const Float32 MinPerceptualRoughness;            /**< 0.045: the smallest roughness of the shading library */
    static const Float32 MinNormalDotView;                  /**< 0.02: the smallest N.V of the table; the lookups clamp to it ( the fit of the BRDF at the horizon is not representable ) */
    static const Float32 MaxReliableError;                  /**< 0.30: the total variation distance of a fit up to which the specular term of the LTC is used as is */
    static const Float32 UnreliableErrorRange;              /**< 0.10: over MaxReliableError the specular term fades out linearly over this range of the error */

    CLtcTable( void );

    /** Fits the BRDF for 'size' x 'size' entries and tabulates the clipped sphere. False for a size below 2 */
    bool Build( UInt32 size );

    /** The table of SharedSize entries, built at the first call */
    static const CLtcTable& GetShared( void );

    bool IsBuilt( void ) const;

    UInt32 GetSize( void ) const;

    /** The entry of the roughness index 'r' and the view index 'v' (the view coordinate sqrt( ( 1 - N.V ) / ( 1 - MinNormalDotView ) ) = v / ( size - 1 )) */
    const SEntry& GetEntry( UInt32 roughnessIndex, UInt32 viewIndex ) const;

    /** The perceptual roughness and the N.V of the grid point of the indices */
    Float32 GetPerceptualRoughness( UInt32 roughnessIndex ) const;
    Float32 GetNormalDotView( UInt32 viewIndex ) const;

    /** The bilinear lookup the shader does: the entry values at a perceptual roughness and an N.V */
    SEntry Lookup( Float32 perceptualRoughness, Float32 normalDotView ) const;

    /** The weight ( 1 .. 0 ) of the specular term of an LTC evaluation whose fit has the total variation distance 'error':
     *  1 up to MaxReliableError, 0 from MaxReliableError + UnreliableErrorRange. The fits of the table stay below MaxReliableError
     *  except for the smoothest surfaces and the roughness near 0.3 at the smallest view angles ( N.V <= 0.04 ), where the
     *  specular of an area light fades by this weight instead of being shaded with a shape that differs from the BRDF */
    static Float32 GetSpecularReliability( Float32 error );

    /** The bilinear lookup of the clipped sphere table: value / length for the cosine z ( -1 .. 1 ) and the length of the vector form factor ( 0 .. 1 ) */
    Float32 LookupSphere( Float32 z, Float32 length ) const;

    /** The texels for the upload, 4 floats per texel, 'size' x 'size' row by row (v rows, roughness columns): the matrix ( a, b, c, d ) */
    void GetMatrixTexels( GUCEF::vector< Float32 >& texels ) const;

    /** The texels ( magnitude, fresnel, error, 0 ) of the same layout */
    void GetBrdfTexels( GUCEF::vector< Float32 >& texels ) const;

    /** The clipped sphere table, GetSphereSize() x GetSphereSize() floats, row by row: the length along the rows ( the row of the length l is l * ( size - 1 ) ), z * 0.5 + 0.5 along the columns */
    void GetSphereTexels( GUCEF::vector< Float32 >& texels ) const;

    UInt32 GetSphereSize( void ) const;

    /** The GGX BRDF times the cosine of the light, Fresnel 1: D( N.H ) V_SmithGGXCorrelated( N.V, N.L ) N.L with alpha = perceptual roughness squared; z is the normal */
    static Float64 BrdfTimesCosine( Float64 alpha, const Float64 view[ 3 ], const Float64 light[ 3 ] );

    /** The LTC distribution of the matrix [ a 0 b; 0 1 0; c 0 d ] in the direction 'w' */
    static Float64 LtcDensity( const Float64 matrix[ 4 ], const Float64 w[ 3 ] );

    /** The form factor of the sphere ( unit vector form factor length 'length', the cosine 'z' of its centre ) clipped by the horizon, divided by 'length' */
    static Float64 ClippedSphereScale( Float64 z, Float64 length );

    private:

    void FitEntry( UInt32 roughnessIndex, UInt32 viewIndex, Float64 lobe[ 4 ], const Float64* alternative );

    typedef GUCEF::vector< SEntry > TEntryVector;

    TEntryVector m_entries;
    GUCEF::vector< Float32 > m_sphere;
    UInt32 m_size;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CLTCTABLE_H ? */

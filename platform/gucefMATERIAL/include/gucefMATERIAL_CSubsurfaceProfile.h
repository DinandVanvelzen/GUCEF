/*
 *  gucefMATERIAL: a subsurface scattering profile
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

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  How light scatters below a surface (skin, wax, leaves): the parameters of a Burley normalized diffusion profile in
 *  metres, with what the sources add (a tint, the lobes of the specular, the transmission of thin objects). A profile
 *  of Unreal (SubsurfaceProfile) and one of the HDRP (Diffusion Profile) both become this. A value type; the cooked
 *  ".gupsss" file ("<name>.gupsss.<codec>", the codec is the last extension) is the object that Serialize() writes with
 *  the members "format": "gupsss" and "version": 1. A material graph with the shading model subsurfaceProfile names the
 *  file in its "subsurfaceProfile".
 *
 *  - surfaceAlbedo: the albedo the profile is fitted for; 1 where the albedo comes from the material (HDRP);
 *  - meanFreePath: the distance in metres a photon travels before it scatters, per colour channel;
 *  - tint, transmissionTint: colour factors of the scattered and the transmitted light;
 *  - thicknessRemap: the thickness range in metres that the thickness of the material maps onto (minimum, maximum);
 *  - ior, roughness0, roughness1, lobeMix: the dual specular lobes and the index of refraction. The runtime reads
 *    roughness0 and roughness1 as factors of the roughness of the surface (the roughness of a lobe is the roughness of
 *    the surface times its factor, at most 1) and lobeMix as the weight of the second lobe: specular = lerp( lobe0, lobe1,
 *    lobeMix ). The reflectance of the lobes at normal incidence is ( ior - 1 )^2 / ( ior + 1 )^2;
 *  - extinctionScale, normalScale, scatteringDistribution, boundaryColorBleed: the controls of the engine of the source;
 *  - transmissionMode: "regular" (the thickness from the scattering) or "thin" (a thin object, the thickness from the material).
 *
 *  The scattering distance of the runtime: the Burley profile R( r ) = ( exp( -r / d ) + exp( -r / ( 3 d ) ) ) / ( 8 pi d r )
 *  (Christensen and Burley 2015, "Approximate Reflectance Profiles for Efficient Subsurface Scattering") of which the
 *  integral over the plane is 1, with the scaling d = l / s of the mean free path l ( divided by the extinctionScale )
 *  and s = 1.85 - A + 7 | A - 0.8 |^3 for the surface albedo A.
 *  The separable kernel (BuildSeparableKernel): the one dimensional kernel of the screen space pass of Jimenez, Zsolnai,
 *  Jarabo, Freude, Auzinger, Wu, der Pahlen, Wimmer and Gutierrez 2015 ("Separable Subsurface Scattering"), applied once
 *  along each screen axis.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CSubsurfaceProfile
{
    public:

    CORE::CString name;
    CORE::CString source;                   /**< "unreal", "hdrp" or empty */
    CORE::CString model;                    /**< "burley" */
    Float32 surfaceAlbedo[ 3 ];
    Float32 meanFreePath[ 3 ];              /**< metres */
    Float32 tint[ 3 ];
    Float32 transmissionTint[ 3 ];
    Float32 thicknessRemap[ 2 ];            /**< metres */
    Float32 ior;
    Float32 roughness0;
    Float32 roughness1;
    Float32 lobeMix;
    Float32 extinctionScale;
    Float32 normalScale;
    Float32 scatteringDistribution;
    Float32 boundaryColorBleed[ 3 ];
    CORE::CString transmissionMode;         /**< "regular" or "thin" */

    CSubsurfaceProfile( void );

    /** Whether the values make a profile: a known model and transmission mode, a mean free path and a thickness range that are not negative, an index of refraction above 1 */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes every member, so a reader needs no defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a member that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Whether the two describe the same scattering: every value, the names and the sources are not compared */
    bool HasSameValues( const CSubsurfaceProfile& other ) const;

    /**
     *  The controls of the engine of the source that the runtime does not have, by name, empty when the profile has none of them
     *  set: scatteringDistribution other than 0 (the phase function of the volume of the source) and boundaryColorBleed
     *  other than 1 (the colour bleed at the boundary of the source)
     */
    CORE::CString GetUnsupportedControls( void ) const;

    /**
     *  The controls of GetUnsupportedControls() with what is missing of each: the definition that no public source holds. Empty when
     *  the profile has none of them set. "scatteringDistribution (...); boundaryColorBleed (...)"
     */
    CORE::CString GetUnsupportedControlReasons( void ) const;

    /** The reflectance of the specular lobes at normal incidence, ( ior - 1 )^2 / ( ior + 1 )^2 */
    Float32 GetSpecularF0( void ) const;

    /** The scale d of the Burley profile of each colour channel in metres: l / ( extinctionScale s( A ) ) */
    void GetBurleyScales( Float32 scales[ 3 ] ) const;

    /** The shape factor s of the Burley profile for an albedo: 1.85 - A + 7 | A - 0.8 |^3 */
    static Float32 BurleyShapeFactor( Float32 albedo );

    /** The Burley profile R( r ) for the scale d; r and d in the same unit, R per square unit; 0 for d not above 0 */
    static Float32 BurleyProfile( Float32 r, Float32 d );

    /** The fraction of the energy of the Burley profile within the radius r: 1 - exp( -r / d ) / 4 - 3 exp( -r / ( 3 d ) ) / 4 */
    static Float32 BurleyCdf( Float32 r, Float32 d );

    /** The fraction of the energy that passes the thickness t of a slab, 1 - BurleyCdf( t, d ), the transmission of a thin object */
    static Float32 BurleyTransmission( Float32 thickness, Float32 d );

    /** The radius within which the fraction 'percentile' (0 .. 1, exclusive) of the energy of the Burley profile lies */
    static Float32 BurleyRadius( Float32 percentile, Float32 d );

    /**
     *  The marginal of the Burley profile on one axis, P( x ) = integral of R( sqrt( x^2 + y^2 ) ) dy (the integral of P
     *  over the line is 1), by the substitution r = | x | cosh( t ); infinite at x = 0, of which the callers integrate
     */
    static Float32 BurleyMarginal( Float32 x, Float32 d );

    /** The integral of the marginal over [ a, b ] ( 0 <= a <= b ), the fraction of the energy in the strip a <= x <= b of one side */
    static Float32 BurleyMarginalIntegral( Float32 a, Float32 b, Float32 d );

    /**
     *  The one dimensional kernel of the screen space pass: 2 * taps - 1 samples at the offsets o( k ) = sign( k ) R ( | k | /
     *  ( taps - 1 ) )^2, k = 1 - taps .. taps - 1, in metres (R: the radius within which 'range' of the energy of the
     *  widest colour channel lies), with per colour channel the weight w( k ) = the integral of the marginal of the Burley
     *  profile of the channel over the cell of the sample (from the midpoint to the previous sample to the midpoint to
     *  the next one, the outermost cells reach R), normalised so that the weights of a channel add up to 1. 'offsets'
     *  and 'weights' (three floats per sample) are written with 2 * taps - 1 entries; the first 'taps' of them the
     *  non negative side starting at the centre: entry 0 is the centre, entries 1 .. taps - 1 the positive offsets, then
     *  the negative offsets in the same order. False for taps below 2 or a profile that is not valid.
     */
    bool BuildSeparableKernel( UInt32 taps, Float32 range, Float32* offsets, Float32* weights ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_CPATHTRACER_H
#define GUCEF_LIGHTBAKE_CPATHTRACER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H
#include "gucefLIGHTBAKE_CBakeGeometry.h"
#define GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H
#endif /* GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#include "gucefLIGHTBAKE_CBakeSettings.h"
#define GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#endif /* GUCEF_LIGHTBAKE_CBAKESETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The unidirectional path tracer behind the lightmap, probe and reflection probe bakes. Surfaces are Lambert
 *  reflectors; light comes from BAKED and MIXED lights (REALTIME lights are ignored), from emissive triangles and
 *  from the sky.
 *
 *  - Units: the irradiance results are E / pi, the radiance a white Lambert surface reflects (see CLightmapPage).
 *  - Direct light: next event estimation to the lights with a shadow ray each, and to one emitting triangle picked
 *    by emitted power. The emission that a cosine sampled ray reaches counts as well; the two ways to reach an
 *    emitter are combined with the power heuristic of multiple importance sampling, so emission is counted once.
 *    The first hit of a TraceRadiance ray adds its emission in full.
 *  - Indirect light: cosine weighted hemisphere sampling, at most BakeSettings::GetBounces() bounces after the
 *    direct light, Russian roulette from RussianRouletteFromBounce. A sample that escapes the scene adds the sky,
 *    also in a bake without bounces.
 *  - Soft shadows: lights with a source radius and emitters are sampled over their extent, one random point per
 *    call.
 *  The object is read only after construction and may be used by many threads at once, each with its own
 *  random stream.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CPathTracer
{
    public:

    typedef MATH::CRandomStream TRandomStream;

    CPathTracer( const CBakeGeometry& geometry, const CBakeSettings& settings );

    const CBakeGeometry& GetGeometry( void ) const                          { return m_geometry; }
    const CBakeSettings& GetSettings( void ) const                          { return m_settings; }

    /**
     *  One sample of the diffuse light arriving at the point with the normals of the facing side: the direct
     *  light of the BAKED lights (and of the MIXED lights when 'includeMixedDirect'), the emitters and the sky, plus
     *  the indirect light. 'dominantDirection' accumulates the luminance weighted direction the light came from
     *  (not normalised) when it is not null.
     */
    TVector3 SampleIrradiance( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal,
                               TRandomStream& random, bool includeMixedDirect, TVector3* dominantDirection ) const;

    /** The direct light of the lights and emitters at the point as one sample; the sky is not part of it */
    TVector3 SampleDirect( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal,
                           TRandomStream& random, bool includeMixedDirect, TVector3* dominantDirection ) const;

    /**
     *  The radiance that arrives at 'origin' along the unit direction 'direction' as one path sample: the sky when
     *  the ray escapes, otherwise the emission of the surface (when 'includeEmission') plus the light it reflects.
     */
    TVector3 TraceRadiance( const TVector3& origin, const TVector3& direction, TRandomStream& random, bool includeEmission ) const;

    /** One visibility sample of light 'lightIndex' from the point: 1 when the (jittered) shadow ray reaches the light, otherwise 0 */
    Float32 SampleLightVisibility( UInt32 lightIndex, const TVector3& position, const TVector3& geometricNormal, TRandomStream& random ) const;

    private:

    TVector3 SampleDirectLight( const CBakeLight& light, const TVector3& position, const TVector3& origin, const TVector3& geometricNormal,
                                const TVector3& shadingNormal, TRandomStream& random, TVector3* dominantDirection ) const;

    TVector3 SampleEmitters( const TVector3& position, const TVector3& origin, const TVector3& geometricNormal,
                             const TVector3& shadingNormal, TRandomStream& random, TVector3* dominantDirection ) const;

    /** Light reflected at a hit towards the ray that found it, without emission, for 'bouncesLeft' further bounces */
    TVector3 ShadeHit( const CBakeHit& hit, UInt32 bouncesLeft, TRandomStream& random ) const;

    /** The indirect radiance arriving at a point from one cosine sampled path of at most 'bouncesLeft' bounces; sky added at the escape */
    TVector3 SampleIndirect( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal, UInt32 bouncesLeft,
                             TRandomStream& random, TVector3* dominantDirection ) const;

    const CBakeGeometry& m_geometry;
    const CBakeSettings& m_settings;
    UInt32 m_lightCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CPATHTRACER_H ? */

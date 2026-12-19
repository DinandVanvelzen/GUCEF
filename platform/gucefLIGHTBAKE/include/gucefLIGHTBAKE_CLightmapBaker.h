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


#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H
#define GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_LIGHTBAKE_CPATHTRACER_H
#include "gucefLIGHTBAKE_CPathTracer.h"
#define GUCEF_LIGHTBAKE_CPATHTRACER_H
#endif /* GUCEF_LIGHTBAKE_CPATHTRACER_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H
#include "gucefLIGHTBAKE_CLightmapPage.h"
#define GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H ? */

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
 *  Computes the light of the covered texels of a rasterised page.
 *
 *  - Radiance: the mean of 'samples per texel' samples of the diffuse light at the texel: the direct light of
 *    BAKED lights and emitters (MIXED lights are left out: they are in the shadow mask), the sky and the indirect
 *    light of all lights.
 *  - Direction: when the page has the direction plane, the luminance weighted mean direction of the incoming
 *    light and the rebalancing factor dot( normal, direction ) + 0.5 clamped to at least 1e-4.
 *  - Shadow mask: when the page has the shadow mask plane, for the first four MIXED lights (the order of the
 *    scene) the fraction of unoccluded jittered shadow rays; GetShadowMaskLights gives the lights of the channels.
 *  - Determinism: the texel with index i of page p draws from a generator seeded by the seed of the settings, p and
 *    i; the result does not depend on the thread count.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightmapBaker
{
    public:

    CLightmapBaker( const CPathTracer& tracer );

    /** The scene lights (indices) of the shadow mask channels 0 ...; at most CLightmapPage::MaxShadowMaskChannels */
    static void GetShadowMaskLights( const CBakeScene& scene, GUCEF::vector< UInt32 >& lightIndices );

    /**
     *  Bakes the covered texels of 'page'. A set cancel flag stops the bake and leaves unfinished tiles zero.
     *  Returns the number of texels that were baked; 'progressTexels' is incremented per baked texel when it is not null.
     */
    UInt32 Bake( UInt32 pageIndex, CLightmapPage& page, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >* progressTexels ) const;

    private:

    const CPathTracer& m_tracer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H ? */

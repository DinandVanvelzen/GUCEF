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


#ifndef GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H
#define GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H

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

#ifndef GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H
#include "gucefLIGHTBAKE_CBakedReflectionProbe.h"
#define GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H
#endif /* GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H ? */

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
 *  Bakes reflection probes: for every texel of the 6 faces of a cube map of the probe size the radiance that arrives
 *  at the probe position from the texel direction, as the mean of 'reflection probe samples' paths of the path
 *  tracer (the first surface hit shows its emission and the light it reflects, rays that escape show the sky), followed by the
 *  specular prefilter of IMAGE::CCubemapPrefilter with the given convention.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CReflectionProbeBaker
{
    public:

    CReflectionProbeBaker( const CPathTracer& tracer );

    /**
     *  Bakes the probe at 'position'; 'probeIndex' seeds its random numbers. False when the bake was cancelled
     *  through the flag or the size is not usable (the size must be at least 1).
     */
    bool Bake( const TVector3& position, UInt32 probeIndex, IMAGE::CCubemapPrefilter::TConvention convention, CBakedReflectionProbe& probe,
               const MT::CTAtomic< bool >* cancelFlag ) const;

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

#endif /* GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H ? */

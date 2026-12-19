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


#ifndef GUCEF_LIGHTBAKE_CPROBEBAKER_H
#define GUCEF_LIGHTBAKE_CPROBEBAKER_H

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

#ifndef GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H
#include "gucefLIGHTBAKE_CBakedProbeField.h"
#define GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H
#endif /* GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H ? */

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
 *  Bakes light probes: the radiance that arrives at a position as spherical harmonics up to band 2, from
 *  'probe samples' directions on a Fibonacci sphere (each traced as a path of the path tracer, emission and sky
 *  included), projected with the solid angle weight 4 pi / count.
 *
 *  The grid over the bounds of the scene has the probe spacing of the settings; its cells at positions inside geometry are
 *  dropped. A position is inside geometry when more than half of 14 directions (the 6 axes and 8 diagonals) first hit the
 *  back of a triangle: that is the interior of a solid, whereas the inside of a room modelled with inward facing walls
 *  sees front faces and keeps its probes.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CProbeBaker
{
    public:

    CProbeBaker( const CPathTracer& tracer );

    /** The harmonics of the radiance at 'position'; 'probeIndex' seeds the random numbers of the probe */
    void BakeProbe( const TVector3& position, UInt32 probeIndex, MATH::CSphericalHarmonicsL2& harmonics ) const;

    /** True when the position lies inside geometry (see the class description) */
    bool IsInsideGeometry( const TVector3& position ) const;

    /**
     *  Bakes the grid over the bounds of the scene. Returns false when the scene has no bounds or the bake was
     *  cancelled through the flag; 'progressCells' is incremented per finished cell when it is not null.
     */
    bool BakeField( CBakedProbeField& field, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >* progressCells ) const;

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

#endif /* GUCEF_LIGHTBAKE_CPROBEBAKER_H ? */

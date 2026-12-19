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


#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H
#define GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  An edge avoiding a-trous wavelet filter for the radiance of a page: every iteration blurs with the 5 tap B3 spline
 *  kernel at twice the step of the iteration before, the weight of a neighbour falling off with the world distance
 *  of its position and with the angle between the normals, so the filter does not cross creases and chart seams.
 *  Only covered texels take part. The radiance of a page that holds no variance stays what it was: a uniform
 *  page is a fixed point of the filter.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightmapDenoiser
{
    public:

    CLightmapDenoiser( void );

    /**
     *  Filters the radiance plane of 'page' with 'iterations' passes. 'texelSize' is the world size of a texel in metres;
     *  the position weight uses a distance of 2 texel sizes times the step of the pass.
     */
    void Denoise( CLightmapPage& page, UInt32 iterations, Float32 texelSize ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H ? */

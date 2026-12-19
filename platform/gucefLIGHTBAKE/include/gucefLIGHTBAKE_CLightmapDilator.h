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


#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H
#define GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H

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
 *  Fills the texels around the charts of a page (the padding) with the light of the covered texels next to them,
 *  so that bilinear filtering at a chart edge does not read black. Every pass fills the uncovered texels that touch a
 *  filled texel (8 neighbourhood) with the mean of those neighbours and marks them with coverage 3.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightmapDilator
{
    public:

    CLightmapDilator( void );

    /** Runs 'passes' passes over the radiance, direction and shadow mask planes; returns the number of filled texels */
    UInt32 Dilate( CLightmapPage& page, UInt32 passes ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H ? */

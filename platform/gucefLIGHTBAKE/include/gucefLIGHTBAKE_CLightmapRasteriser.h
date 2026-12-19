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


#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H
#define GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#include "gucefLIGHTBAKE_CBakeScene.h"
#define GUCEF_LIGHTBAKE_CBAKESCENE_H
#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVATLAS_H
#include "gucefLIGHTBAKE_CUvAtlas.h"
#define GUCEF_LIGHTBAKE_CUVATLAS_H
#endif /* GUCEF_LIGHTBAKE_CUVATLAS_H ? */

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
 *  Turns the triangles of the atlas that landed on one page into texels: for every texel the world position and
 *  the normals of the surface point the texel stands for.
 *
 *  - A texel whose centre lies inside a triangle gets coverage 2 and the position at its centre.
 *  - A texel that a triangle overlaps without containing the centre gets coverage 1 (conservative coverage) and
 *    the position of the point of the triangle nearest to the centre. It only takes a texel no triangle has the
 *    centre of; the first triangle in the order of the meshes and triangles wins.
 *  Triangles of either winding in the page are accepted. The page must be sized as the atlas pages.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightmapRasteriser
{
    public:

    CLightmapRasteriser( void );

    /**
     *  Fills the position, normal, geometric normal and coverage planes of 'page' (sized and cleared here) with the
     *  triangles of page 'pageIndex' of the atlas. Returns the number of covered texels.
     */
    UInt32 Rasterise( const CBakeScene& scene, const CUvAtlas& atlas, UInt32 pageIndex, bool hasDirection, bool hasShadowMask, CLightmapPage& page ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H ? */

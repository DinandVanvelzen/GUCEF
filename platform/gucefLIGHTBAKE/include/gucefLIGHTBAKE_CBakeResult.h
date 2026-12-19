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


#ifndef GUCEF_LIGHTBAKE_CBAKERESULT_H
#define GUCEF_LIGHTBAKE_CBAKERESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

class CLightBaker;

/**
 *  The outcome of a lightmap bake: the atlas (per scene mesh the unwrapped mesh, the page of every triangle and its
 *  lightmap UV) and the baked pages. The shadow mask channel c belongs to the scene light GetShadowMaskLight( c ).
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeResult
{
    public:

    CBakeResult( void );

    const CUvAtlas& GetAtlas( void ) const                                  { return m_atlas; }

    UInt32 GetPageCount( void ) const                                       { return (UInt32) m_pages.size(); }
    const CLightmapPage& GetPage( UInt32 index ) const                      { return m_pages[ index ]; }

    UInt32 GetShadowMaskChannelCount( void ) const                          { return (UInt32) m_shadowMaskLights.size(); }
    UInt32 GetShadowMaskLight( UInt32 channel ) const                       { return m_shadowMaskLights[ channel ]; }

    /** The number of texels that were baked, over all pages */
    UInt32 GetBakedTexelCount( void ) const                                 { return m_bakedTexelCount; }

    /** True when the bake was stopped before it was done */
    bool IsCancelled( void ) const                                          { return m_isCancelled; }

    void Clear( void );

    private:

    friend class CLightBaker;

    CUvAtlas m_atlas;
    GUCEF::vector< CLightmapPage > m_pages;
    GUCEF::vector< UInt32 > m_shadowMaskLights;
    UInt32 m_bakedTexelCount;
    bool m_isCancelled;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKERESULT_H ? */

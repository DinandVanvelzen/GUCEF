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


#ifndef GUCEF_LIGHTBAKE_CUVATLAS_H
#define GUCEF_LIGHTBAKE_CUVATLAS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#include "gucefLIGHTBAKE_CBakeScene.h"
#define GUCEF_LIGHTBAKE_CBAKESCENE_H
#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#include "gucefLIGHTBAKE_CBakeSettings.h"
#define GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#endif /* GUCEF_LIGHTBAKE_CBAKESETTINGS_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVATLASMESH_H
#include "gucefLIGHTBAKE_CUvAtlasMesh.h"
#define GUCEF_LIGHTBAKE_CUVATLASMESH_H
#endif /* GUCEF_LIGHTBAKE_CUVATLASMESH_H ? */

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
 *  Unwraps the lightmapped meshes of a scene into lightmap pages with xatlas: charts are grown from the
 *  geometry, scaled to the texel density of the settings (world units are metres, the density is in texels per
 *  metre) and packed with padding into pages of at most the maximum page size. Meshes that have lightmap UV
 *  that are not generated give their UV charts to the chart generator as a hint so that their seams are kept;
 *  all meshes are packed together.
 *
 *  The result holds, per scene mesh, the unwrapped mesh (CUvAtlasMesh) and the size of the pages. Every page
 *  has the same size.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CUvAtlas
{
    public:

    CUvAtlas( void );

    /**
     *  Computes the atlas. A scene without lightmapped triangles gives an atlas of 0 pages. False when a mesh is
     *  invalid, xatlas fails or the generation was cancelled through the flag.
     */
    bool Generate( const CBakeScene& scene, const CBakeSettings& settings, const MT::CTAtomic< bool >* cancelFlag );

    UInt32 GetPageCount( void ) const                                       { return m_pageCount; }
    UInt32 GetPageWidth( void ) const                                       { return m_pageWidth; }
    UInt32 GetPageHeight( void ) const                                      { return m_pageHeight; }

    /** The unwrap of scene mesh 'meshIndex'; meshes that are not lightmapped answer an unwrap without vertices */
    const CUvAtlasMesh& GetMesh( UInt32 meshIndex ) const                   { return m_meshes[ meshIndex ]; }
    UInt32 GetMeshCount( void ) const                                       { return (UInt32) m_meshes.size(); }

    /** The number of charts over all meshes */
    UInt32 GetChartCount( void ) const                                      { return m_chartCount; }

    private:

    GUCEF::vector< CUvAtlasMesh > m_meshes;
    UInt32 m_pageCount;
    UInt32 m_pageWidth;
    UInt32 m_pageHeight;
    UInt32 m_chartCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CUVATLAS_H ? */

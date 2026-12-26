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


#ifndef GUCEF_LIGHTBAKE_CUVATLASMESH_H
#define GUCEF_LIGHTBAKE_CUVATLASMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_MACROS_H
#include "gucefLIGHTBAKE_macros.h"
#define GUCEF_LIGHTBAKE_MACROS_H
#endif /* GUCEF_LIGHTBAKE_MACROS_H ? */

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

class CUvAtlas;
class CUvChartPacker;

/**
 *  The lightmap unwrap of one mesh: the vertices after the charts were split along their seams, each naming the
 *  vertex of the source mesh it came from, the triangles in the order of the source mesh (the triangle t is the
 *  triangle t of the source mesh) and the page every triangle landed on. The lightmap UV are in image
 *  coordinates of the page: u to the right and v downwards, both in 0 ... 1.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CUvAtlasMesh
{
    public:

    CUvAtlasMesh( void );

    /** True for a mesh that was unwrapped; meshes that are not lightmapped have no vertices */
    bool IsAtlased( void ) const                                            { return !m_triangles.empty(); }

    UInt32 GetVertexCount( void ) const                                     { return (UInt32) m_sourceVertices.size(); }
    UInt32 GetTriangleCount( void ) const                                   { return (UInt32) m_pages.size(); }

    /** The vertex of the source mesh that vertex 'vertex' of the unwrapped mesh was made from */
    UInt32 GetSourceVertex( UInt32 vertex ) const                           { return m_sourceVertices[ vertex ]; }
    const TVector2& GetLightmapUv( UInt32 vertex ) const                    { return m_uvs[ vertex ]; }
    UInt32 GetIndex( UInt32 triangle, UInt32 corner ) const                 { return m_triangles[ (size_t) triangle * 3 + corner ]; }
    UInt32 GetTrianglePage( UInt32 triangle ) const                         { return m_pages[ triangle ]; }

    private:

    friend class CUvAtlas;
    friend class CUvChartPacker;

    GUCEF::vector< UInt32 > m_sourceVertices;
    GUCEF::vector< TVector2 > m_uvs;
    GUCEF::vector< UInt32 > m_triangles;
    GUCEF::vector< UInt32 > m_pages;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CUVATLASMESH_H ? */

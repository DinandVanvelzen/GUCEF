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


#ifndef GUCEF_LIGHTBAKE_CBAKEMESH_H
#define GUCEF_LIGHTBAKE_CBAKEMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  An indexed triangle mesh in world space with the attributes the baker uses. The vertex arrays are parallel: the
 *  vertex i has the position, normal, surface UV and lightmap UV at index i of the arrays. Triangles wind counter
 *  clockwise seen from the front, the geometric normal of a triangle is ( b - a ) x ( c - a ).
 *
 *  - Normals: used for shading when HasNormals, otherwise the geometric normal of the triangle is used.
 *  - Surface UV: the coordinates of the albedo and opacity textures of the materials.
 *  - Lightmap UV: the coordinates in the lightmap page. A mesh without usable lightmap UV (HasLightmapUv false) or
 *    with generated ones (IsLightmapUvGenerated) gets a new unwrap from the atlas.
 *  - Each triangle names a material of the scene.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeMesh
{
    public:

    CBakeMesh( void );

    const CORE::CString& GetName( void ) const                              { return m_name; }
    void SetName( const CORE::CString& name )                               { m_name = name; }

    /** Appends a vertex and returns its index */
    UInt32 AddVertex( const TVector3& position, const TVector3& normal, const TVector2& surfaceUv, const TVector2& lightmapUv );

    /** Appends a vertex without normal and UV coordinates */
    UInt32 AddVertex( const TVector3& position );

    /** Appends a triangle of three vertex indices with a material index of the scene */
    void AddTriangle( UInt32 a, UInt32 b, UInt32 c, UInt32 materialIndex );

    UInt32 GetVertexCount( void ) const                                     { return (UInt32) m_positions.size(); }
    UInt32 GetTriangleCount( void ) const                                   { return (UInt32) m_triangleMaterials.size(); }

    const TVector3& GetPosition( UInt32 vertex ) const                      { return m_positions[ vertex ]; }
    const TVector3& GetNormal( UInt32 vertex ) const                        { return m_normals[ vertex ]; }
    const TVector2& GetSurfaceUv( UInt32 vertex ) const                     { return m_surfaceUvs[ vertex ]; }
    const TVector2& GetLightmapUv( UInt32 vertex ) const                    { return m_lightmapUvs[ vertex ]; }
    UInt32 GetIndex( UInt32 triangle, UInt32 corner ) const                 { return m_indices[ (size_t) triangle * 3 + corner ]; }
    UInt32 GetTriangleMaterial( UInt32 triangle ) const                     { return m_triangleMaterials[ triangle ]; }

    bool HasNormals( void ) const                                           { return m_hasNormals; }
    void SetHasNormals( bool hasNormals )                                   { m_hasNormals = hasNormals; }

    bool HasLightmapUv( void ) const                                        { return m_hasLightmapUv; }
    void SetHasLightmapUv( bool hasLightmapUv )                             { m_hasLightmapUv = hasLightmapUv; }

    bool IsLightmapUvGenerated( void ) const                                { return m_isLightmapUvGenerated; }
    void SetIsLightmapUvGenerated( bool isGenerated )                       { m_isLightmapUvGenerated = isGenerated; }

    /** True when the mesh blocks light */
    bool CastsShadow( void ) const                                          { return m_castsShadow; }
    void SetCastsShadow( bool castsShadow )                                 { m_castsShadow = castsShadow; }

    /** True when the mesh gets a lightmap; a mesh that only casts shadows is not unwrapped */
    bool IsLightmapped( void ) const                                        { return m_isLightmapped; }
    void SetIsLightmapped( bool isLightmapped )                             { m_isLightmapped = isLightmapped; }

    /** True when the vertex data has the same length, all indices are in range and the triangle materials exist */
    bool IsValid( void ) const;

    private:

    CORE::CString m_name;
    GUCEF::vector< TVector3 > m_positions;
    GUCEF::vector< TVector3 > m_normals;
    GUCEF::vector< TVector2 > m_surfaceUvs;
    GUCEF::vector< TVector2 > m_lightmapUvs;
    GUCEF::vector< UInt32 > m_indices;
    GUCEF::vector< UInt32 > m_triangleMaterials;
    bool m_hasNormals;
    bool m_hasLightmapUv;
    bool m_isLightmapUvGenerated;
    bool m_castsShadow;
    bool m_isLightmapped;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEMESH_H ? */

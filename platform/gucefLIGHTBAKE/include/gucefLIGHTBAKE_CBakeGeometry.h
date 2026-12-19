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


#ifndef GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H
#define GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#include "gucefLIGHTBAKE_CBakeScene.h"
#define GUCEF_LIGHTBAKE_CBAKESCENE_H
#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEHIT_H
#include "gucefLIGHTBAKE_CBakeHit.h"
#define GUCEF_LIGHTBAKE_CBAKEHIT_H
#endif /* GUCEF_LIGHTBAKE_CBAKEHIT_H ? */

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
 *  The geometry of a bake scene prepared for ray tracing: the triangles of all meshes that cast shadows in one
 *  bounding volume hierarchy (gucefGEOMETRY CTMeshBvh, one index space for the whole scene), per triangle the mesh
 *  and the material, per vertex the shading normal and surface UV, and the list of emissive triangles with the
 *  cumulative distribution used to pick one in proportion to its emitted power.
 *
 *  The scene must outlive this object. Queries are read only and may run on several threads at the same time.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeGeometry
{
    public:

    CBakeGeometry( void );
    ~CBakeGeometry();

    /** Builds the hierarchy for the scene; false for an invalid scene or one without triangles that cast shadows */
    bool Build( const CBakeScene& scene );

    bool IsBuilt( void ) const                                              { return GUCEF_NULL != m_scene; }
    const CBakeScene& GetScene( void ) const                                { return *m_scene; }

    UInt32 GetTriangleCount( void ) const                                   { return (UInt32) m_triangleMesh.size(); }

    /** The distance a ray origin is moved off a surface to avoid hitting that surface again */
    Float32 GetRayBias( void ) const                                        { return m_rayBias; }

    /** The diagonal of the bounds of the geometry */
    Float32 GetExtent( void ) const                                         { return m_extent; }

    /**
     *  The nearest hit along the unit direction within 'maxDistance'; the distance of the hit is measured from the
     *  origin. Triangles of alpha masked materials let the ray pass where their opacity is below the cutoff.
     */
    bool Intersect( const TVector3& origin, const TVector3& direction, Float32 maxDistance, CBakeHit& hit ) const;

    /** True when something blocks the ray within 'maxDistance' */
    bool IsOccluded( const TVector3& origin, const TVector3& direction, Float32 maxDistance ) const;

    /** The number of emissive triangles */
    UInt32 GetEmitterCount( void ) const                                    { return (UInt32) m_emitterTriangles.size(); }

    /**
     *  A point on an emitting triangle chosen in proportion to emitted power, from the three random numbers 'xi'
     *  in [ 0, 1 ). The unit normal is the emitting side of the triangle (the winding normal), 'pdfArea' is the
     *  probability density with respect to surface area. False without emitters.
     */
    bool SampleEmitter( Float32 xi0, Float32 xi1, Float32 xi2, UInt32& triangle, TVector3& point, TVector3& normal, Float32& pdfArea ) const;

    /** The density per unit area with which SampleEmitter picks a point of the triangle; 0 for a triangle that is no emitter */
    Float32 GetEmitterPdfArea( UInt32 triangle ) const                      { return triangle < m_triangleEmitterPdf.size() ? m_triangleEmitterPdf[ triangle ] : 0.0f; }

    /**
     *  The radiance an emitting triangle sends into the unit direction 'direction' (away from the triangle): zero
     *  for a triangle without emission and for the back of a one sided emitter.
     */
    TVector3 GetEmission( UInt32 triangle, const TVector3& direction ) const;

    /** The material and mesh of a triangle */
    UInt32 GetTriangleMaterial( UInt32 triangle ) const                     { return m_triangleMaterial[ triangle ]; }
    UInt32 GetTriangleMeshIndex( UInt32 triangle ) const                    { return m_triangleMesh[ triangle ]; }
    UInt32 GetTriangleSourceIndex( UInt32 triangle ) const                  { return m_triangleSource[ triangle ]; }

    /** The unit winding normal of a triangle */
    TVector3 GetTriangleNormal( UInt32 triangle ) const;

    /** The vertex position of corner 0, 1 or 2 of a triangle */
    TVector3 GetTriangleVertex( UInt32 triangle, UInt32 corner ) const;

    private:

    CBakeGeometry( const CBakeGeometry& src );
    CBakeGeometry& operator=( const CBakeGeometry& src );

    typedef GEOMETRY::CTTriangleMesh< Float32 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float32 > TBvh;

    TVector3 InterpolateNormal( UInt32 triangle, Float32 u, Float32 v ) const;
    TVector2 InterpolateUv( UInt32 triangle, Float32 u, Float32 v ) const;

    const CBakeScene* m_scene;
    TMesh m_mesh;
    TBvh m_bvh;
    GUCEF::vector< UInt32 > m_triangleMesh;
    GUCEF::vector< UInt32 > m_triangleSource;
    GUCEF::vector< UInt32 > m_triangleMaterial;
    GUCEF::vector< TVector3 > m_vertexNormals;
    GUCEF::vector< TVector2 > m_vertexUvs;
    GUCEF::vector< UInt32 > m_emitterTriangles;
    GUCEF::vector< Float32 > m_emitterCdf;
    GUCEF::vector< Float32 > m_emitterArea;
    GUCEF::vector< Float32 > m_triangleEmitterPdf;
    Float32 m_emitterPowerTotal;
    Float32 m_rayBias;
    Float32 m_extent;
    bool m_hasMaskedMaterials;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H ? */

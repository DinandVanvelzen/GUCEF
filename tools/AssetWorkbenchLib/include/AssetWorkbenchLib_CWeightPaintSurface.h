/*
 *  AssetWorkbenchLib: the surface the weight paint brush works on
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H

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

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#include "gucefGEOMETRY_CTMeshGeodesicDistance.h"
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The surface of the skinned mesh of a rig edit scene for the weight paint brush: the vertices of every submesh of the mesh,
 *  numbered through (global vertices), welded by position (so that the split vertices of UV seams paint as one), a bounding volume
 *  hierarchy to pick with and the edge graph for distances along the surface.
 *
 *  Capture() copies the positions and triangles of the scene on the thread that owns it; Build() does the work and may run on a
 *  thread of a pool. The geometry of a model does not change by rig edits. SetPosition() with Refit() moves the surface to a
 *  posed shape (picking then hits what is seen); the distances along the surface stay those of the rest pose.
 *
 *  Query() is the area of one dab. It allocates nothing: its arrays have the size of the mesh. Its cost follows the area it
 *  reaches, not the size of the mesh.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightPaintSurface
{
    public:

    typedef GEOMETRY::CTTriangleMesh< Float32 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float32 > TBvh;
    typedef GEOMETRY::CTMeshGeodesicDistance< Float32 > TGeodesic;
    typedef MATH::CTPoint3D< Float32 > TPoint;
    typedef MATH::CTVector3D< Float32 > TVector;
    typedef GEOMETRY::CTRay3D< Float32 > TRay;

    /** The vertices of one submesh among the global ones */
    struct SSpan
    {
        UInt32 first;
        UInt32 count;
        bool paintable;     /**< the submesh is skinned */
    };
    typedef GUCEF::vector< SSpan > TSpanVector;

    /** A point of the surface */
    struct SHit
    {
        UInt32 triangle;    /**< of the welded mesh */
        TPoint point;
        TVector normal;     /**< unit, towards the origin of the ray */
    };

    /** The welding tolerance, in metres (that of the skin weight solver) */
    static const Float32 WeldTolerance;

    CWeightPaintSurface( void );

    /** Copies the geometry of a mesh of the scene; false with the reason when it has no triangles */
    bool Capture( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, CORE::CString& problem );

    /** Welds, and builds the hierarchy and the edge graph from what was captured; on any thread */
    bool Build( CORE::CString& problem );

    void Clear( void );

    bool IsBuilt( void ) const;

    UInt32 GetMeshIndex( void ) const;

    /** The global vertices: those of every submesh, in the order of the submeshes */
    UInt32 GetVertexCount( void ) const;
    UInt32 GetTriangleCount( void ) const;
    UInt32 GetWeldCount( void ) const;
    const TSpanVector& GetSpans( void ) const;
    bool IsPaintable( UInt32 vertex ) const;

    /** The welded vertex of a global vertex */
    UInt32 GetWeldOf( UInt32 vertex ) const;

    /** The global vertices of a welded vertex */
    UInt32 GetWeldVertexCount( UInt32 weld ) const;
    const UInt32* GetWeldVertices( UInt32 weld ) const;

    /** The welded vertex of a corner (0, 1, 2) of a triangle of the welded mesh */
    UInt32 GetTriangleWeld( UInt32 triangle, UInt32 corner ) const;

    /** The welded vertices joined to one by an edge */
    UInt32 GetNeighbourCount( UInt32 weld ) const;
    const UInt32* GetNeighbours( UInt32 weld ) const;

    /** Where a welded vertex is in the rest pose, and where it is now */
    const TPoint& GetRestPosition( UInt32 weld ) const;
    const TPoint& GetPosition( UInt32 weld ) const;

    /** Moves a welded vertex of the surface that is picked; Refit() follows the moves */
    void SetPosition( UInt32 weld, const TPoint& position );
    void Refit( void );

    /** The surface back in its rest pose (refitted when it was moved) */
    void ResetPositions( void );
    bool IsPosed( void ) const;

    /** The length of the diagonal of the bounds of the rest pose */
    Float32 GetSize( void ) const;

    /** The first point of the surface on the ray; false when it misses */
    bool Pick( const TRay& ray, SHit& hit ) const;

    /** The point of the surface nearest to a point; its normal is that of the triangle */
    bool FindNearest( const TPoint& near, SHit& hit ) const;

    /**
     *  The welded vertices within 'radius' of a point of the surface, along the surface (the other side of a thin part is not
     *  reached) or straight; their number. GetQueryWeld() and GetQueryDistance() name them
     */
    UInt32 Query( const SHit& hit, Float32 radius, bool alongSurface );
    UInt32 GetQueryCount( void ) const;
    UInt32 GetQueryWeld( UInt32 index ) const;
    Float32 GetQueryDistance( UInt32 index ) const;

    private:

    CWeightPaintSurface( const CWeightPaintSurface& src );
    CWeightPaintSurface& operator=( const CWeightPaintSurface& src );

    private:

    UInt32 m_meshIndex;
    TSpanVector m_spans;
    GUCEF::vector< Float32 > m_positions;       /**< captured: x, y, z of every global vertex */
    GUCEF::vector< UInt32 > m_indices;          /**< captured: global vertices */
    GUCEF::vector< UInt32 > m_weldOf;
    GUCEF::vector< UInt32 > m_weldStart;        /**< weld count + 1 */
    GUCEF::vector< UInt32 > m_weldVertices;
    GUCEF::vector< TPoint > m_rest;
    TMesh m_mesh;                               /**< welded */
    TBvh m_bvh;
    TGeodesic m_geodesic;
    GUCEF::vector< UInt32 > m_queryWelds;
    GUCEF::vector< Float32 > m_queryDistances;
    GUCEF::vector< UInt32 > m_stamps;
    UInt32 m_stamp;
    UInt32 m_queryCount;
    Float32 m_size;
    bool m_built;
    bool m_posed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H ? */

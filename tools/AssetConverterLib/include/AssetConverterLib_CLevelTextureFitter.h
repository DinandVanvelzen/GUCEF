/*
 *  AssetConverterLib: texture coordinates of the reduced levels of a mesh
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

#ifndef ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#define ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives the triangles of the reduced levels of a submesh corners that belong together in the texture.
 *
 *  A reduction that keeps the vertices of the mesh moves corners over the seams of the texture coordinates: a triangle then has
 *  its corners in different islands and shows the texture between them, which belongs to other places. The more islands
 *  the texture has, the more triangles this happens to. Here a triangle whose corners are connected in the texture, over the
 *  triangles of the full detail around it, stays as it is. Another gets the coordinates of the island that fits the
 *  surface below it best: each corner those of the nearest point of the island. The measure is the distance between a
 *  point of the triangle and the place of the full detail whose texture it shows.
 *
 *  A corner with a vertex of the island at its place uses that vertex. Otherwise it gets a vertex of its own, behind those of the
 *  submesh: a copy of the vertex at that place (position, influences, colours, morph targets) with the normal that fits the
 *  island, and the texture coordinates and the tangent of the island. Triangles and levels share the vertices they have in common.
 *  The number of triangles, their places and the first level do not change.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CLevelTextureFitter
{
    public:

    typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

    /** The submesh has the triangles of the full detail. It has to stay alive and unchanged until Apply() */
    explicit CLevelTextureFitter( CAssetSubMesh& subMesh );

    ~CLevelTextureFitter();

    /**
     *  Fits the triangles of a level that uses the vertices of the submesh; the number of triangles that changed. The indices can be
     *  those of vertices that Apply() adds. Nothing changes for a submesh without texture coordinates or with incomplete streams
     */
    UInt32 FitLevel( TUInt32Vector& indices );

    /** Adds the vertices of the fitted levels to the submesh; their number. The fitter cannot be used after it */
    UInt32 Apply( void );

    private:

    typedef GEOMETRY::TFloat64TriangleMesh TMesh;
    typedef GEOMETRY::TFloat64MeshBvh TBvh;
    typedef TMesh::TPoint TPoint;
    typedef TMesh::TVector TVector;
    typedef TMesh::TTriangle TTriangle;

    /** Where a corner is in the full detail: the weights of the corners of a triangle */
    class CPlace
    {
        public:

        UInt32 triangle;
        TVector weights;
        UInt32 vertex;          /**< the vertex of the triangle at the place of the corner, or NoIndex */
        TPoint uv;
    };

    /** Collects the triangles of a query */
    class CTriangleCollector
    {
        public:

        explicit CTriangleCollector( TUInt32Vector& triangles ) : m_triangles( triangles ) {}
        bool Visit( UInt32 triangle ) { m_triangles.push_back( triangle ); return true; }

        private:

        TUInt32Vector& m_triangles;
    };

    static const UInt32 NoIndex = 0xFFFFFFFF;

    CLevelTextureFitter( const CLevelTextureFitter& src );              /**< not implemented */
    CLevelTextureFitter& operator=( const CLevelTextureFitter& src );   /**< not implemented */

    /** Numbers the places of the vertices, and the points: a place with its texture coordinates */
    void FindPoints( void );

    bool IsSamePoint( UInt32 a, UInt32 b ) const;

    static UInt32 FindRoot( TUInt32Vector& parents, UInt32 index );

    /** The triangles of the full detail within the radius, all or those that face the normal */
    void CollectRegion( const TPoint& centre, Float64 radius, const TVector* normal );

    /** Groups the triangles of the region that are connected in the texture */
    void ConnectRegion( void );

    /** The triangles of the region in the group of its triangle 'member' */
    void SelectPatch( UInt32 member );

    /** The first triangle of the region that has the points of all three corners in its group; NoIndex when they are not connected */
    UInt32 FindConnection( const UInt32* corners ) const;

    TTriangle GetUvTriangle( UInt32 triangle ) const;
    TPoint GetUv( UInt32 vertex ) const;

    /** The place of the patch whose texture a coordinate shows, and the distance to it from 'point' */
    Float64 GetDistanceToShown( const TPoint& uv, const TPoint& point ) const;

    /** The mean distance (root of the mean square) between a triangle and what it shows of the patch */
    Float64 Measure( const TPoint* corners, const TPoint* uvs ) const;

    /** The nearest place of the patch; of places as near the one nearest to 'uvNear' in the texture when it is given */
    void Project( const TPoint& point, const TPoint* uvNear, CPlace& place ) const;

    /** The vertex of a corner at a place; one that Apply() adds when the submesh has none */
    UInt32 GetVertex( UInt32 corner, const CPlace& place );

    bool FitTriangle( UInt32* corners );

    CAssetSubMesh& m_subMesh;
    TMesh m_mesh;
    TBvh m_bvh;
    bool m_isUsable;
    UInt32 m_uvSet;                                 /**< the first that the submesh has: the one that is measured */
    TUInt32Vector m_places;                         /**< per vertex the first vertex at its place */
    TUInt32Vector m_nextAtPlace;                    /**< per vertex the next one at its place, NoIndex behind the last */
    TUInt32Vector m_points;                         /**< per vertex the first vertex that is the same point */
    TUInt32Vector m_islands;                        /**< per point its island */
    TUInt32Vector m_region;                         /**< triangles */
    TUInt32Vector m_groups;                         /**< per triangle of the region */
    TUInt32Vector m_pointTriangle;                  /**< per point the first triangle of the region with it */
    TUInt32Vector m_patch;                          /**< triangles */
    Float64 m_patchScale;                           /**< the length on the surface of one unit of the texture */

    TUInt32Vector m_sources;                        /**< per added vertex the one it is a copy of */
    GUCEF::vector< CAssetSubMesh::TFloatVector > m_addedUvs;    /**< per UV set */
    CAssetSubMesh::TFloatVector m_addedTangents;
    GUCEF::map< UInt32, TUInt32Vector > m_copies;   /**< the added vertices of a vertex */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H ? */

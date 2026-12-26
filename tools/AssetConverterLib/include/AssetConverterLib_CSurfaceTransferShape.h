/*
 *  AssetConverterLib: the triangles of a mesh for the rays of a surface transfer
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CAssetMesh;

/**
 *  The triangles of the submeshes of a mesh in one hierarchy for rays and closest points, each with where it came from.
 *
 *  The vertices are those of the submeshes, one submesh behind the other. Triangles whose indices are outside the vertices are left out.
 *  The queries can be made by many threads at once and do not allocate.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CSurfaceTransferShape
{
    public:

    typedef MATH::TFloat32Vector3D TVector3;
    typedef GEOMETRY::TFloat32TriangleMesh TMesh;
    typedef GEOMETRY::TFloat32MeshBvh TBvh;
    typedef GUCEF::vector< bool > TBoolVector;

    /** Where a triangle comes from */
    class ASSETCONVERTERLIB_PRIVATE_CPP COrigin
    {
        public:

        UInt32 subMesh;
        UInt32 triangle;    /**< of the submesh */

        COrigin( UInt32 theSubMesh, UInt32 theTriangle );
    };

    CSurfaceTransferShape( void );

    ~CSurfaceTransferShape();

    /**
     *  @param isWanted per submesh whether its triangles are taken; empty for all
     *  @return false, with the reason, without triangles or with a position that is no number
     */
    bool Build( const CAssetMesh& mesh, const TBoolVector& isWanted, CORE::CString& problem );

    void Clear( void );

    const TMesh& GetMesh( void ) const                              { return m_mesh; }
    const TBvh& GetBvh( void ) const                                { return m_bvh; }
    UInt32 GetTriangleCount( void ) const                           { return (UInt32) m_origins.size(); }
    const COrigin& GetOrigin( UInt32 triangle ) const               { return m_origins[ triangle ]; }

    /** The largest side of the bounds of the triangles */
    Float32 GetLargestSide( void ) const                            { return m_largestSide; }

    /** The unit normal of the plane of a triangle, zero without an area */
    const TVector3& GetFaceNormal( UInt32 triangle ) const          { return m_bvh.GetFaceNormal( triangle ); }

    /** The point with the weights 1 - u - v, u and v of the corners */
    TVector3 GetPoint( UInt32 triangle, Float32 u, Float32 v ) const;

    TVector3 GetCorner( UInt32 triangle, UInt32 corner ) const;

    /** The weights of the second and the third corner for a point of the plane of the triangle, limited to the triangle */
    void GetWeights( UInt32 triangle, const TVector3& point, Float32& u, Float32& v ) const;

    /** The nearest hit of the ray from 'from' in the direction of unit length within 'length' */
    bool RayCast( const TVector3& from, const TVector3& direction, Float32 length, TBvh::TRayHit& hit ) const;

    /** Whether anything is hit within 'length' */
    bool RayTest( const TVector3& from, const TVector3& direction, Float32 length ) const;

    private:

    typedef GUCEF::vector< COrigin > TOriginVector;

    CSurfaceTransferShape( const CSurfaceTransferShape& src );             /**< not implemented: the hierarchy refers to the mesh */
    CSurfaceTransferShape& operator=( const CSurfaceTransferShape& src );  /**< not implemented */

    TMesh m_mesh;
    TBvh m_bvh;
    TOriginVector m_origins;
    Float32 m_largestSide;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

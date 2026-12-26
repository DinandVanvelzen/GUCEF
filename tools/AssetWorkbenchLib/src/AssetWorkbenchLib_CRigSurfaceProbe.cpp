/*
 *  AssetWorkbenchLib: the surface of a model as the bone tools see it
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "AssetWorkbenchLib_CRigSurfaceProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float64 CRigSurfaceProbe::WeldTolerance = 1e-5;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigSurfaceProbe::CRigSurfaceProbe( void )
    : m_fitter()
    , m_built( false )
    , m_sourceVertexCount( 0 )
    , m_triangleCount( 0 )
    , m_size( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigSurfaceProbe::Clear( void )
{GUCEF_TRACE;

    m_built = false;
    m_sourceVertexCount = 0;
    m_triangleCount = 0;
    m_size = 0.0;
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::Build( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    // the meshes that nodes show, each once
    GUCEF::vector< UInt8 > used( scene.m_meshes.size(), 0 );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh >= 0 && (size_t) scene.m_nodes[ n ].mesh < used.size() )
            used[ scene.m_nodes[ n ].mesh ] = 1;
    UInt32 vertexCount = 0, triangleCount = 0;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        if ( 0 == used[ m ] )
            continue;
        vertexCount += scene.m_meshes[ m ].GetVertexCount();
        triangleCount += scene.m_meshes[ m ].GetTriangleCount();
    }
    TFitter::TMesh mesh;
    mesh.Reserve( vertexCount, triangleCount );
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        if ( 0 == used[ m ] )
            continue;
        const ASSETCONVERTER::CAssetMesh& assetMesh = scene.m_meshes[ m ];
        for ( size_t s=0; s<assetMesh.subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = assetMesh.subMeshes[ s ];
            const UInt32 first = mesh.GetVertexCount();
            const UInt32 count = subMesh.GetVertexCount();
            for ( UInt32 v=0; v<count; ++v )
            {
                const Float32* p = &subMesh.m_positions[ (size_t) v * 3 ];
                mesh.AddVertex( TPoint( (Float64) p[ 0 ], (Float64) p[ 1 ], (Float64) p[ 2 ] ) );
            }
            for ( size_t i=0; i+2<subMesh.m_indices.size(); i += 3 )
            {
                const UInt32 a = subMesh.m_indices[ i ], b = subMesh.m_indices[ i + 1 ], c = subMesh.m_indices[ i + 2 ];
                if ( a < count && b < count && c < count && a != b && b != c && a != c )
                    mesh.AddTriangle( first + a, first + b, first + c );
            }
        }
    }
    if ( mesh.IsEmpty() )
    {
        problem = "the model has no triangles";
        return false;
    }
    m_sourceVertexCount = mesh.GetVertexCount();
    m_triangleCount = mesh.GetTriangleCount();
    if ( !m_fitter.Prepare( mesh, WeldTolerance ) )
    {
        Clear();
        problem = "the surface of the model cannot be prepared for picking";
        return false;
    }
    m_size = m_fitter.GetBvh().GetBounds().GetExtents().GetLength();
    m_built = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::IsBuilt( void ) const
{GUCEF_TRACE;

    return m_built;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigSurfaceProbe::GetSourceVertexCount( void ) const
{GUCEF_TRACE;

    return m_sourceVertexCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigSurfaceProbe::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return m_triangleCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigSurfaceProbe::GetWeldedVertexCount( void ) const
{GUCEF_TRACE;

    return m_built ? m_fitter.GetWeldedMesh().GetVertexCount() : 0;
}

/*-------------------------------------------------------------------------*/

Float64
CRigSurfaceProbe::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::Pick( const TRay& ray, TPoint& point, TVector& normal ) const
{GUCEF_TRACE;

    if ( !m_built )
        return false;
    TFitter::TBvh::TRayHit hit;
    if ( !m_fitter.GetBvh().RayCast( ray, MATH::CTNumericTraits< Float64 >::Max(), hit ) )
        return false;
    point = hit.point;
    normal = hit.normal;
    TVector unit;
    if ( normal.TryNormalize( unit, 0.0 ) )
        normal = unit;
    // the side the ray comes from: a model with inward triangles still gets an outward normal for the chord
    if ( normal.Dot( ray.direction.AsVector() ) > 0.0 )
        normal = -normal;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::PlaceJoint( const TPoint& surfacePoint, const TVector& normal, const TPoint& parentJoint, TPoint& joint, Float64& radius )
{GUCEF_TRACE;

    if ( !m_built )
        return false;
    TFitter::SVolumeCentre centre;
    if ( !m_fitter.FindVolumeCentre( surfacePoint, normal, parentJoint, 0.0, centre ) )
        return false;
    joint = centre.centre;
    radius = centre.localRadius;
    return true;
}

/*-------------------------------------------------------------------------*/

CRigSurfaceProbe::TFitter::EFitStatus
CRigSurfaceProbe::FitChain( const TFitter::SParameters& parameters, TFitter::SResult& result )
{GUCEF_TRACE;

    if ( !m_built )
    {
        result = TFitter::SResult();
        result.status = TFitter::FITSTATUS_NOT_PREPARED;
        return result.status;
    }
    return m_fitter.Fit( parameters, result );
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::GetNearestSurfacePoint( const TPoint& near, TPoint& point, TVector& normal ) const
{GUCEF_TRACE;

    if ( !m_built )
        return false;
    TFitter::TBvh::TClosestPoint closest;
    if ( !m_fitter.GetBvh().GetClosestPoint( near, MATH::CTNumericTraits< Float64 >::Max(), closest ) )
        return false;
    point = closest.point;
    TVector n = m_fitter.GetWeldedMesh().GetTriangle( closest.triangle ).GetNormalVector();
    if ( !n.TryNormalize( normal, 0.0 ) )
        return false;
    // outward: a ray from just outside the surface crosses it an even number of times
    TFitter::TDirection direction;
    if ( TFitter::TDirection::TryCreate( normal, direction ) )
    {
        const TRay ray( point + normal * ( m_size * 1e-5 + 1e-9 ), direction );
        GUCEF::vector< TFitter::TBvh::TRayHit > hits;
        if ( 1 == ( m_fitter.GetBvh().RayCastAll( ray, MATH::CTNumericTraits< Float64 >::Max(), hits, false ) & 1 ) )
            normal = -normal;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigSurfaceProbe::IsInside( const TPoint& point ) const
{GUCEF_TRACE;

    if ( !m_built || !m_fitter.IsWeldedMeshClosed() )
        return false;
    Float64 distance = 0.0;
    if ( !m_fitter.GetBvh().GetSignedDistance( point, MATH::CTNumericTraits< Float64 >::Max(), distance, GUCEF_NULL ) )
        return false;
    return distance < 0.0;
}

/*-------------------------------------------------------------------------*/

const CRigSurfaceProbe::TFitter&
CRigSurfaceProbe::GetFitter( void ) const
{GUCEF_TRACE;

    return m_fitter;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

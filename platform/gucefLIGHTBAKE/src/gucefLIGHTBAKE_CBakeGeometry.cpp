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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATH_SAMPLEWARPING_H
#include "gucefMATH_SampleWarping.h"
#define GUCEF_MATH_SAMPLEWARPING_H
#endif /* GUCEF_MATH_SAMPLEWARPING_H ? */

#ifndef GUCEF_GEOMETRY_SGEORAYHIT_H
#include "gucefGEOMETRY_SGeoRayHit.h"
#define GUCEF_GEOMETRY_SGEORAYHIT_H
#endif /* GUCEF_GEOMETRY_SGEORAYHIT_H ? */

#include "gucefLIGHTBAKE_CBakeGeometry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Rays that pass alpha masked surfaces continue; this bounds the number of continuations */
const UInt32 MaxMaskedPasses = 64;

inline GEOMETRY::CTRay3D< Float32 >
MakeRay( const TVector3& origin, const TVector3& direction )
{
    return GEOMETRY::CTRay3D< Float32 >( MATH::CTPoint3D< Float32 >( origin.x, origin.y, origin.z ),
                                         MATH::CTDirectionVector3D< Float32 >::FromNormalized( direction ) );
}

inline TVector3
ToVector( const MATH::CTPoint3D< Float32 >& point )
{
    return TVector3( point.x, point.y, point.z );
}

}

/*-------------------------------------------------------------------------*/

CBakeGeometry::CBakeGeometry( void )
    : m_scene( GUCEF_NULL )
    , m_mesh()
    , m_bvh()
    , m_triangleMesh()
    , m_triangleSource()
    , m_triangleMaterial()
    , m_vertexNormals()
    , m_vertexUvs()
    , m_emitterTriangles()
    , m_emitterCdf()
    , m_emitterArea()
    , m_triangleEmitterPdf()
    , m_emitterPowerTotal( 0.0f )
    , m_rayBias( 1.0e-4f )
    , m_extent( 0.0f )
    , m_hasMaskedMaterials( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBakeGeometry::~CBakeGeometry()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CBakeGeometry::Build( const CBakeScene& scene )
{GUCEF_TRACE;

    m_scene = GUCEF_NULL;
    m_mesh = TMesh();
    m_bvh.Clear();
    m_triangleMesh.clear();
    m_triangleSource.clear();
    m_triangleMaterial.clear();
    m_vertexNormals.clear();
    m_vertexUvs.clear();
    m_emitterTriangles.clear();
    m_emitterCdf.clear();
    m_emitterArea.clear();
    m_triangleEmitterPdf.clear();
    m_emitterPowerTotal = 0.0f;
    m_hasMaskedMaterials = false;

    if ( !scene.IsValid() )
        return false;

    for ( UInt32 m=0; m<scene.GetMeshCount(); ++m )
    {
        const CBakeMesh& mesh = scene.GetMesh( m );
        if ( !mesh.CastsShadow() || 0 == mesh.GetTriangleCount() )
            continue;

        const UInt32 vertexBase = m_mesh.GetVertexCount();
        for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
        {
            const TVector3& p = mesh.GetPosition( v );
            m_mesh.vertices.push_back( MATH::CTPoint3D< Float32 >( p.x, p.y, p.z ) );
            m_vertexNormals.push_back( mesh.HasNormals() ? mesh.GetNormal( v ) : TVector3( 0.0f, 0.0f, 0.0f ) );
            m_vertexUvs.push_back( mesh.GetSurfaceUv( v ) );
        }
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            m_mesh.AddTriangle( vertexBase + mesh.GetIndex( t, 0 ), vertexBase + mesh.GetIndex( t, 1 ), vertexBase + mesh.GetIndex( t, 2 ) );
            const UInt32 material = mesh.GetTriangleMaterial( t );
            m_triangleMesh.push_back( m );
            m_triangleSource.push_back( t );
            m_triangleMaterial.push_back( material );
            if ( scene.GetMaterial( material ).IsAlphaMasked() )
                m_hasMaskedMaterials = true;
        }
    }

    if ( m_mesh.IsEmpty() || !m_bvh.Build( m_mesh ) )
        return false;
    m_scene = &scene;

    const GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds = m_bvh.GetBounds();
    const TVector3 size( bounds.max.x - bounds.min.x, bounds.max.y - bounds.min.y, bounds.max.z - bounds.min.z );
    m_extent = size.GetLength();
    m_rayBias = m_extent * 2.0e-6f;
    if ( m_rayBias < 1.0e-4f )
        m_rayBias = 1.0e-4f;

    // emitters: the triangles of materials with emission, picked by area times luminance
    Float32 total = 0.0f;
    for ( UInt32 t=0; t<GetTriangleCount(); ++t )
    {
        const CBakeMaterial& material = scene.GetMaterial( m_triangleMaterial[ t ] );
        if ( !material.IsEmissive() )
            continue;
        const TVector3 a = GetTriangleVertex( t, 0 );
        const TVector3 b = GetTriangleVertex( t, 1 );
        const TVector3 c = GetTriangleVertex( t, 2 );
        const Float32 area = 0.5f * ( b - a ).Cross( c - a ).GetLength();
        if ( area <= 0.0f )
            continue;
        const TVector3& e = material.GetEmission();
        const Float32 luminance = MATH::GetRelativeLuminance( e.x, e.y, e.z );
        if ( luminance <= 0.0f )
            continue;
        total += area * luminance;
        m_emitterTriangles.push_back( t );
        m_emitterCdf.push_back( total );
        m_emitterArea.push_back( area );
    }
    m_emitterPowerTotal = total;
    m_triangleEmitterPdf.assign( GetTriangleCount(), 0.0f );
    for ( size_t i=0; i<m_emitterTriangles.size(); ++i )
    {
        const Float32 weight = m_emitterCdf[ i ] - ( i > 0 ? m_emitterCdf[ i - 1 ] : 0.0f );
        m_triangleEmitterPdf[ m_emitterTriangles[ i ] ] = ( weight / total ) / m_emitterArea[ i ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeGeometry::GetTriangleVertex( UInt32 triangle, UInt32 corner ) const
{GUCEF_TRACE;

    return ToVector( m_mesh.vertices[ m_mesh.indices[ (size_t) triangle * 3 + corner ] ] );
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeGeometry::GetTriangleNormal( UInt32 triangle ) const
{GUCEF_TRACE;

    const MATH::CTVector3D< Float32 >& n = m_bvh.GetFaceNormal( triangle );
    return TVector3( n.x, n.y, n.z );
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeGeometry::InterpolateNormal( UInt32 triangle, Float32 u, Float32 v ) const
{GUCEF_TRACE;

    const UInt32* i = &m_mesh.indices[ (size_t) triangle * 3 ];
    const TVector3& n0 = m_vertexNormals[ i[ 0 ] ];
    const TVector3& n1 = m_vertexNormals[ i[ 1 ] ];
    const TVector3& n2 = m_vertexNormals[ i[ 2 ] ];
    return n0 * ( 1.0f - u - v ) + n1 * u + n2 * v;
}

/*-------------------------------------------------------------------------*/

TVector2
CBakeGeometry::InterpolateUv( UInt32 triangle, Float32 u, Float32 v ) const
{GUCEF_TRACE;

    const UInt32* i = &m_mesh.indices[ (size_t) triangle * 3 ];
    const TVector2& a = m_vertexUvs[ i[ 0 ] ];
    const TVector2& b = m_vertexUvs[ i[ 1 ] ];
    const TVector2& c = m_vertexUvs[ i[ 2 ] ];
    return a * ( 1.0f - u - v ) + b * u + c * v;
}

/*-------------------------------------------------------------------------*/

bool
CBakeGeometry::Intersect( const TVector3& origin, const TVector3& direction, Float32 maxDistance, CBakeHit& hit ) const
{GUCEF_TRACE;

    TVector3 start = origin;
    Float32 travelled = 0.0f;
    for ( UInt32 pass=0; pass<MaxMaskedPasses; ++pass )
    {
        GEOMETRY::SRayCastResult< Float32 > result;
        const Float32 remaining = maxDistance - travelled;
        if ( remaining <= 0.0f || !m_bvh.RayCast( MakeRay( start, direction ), remaining, result ) )
            return false;

        const UInt32 triangle = (UInt32) result.featureIndex;
        const UInt32 materialIndex = m_triangleMaterial[ triangle ];
        const CBakeMaterial& material = m_scene->GetMaterial( materialIndex );
        const TVector2 uv = InterpolateUv( triangle, result.u, result.v );
        const TVector3 position = start + direction * result.distance;

        if ( !material.IsOpaqueAt( uv.x, uv.y ) )
        {
            travelled += result.distance + m_rayBias;
            start = position + direction * m_rayBias;
            continue;
        }

        const bool isFrontFace = 0 == ( result.flags & GEOMETRY::RAYHIT_BACKFACE );
        TVector3 geometric = GetTriangleNormal( triangle );
        if ( !isFrontFace )
            geometric = TVector3( -geometric.x, -geometric.y, -geometric.z );

        TVector3 shading = geometric;
        if ( m_scene->GetMesh( m_triangleMesh[ triangle ] ).HasNormals() )
        {
            TVector3 interpolated = InterpolateNormal( triangle, result.u, result.v );
            TVector3 unit;
            if ( interpolated.TryNormalize( unit, 1.0e-8f ) )
            {
                if ( !isFrontFace )
                    unit = TVector3( -unit.x, -unit.y, -unit.z );
                // a shading normal on the far side of the geometric normal is not usable
                if ( unit.Dot( geometric ) > 0.0f )
                    shading = unit;
            }
        }

        hit.Set( triangle, m_triangleMesh[ triangle ], materialIndex, travelled + result.distance, position, geometric, shading, uv, isFrontFace );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBakeGeometry::IsOccluded( const TVector3& origin, const TVector3& direction, Float32 maxDistance ) const
{GUCEF_TRACE;

    if ( !m_hasMaskedMaterials )
        return m_bvh.RayTest( MakeRay( origin, direction ), maxDistance );

    CBakeHit hit;
    return Intersect( origin, direction, maxDistance, hit );
}

/*-------------------------------------------------------------------------*/

bool
CBakeGeometry::SampleEmitter( Float32 xi0, Float32 xi1, Float32 xi2, UInt32& triangle, TVector3& point, TVector3& normal, Float32& pdfArea ) const
{GUCEF_TRACE;

    if ( m_emitterTriangles.empty() || m_emitterPowerTotal <= 0.0f )
        return false;

    const Float32 target = xi0 * m_emitterPowerTotal;
    size_t low = 0;
    size_t high = m_emitterCdf.size() - 1;
    while ( low < high )
    {
        const size_t mid = ( low + high ) / 2;
        if ( m_emitterCdf[ mid ] < target )
            low = mid + 1;
        else
            high = mid;
    }

    triangle = m_emitterTriangles[ low ];
    const Float32 previous = low > 0 ? m_emitterCdf[ low - 1 ] : 0.0f;
    const Float32 weight = m_emitterCdf[ low ] - previous;

    const MATH::CTVector3D< Float32 > barycentric = MATH::UniformTriangle< Float32 >( xi1, xi2 );
    point = GetTriangleVertex( triangle, 0 ) * barycentric.x + GetTriangleVertex( triangle, 1 ) * barycentric.y + GetTriangleVertex( triangle, 2 ) * barycentric.z;
    normal = GetTriangleNormal( triangle );
    pdfArea = ( weight / m_emitterPowerTotal ) / m_emitterArea[ low ];
    return true;
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeGeometry::GetEmission( UInt32 triangle, const TVector3& direction ) const
{GUCEF_TRACE;

    const CBakeMaterial& material = m_scene->GetMaterial( m_triangleMaterial[ triangle ] );
    if ( !material.IsEmissive() )
        return TVector3( 0.0f, 0.0f, 0.0f );
    if ( !material.IsEmissionTwoSided() && GetTriangleNormal( triangle ).Dot( direction ) <= 0.0f )
        return TVector3( 0.0f, 0.0f, 0.0f );
    return material.GetEmission();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

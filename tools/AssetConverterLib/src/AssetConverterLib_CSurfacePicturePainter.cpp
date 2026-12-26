/*
 *  AssetConverterLib: draws a mesh with its materials by rays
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

#ifndef GUCEF_GEOMETRY_SGEORAYHIT_H
#include "gucefGEOMETRY_SGeoRayHit.h"
#define GUCEF_GEOMETRY_SGEORAYHIT_H
#endif /* GUCEF_GEOMETRY_SGEORAYHIT_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "AssetConverterLib_CSurfacePicturePainter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CSurfacePicturePainter::TVector3 TVector3;

/** The surfaces behind each other that a ray passes at most */
const UInt32 MaxLayers = 64;

/** How far a ray goes on behind a surface that lets it through, as a part of the reach */
const Float32 LayerStep = 1.0e-4f;

/** The mirror reflection of a surface that is no metal */
const Float32 DielectricReflection = 0.04f;

/** Below this roughness the highlight of a light without a size is smaller than any pixel */
const Float32 MinRoughness = 0.045f;

Float32
Limited( Float32 value )
{GUCEF_TRACE;

    // written so that a value that is no number gives 0
    return value > 0.0f ? ( value < 1.0f ? value : 1.0f ) : 0.0f;
}

/** The part of the light that the surface sends to the eye, per channel; 1 for a white surface that faces the light */
void
Shade( const CMaterialSurfaceSampler::CSample& sample, const TVector3& normal, const TVector3& towardsEye, const TVector3& towardsLight,
       Float32 lightStrength, Float32 ambientStrength, Float32 shaded[ 3 ] )
{GUCEF_TRACE;

    const Float32 metalness = Limited( sample.metalness );
    const Float32 roughness = sample.roughness > MinRoughness ? Limited( sample.roughness ) : MinRoughness;
    const Float32 lightCosine = Limited( normal.Dot( towardsLight ) );
    const Float32 ambient = ambientStrength * Limited( sample.occlusion );

    // GGX with the joint masking of Smith and the reflection of Schlick, times pi as the diffuse part is not divided by it
    Float32 highlight = 0.0f;
    Float32 grazing = 0.0f;
    TVector3 half;
    if ( lightCosine > 0.0f && ( towardsLight + towardsEye ).TryNormalize( half, 1.0e-6f ) )
    {
        const Float32 eyeCosine = normal.Dot( towardsEye ) > 1.0e-3f ? Limited( normal.Dot( towardsEye ) ) : 1.0e-3f;
        const Float32 halfCosine = Limited( normal.Dot( half ) );
        const Float32 alpha = roughness * roughness;
        const Float32 square = alpha * alpha;
        const Float32 spread = halfCosine * halfCosine * ( square - 1.0f ) + 1.0f;
        const Float32 masking = lightCosine * sqrtf( eyeCosine * eyeCosine * ( 1.0f - square ) + square ) +
                                eyeCosine * sqrtf( lightCosine * lightCosine * ( 1.0f - square ) + square );
        highlight = square / ( spread * spread ) * 0.5f / masking;
        const Float32 rest = 1.0f - Limited( towardsEye.Dot( half ) );
        grazing = rest * rest * rest * rest * rest;
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 colour = sample.colour[ c ] > 0.0f ? sample.colour[ c ] : 0.0f;
        const Float32 diffuse = colour * ( 1.0f - metalness );
        const Float32 mirror = DielectricReflection + ( colour - DielectricReflection ) * metalness;
        const Float32 reflection = mirror + ( 1.0f - mirror ) * grazing;
        shaded[ c ] = Limited( lightStrength * lightCosine * ( diffuse * ( 1.0f - reflection ) + reflection * highlight ) + ambient * ( diffuse + mirror ) + sample.emission[ c ] );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfacePicturePainter::CCamera::CCamera( void )
    : centre( 0.0f, 0.0f, 0.0f )
    , right( 1.0f, 0.0f, 0.0f )
    , up( 0.0f, 1.0f, 0.0f )
    , towards( 0.0f, 0.0f, 1.0f )
    , reach( 1.0f )
    , pixelSize( 1.0f )
    , side( 0 )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CSurfacePicturePainter::COrigin::COrigin( UInt32 theSubMesh, UInt32 theTriangle )
    : subMesh( theSubMesh )
    , triangle( theTriangle )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CSurfacePicturePainter::CSurfacePicturePainter( void )
    : m_surfaces( GUCEF_NULL )
    , m_mesh()
    , m_bvh()
    , m_origins()
    , m_low( 0.0f, 0.0f, 0.0f )
    , m_high( 0.0f, 0.0f, 0.0f )
    , m_towardsLight( 0.0f, 1.0f, 0.0f )
    , m_lightStrength( 1.0f )
    , m_ambientStrength( 0.0f )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CSurfacePicturePainter::~CSurfacePicturePainter()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
bool
CSurfacePicturePainter::SetSurfaces( const CMaterialSurfaceSampler& surfaces, CORE::CString& problem )
{GUCEF_TRACE;

    m_surfaces = GUCEF_NULL;
    m_bvh.Clear();
    m_mesh.Clear();
    m_origins.clear();
    const CAssetMesh* mesh = surfaces.GetMesh();
    if ( GUCEF_NULL == mesh )
    {
        problem = "there is no mesh";
        return false;
    }
    m_mesh.Reserve( mesh->GetVertexCount(), mesh->GetTriangleCount() );
    m_origins.reserve( mesh->GetTriangleCount() );
    for ( UInt32 s=0; s<(UInt32) mesh->subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh->subMeshes[ s ];
        const UInt32 vertexCount = (UInt32) ( subMesh.m_positions.size() / 3 );
        const UInt32 first = m_mesh.GetVertexCount();
        for ( UInt32 v=0; v<vertexCount; ++v )
            m_mesh.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( subMesh.m_positions[ v*3 ], subMesh.m_positions[ v*3+1 ], subMesh.m_positions[ v*3+2 ] ) );
        for ( UInt32 t=0; t<(UInt32) ( subMesh.m_indices.size() / 3 ); ++t )
        {
            const UInt32* corners = &subMesh.m_indices[ (size_t) t * 3 ];
            if ( corners[ 0 ] >= vertexCount || corners[ 1 ] >= vertexCount || corners[ 2 ] >= vertexCount )
                continue;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32* p = &subMesh.m_positions[ (size_t) corners[ c ] * 3 ];
                const TVector3 point( p[ 0 ], p[ 1 ], p[ 2 ] );
                if ( !point.IsFinite() )
                {
                    problem = "submesh " + CORE::UInt32ToString( s ) + " has a position that is no number";
                    return false;
                }
                const bool isFirst = m_origins.empty() && 0 == c;
                m_low = isFirst ? point : TVector3( point.x < m_low.x ? point.x : m_low.x, point.y < m_low.y ? point.y : m_low.y, point.z < m_low.z ? point.z : m_low.z );
                m_high = isFirst ? point : TVector3( point.x > m_high.x ? point.x : m_high.x, point.y > m_high.y ? point.y : m_high.y, point.z > m_high.z ? point.z : m_high.z );
            }
            m_mesh.AddTriangle( first + corners[ 0 ], first + corners[ 1 ], first + corners[ 2 ] );
            m_origins.push_back( COrigin( s, t ) );
        }
    }
    if ( m_origins.empty() || !m_bvh.Build( m_mesh ) )
    {
        problem = "the mesh has no triangles";
        return false;
    }
    m_surfaces = &surfaces;
    return true;
}
/*-------------------------------------------------------------------------*/
void
CSurfacePicturePainter::SetLight( const TVector3& towardsLight, Float32 lightStrength, Float32 ambientStrength )
{GUCEF_TRACE;

    m_towardsLight = towardsLight;
    m_lightStrength = lightStrength;
    m_ambientStrength = ambientStrength;
}
/*-------------------------------------------------------------------------*/
const CSurfacePicturePainter::TVector3&
CSurfacePicturePainter::GetLow( void ) const
{GUCEF_TRACE;

    return m_low;
}
/*-------------------------------------------------------------------------*/
const CSurfacePicturePainter::TVector3&
CSurfacePicturePainter::GetHigh( void ) const
{GUCEF_TRACE;

    return m_high;
}
/*-------------------------------------------------------------------------*/
void
CSurfacePicturePainter::Trace( const CCamera& camera, const TVector3& start, Float32 footprint, Float32 light[ 4 ] ) const
{GUCEF_TRACE;

    typedef GEOMETRY::CTRay3D< Float32 > TRay;

    light[ 0 ] = light[ 1 ] = light[ 2 ] = light[ 3 ] = 0.0f;
    const TRay::TDirection direction = TRay::TDirection::FromNormalized( -camera.towards );
    const Float32 step = LayerStep * camera.reach;
    const Float32 length = 2.0f * camera.reach;
    Float32 travelled = 0.0f;
    for ( UInt32 layer=0; layer<MaxLayers && light[ 3 ] < 0.999f && travelled < length; ++layer )
    {
        const TVector3 from = start - camera.towards * travelled;
        GEOMETRY::TFloat32MeshBvh::TRayHit hit;
        if ( !m_bvh.RayCast( TRay( TRay::TPoint( from.x, from.y, from.z ), direction ), length - travelled, hit ) || hit.featureIndex < 0 )
            return;
        travelled += hit.distance + step;

        const COrigin& origin = m_origins[ (size_t) hit.featureIndex ];
        const CMaterialSurfaceSampler::CSurface& surface = m_surfaces->GetSurface( origin.subMesh );
        const bool isBack = 0 != ( hit.flags & GEOMETRY::RAYHIT_BACKFACE );
        if ( isBack && !surface.doubleSided )
            continue;
        CMaterialSurfaceSampler::CHit at;
        at.subMesh = origin.subMesh;
        at.triangle = origin.triangle;
        at.u = hit.u;
        at.v = hit.v;
        at.footprint = footprint;
        CMaterialSurfaceSampler::CSample sample;
        if ( !m_surfaces->Sample( at, sample ) )
            continue;
        const bool isBlended = ALPHAMODE_BLEND == surface.alphaMode;
        if ( ALPHAMODE_MASK == surface.alphaMode && sample.opacity < surface.alphaCutoff )
            continue;
        const Float32 share = ( 1.0f - light[ 3 ] ) * ( isBlended ? Limited( sample.opacity ) : 1.0f );
        if ( share <= 0.0f )
            continue;
        Float32 shaded[ 3 ];
        Shade( sample, isBack ? -sample.normal : sample.normal, camera.towards, m_towardsLight, m_lightStrength, m_ambientStrength, shaded );
        for ( UInt32 c=0; c<3; ++c )
            light[ c ] += share * shaded[ c ];
        light[ 3 ] += share;
        if ( !isBlended )
            return;
    }
}
/*-------------------------------------------------------------------------*/
void
CSurfacePicturePainter::Draw( const CCamera& camera, UInt32 samplesPerSide, Float32 shift, TTexelVector& texels ) const
{GUCEF_TRACE;

    texels.assign( (size_t) camera.side * camera.side * 4, 0 );
    if ( GUCEF_NULL == m_surfaces || 0 == samplesPerSide )
        return;
    const Float32 middle = 0.5f * (Float32) camera.side + shift;
    const Float32 spacing = 1.0f / (Float32) samplesPerSide;
    const Float32 weight = spacing * spacing;
    const TVector3 plane = camera.centre + camera.towards * camera.reach;
    for ( UInt32 y=0; y<camera.side; ++y )
    {
        for ( UInt32 x=0; x<camera.side; ++x )
        {
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            for ( UInt32 s=0; s<samplesPerSide * samplesPerSide; ++s )
            {
                const Float32 toRight = (Float32) x + ( (Float32) ( s % samplesPerSide ) + 0.5f ) * spacing - middle;
                const Float32 toTop = (Float32) ( camera.side - 1 - y ) + ( (Float32) ( s / samplesPerSide ) + 0.5f ) * spacing - middle;
                Float32 light[ 4 ];
                Trace( camera, plane + camera.right * ( toRight * camera.pixelSize ) + camera.up * ( toTop * camera.pixelSize ), camera.pixelSize * spacing, light );
                for ( UInt32 c=0; c<4; ++c )
                    sum[ c ] += weight * light[ c ];
            }
            if ( sum[ 3 ] <= 0.0f )
                continue;
            UInt8* texel = &texels[ ( (size_t) y * camera.side + x ) * 4 ];
            for ( UInt32 c=0; c<3; ++c )
                texel[ c ] = MATH::NormalizedToByte( MATH::LinearToSrgb( sum[ c ] / sum[ 3 ] ) );
            texel[ 3 ] = MATH::NormalizedToByte( sum[ 3 ] );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

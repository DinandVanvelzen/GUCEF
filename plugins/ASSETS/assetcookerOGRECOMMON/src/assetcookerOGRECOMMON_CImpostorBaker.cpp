/*
 *  assetcookerOGRECOMMON: Bakes the atlases of the impostor of a mesh on the CPU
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
#include <algorithm>

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "assetcookerOGRECOMMON_CImpostorBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CImpostorMath TMath;
typedef TMath::TVector3 TVec;
typedef ASSETCONVERTER::CMaterialSurfaceSampler TSampler;
typedef GUCEF::vector< UInt8 > TUInt8Vector;

Float32
SrgbToLinear( UInt8 value )
{
    const Float32 c = (Float32) value / 255.0f;
    return c <= 0.04045f ? c / 12.92f : powf( ( c + 0.055f ) / 1.055f, 2.4f );
}

UInt8
LinearToSrgb( Float32 linear )
{
    const Float32 c = linear <= 0.0f ? 0.0f : ( linear >= 1.0f ? 1.0f : linear );
    const Float32 s = c <= 0.0031308f ? c * 12.92f : 1.055f * powf( c, 1.0f / 2.4f ) - 0.055f;
    return (UInt8) ( s * 255.0f + 0.5f );
}

UInt8
ToUnorm( Float32 value )
{
    const Float32 c = value <= 0.0f ? 0.0f : ( value >= 1.0f ? 1.0f : value );
    return (UInt8) ( c * 255.0f + 0.5f );
}

Float32
Dot( const TVec& a, const TVec& b )
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

TVec
Normalised( const TVec& v, const TVec& fallback )
{
    const Float32 length = sqrtf( Dot( v, v ) );
    if ( length < 1.0e-12f )
        return fallback;
    return TVec( v.x / length, v.y / length, v.z / length );
}

/** A triangle of the concatenated sub meshes */
struct STriangle
{
    UInt32 subMesh;
    UInt32 triangle;        /**< of the sub mesh */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorBaker::SSettings::SSettings( void )
    : framesPerSide( 8 )
    , atlasSize( 2048 )
    , mapping( SFX::CImpostorMath::MAPPING_HEMI_OCTAHEDRAL )
    , dilation( 4 )
    , hasSphere( false )
    , centre( 0.0f, 0.0f, 0.0f )
    , radius( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorBaker::SResult::SResult( void )
    : framesPerSide( 0 )
    , atlasSize( 0 )
    , mapping( SFX::CImpostorMath::MAPPING_HEMI_OCTAHEDRAL )
    , centre( 0.0f, 0.0f, 0.0f )
    , radius( 0.0f )
    , blended( false )
    , albedoAlpha()
    , normalDepth()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorBaker::CImpostorBaker( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorBaker::~CImpostorBaker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::Bake( const ASSETCONVERTER::CMaterialSurfaceSampler& surfaces, const SSettings& settings, SResult& result, CORE::CString& problem )
{GUCEF_TRACE;

    result = SResult();
    const UInt32 n = settings.framesPerSide;
    if ( 0 == n || 0 == settings.atlasSize || 0 != settings.atlasSize % n )
    {
        problem = "the atlas size " + CORE::UInt32ToString( settings.atlasSize ) + " is not a multiple of the " + CORE::UInt32ToString( n ) + " frames per side";
        return false;
    }
    const UInt32 frameSize = settings.atlasSize / n;
    if ( GUCEF_NULL == surfaces.GetMesh() )
    {
        problem = "the mesh has no triangles";
        return false;
    }
    const ASSETCONVERTER::CAssetMesh& mesh = *surfaces.GetMesh();

    // the triangles of all sub meshes in one mesh
    GEOMETRY::TFloat32TriangleMesh triangleMesh;
    GUCEF::vector< STriangle > triangles;
    Float32 minimum[ 3 ] = { 0, 0, 0 }, maximum[ 3 ] = { 0, 0, 0 };
    bool first = true;
    bool anyBlended = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = (UInt32) ( subMesh.m_positions.size() / 3 );
        const UInt32 offset = triangleMesh.GetVertexCount();
        const TSampler::CSurface& surface = surfaces.GetSurface( (UInt32) s );
        if ( !subMesh.m_indices.empty() && ( surface.emissionFactor[ 0 ] > 0.0f || surface.emissionFactor[ 1 ] > 0.0f || surface.emissionFactor[ 2 ] > 0.0f ) )
        {
            problem = "sub mesh " + CORE::UInt32ToString( (UInt32) s ) + " has emission, which the atlases cannot carry: they hold base colour, coverage, normal and depth, and a lit impostor scales the base colour with the light";
            return false;
        }
        if ( ASSETCONVERTER::ALPHAMODE_BLEND == surface.alphaMode && !subMesh.m_indices.empty() )
            anyBlended = true;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            triangleMesh.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( subMesh.m_positions[ v*3 ], subMesh.m_positions[ v*3+1 ], subMesh.m_positions[ v*3+2 ] ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 p = subMesh.m_positions[ v*3+c ];
                if ( first || p < minimum[ c ] ) minimum[ c ] = p;
                if ( first || p > maximum[ c ] ) maximum[ c ] = p;
            }
            first = false;
        }
        for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
        {
            if ( subMesh.m_indices[ i ] >= vertexCount || subMesh.m_indices[ i+1 ] >= vertexCount || subMesh.m_indices[ i+2 ] >= vertexCount )
                continue;
            STriangle triangle;
            triangle.subMesh = (UInt32) s;
            triangle.triangle = (UInt32) ( i / 3 );
            triangleMesh.AddTriangle( offset + subMesh.m_indices[ i ], offset + subMesh.m_indices[ i+1 ], offset + subMesh.m_indices[ i+2 ] );
            triangles.push_back( triangle );
        }
    }
    if ( triangles.empty() )
    {
        problem = "the mesh has no triangles";
        return false;
    }
    GEOMETRY::TFloat32MeshBvh bvh;
    if ( !bvh.Build( triangleMesh ) )
    {
        problem = "the bounding volume hierarchy of the mesh cannot be built";
        return false;
    }

    TVec centre( 0.5f * ( minimum[ 0 ] + maximum[ 0 ] ), 0.5f * ( minimum[ 1 ] + maximum[ 1 ] ), 0.5f * ( minimum[ 2 ] + maximum[ 2 ] ) );
    Float32 radius = 0.0f;
    for ( size_t m=0; m<mesh.subMeshes.size(); ++m )
        for ( size_t v=0; v+2<mesh.subMeshes[ m ].m_positions.size(); v+=3 )
        {
            const Float32* p = &mesh.subMeshes[ m ].m_positions[ v ];
            radius = std::max( radius, sqrtf( ( p[ 0 ] - centre.x ) * ( p[ 0 ] - centre.x ) + ( p[ 1 ] - centre.y ) * ( p[ 1 ] - centre.y ) + ( p[ 2 ] - centre.z ) * ( p[ 2 ] - centre.z ) ) );
        }
    if ( settings.hasSphere )
    {
        centre = settings.centre;
        radius = settings.radius;
    }
    if ( radius <= 0.0f )
    {
        problem = "the bounding sphere of the mesh has no radius";
        return false;
    }

    result.framesPerSide = n;
    result.atlasSize = settings.atlasSize;
    result.mapping = settings.mapping;
    result.centre = centre;
    result.radius = radius;
    result.blended = anyBlended;
    const size_t texelCount = (size_t) settings.atlasSize * settings.atlasSize;
    result.albedoAlpha.assign( texelCount * 4, 0 );
    result.normalDepth.assign( texelCount * 4, 0 );
    const Float32 epsilon = 1.0e-4f * radius;

    for ( UInt32 fy=0; fy<n; ++fy )
    {
        for ( UInt32 fx=0; fx<n; ++fx )
        {
            const TVec direction = TMath::FrameDirection( settings.mapping, fx, fy, n );
            TVec right, up;
            TMath::FrameBasis( direction, right, up );
            const TVec rayDirection( -direction.x, -direction.y, -direction.z );
            const GEOMETRY::CTRay3D< Float32 >::TDirection rayUnit = GEOMETRY::CTRay3D< Float32 >::TDirection::FromNormalized( rayDirection );
            GUCEF::vector< UInt8 > covered( (size_t) frameSize * frameSize, 0 );
            const size_t frameBase = ( (size_t) fy * frameSize ) * settings.atlasSize + (size_t) fx * frameSize;

            for ( UInt32 py=0; py<frameSize; ++py )
            {
                for ( UInt32 px=0; px<frameSize; ++px )
                {
                    const Float32 s = ( (Float32) px + 0.5f ) / (Float32) frameSize;
                    const Float32 t = 1.0f - ( (Float32) py + 0.5f ) / (Float32) frameSize;
                    const Float32 a = ( 2.0f * s - 1.0f ) * radius, b = ( 2.0f * t - 1.0f ) * radius;
                    const TVec start( centre.x + right.x * a + up.x * b + direction.x * 2.0f * radius,
                                      centre.y + right.y * a + up.y * b + direction.y * 2.0f * radius,
                                      centre.z + right.z * a + up.z * b + direction.z * 2.0f * radius );
                    const size_t texel = frameBase + (size_t) py * settings.atlasSize + px;
                    Float32 travelled = 0.0f;
                    TVec origin = start;
                    // front to back: the colour and opacity so far, and the layer that contributes most (its normal and depth)
                    Float32 accumulated[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    Float32 opacity = 0.0f, bestWeight = 0.0f, bestDepth = 0.0f;
                    TVec bestNormal( direction.x, direction.y, direction.z );
                    for ( UInt32 attempt=0; attempt<64 && opacity < 0.999f; ++attempt )
                    {
                        GEOMETRY::TFloat32MeshBvh::TRayHit hit;
                        if ( !bvh.RayCast( GEOMETRY::CTRay3D< Float32 >( GEOMETRY::CTRay3D< Float32 >::TPoint( origin.x, origin.y, origin.z ), rayUnit ), 4.0f * radius - travelled, hit ) || hit.featureIndex < 0 )
                            break;
                        const STriangle& triangle = triangles[ (size_t) hit.featureIndex ];
                        const TSampler::CSurface& surface = surfaces.GetSurface( triangle.subMesh );
                        TSampler::CHit at;
                        at.subMesh = triangle.subMesh;
                        at.triangle = triangle.triangle;
                        at.u = hit.u;
                        at.v = hit.v;
                        TVec geometric( 0.0f, 1.0f, 0.0f );
                        surfaces.GetFaceNormal( at.subMesh, at.triangle, geometric );
                        const bool backFace = Dot( geometric, rayDirection ) > 0.0f;
                        const Float32 hitAt = hit.distance;
                        const TVec hitPoint( origin.x + rayDirection.x * hitAt, origin.y + rayDirection.y * hitAt, origin.z + rayDirection.z * hitAt );

                        const bool blends = ASSETCONVERTER::ALPHAMODE_BLEND == surface.alphaMode;
                        bool rejects = backFace && !surface.doubleSided;
                        Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
                        if ( !rejects )
                        {
                            surfaces.SampleColour( at, colour );
                            rejects = ( ASSETCONVERTER::ALPHAMODE_MASK == surface.alphaMode && colour[ 3 ] < surface.alphaCutoff ) || ( blends && colour[ 3 ] <= 0.0f );
                        }
                        if ( rejects )
                        {
                            // the ray goes on behind the hit
                            travelled += hitAt + epsilon;
                            origin = TVec( hitPoint.x + rayDirection.x * epsilon, hitPoint.y + rayDirection.y * epsilon, hitPoint.z + rayDirection.z * epsilon );
                            continue;
                        }

                        TVec normal = geometric;
                        surfaces.SampleNormal( at, normal );
                        if ( backFace )
                            normal = TVec( -normal.x, -normal.y, -normal.z );

                        // opaque and masked surfaces end the ray, alpha blended ones let a share of it through
                        const Float32 alpha = blends ? ( colour[ 3 ] >= 1.0f ? 1.0f : colour[ 3 ] ) : 1.0f;
                        const Float32 weight = ( 1.0f - opacity ) * alpha;
                        for ( UInt32 c=0; c<3; ++c )
                            accumulated[ c ] += weight * colour[ c ];
                        if ( weight > bestWeight )
                        {
                            bestWeight = weight;
                            bestNormal = normal;
                            bestDepth = 0.5f + 0.5f * Dot( TVec( hitPoint.x - centre.x, hitPoint.y - centre.y, hitPoint.z - centre.z ), direction ) / radius;
                        }
                        opacity += weight;
                        if ( !blends )
                        {
                            opacity = 1.0f;
                            break;
                        }
                        travelled += hitAt + epsilon;
                        origin = TVec( hitPoint.x + rayDirection.x * epsilon, hitPoint.y + rayDirection.y * epsilon, hitPoint.z + rayDirection.z * epsilon );
                    }
                    if ( opacity > 0.0f )
                    {
                        UInt8* albedo = &result.albedoAlpha[ texel * 4 ];
                        for ( UInt32 c=0; c<3; ++c )
                            albedo[ c ] = LinearToSrgb( accumulated[ c ] / opacity );
                        albedo[ 3 ] = ToUnorm( opacity );
                        UInt8* packed = &result.normalDepth[ texel * 4 ];
                        packed[ 0 ] = ToUnorm( 0.5f + 0.5f * bestNormal.x );
                        packed[ 1 ] = ToUnorm( 0.5f + 0.5f * bestNormal.y );
                        packed[ 2 ] = ToUnorm( 0.5f + 0.5f * bestNormal.z );
                        packed[ 3 ] = ToUnorm( bestDepth );
                        covered[ (size_t) py * frameSize + px ] = 1;
                    }
                }
            }

            // the texels outside the silhouette: the view direction as normal, and colour from the nearest covered texels inside the frame
            for ( UInt32 py=0; py<frameSize; ++py )
                for ( UInt32 px=0; px<frameSize; ++px )
                    if ( !covered[ (size_t) py * frameSize + px ] )
                    {
                        UInt8* packed = &result.normalDepth[ ( frameBase + (size_t) py * settings.atlasSize + px ) * 4 ];
                        packed[ 0 ] = ToUnorm( 0.5f + 0.5f * direction.x );
                        packed[ 1 ] = ToUnorm( 0.5f + 0.5f * direction.y );
                        packed[ 2 ] = ToUnorm( 0.5f + 0.5f * direction.z );
                        packed[ 3 ] = 0;
                    }
            GUCEF::vector< UInt8 > filled( covered );
            for ( UInt32 pass=0; pass<settings.dilation; ++pass )
            {
                GUCEF::vector< UInt8 > next( filled );
                for ( UInt32 py=0; py<frameSize; ++py )
                    for ( UInt32 px=0; px<frameSize; ++px )
                    {
                        if ( filled[ (size_t) py * frameSize + px ] )
                            continue;
                        static const Int32 steps[ 4 ][ 2 ] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
                        for ( UInt32 k=0; k<4; ++k )
                        {
                            const Int32 nx = (Int32) px + steps[ k ][ 0 ], ny = (Int32) py + steps[ k ][ 1 ];
                            if ( nx < 0 || ny < 0 || nx >= (Int32) frameSize || ny >= (Int32) frameSize || !filled[ (size_t) ny * frameSize + (size_t) nx ] )
                                continue;
                            const size_t from = ( frameBase + (size_t) ny * settings.atlasSize + (size_t) nx ) * 4;
                            const size_t to = ( frameBase + (size_t) py * settings.atlasSize + px ) * 4;
                            for ( UInt32 c=0; c<3; ++c )
                            {
                                result.albedoAlpha[ to + c ] = result.albedoAlpha[ from + c ];
                                result.normalDepth[ to + c ] = result.normalDepth[ from + c ];
                            }
                            next[ (size_t) py * frameSize + px ] = 1;
                            break;
                        }
                    }
                filled.swap( next );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::MeasureBody( const SResult& result, SFX::CImpostorMath::TVector3& centre, SFX::CImpostorMath::TVector3& halfSize, SFX::CImpostorMath::TVector3& linearColour )
{GUCEF_TRACE;

    const UInt32 frames = result.framesPerSide;
    const size_t texels = (size_t) result.atlasSize * result.atlasSize;
    if ( 0 == frames || result.atlasSize < frames || result.albedoAlpha.size() < texels * 4 || result.normalDepth.size() < texels * 4 )
        return false;
    // the points of the surface that the frames see, each weighted by its coverage. The height comes from the frames that look along the
    // ground: the others of a hemisphere see the top and never the bottom
    const Float32 LevelView = 1 == frames ? 1.1f : 0.35f;
    const UInt32 frameSize = result.atlasSize / frames;
    Float64 weights = 0.0;
    Float64 weightOfAxis[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 sum[ 3 ] = { 0.0, 0.0, 0.0 }, squares[ 3 ] = { 0.0, 0.0, 0.0 }, colour[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 fy=0; fy<frames; ++fy )
        for ( UInt32 fx=0; fx<frames; ++fx )
        {
            const TVec direction = SFX::CImpostorMath::FrameDirection( result.mapping, fx, fy, frames );
            TVec right, up;
            SFX::CImpostorMath::FrameBasis( direction, right, up );
            for ( UInt32 y=0; y<frameSize; ++y )
                for ( UInt32 x=0; x<frameSize; ++x )
                {
                    const size_t texel = ( ( (size_t) fy * frameSize + y ) * result.atlasSize + (size_t) fx * frameSize + x ) * 4;
                    const Float64 weight = result.albedoAlpha[ texel + 3 ] / 255.0;
                    if ( 0.0 == weight )
                        continue;
                    const Float32 s = ( ( (Float32) x + 0.5f ) / (Float32) frameSize * 2.0f - 1.0f ) * result.radius;
                    const Float32 t = ( 1.0f - ( (Float32) y + 0.5f ) / (Float32) frameSize * 2.0f ) * result.radius;
                    const Float32 depth = ( (Float32) result.normalDepth[ texel + 3 ] / 255.0f * 2.0f - 1.0f ) * result.radius;
                    const Float32 point[ 3 ] = { right.x * s + up.x * t + direction.x * depth, right.y * s + up.y * t + direction.y * depth, right.z * s + up.z * t + direction.z * depth };
                    weights += weight;
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        if ( 1 != c || fabsf( direction.y ) < LevelView )
                        {
                            weightOfAxis[ c ] += weight;
                            sum[ c ] += weight * point[ c ];
                            squares[ c ] += weight * point[ c ] * point[ c ];
                        }
                        colour[ c ] += weight * SrgbToLinear( result.albedoAlpha[ texel + c ] );
                    }
                }
        }
    if ( 0.0 == weights )
        return false;
    Float64 extent[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        if ( 0.0 == weightOfAxis[ c ] )
            return false;
        sum[ c ] /= weightOfAxis[ c ];
        const Float64 variance = squares[ c ] / weightOfAxis[ c ] - sum[ c ] * sum[ c ];
        extent[ c ] = variance > 0.0 ? sqrt( variance ) : 0.0;
    }
    // the mean silhouette of a convex body is a quarter of its surface: 2 ( xy + yz + zx ) for a box of the half sizes x, y and z
    const Float64 area = weights / (Float64) texels * 4.0 * result.radius * result.radius;
    const Float64 silhouette = 2.0 * ( extent[ 0 ] * extent[ 1 ] + extent[ 1 ] * extent[ 2 ] + extent[ 2 ] * extent[ 0 ] );
    const Float64 scale = silhouette > 0.0 ? sqrt( area / silhouette ) : 0.0;
    centre = TVec( result.centre.x + (Float32) sum[ 0 ], result.centre.y + (Float32) sum[ 1 ], result.centre.z + (Float32) sum[ 2 ] );
    halfSize = TVec( (Float32) ( extent[ 0 ] * scale ), (Float32) ( extent[ 1 ] * scale ), (Float32) ( extent[ 2 ] * scale ) );
    linearColour = TVec( (Float32) ( colour[ 0 ] / weights ), (Float32) ( colour[ 1 ] / weights ), (Float32) ( colour[ 2 ] / weights ) );
    return true;
}

/*-------------------------------------------------------------------------*/

SFX::CImpostorDefinition
CImpostorBaker::MakeDefinition( const SResult& result, const CORE::CString& name, const CORE::CString& albedoAlphaResource, const CORE::CString& normalDepthResource )
{GUCEF_TRACE;

    SFX::CImpostorDefinition definition;
    definition.SetName( name );
    definition.SetMapping( result.mapping );
    definition.SetFramesPerSide( result.framesPerSide );
    definition.SetAtlasSize( result.atlasSize );
    definition.SetAlbedoAlphaTexture( albedoAlphaResource );
    definition.SetNormalDepthTexture( normalDepthResource );
    definition.SetCentre( result.centre );
    definition.SetRadius( result.radius );
    definition.SetAlphaCutoff( result.blended ? 0.0f : 0.5f );
    TVec centre, halfSize, colour;
    if ( MeasureBody( result, centre, halfSize, colour ) )
        definition.SetBody( centre, halfSize, colour );
    return definition;
}

/*-------------------------------------------------------------------------*/

UInt32
CImpostorBaker::GetLevelCount( UInt32 atlasSize, UInt32 framesPerSide )
{GUCEF_TRACE;

    UInt32 count = 1;
    if ( 0 == framesPerSide )
        return count;
    for ( UInt32 frame=atlasSize/framesPerSide; 0 == frame % 2 && frame / 2 >= SmallestFrame; frame/=2 )
        ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::MakeLevels( const SResult& result, UInt32 levelCount, TPixelMapPtrVector& albedoAlpha, TPixelMapPtrVector& normalDepth )
{GUCEF_TRACE;

    albedoAlpha.clear();
    normalDepth.clear();
    const size_t bytes = (size_t) result.atlasSize * result.atlasSize * 4;
    if ( 0 == bytes || result.albedoAlpha.size() < bytes || result.normalDepth.size() < bytes )
        return false;
    levelCount = std::min( std::max( levelCount, (UInt32) 1 ), GetLevelCount( result.atlasSize, result.framesPerSide ) );
    albedoAlpha.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &result.albedoAlpha[ 0 ], result.atlasSize, result.atlasSize, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ) );
    normalDepth.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &result.normalDepth[ 0 ], result.atlasSize, result.atlasSize, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ) );

    // per level the unscaled coverage, which weighs the next level, and the part of it that the cutoff keeps
    TUInt8Vector coverage( (size_t) result.atlasSize * result.atlasSize );
    size_t drawn = 0;
    for ( size_t p=0; p<coverage.size(); ++p )
    {
        coverage[ p ] = result.albedoAlpha[ p * 4 + 3 ];
        drawn += coverage[ p ] >= 128 ? 1 : 0;
    }
    for ( UInt32 l=1; l<levelCount; ++l )
    {
        const UInt32 size = result.atlasSize >> l, sourceSize = size * 2;
        const UInt8* sourceColour = static_cast< const UInt8* >( albedoAlpha[ l - 1 ]->GetDataPtr() );
        const UInt8* sourceNormal = static_cast< const UInt8* >( normalDepth[ l - 1 ]->GetDataPtr() );
        IMAGE::TPixelMapPtr colourMap( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        IMAGE::TPixelMapPtr normalMap( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* colour = static_cast< UInt8* >( colourMap->GetDataPtr() );
        UInt8* normal = static_cast< UInt8* >( normalMap->GetDataPtr() );
        TUInt8Vector levelCoverage( (size_t) size * size );
        GUCEF::vector< size_t > histogram( 256, 0 );
        for ( UInt32 y=0; y<size; ++y )
        {
            for ( UInt32 x=0; x<size; ++x )
            {
                Float32 sum[ 3 ] = { 0.0f, 0.0f, 0.0f }, depth = 0.0f, weights = 0.0f;
                TVec direction( 0.0f, 0.0f, 0.0f );
                UInt32 covered = 0;
                for ( UInt32 t=0; t<4; ++t )
                {
                    const size_t from = (size_t) ( y * 2 + t / 2 ) * sourceSize + x * 2 + t % 2;
                    const UInt8* c = sourceColour + from * 4;
                    const UInt8* n = sourceNormal + from * 4;
                    covered += coverage[ from ];
                    // a texel that covers nothing counts where nothing beside it does: the dilation gave it a colour, or it is empty
                    const bool isFilled = 0 != n[ 0 ] || 0 != n[ 1 ] || 0 != n[ 2 ];
                    const Float32 weight = coverage[ from ] > 0 ? (Float32) coverage[ from ] : ( isFilled ? 1.0e-3f : 0.0f );
                    for ( UInt32 i=0; i<3; ++i )
                        sum[ i ] += weight * SrgbToLinear( c[ i ] );
                    direction.x += weight * ( (Float32) n[ 0 ] / 127.5f - 1.0f );
                    direction.y += weight * ( (Float32) n[ 1 ] / 127.5f - 1.0f );
                    direction.z += weight * ( (Float32) n[ 2 ] / 127.5f - 1.0f );
                    depth += weight * (Float32) n[ 3 ];
                    weights += weight;
                }
                const size_t to = (size_t) y * size + x;
                UInt8* outColour = colour + to * 4;
                UInt8* outNormal = normal + to * 4;
                const UInt8 alpha = (UInt8) ( ( covered + 2 ) / 4 );
                levelCoverage[ to ] = alpha;
                ++histogram[ alpha ];
                outColour[ 3 ] = alpha;
                for ( UInt32 i=0; i<3; ++i )
                    outColour[ i ] = weights > 0.0f ? LinearToSrgb( sum[ i ] / weights ) : 0;
                direction = Normalised( direction, TVec( 0.0f, 1.0f, 0.0f ) );
                outNormal[ 0 ] = weights > 0.0f ? ToUnorm( 0.5f + 0.5f * direction.x ) : 0;
                outNormal[ 1 ] = weights > 0.0f ? ToUnorm( 0.5f + 0.5f * direction.y ) : 0;
                outNormal[ 2 ] = weights > 0.0f ? ToUnorm( 0.5f + 0.5f * direction.z ) : 0;
                outNormal[ 3 ] = weights > 0.0f ? (UInt8) ( depth / weights + 0.5f ) : 0;
            }
        }

        if ( !result.blended )
        {
            // the alpha from which the share of the atlas is kept becomes the cutoff
            const size_t wanted = ( drawn + ( (size_t) 1 << ( 2 * l - 1 ) ) ) >> ( 2 * l );
            size_t above = 0, best = coverage.size();
            UInt32 threshold = 128;
            for ( UInt32 a=255; a>0; --a )
            {
                above += histogram[ a ];
                const size_t distance = above > wanted ? above - wanted : wanted - above;
                const UInt32 change = a > 128 ? a - 128 : 128 - a, bestChange = threshold > 128 ? threshold - 128 : 128 - threshold;
                if ( distance < best || ( distance == best && change < bestChange ) )
                {
                    best = distance;
                    threshold = a;
                }
            }
            if ( 128 != threshold )
                for ( size_t p=0; p<levelCoverage.size(); ++p )
                    colour[ p * 4 + 3 ] = (UInt8) std::min( ( (UInt32) levelCoverage[ p ] * 128 + threshold - 1 ) / threshold, (UInt32) 255 );
        }
        coverage.swap( levelCoverage );
        albedoAlpha.push_back( colourMap );
        normalDepth.push_back( normalMap );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::WriteLevels( const TPixelMapPtrVector& levels, bool isSrgb, CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    file.Clear( true );
    if ( levels.empty() || levels[ 0 ].IsNULL() )
        return false;
    IMAGE::CDdsFile dds;
    if ( !dds.Create( isSrgb ? IMAGE::CDdsFile::FORMAT_RGBA8_SRGB : IMAGE::CDdsFile::FORMAT_RGBA8, levels[ 0 ]->GetWidthInPixels(), levels[ 0 ]->GetHeightInPixels(), 1, (UInt32) levels.size(), 1, false ) )
        return false;
    for ( UInt32 l=0; l<(UInt32) levels.size(); ++l )
        if ( !dds.SetLevelData( 0, l, levels[ l ]->GetDataPtr(), (size_t) levels[ l ]->GetPixelCount() * 4 ) )
            return false;
    dds.SetAlphaMode( IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );
    CORE::CDynamicBufferAccess access( &file, false );
    return dds.Save( access );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::WriteAtlases( const SResult& result, CORE::CDynamicBuffer& albedoAlpha, CORE::CDynamicBuffer& normalDepth )
{GUCEF_TRACE;

    TPixelMapPtrVector albedoLevels, normalLevels;
    return MakeLevels( result, 1, albedoLevels, normalLevels ) && WriteLevels( albedoLevels, true, albedoAlpha ) && WriteLevels( normalLevels, false, normalDepth );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorBaker::ReadAtlas( const CORE::CDynamicBuffer& file, UInt32& size, GUCEF::vector< UInt8 >& rgba )
{GUCEF_TRACE;

    CORE::CDynamicBuffer copy;
    copy.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
    CORE::CDynamicBufferAccess access( &copy, false );
    IMAGE::CDdsFile dds;
    if ( !dds.Load( access ) || !dds.IsValid() || dds.GetWidth() != dds.GetHeight() )
        return false;
    if ( IMAGE::CDdsFile::FORMAT_RGBA8 != dds.GetFormat() && IMAGE::CDdsFile::FORMAT_RGBA8_SRGB != dds.GetFormat() )
        return false;
    size = dds.GetWidth();
    rgba.assign( dds.GetLevelData( 0, 0 ), dds.GetLevelData( 0, 0 ) + (size_t) size * size * 4 );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

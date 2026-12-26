/*
 *  AssetConverterLib: chooses how the surface of a mesh goes onto the mesh that is left of it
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#include "AssetConverterLib_CSurfaceTransferShape.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

#include "AssetConverterLib_CSurfaceTransferMethodSelector.h"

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

typedef CSurfaceTransferShape::TVector3 TVector3;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

/** The side of the grid that the use of a texture is counted on */
const UInt32 GridSide = 256;

/** Texture coordinates that are farther apart than this, as a part of the texture, belong to another place */
const Float32 SameUv = 0.03f;

/** The part of the used texels that two parts of the surface can share by the borders of their triangles */
const Float32 SharedPart = 0.01f;

/** A share of a corner that is closer to 0 than this is on the side of a triangle */
const Float32 OnSide = 1.0e-3f;

/** The points of a triangle that are compared: each stands for a quarter of it */
const Float32 Points[ 4 ][ 2 ] = { { 1.0f / 3.0f, 1.0f / 3.0f }, { 1.0f / 6.0f, 1.0f / 6.0f }, { 2.0f / 3.0f, 1.0f / 6.0f }, { 1.0f / 6.0f, 2.0f / 3.0f } };

CORE::CString
Percent( Float32 part )
{GUCEF_TRACE;

    const UInt32 tenths = (UInt32) ( std::max( 0.0f, part ) * 1000.0f + 0.5f );
    return CORE::UInt32ToString( tenths / 10 ) + ( 0 == tenths % 10 ? CORE::CString() : "." + CORE::UInt32ToString( tenths % 10 ) ) + " %";
}

/** The blend of a stream at a point of a triangle; false when the submesh does not have it */
bool
Blend( const CAssetSubMesh& subMesh, const CAssetSubMesh::TFloatVector& stream, UInt32 width, UInt32 triangle, Float32 u, Float32 v, Float32 values[ 3 ] )
{GUCEF_TRACE;

    const UInt32* const corners = &subMesh.m_indices[ (size_t) triangle * 3 ];
    const Float32 share[ 3 ] = { 1.0f - u - v, u, v };
    for ( UInt32 i=0; i<width; ++i )
        values[ i ] = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        if ( ( (size_t) corners[ c ] + 1 ) * width > stream.size() )
            return false;
        for ( UInt32 i=0; i<width; ++i )
            values[ i ] += share[ c ] * stream[ (size_t) corners[ c ] * width + i ];
    }
    return true;
}

/** What is known of a cell, as bits: its centre is in a triangle or on its border, is inside of one, is inside of two */
enum ECellUse
{
    CELLUSE_COVERED = 1,
    CELLUSE_INSIDE = 2,
    CELLUSE_SHARED = 4
};

/** Marks the cells whose centre is in a triangle. A centre on the common side of two triangles belongs to both, which is no overlap */
void
Mark( const Float32 a[ 2 ], const Float32 b[ 2 ], const Float32 c[ 2 ], GUCEF::vector< UInt8 >& cells )
{GUCEF_TRACE;

    const Float32 side = (Float32) GridSide;
    const Float32 e1[ 2 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ] }, e2[ 2 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ] };
    const Float32 area = e1[ 0 ] * e2[ 1 ] - e2[ 0 ] * e1[ 1 ];
    if ( !( fabsf( area ) > 0.0f ) )
        return;
    const Float32 left = std::max( 0.0f, floorf( std::min( a[ 0 ], std::min( b[ 0 ], c[ 0 ] ) ) * side ) ), right = std::min( side, std::max( a[ 0 ], std::max( b[ 0 ], c[ 0 ] ) ) * side + 1.0f );
    const Float32 top = std::max( 0.0f, floorf( std::min( a[ 1 ], std::min( b[ 1 ], c[ 1 ] ) ) * side ) ), bottom = std::min( side, std::max( a[ 1 ], std::max( b[ 1 ], c[ 1 ] ) ) * side + 1.0f );
    for ( Float32 y=top; y<bottom; y+=1.0f )
        for ( Float32 x=left; x<right; x+=1.0f )
        {
            const Float32 dx = ( x + 0.5f ) / side - a[ 0 ], dy = ( y + 0.5f ) / side - a[ 1 ];
            const Float32 u = ( dx * e2[ 1 ] - e2[ 0 ] * dy ) / area, v = ( e1[ 0 ] * dy - dx * e1[ 1 ] ) / area;
            const Float32 least = std::min( u, std::min( v, 1.0f - u - v ) );
            if ( least < -OnSide )
                continue;
            UInt8& cell = cells[ (size_t) y * GridSide + (size_t) x ];
            cell |= CELLUSE_COVERED;
            if ( least > OnSide )
                cell |= 0 == ( cell & CELLUSE_INSIDE ) ? CELLUSE_INSIDE : CELLUSE_SHARED;
        }
}

/** How the submeshes use the textures of their materials */
void
MeasureLayout( const CAssetMesh& mesh, const TUInt32Vector& uvSets, CSurfaceTransferMethodSelector::CMeasures& measures )
{GUCEF_TRACE;

    GUCEF::set< Int32 > materials;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].GetTriangleCount() > 0 )
            materials.insert( mesh.subMeshes[ s ].m_materialIndex );
    UInt64 used = 0, shared = 0;
    measures.isTiling = false;
    for ( GUCEF::set< Int32 >::const_iterator m = materials.begin(); m != materials.end(); ++m )
    {
        GUCEF::vector< UInt8 > cells( (size_t) GridSide * GridSide, 0 );
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            if ( subMesh.m_materialIndex != *m || s >= uvSets.size() || uvSets[ s ] >= CAssetSubMesh::MaxUvSets )
                continue;
            const CAssetSubMesh::TFloatVector& uvs = subMesh.m_uvSets[ uvSets[ s ] ];
            for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
            {
                Float32 corners[ 3 ][ 3 ];
                bool hasUvs = true;
                for ( UInt32 c=0; c<3; ++c )
                {
                    hasUvs = Blend( subMesh, uvs, 2, t, 1 == c ? 1.0f : 0.0f, 2 == c ? 1.0f : 0.0f, corners[ c ] ) && hasUvs;
                    measures.isTiling = measures.isTiling || ( hasUvs && ( corners[ c ][ 0 ] < -1.0e-3f || corners[ c ][ 0 ] > 1.001f || corners[ c ][ 1 ] < -1.0e-3f || corners[ c ][ 1 ] > 1.001f ) );
                }
                if ( hasUvs && !measures.isTiling )
                    Mark( corners[ 0 ], corners[ 1 ], corners[ 2 ], cells );
            }
        }
        for ( size_t i=0; i<cells.size(); ++i )
        {
            used += 0 != ( cells[ i ] & CELLUSE_COVERED ) ? 1 : 0;
            shared += 0 != ( cells[ i ] & CELLUSE_SHARED ) ? 1 : 0;
        }
    }
    const Float64 all = (Float64) GridSide * GridSide * (Float64) std::max( (size_t) 1, materials.size() );
    // a layout that repeats has a use for every texel
    measures.cover = measures.isTiling ? 1.0f : (Float32) ( (Float64) used / all );
    measures.hasOverlaps = measures.isTiling || (Float64) shared > SharedPart * (Float64) used;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CSurfaceTransferMethodSelector::MaxTilingSurface = 150.0f;
const Float32 CSurfaceTransferMethodSelector::LeastTrianglePart = 0.3f;
const Float32 CSurfaceTransferMethodSelector::LeastCover = 0.5f;
const Float32 CSurfaceTransferMethodSelector::MaxNormalAngle = 8.0f;
const Float32 CSurfaceTransferMethodSelector::LeastNormalPart = 0.95f;
const Float32 CSurfaceTransferMethodSelector::MaxCrossedPart = 0.01f;

/*-------------------------------------------------------------------------*/

CSurfaceTransferMethodSelector::CMeasures::CMeasures( void )
    : surface( 0.0f )
    , isTiling( false )
    , hasOverlaps( false )
    , hasTextures( true )
    , isReduced( true )
    , trianglePart( 1.0f )
    , crossedPart( 0.0f )
    , materials( 1 )
    , cover( 1.0f )
    , normalPart( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSettings::TMethod
CSurfaceTransferMethodSelector::Select( const CMeasures& measures, CORE::CString& reason )
{GUCEF_TRACE;

    if ( measures.isTiling && measures.surface > MaxTilingSurface )
    {
        reason = "the texture repeats over " + CORE::UInt32ToString( (UInt32) ( measures.surface + 0.5f ) ) + " square metres";
        return CSurfaceTransferSettings::METHOD_LEAVE;
    }
    if ( !measures.isReduced && !measures.hasTextures && measures.materials < 2 )
    {
        reason = "the mesh was not reduced and has no textures";
        return CSurfaceTransferSettings::METHOD_KEEP;
    }

    CORE::CString::StringVector failed;
    const bool isLowered = measures.trianglePart < LeastTrianglePart;
    const bool isCrossed = measures.crossedPart > MaxCrossedPart;
    const bool isWasted = measures.cover < LeastCover;
    const bool isBent = measures.normalPart < LeastNormalPart;
    const bool isDivided = measures.materials > 1;
    if ( isLowered )
        failed.push_back( Percent( measures.trianglePart ) + " of the triangles are left" );
    if ( isCrossed )
        failed.push_back( Percent( measures.crossedPart ) + " of the surface is over a seam" );
    if ( isWasted )
        failed.push_back( "the islands use " + Percent( measures.cover ) + " of the texture" );
    if ( isDivided )
        failed.push_back( "there are " + CORE::UInt32ToString( measures.materials ) + " materials" );
    if ( isBent )
        failed.push_back( "the normals fit on " + Percent( measures.normalPart ) + " of the surface" );
    if ( failed.empty() )
    {
        reason = "the layout and the normals are still good";
        return CSurfaceTransferSettings::METHOD_KEEP;
    }
    reason = failed[ 0 ];
    for ( size_t f=1; f<failed.size(); ++f )
        reason += " and " + failed[ f ];
    if ( 1 == failed.size() && isBent && !measures.hasOverlaps && !measures.isTiling )
        return CSurfaceTransferSettings::METHOD_REBAKE;
    if ( 1 == failed.size() && isDivided && !measures.isTiling )
        return CSurfaceTransferSettings::METHOD_PACK;
    if ( 1 == failed.size() && ( isBent || isDivided ) )
        reason += measures.isTiling ? " and the texture repeats" : " and parts of the surface share texels";
    return CSurfaceTransferSettings::METHOD_NEWLAYOUT;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferMethodSelector::Measure( const CAssetMesh& source, const GUCEF::vector< UInt32 >& sourceSets, const CAssetMesh& reduced, const GUCEF::vector< UInt32 >& reducedSets, Float32 maxDistance, CMeasures& measures )
{GUCEF_TRACE;

    measures.trianglePart = source.GetTriangleCount() > 0 ? (Float32) reduced.GetTriangleCount() / (Float32) source.GetTriangleCount() : 1.0f;
    MeasureLayout( reduced, reducedSets, measures );
    measures.crossedPart = 0.0f;
    measures.normalPart = 1.0f;
    if ( !measures.isReduced )
        return;

    CSurfaceTransferShape from, to;
    CORE::CString problem;
    const CSurfaceTransferShape::TBoolVector all;
    if ( !from.Build( source, all, problem ) || !to.Build( reduced, all, problem ) )
        return;
    const Float32 reach = maxDistance * to.GetLargestSide();
    const Float32 leastCosine = cosf( MaxNormalAngle * 3.14159265f / 180.0f );
    Float64 surface = 0.0, crossed = 0.0, fitting = 0.0;
    for ( UInt32 t=0; t<to.GetTriangleCount(); ++t )
    {
        const CSurfaceTransferShape::COrigin& origin = to.GetOrigin( t );
        const CAssetSubMesh& subMesh = reduced.subMeshes[ origin.subMesh ];
        const Float64 share = 0.25 * to.GetMesh().GetTriangle( t ).GetArea();
        for ( UInt32 p=0; p<4; ++p )
        {
            surface += share;
            const TVector3 point = to.GetPoint( t, Points[ p ][ 0 ], Points[ p ][ 1 ] );
            CSurfaceTransferShape::TBvh::TClosestPoint closest;
            if ( !from.GetBvh().GetClosestPoint( CSurfaceTransferShape::TMesh::TPoint( point.x, point.y, point.z ), reach, closest ) )
                continue;
            const CSurfaceTransferShape::COrigin& other = from.GetOrigin( closest.triangle );
            const CAssetSubMesh& sourceSubMesh = source.subMeshes[ other.subMesh ];
            Float32 u = 0.0f, v = 0.0f;
            from.GetWeights( closest.triangle, TVector3( closest.point.x, closest.point.y, closest.point.z ), u, v );

            Float32 here[ 3 ], there[ 3 ];
            TVector3 a = to.GetFaceNormal( t ), b = from.GetFaceNormal( closest.triangle );
            if ( Blend( subMesh, subMesh.m_normals, 3, origin.triangle, Points[ p ][ 0 ], Points[ p ][ 1 ], here ) && Blend( sourceSubMesh, sourceSubMesh.m_normals, 3, other.triangle, u, v, there ) )
            {
                a = TVector3( here[ 0 ], here[ 1 ], here[ 2 ] );
                b = TVector3( there[ 0 ], there[ 1 ], there[ 2 ] );
            }
            if ( a.TryNormalize( a, 1.0e-6f ) && b.TryNormalize( b, 1.0e-6f ) && a.Dot( b ) >= leastCosine )
                fitting += share;
            if ( origin.subMesh < reducedSets.size() && other.subMesh < sourceSets.size() && reducedSets[ origin.subMesh ] < CAssetSubMesh::MaxUvSets && sourceSets[ other.subMesh ] < CAssetSubMesh::MaxUvSets &&
                 Blend( subMesh, subMesh.m_uvSets[ reducedSets[ origin.subMesh ] ], 2, origin.triangle, Points[ p ][ 0 ], Points[ p ][ 1 ], here ) &&
                 Blend( sourceSubMesh, sourceSubMesh.m_uvSets[ sourceSets[ other.subMesh ] ], 2, other.triangle, u, v, there ) &&
                 ( subMesh.m_materialIndex != sourceSubMesh.m_materialIndex || fabsf( here[ 0 ] - there[ 0 ] ) > SameUv || fabsf( here[ 1 ] - there[ 1 ] ) > SameUv ) )
                crossed += share;
        }
    }
    if ( surface > 0.0 )
    {
        measures.crossedPart = (Float32) ( crossed / surface );
        measures.normalPart = (Float32) ( fitting / surface );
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

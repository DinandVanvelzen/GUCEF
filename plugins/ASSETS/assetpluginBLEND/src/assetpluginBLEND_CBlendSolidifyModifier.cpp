/*
 *  assetpluginBLEND: The Blender solidify modifier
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "assetpluginBLEND_CBlendSolidifyModifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

}

/** SolidifyModifierData.flag */
static const Int64 SolidifyRim = 1 << 0;
static const Int64 SolidifyEvenThickness = 1 << 2;
static const Int64 SolidifyFlipNormals = 1 << 4;
static const Int64 SolidifyNoShell = 1 << 5;
static const Int64 SolidifyInvertGroup = 1 << 6;

/** SolidifyModifierData.mode */
static const Int64 SolidifyNonManifold = 1;

/** SolidifyModifierData.nonmanifold_offset_mode and nonmanifold_boundary_mode */
static const Int64 NonManifoldOffsetFixed = 0;
static const Int64 NonManifoldBoundaryNone = 0;

/*-------------------------------------------------------------------------*/

bool
CBlendSolidifyModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();
    (void) report; (void) name; (void) faces;

    const Float32 thickness = (Float32) modifier.GetFloat( "offset" );
    const Float32 direction = (Float32) modifier.GetFloat( "offset_fac", -1.0 );
    if ( thickness < 0.0f )
    {
        report.AddSkipped( SourceName, name, "the solidify modifier has a negative thickness: not evaluated" );
        return false;
    }
    if ( thickness == 0.0f )
        return true;
    const Int64 flag = modifier.GetInt( "flag" );
    if ( 0 != ( flag & ( SolidifyFlipNormals | SolidifyNoShell ) ) )
        report.AddApproximation( SourceName, name, "the solidify modifier flips the normals or only makes the rim: the shell is made as usual" );
    const bool isNonManifold = SolidifyNonManifold == modifier.GetInt( "mode" );
    if ( isNonManifold )
        report.AddApproximation( SourceName, name, "the solidify modifier is in the non-manifold mode: the shell is made per vertex along the vertex normal, without splitting vertices at non-manifold edges, the constraints offset is made as even thickness and the round boundary as the flat one" );
    const bool isEven = isNonManifold ? NonManifoldOffsetFixed != modifier.GetInt( "nonmanifold_offset_mode", 2 ) : 0 != ( flag & SolidifyEvenThickness );
    const bool hasRim = isNonManifold ? NonManifoldBoundaryNone != modifier.GetInt( "nonmanifold_boundary_mode", 2 ) : 0 != ( flag & SolidifyRim );
    const CORE::CString group = modifier.GetString( "defgrp_name" );
    const bool isGroupInverted = 0 != ( flag & SolidifyInvertGroup );
    const Float32 groupFloor = (Float32) modifier.GetFloat( "offset_fac_vg", 0.0 );
    if ( !group.IsNULLOrEmpty() && !context.HasOrigins() )
        report.AddApproximation( SourceName, name, "the solidify modifier has a vertex group for the thickness, which is not known after a modifier that changes the vertices: the thickness is the same everywhere" );
    if ( isEven && 0 != ( flag & ( 1 << 3 ) ) )
        report.AddApproximation( SourceName, name, "the solidify modifier clamps the offset by angle: not clamped" );

    CBlendMeshEditor::FitFaceMaps( mesh, faces );
    const Float32 shift = thickness * ( direction + 1.0f ) * 0.5f;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        const ASSETCONVERTER::CAssetSubMesh original = sub;
        const UInt32 vertexCount = original.GetVertexCount();
        CBlendMeshEditor::TFloatVector normals;
        CBlendMeshEditor::TUInt32Vector welded;
        CBlendMeshEditor::ComputeSurfaceNormals( original, normals, &welded );
        UInt32 faceBase = 0;
        for ( size_t f=0; f<faces[ s ].size(); ++f )
            if ( faces[ s ][ f ] >= faceBase )
                faceBase = faces[ s ][ f ] + 1;

        // per vertex: the thickness factor of the vertex group and the scale of the even thickness
        // (the shell moves along the vertex normal so that every face around the vertex is offset by the thickness: 1 / the mean cosine to the faces)
        GUCEF::vector< Float32 > factors( vertexCount, 1.0f ), scales( vertexCount, 1.0f );
        for ( UInt32 v=0; v<vertexCount && !group.IsNULLOrEmpty(); ++v )
        {
            Float32 weight = 0.0f;
            if ( !context.GetGroupWeight( (UInt32) s, v, group, weight ) )
                break;
            weight = isGroupInverted ? 1.0f - weight : weight;
            factors[ v ] = groupFloor + ( 1.0f - groupFloor ) * weight;
        }
        if ( isEven )
        {
            GUCEF::vector< Float32 > sums( vertexCount, 0.0f ), angles( vertexCount, 0.0f );
            for ( size_t t=0; t+2<original.m_indices.size(); t+=3 )
            {
                const UInt32 corner[ 3 ] = { original.m_indices[ t ], original.m_indices[ t + 1 ], original.m_indices[ t + 2 ] };
                MATH::TFloat32Vector3D p[ 3 ];
                for ( UInt32 k=0; k<3; ++k )
                    p[ k ] = MATH::TFloat32Vector3D( original.m_positions[ (size_t) corner[ k ] * 3 ], original.m_positions[ (size_t) corner[ k ] * 3 + 1 ], original.m_positions[ (size_t) corner[ k ] * 3 + 2 ] );
                MATH::TFloat32Vector3D faceNormal = ( p[ 1 ] - p[ 0 ] ).Cross( p[ 2 ] - p[ 0 ] );
                const Float32 faceLength = faceNormal.GetLength();
                if ( !( faceLength > 0.0f ) )
                    continue;
                faceNormal = faceNormal * ( 1.0f / faceLength );
                for ( UInt32 k=0; k<3; ++k )
                {
                    const MATH::TFloat32Vector3D a = p[ ( k + 1 ) % 3 ] - p[ k ], b = p[ ( k + 2 ) % 3 ] - p[ k ];
                    const Float32 lengths = a.GetLength() * b.GetLength();
                    Float32 cosine = lengths > 0.0f ? a.Dot( b ) / lengths : 1.0f;
                    cosine = cosine < -1.0f ? -1.0f : ( cosine > 1.0f ? 1.0f : cosine );
                    const Float32 angle = acosf( cosine );
                    const MATH::TFloat32Vector3D n( normals[ (size_t) corner[ k ] * 3 ], normals[ (size_t) corner[ k ] * 3 + 1 ], normals[ (size_t) corner[ k ] * 3 + 2 ] );
                    sums[ corner[ k ] ] += angle * faceNormal.Dot( n );
                    angles[ corner[ k ] ] += angle;
                }
            }
            for ( UInt32 v=0; v<vertexCount; ++v )
                if ( angles[ v ] > 0.0f )
                {
                    const Float32 mean = sums[ v ] / angles[ v ];
                    scales[ v ] = mean > 0.1f ? 1.0f / mean : 10.0f;
                }
        }

        // the original surface at its place in the shell, the new surface behind it
        for ( UInt32 v=0; v<vertexCount; ++v )
            for ( UInt32 c=0; c<3; ++c )
                sub.m_positions[ (size_t) v * 3 + c ] = original.m_positions[ (size_t) v * 3 + c ] + normals[ (size_t) v * 3 + c ] * shift * factors[ v ] * scales[ v ];
        for ( UInt32 v=0; v<vertexCount; ++v )
            for ( UInt32 c=0; c<3; ++c )
                sub.m_positions.push_back( original.m_positions[ (size_t) v * 3 + c ] + normals[ (size_t) v * 3 + c ] * ( shift - thickness ) * factors[ v ] * scales[ v ] );
        if ( context.HasOrigins() )
        {
            CBlendModifierContext::TUInt32Vector& origins = context.GetOrigins( (UInt32) s );
            const size_t count = origins.size();
            for ( size_t v=0; v<count; ++v )
                origins.push_back( origins[ v ] );
        }
        // the shell vertices have the influences of the surface vertices, and its morph targets follow with the same deltas
        for ( UInt32 v=0; v<vertexCount; ++v )
            CBlendMeshEditor::AppendBoundData( sub, original, v, vertexCount + v, true );
        if ( CBlendMeshEditor::HasVertexBoundData( mesh ) && 0 == s )
            report.AddApproximation( SourceName, name, "the solidify modifier on a mesh with joint weights or morph targets: the shell has the weights of the surface and moves with the same morph deltas, it is not offset again along the morphed normals" );
        if ( !original.m_normals.empty() )
            for ( UInt32 v=0; v<vertexCount; ++v )
                for ( UInt32 c=0; c<3; ++c )
                    sub.m_normals.push_back( -original.m_normals[ (size_t) v * 3 + c ] );
        for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
            sub.m_uvSets[ u ].insert( sub.m_uvSets[ u ].end(), original.m_uvSets[ u ].begin(), original.m_uvSets[ u ].end() );
        sub.m_colours.insert( sub.m_colours.end(), original.m_colours.begin(), original.m_colours.end() );
        sub.m_masks.insert( sub.m_masks.end(), original.m_masks.begin(), original.m_masks.end() );
        for ( size_t t=0; t+2<original.m_indices.size(); t+=3 )
        {
            sub.m_indices.push_back( vertexCount + original.m_indices[ t ] );
            sub.m_indices.push_back( vertexCount + original.m_indices[ t + 2 ] );
            sub.m_indices.push_back( vertexCount + original.m_indices[ t + 1 ] );
            faces[ s ].push_back( faceBase + faces[ s ][ t / 3 ] );
        }
        if ( !hasRim )
            continue;

        // the rim: along every edge that only one triangle uses
        typedef GUCEF::map< UInt64, UInt32 > TEdgeMap;
        TEdgeMap directed;
        for ( size_t t=0; t+2<original.m_indices.size(); t+=3 )
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt32 a = original.m_indices[ t + c ], b = original.m_indices[ t + ( c + 1 ) % 3 ];
                directed[ ( (UInt64) welded[ a ] << 32 ) | welded[ b ] ] = (UInt32) ( t + c );
            }
        UInt32 rimFace = faceBase + (UInt32) ( original.m_indices.size() / 3 );
        for ( TEdgeMap::const_iterator e = directed.begin(); e != directed.end(); ++e )
        {
            const UInt32 from = (UInt32) ( (*e).first >> 32 ), to = (UInt32) ( (*e).first & 0xFFFFFFFFu );
            if ( directed.find( ( (UInt64) to << 32 ) | from ) != directed.end() )
                continue;
            const size_t corner = (*e).second;
            const size_t triangle = corner - corner % 3;
            const UInt32 a = original.m_indices[ corner ], b = original.m_indices[ triangle + ( corner % 3 + 1 ) % 3 ];
            const UInt32 sources[ 4 ] = { a, a, b, b };                      // outer a, inner a, inner b, outer b
            const UInt32 inner[ 4 ] = { 0, 1, 1, 0 };
            MATH::TFloat32Vector3D points[ 4 ];
            for ( UInt32 k=0; k<4; ++k )
                for ( UInt32 c=0; c<3; ++c )
                    ( 0 == c ? points[ k ].x : 1 == c ? points[ k ].y : points[ k ].z ) = original.m_positions[ (size_t) sources[ k ] * 3 + c ] + normals[ (size_t) sources[ k ] * 3 + c ] * ( shift - ( 0 != inner[ k ] ? thickness : 0.0f ) ) * factors[ sources[ k ] ] * scales[ sources[ k ] ];
            MATH::TFloat32Vector3D rimNormal = ( points[ 1 ] - points[ 0 ] ).Cross( points[ 2 ] - points[ 0 ] );
            const Float32 length = rimNormal.GetLength();
            rimNormal = length > 0.0f ? rimNormal * ( 1.0f / length ) : MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
            const UInt32 first = sub.GetVertexCount();
            for ( UInt32 k=0; k<4; ++k )
            {
                sub.m_positions.push_back( points[ k ].x ); sub.m_positions.push_back( points[ k ].y ); sub.m_positions.push_back( points[ k ].z );
                if ( !original.m_normals.empty() )
                {
                    sub.m_normals.push_back( rimNormal.x ); sub.m_normals.push_back( rimNormal.y ); sub.m_normals.push_back( rimNormal.z );
                }
                if ( context.HasOrigins() )
                    context.GetOrigins( (UInt32) s ).push_back( context.GetOrigins( (UInt32) s )[ sources[ k ] ] );
                CBlendMeshEditor::AppendBoundData( sub, original, sources[ k ], first + k, 0 != inner[ k ] );
                for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
                    if ( !original.m_uvSets[ u ].empty() )
                    {
                        sub.m_uvSets[ u ].push_back( original.m_uvSets[ u ][ (size_t) sources[ k ] * 2 ] );
                        sub.m_uvSets[ u ].push_back( original.m_uvSets[ u ][ (size_t) sources[ k ] * 2 + 1 ] );
                    }
                if ( !original.m_colours.empty() )
                    for ( UInt32 c=0; c<4; ++c )
                        sub.m_colours.push_back( original.m_colours[ (size_t) sources[ k ] * 4 + c ] );
                if ( !original.m_masks.empty() )
                    for ( UInt32 c=0; c<4; ++c )
                        sub.m_masks.push_back( original.m_masks[ (size_t) sources[ k ] * 4 + c ] );
            }
            const UInt32 quad[ 6 ] = { 0, 1, 2, 0, 2, 3 };
            for ( UInt32 q=0; q<6; ++q )
                sub.m_indices.push_back( first + quad[ q ] );
            faces[ s ].push_back( rimFace );
            faces[ s ].push_back( rimFace );
            ++rimFace;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

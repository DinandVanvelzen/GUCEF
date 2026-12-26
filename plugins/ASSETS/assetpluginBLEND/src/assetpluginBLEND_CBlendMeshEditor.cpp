/*
 *  assetpluginBLEND: Shared editing operations of the modifier evaluators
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "assetpluginBLEND_CBlendMeshEditor.h"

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

typedef CBlendMeshEditor::TUInt32Vector TUInt32Vector;

/** Orders vertex numbers by their position */
class CPositionLess
{
    public:

    explicit CPositionLess( const CBlendMeshEditor::TFloatVector& positions ) : m_positions( positions ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 x = m_positions[ (size_t) a * 3 + c ];
            const Float32 y = m_positions[ (size_t) b * 3 + c ];
            if ( x < y ) return true;
            if ( y < x ) return false;
        }
        return false;
    }

    private:

    const CBlendMeshEditor::TFloatVector& m_positions;
};


/** Keeps the entries of the vertices that are kept ('remap' not 0xFFFFFFFF) of a stream of 'per' values per vertex */
void
FilterStream( ASSETCONVERTER::CAssetSubMesh::TFloatVector& stream, UInt32 per, UInt32 vertexCount, const TUInt32Vector& remap )
{
    if ( stream.size() != (size_t) vertexCount * per )
        return;
    size_t out = 0;
    for ( UInt32 v=0; v<vertexCount; ++v )
        if ( 0xFFFFFFFFu != remap[ v ] )
        {
            for ( UInt32 c=0; c<per; ++c )
                stream[ out * per + c ] = stream[ (size_t) v * per + c ];
            ++out;
        }
    stream.resize( out * per );
}
}

/*-------------------------------------------------------------------------*/

void
CBlendMeshEditor::FitFaceMaps( const ASSETCONVERTER::CAssetMesh& mesh, TFaceMaps& faces )
{GUCEF_TRACE;

    faces.resize( mesh.subMeshes.size() );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const size_t triangles = mesh.subMeshes[ s ].m_indices.size() / 3;
        if ( faces[ s ].size() != triangles )
        {
            faces[ s ].resize( triangles );
            for ( size_t t=0; t<triangles; ++t )
                faces[ s ][ t ] = (UInt32) t;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMeshEditor::GetLinearDeterminant( const MATH::TFloat32Matrix4D& m )
{GUCEF_TRACE;

    return m( 0, 0 ) * ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) )
         - m( 0, 1 ) * ( m( 1, 0 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 0 ) )
         + m( 0, 2 ) * ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The cofactor matrix of the linear part (the inverse transpose times the determinant), row major */
void
CofactorOf( const MATH::TFloat32Matrix4D& m, Float32* c )
{
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 k=0; k<3; ++k )
        {
            const UInt32 r1 = ( r + 1 ) % 3, r2 = ( r + 2 ) % 3, k1 = ( k + 1 ) % 3, k2 = ( k + 2 ) % 3;
            c[ r * 3 + k ] = m( r1, k1 ) * m( r2, k2 ) - m( r1, k2 ) * m( r2, k1 );
        }
}

void
Multiply3( const Float32* c, const Float32* in, Float32* out )
{
    for ( UInt32 r=0; r<3; ++r )
        out[ r ] = c[ r * 3 ] * in[ 0 ] + c[ r * 3 + 1 ] * in[ 1 ] + c[ r * 3 + 2 ] * in[ 2 ];
}

void
Normalize3( Float32* v )
{
    const Float32 length = sqrtf( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] );
    if ( length > 0.0f )
        for ( UInt32 c=0; c<3; ++c )
            v[ c ] /= length;
}

}

/*-------------------------------------------------------------------------*/

void
CBlendMeshEditor::AppendTransformedCopy( ASSETCONVERTER::CAssetSubMesh& target, TUInt32Vector& faces, const ASSETCONVERTER::CAssetSubMesh& original, const TUInt32Vector& originalFaces,
                                         const MATH::TFloat32Matrix4D& matrix, bool flipU, bool flipV, const TUInt32Vector* jointMap )
{GUCEF_TRACE;

    const UInt32 base = target.GetVertexCount();
    const UInt32 vertexCount = original.GetVertexCount();
    UInt32 faceBase = 0;
    for ( size_t f=0; f<faces.size(); ++f )
        if ( faces[ f ] >= faceBase )
            faceBase = faces[ f ] + 1;

    const Float32 determinant = GetLinearDeterminant( matrix );
    const bool isMirrored = determinant < 0.0f;
    const Float32 sign = isMirrored ? -1.0f : 1.0f;
    Float32 cofactor[ 9 ], linear[ 9 ];
    CofactorOf( matrix, cofactor );
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 k=0; k<3; ++k )
            linear[ r * 3 + k ] = matrix( r, k );

    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        Float32 out[ 3 ];
        Multiply3( linear, &original.m_positions[ (size_t) v * 3 ], out );
        for ( UInt32 c=0; c<3; ++c )
            target.m_positions.push_back( out[ c ] + matrix( c, 3 ) );
    }
    if ( original.m_normals.size() == (size_t) vertexCount * 3 )
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float32 out[ 3 ];
            Multiply3( cofactor, &original.m_normals[ (size_t) v * 3 ], out );
            for ( UInt32 c=0; c<3; ++c )
                out[ c ] *= sign;
            Normalize3( out );
            target.m_normals.insert( target.m_normals.end(), out, out + 3 );
        }
    if ( original.m_tangents.size() == (size_t) vertexCount * 4 )
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float32 out[ 3 ];
            Multiply3( linear, &original.m_tangents[ (size_t) v * 4 ], out );
            Normalize3( out );
            target.m_tangents.insert( target.m_tangents.end(), out, out + 3 );
            target.m_tangents.push_back( original.m_tangents[ (size_t) v * 4 + 3 ] * sign );
        }
    for ( UInt32 s=0; s<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++s )
        if ( original.m_uvSets[ s ].size() == (size_t) vertexCount * 2 )
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                const Float32 u = original.m_uvSets[ s ][ (size_t) v * 2 ];
                const Float32 w = original.m_uvSets[ s ][ (size_t) v * 2 + 1 ];
                target.m_uvSets[ s ].push_back( flipU ? 1.0f - u : u );
                target.m_uvSets[ s ].push_back( flipV ? 1.0f - w : w );
            }
    if ( original.m_colours.size() == (size_t) vertexCount * 4 )
        target.m_colours.insert( target.m_colours.end(), original.m_colours.begin(), original.m_colours.end() );
    if ( original.m_masks.size() == (size_t) vertexCount * 4 )
        target.m_masks.insert( target.m_masks.end(), original.m_masks.begin(), original.m_masks.end() );

    // the influences of the vertices, with the joints of the other side when asked
    if ( original.IsSkinned() )
        for ( size_t i=0; i<original.m_joints.size(); ++i )
        {
            const UInt32 joint = original.m_joints[ i ];
            target.m_joints.push_back( GUCEF_NULL != jointMap && joint < jointMap->size() ? (*jointMap)[ joint ] : joint );
            target.m_weights.push_back( original.m_weights[ i ] );
        }

    // the morph targets: the deltas are directions
    for ( size_t m=0; m<original.m_morphTargets.size() && m<target.m_morphTargets.size(); ++m )
    {
        const ASSETCONVERTER::CAssetMorphTarget& from = original.m_morphTargets[ m ];
        ASSETCONVERTER::CAssetMorphTarget& to = target.m_morphTargets[ m ];
        const Float32* const matrices[ 3 ] = { linear, cofactor, linear };
        const ASSETCONVERTER::CAssetMorphTarget::TFloatVector* const sources[ 3 ] = { &from.positionDeltas, &from.normalDeltas, &from.tangentDeltas };
        ASSETCONVERTER::CAssetMorphTarget::TFloatVector* const targets[ 3 ] = { &to.positionDeltas, &to.normalDeltas, &to.tangentDeltas };
        for ( UInt32 k=0; k<3; ++k )
            if ( sources[ k ]->size() == (size_t) vertexCount * 3 )
            {
                if ( targets[ k ]->size() < (size_t) base * 3 )
                    targets[ k ]->resize( (size_t) base * 3, 0.0f );
                for ( UInt32 v=0; v<vertexCount; ++v )
                {
                    Float32 out[ 3 ];
                    Multiply3( matrices[ k ], &(*sources[ k ])[ (size_t) v * 3 ], out );
                    for ( UInt32 c=0; c<3; ++c )
                        targets[ k ]->push_back( 1 == k ? out[ c ] * sign : out[ c ] );
                }
            }
    }

    for ( size_t t=0; t+2<original.m_indices.size(); t+=3 )
    {
        target.m_indices.push_back( base + original.m_indices[ t ] );
        target.m_indices.push_back( base + original.m_indices[ isMirrored ? t + 2 : t + 1 ] );
        target.m_indices.push_back( base + original.m_indices[ isMirrored ? t + 1 : t + 2 ] );
        faces.push_back( faceBase + originalFaces[ t / 3 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendMeshEditor::AppendBoundData( ASSETCONVERTER::CAssetSubMesh& target, const ASSETCONVERTER::CAssetSubMesh& original, UInt32 source, UInt32 targetVertex, bool negateNormals )
{GUCEF_TRACE;

    const UInt32 per = original.m_influencesPerVertex;
    if ( original.IsSkinned() )
        for ( UInt32 i=0; i<per; ++i )
        {
            target.m_joints.push_back( original.m_joints[ (size_t) source * per + i ] );
            target.m_weights.push_back( original.m_weights[ (size_t) source * per + i ] );
        }
    const UInt32 vertexCount = original.GetVertexCount();
    for ( size_t m=0; m<original.m_morphTargets.size() && m<target.m_morphTargets.size(); ++m )
    {
        const ASSETCONVERTER::CAssetMorphTarget::TFloatVector* const sources[ 3 ] = { &original.m_morphTargets[ m ].positionDeltas, &original.m_morphTargets[ m ].normalDeltas, &original.m_morphTargets[ m ].tangentDeltas };
        ASSETCONVERTER::CAssetMorphTarget::TFloatVector* const targets[ 3 ] = { &target.m_morphTargets[ m ].positionDeltas, &target.m_morphTargets[ m ].normalDeltas, &target.m_morphTargets[ m ].tangentDeltas };
        for ( UInt32 k=0; k<3; ++k )
            if ( sources[ k ]->size() == (size_t) vertexCount * 3 )
            {
                const size_t before = (size_t) targetVertex * 3;
                if ( targets[ k ]->size() < before )
                    targets[ k ]->resize( before, 0.0f );
                for ( UInt32 c=0; c<3; ++c )
                    targets[ k ]->push_back( ( 1 == k && negateNormals ? -1.0f : 1.0f ) * (*sources[ k ])[ (size_t) source * 3 + c ] );
            }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshEditor::GetJointRange( const ASSETCONVERTER::CAssetSubMesh& sub )
{GUCEF_TRACE;

    UInt32 range = 0;
    for ( size_t i=0; i<sub.m_joints.size(); ++i )
        if ( sub.m_joints[ i ] + 1 > range )
            range = sub.m_joints[ i ] + 1;
    return range;
}

/*-------------------------------------------------------------------------*/

void
CBlendMeshEditor::RemoveUnusedVertices( ASSETCONVERTER::CAssetSubMesh& sub, TUInt32Vector* origins )
{GUCEF_TRACE;

    const UInt32 vertexCount = sub.GetVertexCount();
    TUInt32Vector remap( vertexCount, 0xFFFFFFFFu );
    for ( size_t i=0; i<sub.m_indices.size(); ++i )
        if ( sub.m_indices[ i ] < vertexCount )
            remap[ sub.m_indices[ i ] ] = 0;
    UInt32 kept = 0;
    for ( UInt32 v=0; v<vertexCount; ++v )
        if ( 0xFFFFFFFFu != remap[ v ] )
            remap[ v ] = kept++;
    if ( kept == vertexCount )
        return;

    FilterStream( sub.m_positions, 3, vertexCount, remap );
    FilterStream( sub.m_normals, 3, vertexCount, remap );
    FilterStream( sub.m_tangents, 4, vertexCount, remap );
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
        FilterStream( sub.m_uvSets[ u ], 2, vertexCount, remap );
    FilterStream( sub.m_colours, 4, vertexCount, remap );
    FilterStream( sub.m_masks, 4, vertexCount, remap );
    FilterStream( sub.m_weights, sub.m_influencesPerVertex, vertexCount, remap );
    if ( sub.m_joints.size() == (size_t) vertexCount * sub.m_influencesPerVertex )
    {
        size_t out = 0;
        for ( UInt32 v=0; v<vertexCount; ++v )
            if ( 0xFFFFFFFFu != remap[ v ] )
            {
                for ( UInt32 c=0; c<sub.m_influencesPerVertex; ++c )
                    sub.m_joints[ out * sub.m_influencesPerVertex + c ] = sub.m_joints[ (size_t) v * sub.m_influencesPerVertex + c ];
                ++out;
            }
        sub.m_joints.resize( out * sub.m_influencesPerVertex );
    }
    for ( size_t m=0; m<sub.m_morphTargets.size(); ++m )
    {
        FilterStream( sub.m_morphTargets[ m ].positionDeltas, 3, vertexCount, remap );
        FilterStream( sub.m_morphTargets[ m ].normalDeltas, 3, vertexCount, remap );
        FilterStream( sub.m_morphTargets[ m ].tangentDeltas, 3, vertexCount, remap );
    }
    if ( GUCEF_NULL != origins && origins->size() == vertexCount )
    {
        size_t out = 0;
        for ( UInt32 v=0; v<vertexCount; ++v )
            if ( 0xFFFFFFFFu != remap[ v ] )
                (*origins)[ out++ ] = (*origins)[ v ];
        origins->resize( out );
    }
    for ( size_t i=0; i<sub.m_indices.size(); ++i )
        if ( sub.m_indices[ i ] < vertexCount )
            sub.m_indices[ i ] = remap[ sub.m_indices[ i ] ];
}

/*-------------------------------------------------------------------------*/

void
CBlendMeshEditor::ComputeSurfaceNormals( const ASSETCONVERTER::CAssetSubMesh& sub, TFloatVector& normals, TUInt32Vector* weldedOut )
{GUCEF_TRACE;

    const UInt32 vertexCount = sub.GetVertexCount();
    for ( size_t i=0; i<(size_t) vertexCount * 3; ++i )
        if ( !( sub.m_positions[ i ] == sub.m_positions[ i ] ) )
        {
            // not a number: the positions cannot be ordered
            normals.assign( (size_t) vertexCount * 3, 0.0f );
            for ( UInt32 v=0; v<vertexCount; ++v )
                normals[ (size_t) v * 3 + 2 ] = 1.0f;
            if ( GUCEF_NULL != weldedOut )
            {
                weldedOut->resize( vertexCount );
                for ( UInt32 v=0; v<vertexCount; ++v )
                    (*weldedOut)[ v ] = v;
            }
            return;
        }
    TUInt32Vector order( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
        order[ v ] = v;
    const CPositionLess less( sub.m_positions );
    std::sort( order.begin(), order.end(), less );
    TUInt32Vector welded( vertexCount, 0 );
    UInt32 weldedCount = 0;
    for ( UInt32 o=0; o<vertexCount; ++o )
        welded[ order[ o ] ] = o > 0 && !less( order[ o - 1 ], order[ o ] ) ? weldedCount - 1 : weldedCount++;

    TFloatVector sums( (size_t) weldedCount * 3, 0.0f );
    for ( size_t t=0; t+2<sub.m_indices.size(); t+=3 )
    {
        const UInt32 i0 = sub.m_indices[ t ], i1 = sub.m_indices[ t + 1 ], i2 = sub.m_indices[ t + 2 ];
        if ( i0 >= vertexCount || i1 >= vertexCount || i2 >= vertexCount )
            continue;
        const MATH::TFloat32Vector3D p0( sub.m_positions[ (size_t) i0 * 3 ], sub.m_positions[ (size_t) i0 * 3 + 1 ], sub.m_positions[ (size_t) i0 * 3 + 2 ] );
        const MATH::TFloat32Vector3D p1( sub.m_positions[ (size_t) i1 * 3 ], sub.m_positions[ (size_t) i1 * 3 + 1 ], sub.m_positions[ (size_t) i1 * 3 + 2 ] );
        const MATH::TFloat32Vector3D p2( sub.m_positions[ (size_t) i2 * 3 ], sub.m_positions[ (size_t) i2 * 3 + 1 ], sub.m_positions[ (size_t) i2 * 3 + 2 ] );
        const MATH::TFloat32Vector3D p[ 3 ] = { p0, p1, p2 };
        MATH::TFloat32Vector3D faceNormal = ( p1 - p0 ).Cross( p2 - p0 );
        const Float32 faceLength = faceNormal.GetLength();
        if ( !( faceLength > 0.0f ) )
            continue;
        faceNormal = faceNormal * ( 1.0f / faceLength );
        const UInt32 corners[ 3 ] = { i0, i1, i2 };
        for ( UInt32 c=0; c<3; ++c )
        {
            // the angle of the triangle at the vertex is the weight: the normal does not depend on how the faces were cut into triangles
            const MATH::TFloat32Vector3D a = p[ ( c + 1 ) % 3 ] - p[ c ];
            const MATH::TFloat32Vector3D b = p[ ( c + 2 ) % 3 ] - p[ c ];
            const Float32 lengths = a.GetLength() * b.GetLength();
            Float32 cosine = lengths > 0.0f ? a.Dot( b ) / lengths : 1.0f;
            cosine = cosine < -1.0f ? -1.0f : ( cosine > 1.0f ? 1.0f : cosine );
            const Float32 angle = acosf( cosine );
            sums[ (size_t) welded[ corners[ c ] ] * 3 ] += faceNormal.x * angle;
            sums[ (size_t) welded[ corners[ c ] ] * 3 + 1 ] += faceNormal.y * angle;
            sums[ (size_t) welded[ corners[ c ] ] * 3 + 2 ] += faceNormal.z * angle;
        }
    }
    normals.assign( (size_t) vertexCount * 3, 0.0f );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const MATH::TFloat32Vector3D n( sums[ (size_t) welded[ v ] * 3 ], sums[ (size_t) welded[ v ] * 3 + 1 ], sums[ (size_t) welded[ v ] * 3 + 2 ] );
        const Float32 length = n.GetLength();
        if ( length > 0.0f )
        {
            normals[ (size_t) v * 3 ] = n.x / length; normals[ (size_t) v * 3 + 1 ] = n.y / length; normals[ (size_t) v * 3 + 2 ] = n.z / length;
        }
        else
            normals[ (size_t) v * 3 + 2 ] = 1.0f;
    }
    if ( GUCEF_NULL != weldedOut )
        *weldedOut = welded;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMeshEditor::GetBounds( const ASSETCONVERTER::CAssetMesh& mesh, Float32* minimum, Float32* maximum )
{GUCEF_TRACE;

    bool isFirst = true;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh::TFloatVector& positions = mesh.subMeshes[ s ].m_positions;
        for ( size_t v=0; v+2<positions.size(); v+=3 )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( isFirst || positions[ v + c ] < minimum[ c ] ) minimum[ c ] = positions[ v + c ];
                if ( isFirst || positions[ v + c ] > maximum[ c ] ) maximum[ c ] = positions[ v + c ];
            }
            isFirst = false;
        }
    }
    return !isFirst;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMeshEditor::HasVertexBoundData( const ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].IsSkinned() || !mesh.subMeshes[ s ].m_morphTargets.empty() )
            return true;
    return false;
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

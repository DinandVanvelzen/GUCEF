/*
 *  AssetConverterLib: gives a vertex what the surface of a mesh has at its place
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

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#include "AssetConverterLib_CSurfaceTransferShape.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

#include "AssetConverterLib_CVertexStreamSampler.h"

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

typedef CAssetSubMesh::TFloatVector TFloatVector;

/** A joint with the weight it has at a place */
class CJointWeight
{
    public:

    UInt32 joint;
    Float32 weight;

    CJointWeight( UInt32 theJoint, Float32 theWeight )
        : joint( theJoint )
        , weight( theWeight )
    {GUCEF_TRACE;
    }

    /** The heaviest first, of equal ones the lowest joint */
    bool operator<( const CJointWeight& other ) const
    {GUCEF_TRACE;

        return weight != other.weight ? weight > other.weight : joint < other.joint;
    }
};

void
Blend( const TFloatVector& from, UInt32 size, const UInt32 corners[ 3 ], const Float32 shares[ 3 ], TFloatVector& to, UInt32 vertex )
{GUCEF_TRACE;

    if ( to.size() < ( (size_t) vertex + 1 ) * size )
        return;
    for ( UInt32 c=0; c<3; ++c )
        if ( from.size() < ( (size_t) corners[ c ] + 1 ) * size )
            return;
    for ( UInt32 i=0; i<size; ++i )
        to[ (size_t) vertex * size + i ] = from[ (size_t) corners[ 0 ] * size + i ] * shares[ 0 ] + from[ (size_t) corners[ 1 ] * size + i ] * shares[ 1 ] + from[ (size_t) corners[ 2 ] * size + i ] * shares[ 2 ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVertexStreamSampler::CVertexStreamSampler( const CAssetMesh& mesh )
    : m_mesh( mesh )
    , m_shapes( mesh.subMeshes.size(), GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVertexStreamSampler::~CVertexStreamSampler()
{GUCEF_TRACE;

    for ( size_t s=0; s<m_shapes.size(); ++s )
        GUCEF_DELETE m_shapes[ s ];
}

/*-------------------------------------------------------------------------*/

bool
CVertexStreamSampler::Sample( UInt32 subMesh, const TVector3& position, CAssetSubMesh& target, UInt32 vertex )
{GUCEF_TRACE;

    if ( subMesh >= m_shapes.size() )
        return false;
    if ( GUCEF_NULL == m_shapes[ subMesh ] )
    {
        m_shapes[ subMesh ] = GUCEF_NEW CSurfaceTransferShape();
        CSurfaceTransferShape::TBoolVector isWanted( m_shapes.size(), false );
        isWanted[ subMesh ] = true;
        CORE::CString problem;
        m_shapes[ subMesh ]->Build( m_mesh, isWanted, problem );
    }
    const CSurfaceTransferShape& shape = *m_shapes[ subMesh ];
    CSurfaceTransferShape::TBvh::TClosestPoint closest;
    if ( 0 == shape.GetTriangleCount() || !shape.GetBvh().GetClosestPoint( CSurfaceTransferShape::TMesh::TPoint( position.x, position.y, position.z ), GUCEF_FLOAT32MAX, closest ) )
        return false;
    Float32 shares[ 3 ] = { 0.0f, 0.0f, 0.0f };
    shape.GetWeights( closest.triangle, TVector3( closest.point.x, closest.point.y, closest.point.z ), shares[ 1 ], shares[ 2 ] );
    shares[ 0 ] = 1.0f - shares[ 1 ] - shares[ 2 ];

    const CAssetSubMesh& source = m_mesh.subMeshes[ subMesh ];
    const UInt32* const corners = &source.m_indices[ (size_t) shape.GetOrigin( closest.triangle ).triangle * 3 ];
    Blend( source.m_colours, 4, corners, shares, target.m_colours, vertex );
    Blend( source.m_masks, 4, corners, shares, target.m_masks, vertex );
    for ( size_t m=0; m<source.m_morphTargets.size() && m<target.m_morphTargets.size(); ++m )
    {
        Blend( source.m_morphTargets[ m ].positionDeltas, 3, corners, shares, target.m_morphTargets[ m ].positionDeltas, vertex );
        Blend( source.m_morphTargets[ m ].normalDeltas, 3, corners, shares, target.m_morphTargets[ m ].normalDeltas, vertex );
        Blend( source.m_morphTargets[ m ].tangentDeltas, 3, corners, shares, target.m_morphTargets[ m ].tangentDeltas, vertex );
    }

    const UInt32 influences = source.m_influencesPerVertex;
    if ( 0 == influences || target.m_influencesPerVertex != influences || target.m_joints.size() < ( (size_t) vertex + 1 ) * influences || target.m_weights.size() < ( (size_t) vertex + 1 ) * influences )
        return true;
    GUCEF::vector< CJointWeight > merged;
    for ( UInt32 c=0; c<3; ++c )
        for ( UInt32 i=0; i<influences; ++i )
        {
            const size_t at = (size_t) corners[ c ] * influences + i;
            const Float32 weight = at < source.m_weights.size() && at < source.m_joints.size() ? source.m_weights[ at ] * shares[ c ] : 0.0f;
            if ( !( weight > 0.0f ) )
                continue;
            size_t known = 0;
            while ( known < merged.size() && merged[ known ].joint != source.m_joints[ at ] )
                ++known;
            if ( known < merged.size() )
                merged[ known ].weight += weight;
            else
                merged.push_back( CJointWeight( source.m_joints[ at ], weight ) );
        }
    std::sort( merged.begin(), merged.end() );
    Float32 sum = 0.0f;
    for ( size_t i=0; i<merged.size() && i<influences; ++i )
        sum += merged[ i ].weight;
    if ( !( sum > 0.0f ) )
        return true;
    for ( UInt32 i=0; i<influences; ++i )
    {
        target.m_joints[ (size_t) vertex * influences + i ] = i < merged.size() ? merged[ i ].joint : 0;
        target.m_weights[ (size_t) vertex * influences + i ] = i < merged.size() ? merged[ i ].weight / sum : 0.0f;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

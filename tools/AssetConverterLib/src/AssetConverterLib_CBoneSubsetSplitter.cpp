/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#include "AssetConverterLib_CBoneSubsetSplitter.h"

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

/** The most bones that one triangle can use: three vertices of four influences */
static const UInt32 MinimumBoneLimit = 12;

/** A triangle in the order it is dealt into the parts: by the joint its first vertex is weighted to the most, then as in the source */
class CTriangleOrder
{
    public:

    CTriangleOrder( UInt32 firstCorner, UInt32 joint ) : m_firstCorner( firstCorner ), m_joint( joint ) {}

    /** The index of its first corner in the indices */
    UInt32 GetFirstCorner( void ) const { return m_firstCorner; }

    bool operator<( const CTriangleOrder& other ) const { return m_joint != other.m_joint ? m_joint < other.m_joint : m_firstCorner < other.m_firstCorner; }

    private:

    UInt32 m_firstCorner;
    UInt32 m_joint;
};

typedef GUCEF::set< UInt32 > TJointSet;

void
CollectJoints( const CAssetSubMesh& subMesh, UInt32 vertex, TJointSet& joints )
{
    const UInt32 n = subMesh.m_influencesPerVertex;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at < subMesh.m_joints.size() && at < subMesh.m_weights.size() && subMesh.m_weights[ at ] > 0.0f )
            joints.insert( subMesh.m_joints[ at ] );
    }
}

UInt32
GetStrongestJoint( const CAssetSubMesh& subMesh, UInt32 vertex )
{
    const UInt32 n = subMesh.m_influencesPerVertex;
    UInt32 joint = 0;
    Float32 weight = 0.0f;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at < subMesh.m_joints.size() && at < subMesh.m_weights.size() && ( subMesh.m_weights[ at ] > weight || ( subMesh.m_weights[ at ] == weight && weight > 0.0f && subMesh.m_joints[ at ] < joint ) ) )
        {
            weight = subMesh.m_weights[ at ];
            joint = subMesh.m_joints[ at ];
        }
    }
    return joint;
}

typedef GUCEF::vector< Float32 > TFloatVector;

void
CopyValues( const TFloatVector& from, UInt32 vertex, UInt32 stride, TFloatVector& to )
{
    if ( from.size() >= (size_t) ( vertex + 1 ) * stride )
        to.insert( to.end(), from.begin() + (size_t) vertex * stride, from.begin() + (size_t) ( vertex + 1 ) * stride );
}

/** The submesh of the triangles in the list: their vertices with all the streams of the source, in the order they are first used */
void
BuildPart( const CAssetSubMesh& source, const GUCEF::vector< UInt32 >& triangleStarts, CAssetSubMesh& part )
{
    const UInt32 vertexCount = source.GetVertexCount();
    GUCEF::vector< Int32 > remap( vertexCount, -1 );
    GUCEF::vector< UInt32 > used;
    part = CAssetSubMesh();
    part.m_materialIndex = source.m_materialIndex;
    part.m_coloursAreBaseColour = source.m_coloursAreBaseColour;
    part.m_hiddenBy = source.m_hiddenBy;
    part.m_influencesPerVertex = source.m_influencesPerVertex;
    for ( size_t t=0; t<triangleStarts.size(); ++t )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = source.m_indices[ triangleStarts[ t ] + c ];
            if ( remap[ vertex ] < 0 )
            {
                remap[ vertex ] = (Int32) used.size();
                used.push_back( vertex );
            }
            part.m_indices.push_back( (UInt32) remap[ vertex ] );
        }
    }

    const UInt32 n = source.m_influencesPerVertex;
    part.m_morphTargets.resize( source.m_morphTargets.size() );
    for ( size_t m=0; m<source.m_morphTargets.size(); ++m )
    {
        part.m_morphTargets[ m ].name = source.m_morphTargets[ m ].name;
        part.m_morphTargets[ m ].defaultWeight = source.m_morphTargets[ m ].defaultWeight;
    }
    const UInt32 colourComponents = vertexCount > 0 ? (UInt32) ( source.m_colours.size() / vertexCount ) : 0;
    for ( size_t u=0; u<used.size(); ++u )
    {
        const UInt32 v = used[ u ];
        CopyValues( source.m_positions, v, 3, part.m_positions );
        CopyValues( source.m_normals, v, 3, part.m_normals );
        CopyValues( source.m_tangents, v, 4, part.m_tangents );
        for ( UInt32 s=0; s<CAssetSubMesh::MaxUvSets; ++s )
            CopyValues( source.m_uvSets[ s ], v, 2, part.m_uvSets[ s ] );
        CopyValues( source.m_colours, v, colourComponents, part.m_colours );
        if ( source.m_masks.size() == (size_t) vertexCount * 4 )
            CopyValues( source.m_masks, v, 4, part.m_masks );
        if ( n > 0 )
        {
            part.m_joints.insert( part.m_joints.end(), source.m_joints.begin() + (size_t) v * n, source.m_joints.begin() + (size_t) ( v + 1 ) * n );
            part.m_weights.insert( part.m_weights.end(), source.m_weights.begin() + (size_t) v * n, source.m_weights.begin() + (size_t) ( v + 1 ) * n );
        }
        for ( size_t m=0; m<source.m_morphTargets.size(); ++m )
        {
            CopyValues( source.m_morphTargets[ m ].positionDeltas, v, 3, part.m_morphTargets[ m ].positionDeltas );
            CopyValues( source.m_morphTargets[ m ].normalDeltas, v, 3, part.m_morphTargets[ m ].normalDeltas );
            CopyValues( source.m_morphTargets[ m ].tangentDeltas, v, 3, part.m_morphTargets[ m ].tangentDeltas );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CBoneSubsetSplitter::SplitSubMesh( const CAssetSubMesh& subMesh, UInt32 maxBones, CAssetMesh::TSubMeshVector& parts )
{GUCEF_TRACE;

    if ( maxBones < MinimumBoneLimit )
        maxBones = MinimumBoneLimit;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( !subMesh.IsSkinned() || subMesh.GetUsedJointCount() <= maxBones || 0 == vertexCount || 0 != subMesh.m_indices.size() % 3 )
    {
        parts.push_back( subMesh );
        return;
    }
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
    {
        if ( subMesh.m_indices[ i ] >= vertexCount )
        {
            parts.push_back( subMesh );
            return;
        }
    }

    // the triangles in the order of the bone their first vertex is mostly weighted to: the triangles of a limb are next to each other
    GUCEF::vector< CTriangleOrder > triangles;
    triangles.reserve( subMesh.m_indices.size() / 3 );
    for ( size_t i=0; i<subMesh.m_indices.size(); i+=3 )
    {
        triangles.push_back( CTriangleOrder( (UInt32) i, GetStrongestJoint( subMesh, subMesh.m_indices[ i ] ) ) );
    }
    std::stable_sort( triangles.begin(), triangles.end() );

    // the parts: a part takes triangles until the next one would bring it over the limit
    TJointSet inPart;
    GUCEF::vector< UInt32 > partTriangles;
    for ( size_t t=0; t<triangles.size(); ++t )
    {
        TJointSet needed;
        for ( UInt32 c=0; c<3; ++c )
            CollectJoints( subMesh, subMesh.m_indices[ triangles[ t ].GetFirstCorner() + c ], needed );
        UInt32 additional = 0;
        for ( TJointSet::const_iterator it = needed.begin(); it != needed.end(); ++it )
            if ( inPart.find( *it ) == inPart.end() )
                ++additional;
        if ( !partTriangles.empty() && inPart.size() + additional > maxBones )
        {
            parts.push_back( CAssetSubMesh() );
            BuildPart( subMesh, partTriangles, parts.back() );
            partTriangles.clear();
            inPart.clear();
        }
        inPart.insert( needed.begin(), needed.end() );
        partTriangles.push_back( triangles[ t ].GetFirstCorner() );
    }
    if ( !partTriangles.empty() )
    {
        parts.push_back( CAssetSubMesh() );
        BuildPart( subMesh, partTriangles, parts.back() );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBoneSubsetSplitter::Split( const CAssetMesh& mesh, UInt32 maxBones, CAssetMesh& split, UInt32& extraSubMeshes )
{GUCEF_TRACE;

    split = mesh;
    split.subMeshes.clear();
    extraSubMeshes = 0;
    UInt32 splitCount = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const size_t before = split.subMeshes.size();
        SplitSubMesh( mesh.subMeshes[ s ], maxBones, split.subMeshes );
        const UInt32 partCount = (UInt32) ( split.subMeshes.size() - before );
        if ( partCount > 1 )
        {
            ++splitCount;
            extraSubMeshes += partCount - 1;
        }
    }
    return splitCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

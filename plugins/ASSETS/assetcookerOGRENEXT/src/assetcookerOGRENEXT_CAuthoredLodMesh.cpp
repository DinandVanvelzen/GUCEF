/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H
#include "assetcookerOGRENEXT_CV1MeshBuilder.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H ? */

#include "assetcookerOGRENEXT_CAuthoredLodMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCONVERTER::CAssetSubMesh::TFloatVector TFloatVector;

/** Gives the stream of a submesh the value for every vertex when the other submesh has the stream and it has not */
void
FillStream( TFloatVector& stream, const TFloatVector& other, UInt32 vertexCount, const Float32* value, UInt32 components )
{GUCEF_TRACE;

    if ( other.empty() || !stream.empty() )
        return;
    stream.reserve( (size_t) vertexCount * components );
    for ( UInt32 v=0; v<vertexCount; ++v )
        stream.insert( stream.end(), value, value + components );
}

/*-------------------------------------------------------------------------*/

/** Fills in the streams that the other submesh has */
void
FillStreams( ASSETCONVERTER::CAssetSubMesh& subMesh, const ASSETCONVERTER::CAssetSubMesh& other )
{GUCEF_TRACE;

    static const Float32 Up[ 3 ] = { 0.0f, 1.0f, 0.0f };
    static const Float32 Tangent[ 4 ] = { 1.0f, 0.0f, 0.0f, 1.0f };
    static const Float32 Ones[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static const Float32 Zeros[ 3 ] = { 0.0f, 0.0f, 0.0f };

    const UInt32 vertexCount = subMesh.GetVertexCount();
    FillStream( subMesh.m_normals, other.m_normals, vertexCount, Up, 3 );
    FillStream( subMesh.m_tangents, other.m_tangents, vertexCount, Tangent, 4 );
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
        FillStream( subMesh.m_uvSets[ u ], other.m_uvSets[ u ], vertexCount, Zeros, 2 );
    if ( subMesh.m_colours.empty() )
        subMesh.m_coloursAreBaseColour = other.m_coloursAreBaseColour;
    FillStream( subMesh.m_colours, other.m_colours, vertexCount, Ones, 4 );
    FillStream( subMesh.m_masks, other.m_masks, vertexCount, Ones, 4 );
    for ( size_t t=0; t<subMesh.m_morphTargets.size() && t<other.m_morphTargets.size(); ++t )
    {
        FillStream( subMesh.m_morphTargets[ t ].positionDeltas, other.m_morphTargets[ t ].positionDeltas, vertexCount, Zeros, 3 );
        FillStream( subMesh.m_morphTargets[ t ].normalDeltas, other.m_morphTargets[ t ].normalDeltas, vertexCount, Zeros, 3 );
        FillStream( subMesh.m_morphTargets[ t ].tangentDeltas, other.m_morphTargets[ t ].tangentDeltas, vertexCount, Zeros, 3 );
    }

    if ( subMesh.m_influencesPerVertex < other.m_influencesPerVertex && subMesh.IsSkinned() )
    {
        const UInt32 from = subMesh.m_influencesPerVertex;
        const UInt32 to = other.m_influencesPerVertex;
        ASSETCONVERTER::CAssetSubMesh::TUInt32Vector joints( (size_t) vertexCount * to, 0 );
        TFloatVector weights( (size_t) vertexCount * to, 0.0f );
        for ( size_t v=0; v<vertexCount; ++v )
            for ( size_t i=0; i<from; ++i )
            {
                joints[ v * to + i ] = subMesh.m_joints[ v * from + i ];
                weights[ v * to + i ] = subMesh.m_weights[ v * from + i ];
            }
        subMesh.m_joints.swap( joints );
        subMesh.m_weights.swap( weights );
        subMesh.m_influencesPerVertex = to;
    }
}

/*-------------------------------------------------------------------------*/

/** Whether two submeshes can be levels of each other: the same material, the same hidden face sets, and colours of the same use */
bool
IsSamePart( const ASSETCONVERTER::CAssetSubMesh& a, const ASSETCONVERTER::CAssetSubMesh& b )
{GUCEF_TRACE;

    return a.m_materialIndex == b.m_materialIndex && a.m_hiddenBy == b.m_hiddenBy &&
           ( a.m_colours.empty() || b.m_colours.empty() || a.m_coloursAreBaseColour == b.m_coloursAreBaseColour );
}

/*-------------------------------------------------------------------------*/

/** Whether every stream of the submesh has a value for every vertex, and every index a vertex */
bool
IsComplete( const ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const size_t n = subMesh.GetVertexCount();
    if ( ( !subMesh.m_normals.empty() && subMesh.m_normals.size() != n * 3 ) || ( !subMesh.m_tangents.empty() && subMesh.m_tangents.size() != n * 4 ) ||
         ( !subMesh.m_colours.empty() && subMesh.m_colours.size() != n * 4 ) || ( !subMesh.m_masks.empty() && subMesh.m_masks.size() != n * 4 ) ||
         ( subMesh.IsSkinned() && ( subMesh.m_joints.size() != n * subMesh.m_influencesPerVertex || subMesh.m_weights.size() != n * subMesh.m_influencesPerVertex ) ) )
        return false;
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
        if ( !subMesh.m_uvSets[ u ].empty() && subMesh.m_uvSets[ u ].size() != n * 2 )
            return false;
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
    {
        const ASSETCONVERTER::CAssetMorphTarget& target = subMesh.m_morphTargets[ t ];
        if ( ( !target.positionDeltas.empty() && target.positionDeltas.size() != n * 3 ) || ( !target.normalDeltas.empty() && target.normalDeltas.size() != n * 3 ) ||
             ( !target.tangentDeltas.empty() && target.tangentDeltas.size() != n * 3 ) )
            return false;
    }
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
        if ( subMesh.m_indices[ i ] >= n )
            return false;
    return 0 == subMesh.m_indices.size() % 3;
}

/*-------------------------------------------------------------------------*/

/** Gives a submesh the morph targets with the names; its own target t is at positions[ t ] */
void
PlaceMorphTargets( ASSETCONVERTER::CAssetSubMesh& subMesh, const GUCEF::vector< size_t >& positions, const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetSubMesh::TMorphTargetVector targets( names.size() );
    for ( size_t t=0; t<names.size(); ++t )
        targets[ t ].name = names[ t ];
    for ( size_t t=0; t<subMesh.m_morphTargets.size() && t<positions.size(); ++t )
    {
        targets[ positions[ t ] ] = subMesh.m_morphTargets[ t ];
        targets[ positions[ t ] ].name = names[ positions[ t ] ];
    }
    subMesh.m_morphTargets.swap( targets );
}

/*-------------------------------------------------------------------------*/

/** A triangle without a surface */
const CAuthoredLodMesh::TUInt32Vector&
GetEmptyTriangle( void )
{GUCEF_TRACE;

    static const CAuthoredLodMesh::TUInt32Vector triangle( 3, 0 );
    return triangle;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAuthoredLodMesh::CAuthoredLodMesh( const ASSETCONVERTER::CAssetMesh& firstLevel )
    : m_mesh( firstLevel )
    , m_levelCount( 0 )
    , m_indices( firstLevel.subMeshes.size() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAuthoredLodMesh::~CAuthoredLodMesh()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAuthoredLodMesh::SetSubMeshLevels( UInt32 subMesh, const GUCEF::vector< TUInt32Vector >& levels )
{GUCEF_TRACE;

    m_indices[ subMesh ] = levels;
    m_levelCount = (UInt32) levels.size();
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetMesh&
CAuthoredLodMesh::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

UInt32
CAuthoredLodMesh::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

const CAuthoredLodMesh::TUInt32Vector&
CAuthoredLodMesh::GetIndices( UInt32 subMesh, UInt32 level ) const
{GUCEF_TRACE;

    return m_indices[ subMesh ][ level ];
}

/*-------------------------------------------------------------------------*/

size_t
CAuthoredLodMesh::FindSubMesh( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 occurrence ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        if ( !IsSamePart( m_mesh.subMeshes[ s ], subMesh ) )
            continue;
        if ( 0 == occurrence )
            return s;
        --occurrence;
    }
    return m_mesh.subMeshes.size();
}

/*-------------------------------------------------------------------------*/

void
CAuthoredLodMesh::MatchMorphTargets( ASSETCONVERTER::CAssetMesh& level )
{GUCEF_TRACE;

    CORE::CString::StringVector names, levelNames;
    ASSETCONVERTER::CMeshPreparation::GetMorphTargetNames( m_mesh, names );
    ASSETCONVERTER::CMeshPreparation::GetMorphTargetNames( level, levelNames );
    GUCEF::vector< size_t > own( names.size() ), positions( levelNames.size() );
    for ( size_t t=0; t<own.size(); ++t )
        own[ t ] = t;
    for ( size_t t=0; t<levelNames.size(); ++t )
    {
        positions[ t ] = (size_t) ( std::find( names.begin(), names.end(), levelNames[ t ] ) - names.begin() );
        if ( positions[ t ] == names.size() )
            names.push_back( levelNames[ t ] );
    }
    if ( names.empty() )
        return;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
        PlaceMorphTargets( m_mesh.subMeshes[ s ], own, names );
    for ( size_t s=0; s<level.subMeshes.size(); ++s )
        PlaceMorphTargets( level.subMeshes[ s ], positions, names );
}

/*-------------------------------------------------------------------------*/

bool
CAuthoredLodMesh::AddLevel( const ASSETCONVERTER::CAssetMesh& level, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetMesh source( level );
    MatchMorphTargets( source );
    const UInt32 levelIndex = m_levelCount++;
    for ( size_t s=0; s<m_indices.size(); ++s )
        m_indices[ s ].push_back( GetEmptyTriangle() );

    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& part = source.subMeshes[ s ];
        const CORE::CString name = "submesh " + CORE::UInt32ToString( (UInt32) s ) + " of level " + CORE::UInt32ToString( levelIndex + 1 );
        if ( !IsComplete( part ) )
        {
            problem = name + " has an index or a vertex stream that does not match its vertices";
            return false;
        }
        UInt32 occurrence = 0;
        for ( size_t before=0; before<s; ++before )
            if ( IsSamePart( source.subMeshes[ before ], part ) )
                ++occurrence;
        const size_t found = FindSubMesh( part, occurrence );
        if ( part.m_indices.empty() )
            continue;
        TUInt32Vector indices;
        indices.swap( part.m_indices );
        if ( found == m_mesh.subMeshes.size() )
        {
            // the levels before this one do not have the submesh
            part.m_indices = GetEmptyTriangle();
            m_mesh.subMeshes.push_back( part );
            m_indices.push_back( TIndicesVector( m_levelCount, GetEmptyTriangle() ) );
            m_indices.back()[ levelIndex ].swap( indices );
            continue;
        }

        ASSETCONVERTER::CAssetSubMesh& target = m_mesh.subMeshes[ found ];
        if ( target.IsSkinned() != part.IsSkinned() )
        {
            problem = name + ( part.IsSkinned() ? " is skinned and that of the levels before is not" : " is not skinned and that of the levels before is" );
            return false;
        }
        if ( !IsComplete( target ) )
        {
            problem = "submesh " + CORE::UInt32ToString( (UInt32) found ) + " has an index or a vertex stream that does not match its vertices";
            return false;
        }
        if ( target.m_indices.empty() )
            target.m_indices = GetEmptyTriangle();
        FillStreams( target, part );
        FillStreams( part, target );
        const UInt32 offset = ASSETCONVERTER::CMeshPreparation::AppendSubMesh( target, part );
        if ( target.GetUsedJointCount() > CV1MeshBuilder::MaxBonesPerSubMesh )
        {
            problem = name + " and the levels before it use more than " + CORE::UInt32ToString( CV1MeshBuilder::MaxBonesPerSubMesh ) + " bones together";
            return false;
        }
        for ( size_t i=0; i<indices.size(); ++i )
            indices[ i ] += offset;
        m_indices[ found ][ levelIndex ].swap( indices );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

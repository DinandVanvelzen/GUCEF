/*
 *  AssetWorkbenchLib: the skin weights of a model shown on it, and changed while it is shown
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

#include <string.h>

#ifndef ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CSTAGESKINWEIGHTDISPLAY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 NoVertex = 0xFFFFFFFF;

/** A position as the key of a map: the bits of its three numbers */
class CPositionKey
{
    public:

    CPositionKey( const Float32* p )
    {
        ::memcpy( &m_bits[ 0 ], p, 3 * sizeof( UInt32 ) );
    }

    bool operator<( const CPositionKey& other ) const
    {
        for ( UInt32 i=0; i<3; ++i )
            if ( m_bits[ i ] != other.m_bits[ i ] )
                return m_bits[ i ] < other.m_bits[ i ];
        return false;
    }

    private:

    UInt32 m_bits[ 3 ];
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageSkinWeightDisplay::CStageSkinWeightDisplay( void )
    : CIStageSkinWeightDisplay()
    , m_setFirst()
    , m_setCount()
    , m_setDirtyFirst()
    , m_setDirtyLast()
    , m_setDirty()
    , m_positions()
    , m_bones()
    , m_weights()
    , m_boneNames()
    , m_shownBone()
    , m_highlighted()
    , m_highlightsShown( false )
    , m_dirtyVertex()
    , m_dirtyList()
    , m_dirtyCount( 0 )
    , m_shownNames()
    , m_highlightedCount( 0 )
    , m_bound( false )
    , m_boundMesh( 0 )
    , m_jointBones()
    , m_sceneStart()
    , m_sceneVertices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStageSkinWeightDisplay::~CStageSkinWeightDisplay()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::ClearVertices( void )
{GUCEF_TRACE;

    m_setFirst.clear();
    m_setCount.clear();
    m_setDirtyFirst.clear();
    m_setDirtyLast.clear();
    m_setDirty.clear();
    m_positions.clear();
    m_bones.clear();
    m_weights.clear();
    m_dirtyVertex.clear();
    m_dirtyList.clear();
    m_dirtyCount = 0;
    m_boneNames.clear();
    m_shownBone.clear();
    m_highlighted.clear();
    m_highlightedCount = 0;
    m_highlightsShown = false;
    m_bound = false;
    m_jointBones.clear();
    m_sceneStart.clear();
    m_sceneVertices.clear();
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetBoneNames( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_boneNames = names;
    m_shownBone.assign( names.size(), 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::AddVertexRange( const Float32* positions, UInt32 count )
{GUCEF_TRACE;

    const UInt32 first = GetVertexCount();
    const size_t total = (size_t) first + count;
    m_setFirst.push_back( first );
    m_setCount.push_back( count );
    m_setDirtyFirst.push_back( 0 );
    m_setDirtyLast.push_back( 0 );
    m_setDirty.push_back( 0 );
    m_positions.insert( m_positions.end(), positions, positions + (size_t) count * 3 );
    m_bones.resize( total * Influences, 0 );
    m_weights.resize( total * Influences, 0.0f );
    m_dirtyVertex.resize( total, 0 );
    m_dirtyList.resize( total, 0 );
    m_highlighted.resize( total, 0 );
    return first;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::KeepStrongest( Float32 weight, UInt16 bone, UInt16* bones, Float32* weights )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        if ( weight > weights[ k ] )
        {
            const Float32 keptWeight = weights[ k ];
            const UInt16 keptBone = bones[ k ];
            weights[ k ] = weight;
            bones[ k ] = bone;
            weight = keptWeight;
            bone = keptBone;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::AddInfluence( UInt32 vertex, UInt16 bone, Float32 weight )
{GUCEF_TRACE;

    if ( vertex < GetVertexCount() && bone < m_boneNames.size() && weight > 0.0f )
        KeepStrongest( weight, bone, &m_bones[ (size_t) vertex * Influences ], &m_weights[ (size_t) vertex * Influences ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::GetDrawnInfluences( UInt32 vertex, UInt16* bones, Float32* weights ) const
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * Influences;
    UInt32 strongest = 0;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        weights[ k ] = m_weights[ at + k ];
        // an unused slot names the first bone of the vertex: its weight is 0
        bones[ k ] = weights[ k ] > 0.0f ? m_bones[ at + k ] : m_bones[ at ];
        if ( weights[ k ] > weights[ strongest ] )
            strongest = k;
    }
    if ( weights[ strongest ] > 0.0f )
        return bones[ strongest ];
    // a vertex without weights follows the first bone: nothing collapses
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        bones[ k ] = 0;
    weights[ 0 ] = 1.0f;
    return NoBone;
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::FindDirtyRanges( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_setDirty.size(); ++s )
        m_setDirty[ s ] = 0;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
    {
        const UInt32 v = m_dirtyList[ i ];
        const UInt32 set = GetSetOf( v );
        const UInt32 local = v - m_setFirst[ set ];
        if ( 0 == m_setDirty[ set ] )
        {
            m_setDirty[ set ] = 1;
            m_setDirtyFirst[ set ] = local;
            m_setDirtyLast[ set ] = local;
        }
        else
        if ( local < m_setDirtyFirst[ set ] )
            m_setDirtyFirst[ set ] = local;
        else
        if ( local > m_setDirtyLast[ set ] )
            m_setDirtyLast[ set ] = local;
    }
    return m_dirtyCount > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::ClearDirty( void )
{GUCEF_TRACE;

    const UInt32 cleared = m_dirtyCount;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
        m_dirtyVertex[ m_dirtyList[ i ] ] = 0;
    m_dirtyCount = 0;
    return cleared;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights )
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_dirtyVertex.size() )
        return;
    const size_t at = (size_t) vertex * Influences;
    bool differs = false;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        differs = differs || m_bones[ at + k ] != bones[ k ] || m_weights[ at + k ] != weights[ k ];
    if ( !differs )
        return;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        m_bones[ at + k ] = bones[ k ];
        m_weights[ at + k ] = weights[ k ];
    }
    MarkDirty( vertex );
}

/*-------------------------------------------------------------------------*/

const UInt16*
CStageSkinWeightDisplay::GetBones( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_dirtyVertex.size() ? &m_bones[ (size_t) vertex * Influences ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Float32*
CStageSkinWeightDisplay::GetWeights( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_dirtyVertex.size() ? &m_weights[ (size_t) vertex * Influences ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
CStageSkinWeightDisplay::GetShownWeight( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return 0.0f;
    const size_t at = (size_t) vertex * Influences;
    Float32 weight = 0.0f;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        if ( m_weights[ at + k ] > 0.0f && m_bones[ at + k ] < m_shownBone.size() && 0 != m_shownBone[ m_bones[ at + k ] ] )
            weight += m_weights[ at + k ];
    return weight > 1.0f ? 1.0f : weight;
}

/*-------------------------------------------------------------------------*/

Float32
CStageSkinWeightDisplay::GetHeat( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_highlighted.size() )
        return 0.0f;
    if ( m_highlightsShown )
        return 0 != m_highlighted[ vertex ] ? 1.0f : 0.0f;
    return GetShownWeight( vertex );
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetHighlighted( UInt32 vertex, bool highlighted )
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_highlighted.size() || ( 0 != m_highlighted[ vertex ] ) == highlighted )
        return;
    m_highlighted[ vertex ] = highlighted ? 1 : 0;
    if ( highlighted )
        ++m_highlightedCount;
    else
        --m_highlightedCount;
    if ( m_highlightsShown )
        MarkDirty( vertex );
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::IsHighlighted( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_highlighted.size() && 0 != m_highlighted[ vertex ];
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetHighlighted( m_sceneVertices[ i ], highlighted );
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::ClearHighlights( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_highlighted.size() && m_highlightedCount > 0; ++v )
        SetHighlighted( v, false );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::GetHighlightedCount( void ) const
{GUCEF_TRACE;

    return m_highlightedCount;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetHighlightsShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_highlightsShown )
        return;
    m_highlightsShown = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::AreHighlightsShown( void ) const
{GUCEF_TRACE;

    return m_highlightsShown;
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const
{GUCEF_TRACE;

    Float32 best = -1.0f;
    for ( UInt32 v=0; v<GetVertexCount(); ++v )
    {
        const Float32 dx = m_positions[ (size_t) v * 3 ] - x, dy = m_positions[ (size_t) v * 3 + 1 ] - y, dz = m_positions[ (size_t) v * 3 + 2 ] - z;
        const Float32 squared = dx*dx + dy*dy + dz*dz;
        if ( best < 0.0f || squared < best )
        {
            best = squared;
            vertex = v;
        }
    }
    return best >= 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetShownBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_shownNames = names;
    if ( !IsAttached() )
        return;
    GUCEF::vector< UInt8 > shown( m_boneNames.size(), 0 );
    for ( size_t i=0; i<names.size(); ++i )
        for ( size_t b=0; b<m_boneNames.size(); ++b )
            if ( m_boneNames[ b ] == names[ i ] )
                shown[ b ] = 1;
    if ( shown == m_shownBone )
        return;
    m_shownBone = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CStageSkinWeightDisplay::GetShownBones( void ) const
{GUCEF_TRACE;

    return m_shownNames;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_dirtyVertex.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::GetSetOf( UInt32 vertex ) const
{GUCEF_TRACE;

    UInt32 set = 0;
    while ( set + 1 < (UInt32) m_setFirst.size() && vertex >= m_setFirst[ set + 1 ] )
        ++set;
    return set;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::MarkDirty( UInt32 vertex )
{GUCEF_TRACE;

    if ( 0 != m_dirtyVertex[ vertex ] )
        return;
    m_dirtyVertex[ vertex ] = 1;
    m_dirtyList[ m_dirtyCount++ ] = vertex;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::MarkAllDirty( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_dirtyVertex.size(); ++v )
        MarkDirty( v );
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem )
{GUCEF_TRACE;

    m_bound = false;
    if ( !IsAttached() || mesh >= (UInt32) scene.m_meshes.size() || skin >= (UInt32) scene.m_skins.size() )
    {
        problem = "the scene does not have the mesh that is shown";
        return false;
    }
    // the joints of the skin to the bones by name
    const ASSETCONVERTER::CAssetSkin& source = scene.m_skins[ skin ];
    m_jointBones.assign( source.joints.size(), 0 );
    for ( size_t j=0; j<source.joints.size(); ++j )
    {
        bool found = false;
        if ( source.joints[ j ] < scene.m_nodes.size() )
        {
            const CORE::CString& name = scene.m_nodes[ source.joints[ j ] ].name;
            for ( size_t b=0; b<m_boneNames.size() && !found; ++b )
            {
                if ( m_boneNames[ b ] == name )
                {
                    m_jointBones[ j ] = (UInt16) b;
                    found = true;
                }
            }
        }
        if ( !found && j < m_boneNames.size() )
            m_jointBones[ j ] = (UInt16) j;
    }

    // the vertices: the cooker keeps their order and puts whole submeshes one after another, so a run of the display is a submesh
    // of the scene; what does not match that way is found by its position
    const ASSETCONVERTER::CAssetMesh& meshSource = scene.m_meshes[ mesh ];
    GUCEF::vector< UInt32 > starts;
    UInt32 sceneCount = 0;
    for ( size_t s=0; s<meshSource.subMeshes.size(); ++s )
    {
        starts.push_back( sceneCount );
        sceneCount += meshSource.subMeshes[ s ].GetVertexCount();
    }
    const UInt32 displayCount = GetVertexCount();
    GUCEF::vector< UInt32 > sceneOf( displayCount, NoVertex );
    GUCEF::vector< UInt8 > used( meshSource.subMeshes.size(), 0 );
    GUCEF::map< CPositionKey, UInt32 > byPosition;
    for ( size_t set=0; set<m_setFirst.size(); ++set )
    {
        UInt32 offset = 0;
        while ( offset < m_setCount[ set ] )
        {
            const UInt32 at = m_setFirst[ set ] + offset;
            bool found = false;
            for ( size_t s=0; s<meshSource.subMeshes.size() && !found; ++s )
            {
                const ASSETCONVERTER::CAssetSubMesh& subMesh = meshSource.subMeshes[ s ];
                const UInt32 count = subMesh.GetVertexCount();
                if ( 0 != used[ s ] || 0 == count || count > m_setCount[ set ] - offset )
                    continue;
                if ( 0 != ::memcmp( &subMesh.m_positions[ 0 ], &m_positions[ (size_t) at * 3 ], (size_t) count * 3 * sizeof( Float32 ) ) )
                    continue;
                for ( UInt32 v=0; v<count; ++v )
                    sceneOf[ at + v ] = starts[ s ] + v;
                used[ s ] = 1;
                offset += count;
                found = true;
            }
            if ( !found )
                break;
        }
        for ( ; offset<m_setCount[ set ]; ++offset )
        {
            if ( byPosition.empty() )
            {
                for ( size_t s=0; s<meshSource.subMeshes.size(); ++s )
                    for ( UInt32 v=0; v<meshSource.subMeshes[ s ].GetVertexCount(); ++v )
                        byPosition[ CPositionKey( &meshSource.subMeshes[ s ].m_positions[ (size_t) v * 3 ] ) ] = starts[ s ] + v;
            }
            const UInt32 at = m_setFirst[ set ] + offset;
            GUCEF::map< CPositionKey, UInt32 >::const_iterator i = byPosition.find( CPositionKey( &m_positions[ (size_t) at * 3 ] ) );
            if ( i == byPosition.end() )
            {
                problem = "the vertices of the shown model are not those of the rig edit scene";
                return false;
            }
            sceneOf[ at ] = i->second;
        }
    }
    m_sceneStart.assign( (size_t) sceneCount + 1, 0 );
    for ( UInt32 v=0; v<displayCount; ++v )
        ++m_sceneStart[ sceneOf[ v ] + 1 ];
    for ( UInt32 v=0; v<sceneCount; ++v )
        m_sceneStart[ v + 1 ] += m_sceneStart[ v ];
    m_sceneVertices.assign( displayCount, 0 );
    GUCEF::vector< UInt32 > fill( m_sceneStart.begin(), m_sceneStart.end() - 1 );
    for ( UInt32 v=0; v<displayCount; ++v )
        m_sceneVertices[ fill[ sceneOf[ v ] ]++ ] = v;
    m_boundMesh = mesh;
    m_bound = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageSkinWeightDisplay::IsBound( void ) const
{GUCEF_TRACE;

    return m_bound;
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    UInt16 bones[ Influences ];
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        bones[ k ] = weights[ k ] > 0.0f && joints[ k ] < m_jointBones.size() ? m_jointBones[ joints[ k ] ] : 0;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetInfluences( m_sceneVertices[ i ], bones, weights );
}

/*-------------------------------------------------------------------------*/

void
CStageSkinWeightDisplay::ReadSceneVertex( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* bones, Float32* weights )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        bones[ k ] = 0;
        weights[ k ] = 0.0f;
    }
    const UInt32 n = subMesh.m_influencesPerVertex;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at >= subMesh.m_weights.size() || at >= subMesh.m_joints.size() || !( subMesh.m_weights[ at ] > 0.0f ) )
            continue;
        KeepStrongest( subMesh.m_weights[ at ], (UInt16) subMesh.m_joints[ at ], bones, weights );
    }
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        sum += weights[ k ];
    if ( sum > 0.0f && ( sum < 0.999999f || sum > 1.000001f ) )
        for ( UInt32 k=0; k<(UInt32) Influences; ++k )
            weights[ k ] /= sum;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSkinWeightDisplay::SyncFromScene( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( !m_bound || m_boundMesh >= (UInt32) scene.m_meshes.size() )
        return 0;
    const UInt32 before = m_dirtyCount;
    UInt32 sceneVertex = 0;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ m_boundMesh ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v, ++sceneVertex )
        {
            if ( !subMesh.IsSkinned() )
                continue;
            UInt16 joints[ Influences ];
            Float32 weights[ Influences ];
            ReadSceneVertex( subMesh, v, joints, weights );
            SetSceneVertex( sceneVertex, joints, weights );
        }
    }
    return m_dirtyCount - before;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

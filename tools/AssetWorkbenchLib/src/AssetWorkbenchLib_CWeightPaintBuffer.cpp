/*
 *  AssetWorkbenchLib: the skin weights the weight paint brush changes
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

#include "AssetWorkbenchLib_CWeightPaintBuffer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CWeightPaintBuffer::MinWeight = 0.005f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The strongest Influences influences of a vertex of a submesh, normalised; unused slots are joint 0 with weight 0 */
void
ReadStrongest( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* joints, Float32* weights )
{
    for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
    {
        joints[ k ] = 0;
        weights[ k ] = 0.0f;
    }
    const UInt32 n = subMesh.m_influencesPerVertex;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at >= subMesh.m_weights.size() || at >= subMesh.m_joints.size() || !( subMesh.m_weights[ at ] > 0.0f ) )
            continue;
        Float32 weight = subMesh.m_weights[ at ];
        UInt16 joint = (UInt16) subMesh.m_joints[ at ];
        for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
        {
            if ( weight > weights[ k ] )
            {
                const Float32 w = weights[ k ];
                const UInt16 j = joints[ k ];
                weights[ k ] = weight;
                joints[ k ] = joint;
                weight = w;
                joint = j;
            }
        }
    }
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
        sum += weights[ k ];
    if ( sum > 0.0f && ( sum < 0.999999f || sum > 1.000001f ) )
        for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
            weights[ k ] /= sum;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWeightPaintBuffer::CWeightPaintBuffer( void )
    : m_joints()
    , m_weights()
    , m_startJoints()
    , m_startWeights()
    , m_alpha()
    , m_strokeStamps()
    , m_changedStamps()
    , m_strokeVertices()
    , m_changed()
    , m_smoothJoints()
    , m_smoothWeights()
    , m_accumulator()
    , m_accumulated()
    , m_settings()
    , m_strokeCount( 0 )
    , m_changedCount( 0 )
    , m_strokeStamp( 0 )
    , m_changedStamp( 0 )
    , m_strokeJoint( 0 )
    , m_fallbackJoint( -1 )
    , m_skin( 0 )
    , m_jointCount( 0 )
    , m_loaded( false )
    , m_stroking( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::Clear( void )
{GUCEF_TRACE;

    m_joints.clear();
    m_weights.clear();
    m_startJoints.clear();
    m_startWeights.clear();
    m_alpha.clear();
    m_strokeStamps.clear();
    m_changedStamps.clear();
    m_strokeVertices.clear();
    m_changed.clear();
    m_smoothJoints.clear();
    m_smoothWeights.clear();
    m_accumulator.clear();
    m_accumulated.clear();
    m_strokeCount = 0;
    m_changedCount = 0;
    m_strokeStamp = 0;
    m_changedStamp = 0;
    m_jointCount = 0;
    m_loaded = false;
    m_stroking = false;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::Load( const ASSETCONVERTER::CAssetScene& scene, UInt32 skin, const CWeightPaintSurface& surface, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    if ( !surface.IsBuilt() )
    {
        problem = "the surface is not built";
        return false;
    }
    if ( skin >= (UInt32) scene.m_skins.size() || scene.m_skins[ skin ].joints.empty() )
    {
        problem = "the model has no skeleton";
        return false;
    }
    m_skin = skin;
    const size_t vertices = surface.GetVertexCount();
    m_joints.assign( vertices * Influences, 0 );
    m_weights.assign( vertices * Influences, 0.0f );
    m_startJoints.assign( vertices * Influences, 0 );
    m_startWeights.assign( vertices * Influences, 0.0f );
    m_alpha.assign( vertices, 0.0f );
    m_strokeStamps.assign( vertices, 0 );
    m_changedStamps.assign( vertices, 0 );
    m_strokeVertices.assign( vertices, 0 );
    m_changed.assign( vertices, 0 );
    m_smoothJoints.assign( (size_t) surface.GetWeldCount() * Influences, 0 );
    m_smoothWeights.assign( (size_t) surface.GetWeldCount() * Influences, 0.0f );
    if ( !Read( scene, surface, false, problem ) )
    {
        Clear();
        return false;
    }
    m_loaded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::Reload( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_loaded )
    {
        problem = "no weights are loaded";
        return false;
    }
    m_stroking = false;
    return Read( scene, surface, true, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::Read( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, bool compare, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 meshIndex = surface.GetMeshIndex();
    if ( meshIndex >= (UInt32) scene.m_meshes.size() || m_skin >= (UInt32) scene.m_skins.size() ||
         scene.m_meshes[ meshIndex ].subMeshes.size() != surface.GetSpans().size() )
    {
        problem = "the scene does not have the mesh that is painted";
        return false;
    }
    m_jointCount = (UInt32) scene.m_skins[ m_skin ].joints.size();
    if ( m_accumulator.size() < (size_t) m_jointCount )
    {
        m_accumulator.resize( m_jointCount, 0.0f );
        m_accumulated.resize( m_jointCount, 0 );
    }
    BeginChanges();
    bool skinned = false;
    for ( size_t s=0; s<surface.GetSpans().size(); ++s )
    {
        const CWeightPaintSurface::SSpan& span = surface.GetSpans()[ s ];
        const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ meshIndex ].subMeshes[ s ];
        if ( subMesh.GetVertexCount() != span.count )
        {
            problem = "the scene does not have the mesh that is painted";
            return false;
        }
        if ( !span.paintable )
            continue;
        skinned = true;
        for ( UInt32 v=0; v<span.count; ++v )
        {
            UInt16 joints[ Influences ];
            Float32 weights[ Influences ];
            ReadStrongest( subMesh, v, joints, weights );
            const size_t at = (size_t) ( span.first + v ) * Influences;
            bool differs = false;
            for ( UInt32 k=0; k<Influences; ++k )
                differs = differs || joints[ k ] != m_joints[ at + k ] || weights[ k ] != m_weights[ at + k ];
            if ( !differs )
                continue;
            for ( UInt32 k=0; k<Influences; ++k )
            {
                m_joints[ at + k ] = joints[ k ];
                m_weights[ at + k ] = weights[ k ];
            }
            if ( compare )
                MarkChanged( span.first + v );
        }
    }
    if ( !skinned )
    {
        problem = "the mesh has no skin weights yet: run Rig, Automatic weights first";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::IsLoaded( void ) const
{GUCEF_TRACE;

    return m_loaded;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_alpha.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetSkin( void ) const
{GUCEF_TRACE;

    return m_skin;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetJointCount( void ) const
{GUCEF_TRACE;

    return m_jointCount;
}

/*-------------------------------------------------------------------------*/

const UInt16*
CWeightPaintBuffer::GetJoints( UInt32 vertex ) const
{GUCEF_TRACE;

    return &m_joints[ (size_t) vertex * Influences ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CWeightPaintBuffer::GetWeights( UInt32 vertex ) const
{GUCEF_TRACE;

    return &m_weights[ (size_t) vertex * Influences ];
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintBuffer::GetWeight( UInt32 vertex, UInt32 joint ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return 0.0f;
    const size_t at = (size_t) vertex * Influences;
    Float32 weight = 0.0f;
    for ( UInt32 k=0; k<Influences; ++k )
        if ( (UInt32) m_joints[ at + k ] == joint )
            weight += m_weights[ at + k ];
    return weight;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::BeginStroke( const SWeightBrushSettings& settings, UInt32 joint, Int32 fallbackJoint )
{GUCEF_TRACE;

    m_settings = settings;
    m_settings.Clamp();
    m_strokeJoint = joint;
    m_fallbackJoint = fallbackJoint >= 0 && (UInt32) fallbackJoint != joint ? fallbackJoint : -1;
    m_strokeCount = 0;
    ++m_strokeStamp;
    m_stroking = m_loaded && joint < m_jointCount;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::Touch( UInt32 vertex )
{GUCEF_TRACE;

    if ( m_strokeStamps[ vertex ] == m_strokeStamp )
        return;
    m_strokeStamps[ vertex ] = m_strokeStamp;
    m_strokeVertices[ m_strokeCount++ ] = vertex;
    m_alpha[ vertex ] = 0.0f;
    const size_t at = (size_t) vertex * Influences;
    for ( UInt32 k=0; k<Influences; ++k )
    {
        m_startJoints[ at + k ] = m_joints[ at + k ];
        m_startWeights[ at + k ] = m_weights[ at + k ];
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::BeginChanges( void )
{GUCEF_TRACE;

    ++m_changedStamp;
    m_changedCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::MarkChanged( UInt32 vertex )
{GUCEF_TRACE;

    if ( m_changedStamps[ vertex ] == m_changedStamp )
        return;
    m_changedStamps[ vertex ] = m_changedStamp;
    m_changed[ m_changedCount++ ] = vertex;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::Store( UInt32 vertex, UInt16* joints, Float32* weights, UInt32 count, Int32 keep )
{GUCEF_TRACE;

    // weights that count for nothing go, then the weakest until they fit; the painted joint stays while it has a weight
    for ( UInt32 i=0; i<count; ++i )
        if ( !( weights[ i ] >= MinWeight ) )
            weights[ i ] = 0.0f;
    UInt16 outJoints[ Influences ] = { 0, 0, 0, 0 };
    Float32 outWeights[ Influences ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 used = 0;
    if ( keep >= 0 )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( (Int32) joints[ i ] == keep && weights[ i ] > 0.0f )
            {
                outJoints[ used ] = joints[ i ];
                outWeights[ used ] = weights[ i ];
                weights[ i ] = 0.0f;
                ++used;
                break;
            }
        }
    }
    while ( used < Influences )
    {
        Int32 best = -1;
        for ( UInt32 i=0; i<count; ++i )
            if ( weights[ i ] > 0.0f && ( best < 0 || weights[ i ] > weights[ best ] ) )
                best = (Int32) i;
        if ( best < 0 )
            break;
        outJoints[ used ] = joints[ best ];
        outWeights[ used ] = weights[ best ];
        weights[ best ] = 0.0f;
        ++used;
    }
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<used; ++k )
        sum += outWeights[ k ];
    if ( !( sum > 0.0f ) )
        return;     // nothing is left: the vertex keeps what it has
    for ( UInt32 k=0; k<used; ++k )
        outWeights[ k ] /= sum;
    // strongest first
    for ( UInt32 i=1; i<used; ++i )
    {
        for ( UInt32 k=i; k>0 && outWeights[ k ] > outWeights[ k - 1 ]; --k )
        {
            const Float32 w = outWeights[ k ];
            const UInt16 j = outJoints[ k ];
            outWeights[ k ] = outWeights[ k - 1 ];
            outJoints[ k ] = outJoints[ k - 1 ];
            outWeights[ k - 1 ] = w;
            outJoints[ k - 1 ] = j;
        }
    }
    const size_t at = (size_t) vertex * Influences;
    bool differs = false;
    for ( UInt32 k=0; k<Influences; ++k )
        differs = differs || outJoints[ k ] != m_joints[ at + k ] || outWeights[ k ] != m_weights[ at + k ];
    if ( !differs )
        return;
    for ( UInt32 k=0; k<Influences; ++k )
    {
        m_joints[ at + k ] = outJoints[ k ];
        m_weights[ at + k ] = outWeights[ k ];
    }
    MarkChanged( vertex );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::ComputeNeighbourMean( const CWeightPaintSurface& surface, UInt32 weld, UInt32 slot )
{GUCEF_TRACE;

    const UInt32 neighbourCount = surface.GetNeighbourCount( weld );
    const UInt32* neighbours = surface.GetNeighbours( weld );
    UInt32 used = 0;
    UInt32 counted = 0;
    for ( UInt32 n=0; n<neighbourCount; ++n )
    {
        const UInt32 first = surface.GetWeldVertices( neighbours[ n ] )[ 0 ];
        if ( !surface.IsPaintable( first ) )
            continue;
        const size_t at = (size_t) first * Influences;
        for ( UInt32 k=0; k<Influences; ++k )
        {
            const UInt32 joint = m_joints[ at + k ];
            const Float32 weight = m_weights[ at + k ];
            if ( !( weight > 0.0f ) || joint >= m_jointCount )
                continue;
            if ( !( m_accumulator[ joint ] > 0.0f ) )
                m_accumulated[ used++ ] = joint;
            m_accumulator[ joint ] += weight;
        }
        ++counted;
    }
    const size_t to = (size_t) slot * Influences;
    for ( UInt32 k=0; k<Influences; ++k )
    {
        UInt32 best = used;
        for ( UInt32 i=0; i<used; ++i )
            if ( m_accumulator[ m_accumulated[ i ] ] > 0.0f && ( best == used || m_accumulator[ m_accumulated[ i ] ] > m_accumulator[ m_accumulated[ best ] ] ) )
                best = i;
        if ( best == used || 0 == counted )
        {
            m_smoothJoints[ to + k ] = 0;
            m_smoothWeights[ to + k ] = 0.0f;
            continue;
        }
        m_smoothJoints[ to + k ] = (UInt16) m_accumulated[ best ];
        m_smoothWeights[ to + k ] = m_accumulator[ m_accumulated[ best ] ] / (Float32) counted;
        m_accumulator[ m_accumulated[ best ] ] = -1.0f;
    }
    for ( UInt32 i=0; i<used; ++i )
        m_accumulator[ m_accumulated[ i ] ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::Dab( CWeightPaintSurface& surface, Float32 radius )
{GUCEF_TRACE;

    BeginChanges();
    if ( !m_stroking )
        return 0;
    const UInt32 count = surface.GetQueryCount();
    const bool smooth = SWeightBrushSettings::MODE_SMOOTH == m_settings.mode;
    if ( smooth )
    {
        // the means first, from the weights before the dab: the order of the vertices does not matter
        for ( UInt32 i=0; i<count; ++i )
            ComputeNeighbourMean( surface, surface.GetQueryWeld( i ), i );
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt32 weld = surface.GetQueryWeld( i );
        const Float32 amount = m_settings.strength * m_settings.GetFalloffAt( surface.GetQueryDistance( i ), radius );
        if ( !( amount > 0.0f ) )
            continue;
        const UInt32 sharedCount = surface.GetWeldVertexCount( weld );
        const UInt32* shared = surface.GetWeldVertices( weld );
        for ( UInt32 n=0; n<sharedCount; ++n )
        {
            const UInt32 v = shared[ n ];
            if ( !surface.IsPaintable( v ) )
                continue;
            UInt16 joints[ Influences * 2 ];
            Float32 weights[ Influences * 2 ];
            UInt32 used = 0;
            if ( smooth )
            {
                const size_t at = (size_t) v * Influences;
                const size_t mean = (size_t) i * Influences;
                if ( !( m_smoothWeights[ mean ] > 0.0f ) )
                    continue;
                Touch( v );
                for ( UInt32 k=0; k<Influences; ++k )
                {
                    if ( !( m_weights[ at + k ] > 0.0f ) )
                        continue;
                    joints[ used ] = m_joints[ at + k ];
                    weights[ used ] = m_weights[ at + k ] * ( 1.0f - amount );
                    ++used;
                }
                for ( UInt32 k=0; k<Influences; ++k )
                {
                    if ( !( m_smoothWeights[ mean + k ] > 0.0f ) )
                        continue;
                    UInt32 j = 0;
                    while ( j < used && joints[ j ] != m_smoothJoints[ mean + k ] )
                        ++j;
                    if ( j == used )
                    {
                        joints[ used ] = m_smoothJoints[ mean + k ];
                        weights[ used ] = 0.0f;
                        ++used;
                    }
                    weights[ j ] += m_smoothWeights[ mean + k ] * amount;
                }
                Store( v, joints, weights, used, -1 );
                continue;
            }
            Touch( v );
            if ( !( amount > m_alpha[ v ] ) )
                continue;
            m_alpha[ v ] = amount;
            const size_t at = (size_t) v * Influences;
            Float32 own = 0.0f;
            Float32 others = 0.0f;
            for ( UInt32 k=0; k<Influences; ++k )
            {
                const Float32 weight = m_startWeights[ at + k ];
                if ( !( weight > 0.0f ) )
                    continue;
                if ( (UInt32) m_startJoints[ at + k ] == m_strokeJoint )
                {
                    own += weight;
                    continue;
                }
                joints[ used ] = m_startJoints[ at + k ];
                weights[ used ] = weight;
                others += weight;
                ++used;
            }
            Float32 wanted = own;
            if ( SWeightBrushSettings::MODE_ADD == m_settings.mode )
                wanted = own + amount;
            else if ( SWeightBrushSettings::MODE_SUBTRACT == m_settings.mode )
                wanted = own - amount;
            else
                wanted = own + ( m_settings.value - own ) * amount;
            wanted = wanted > 1.0f ? 1.0f : ( wanted > 0.0f ? wanted : 0.0f );
            if ( others > 1e-6f )
            {
                const Float32 scale = ( 1.0f - wanted ) / others;
                for ( UInt32 k=0; k<used; ++k )
                    weights[ k ] *= scale;
            }
            else if ( wanted < 1.0f )
            {
                // only the painted bone: what it loses goes to the fallback, without one the vertex keeps it
                if ( m_fallbackJoint >= 0 )
                {
                    joints[ used ] = (UInt16) m_fallbackJoint;
                    weights[ used ] = 1.0f - wanted;
                    ++used;
                }
                else
                    wanted = 1.0f;
            }
            if ( wanted > 0.0f )
            {
                joints[ used ] = (UInt16) m_strokeJoint;
                weights[ used ] = wanted;
                ++used;
            }
            Store( v, joints, weights, used, wanted > own ? (Int32) m_strokeJoint : -1 );
        }
    }
    return m_changedCount;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::IsStroking( void ) const
{GUCEF_TRACE;

    return m_stroking;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetStrokeJoint( void ) const
{GUCEF_TRACE;

    return m_strokeJoint;
}

/*-------------------------------------------------------------------------*/

const SWeightBrushSettings&
CWeightPaintBuffer::GetStrokeSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::IsDifferentFromStart( UInt32 vertex ) const
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * Influences;
    for ( UInt32 k=0; k<Influences; ++k )
        if ( m_joints[ at + k ] != m_startJoints[ at + k ] || m_weights[ at + k ] != m_startWeights[ at + k ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetStrokeChangedCount( void ) const
{GUCEF_TRACE;

    UInt32 changed = 0;
    for ( UInt32 i=0; i<m_strokeCount; ++i )
        if ( IsDifferentFromStart( m_strokeVertices[ i ] ) )
            ++changed;
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::EndStroke( void )
{GUCEF_TRACE;

    if ( !m_stroking )
        return false;
    m_stroking = false;
    for ( UInt32 i=0; i<m_strokeCount; ++i )
        if ( IsDifferentFromStart( m_strokeVertices[ i ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintBuffer::CancelStroke( void )
{GUCEF_TRACE;

    BeginChanges();
    if ( !m_loaded )
        return;
    for ( UInt32 i=0; i<m_strokeCount; ++i )
    {
        const UInt32 v = m_strokeVertices[ i ];
        if ( !IsDifferentFromStart( v ) )
            continue;
        const size_t at = (size_t) v * Influences;
        for ( UInt32 k=0; k<Influences; ++k )
        {
            m_joints[ at + k ] = m_startJoints[ at + k ];
            m_weights[ at + k ] = m_startWeights[ at + k ];
        }
        MarkChanged( v );
    }
    m_strokeCount = 0;
    m_stroking = false;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintBuffer::MakeWeightSets( const ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, TWeightSetVector& sets, CORE::CString& problem ) const
{GUCEF_TRACE;

    sets.clear();
    const UInt32 meshIndex = surface.GetMeshIndex();
    if ( meshIndex >= (UInt32) scene.m_meshes.size() || m_skin >= (UInt32) scene.m_skins.size() )
    {
        problem = "the scene does not have the mesh that was painted";
        return false;
    }
    const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ m_skin ];
    TUInt32Vector changed;
    for ( UInt32 i=0; i<m_strokeCount; ++i )
        if ( IsDifferentFromStart( m_strokeVertices[ i ] ) )
            changed.push_back( m_strokeVertices[ i ] );
    std::sort( changed.begin(), changed.end() );
    size_t next = 0;
    for ( size_t s=0; s<surface.GetSpans().size() && next<changed.size(); ++s )
    {
        const CWeightPaintSurface::SSpan& span = surface.GetSpans()[ s ];
        if ( changed[ next ] >= span.first + span.count )
            continue;
        ASSETCONVERTER::CRigEditWeightSet set;
        set.mesh = meshIndex;
        set.subMesh = (UInt32) s;
        set.influences = Influences;
        GUCEF::vector< Int32 > table( skin.joints.size(), -1 );
        for ( ; next<changed.size() && changed[ next ] < span.first + span.count; ++next )
        {
            const UInt32 v = changed[ next ];
            const size_t at = (size_t) v * Influences;
            set.vertices.push_back( v - span.first );
            for ( UInt32 k=0; k<Influences; ++k )
            {
                const UInt32 joint = m_joints[ at + k ];
                if ( !( m_weights[ at + k ] > 0.0f ) || joint >= (UInt32) skin.joints.size() || skin.joints[ joint ] >= (UInt32) scene.m_nodes.size() )
                {
                    set.joints.push_back( 0 );
                    set.weights.push_back( 0.0f );
                    continue;
                }
                if ( table[ joint ] < 0 )
                {
                    table[ joint ] = (Int32) set.boneTable.size();
                    set.boneTable.push_back( scene.m_nodes[ skin.joints[ joint ] ].name );
                }
                set.joints.push_back( (UInt16) table[ joint ] );
                set.weights.push_back( m_weights[ at + k ] );
            }
        }
        if ( !set.CapturePositions( scene.m_meshes[ meshIndex ].subMeshes[ s ] ) )
        {
            problem = "the positions of the painted vertices cannot be read";
            return false;
        }
        sets.push_back( set );
    }
    if ( sets.empty() )
    {
        problem = "the stroke changed no weights";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetChangedCount( void ) const
{GUCEF_TRACE;

    return m_changedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CWeightPaintBuffer::GetChanged( UInt32 index ) const
{GUCEF_TRACE;

    return m_changed[ index ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

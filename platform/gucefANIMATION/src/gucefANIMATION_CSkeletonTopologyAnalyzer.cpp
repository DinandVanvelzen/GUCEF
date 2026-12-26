/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/* an unpaired bone has a side only this many side tolerances away from the middle plane */
static const Float32 UnpairedSideFactor = 3.0f;

/* the symmetry of another plane overrules the convention when it pairs this many times as many bones */
static const UInt32 AxisOverruleFactor = 2;

/* end joints below this share of the height tell where forward is */
static const Float32 LowLeafShare = 0.2f;

/* paired low end joints that point backward by more than this share of the size turn the convention's forward around */
static const Float32 BackwardShare = 0.02f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;

/*-------------------------------------------------------------------------*/

static TVector
UnitOr( const TVector& v, const TVector& fallback )
{GUCEF_TRACE;

    TVector unit;
    if ( v.TryNormalize( unit, 1.0e-12f ) )
        return unit;
    return fallback;
}

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{GUCEF_TRACE;

    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

static Float32
Median( GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return 0.0f;
    std::sort( values.begin(), values.end() );
    const size_t half = values.size() / 2;
    if ( 0 == ( values.size() % 2 ) )
        return 0.5f * ( values[ half - 1 ] + values[ half ] );
    return values[ half ];
}

/*-------------------------------------------------------------------------*/

static Float32
MedianAlong( const CSkeletonTopologyAnalyzer::TVector3DVector& positions, const TVector& axis )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > values;
    values.reserve( positions.size() );
    for ( size_t i=0; i<positions.size(); ++i )
        values.push_back( positions[ i ].Dot( axis ) );
    return Median( values );
}

/*-------------------------------------------------------------------------*/

struct SPairCandidate
{
    Float32 distance;
    UInt32 left;
    UInt32 right;

    bool operator<( const SPairCandidate& other ) const
    {
        if ( distance != other.distance )
            return distance < other.distance;
        if ( left != other.left )
            return left < other.left;
        return right < other.right;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::SSettings::SSettings( void )
    : up( 0.0f, 1.0f, 0.0f )
    , forward( 0.0f, 0.0f, 1.0f )
    , checkAxes( true )
    , symmetryTolerance( 0.08f )
    , sideTolerance( 0.02f )
    , flatTolerance( 0.01f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::SChain::SChain( void )
    : bones()
    , parent( -1 )
    , length( 0.0f )
    , direction()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::SAnalysis::SAnalysis( void )
    : positions()
    , parents()
    , children()
    , depths()
    , roots()
    , branchPoints()
    , leaves()
    , chains()
    , chainOfBone()
    , mirrors()
    , sides()
    , heights()
    , reaches()
    , subtreeLowest()
    , subtreeHighest()
    , up( 0.0f, 1.0f, 0.0f )
    , forward( 0.0f, 0.0f, 1.0f )
    , left( 1.0f, 0.0f, 0.0f )
    , middle( 0.0f )
    , height( 0.0f )
    , size( 0.0f )
    , symmetricPairs( 0 )
    , axesFromConvention( true )
    , hasGeometry( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkeletonTopologyAnalyzer::SAnalysis::Clear( void )
{GUCEF_TRACE;

    *this = SAnalysis();
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonTopologyAnalyzer::SAnalysis::GetBoneCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( positions.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonTopologyAnalyzer::SAnalysis::GetLateral( const MATH::TFloat32Vector3D& p ) const
{GUCEF_TRACE;

    return p.Dot( left ) - middle;
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonTopologyAnalyzer::SAnalysis::GetSegmentLength( UInt32 bone ) const
{GUCEF_TRACE;

    if ( bone >= children.size() || children[ bone ].empty() )
        return 0.0f;
    const TUInt32Vector& below = children[ bone ];
    TVector mean;
    for ( size_t i=0; i<below.size(); ++i )
        mean += positions[ below[ i ] ];
    mean = mean / static_cast< Float32 >( below.size() );
    return Distance( mean, positions[ bone ] );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonTopologyAnalyzer::SAnalysis::IsInSubtree( UInt32 bone, UInt32 ancestor ) const
{GUCEF_TRACE;

    if ( bone >= parents.size() )
        return false;
    Int32 b = static_cast< Int32 >( bone );
    while ( b >= 0 )
    {
        if ( static_cast< UInt32 >( b ) == ancestor )
            return true;
        b = parents[ b ];
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonTopologyAnalyzer::SAnalysis::GetPathBelow( UInt32 ancestor, UInt32 bone, TUInt32Vector& path ) const
{GUCEF_TRACE;

    path.clear();
    if ( bone == ancestor || !IsInSubtree( bone, ancestor ) )
        return;
    Int32 b = static_cast< Int32 >( bone );
    while ( b >= 0 && static_cast< UInt32 >( b ) != ancestor )
    {
        path.push_back( static_cast< UInt32 >( b ) );
        b = parents[ b ];
    }
    std::reverse( path.begin(), path.end() );
}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::CSkeletonTopologyAnalyzer( void )
    : m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::CSkeletonTopologyAnalyzer( const SSettings& settings )
    : m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer::SSettings&
CSkeletonTopologyAnalyzer::GetSettings( void )
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CSkeletonTopologyAnalyzer::SSettings&
CSkeletonTopologyAnalyzer::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonTopologyAnalyzer::FindPairs( SAnalysis& analysis, const MATH::TFloat32Vector3D& lateral, Float32 middle, bool keep ) const
{GUCEF_TRACE;

    const UInt32 boneCount = analysis.GetBoneCount();
    const Float32 tolerance = m_settings.symmetryTolerance * analysis.size;
    const Float32 sideTolerance = m_settings.sideTolerance * analysis.size;
    TInt32Vector mirrors( boneCount, -1 );
    TFloat32Vector offsets( boneCount, 0.0f );
    UInt32 deepest = 0;
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        offsets[ b ] = analysis.positions[ b ].Dot( lateral ) - middle;
        if ( analysis.depths[ b ] > deepest )
            deepest = analysis.depths[ b ];
    }
    TUInt32VectorVector levels( deepest + 1 );
    for ( UInt32 b=0; b<boneCount; ++b )
        levels[ analysis.depths[ b ] ].push_back( b );

    UInt32 pairs = 0;
    GUCEF::vector< SPairCandidate > candidates;
    TUInt32Vector partners;
    for ( size_t level=0; level<levels.size(); ++level )
    {
        candidates.clear();
        const TUInt32Vector& bones = levels[ level ];
        for ( size_t i=0; i<bones.size(); ++i )
        {
            const UInt32 a = bones[ i ];
            if ( offsets[ a ] <= sideTolerance )
                continue;

            // the partner hangs on the same bone or on the counterpart of the parent
            partners.clear();
            const Int32 parent = analysis.parents[ a ];
            if ( parent < 0 )
            {
                partners = analysis.roots;
            }
            else
            {
                partners = analysis.children[ parent ];
                if ( mirrors[ parent ] >= 0 )
                    partners.insert( partners.end(), analysis.children[ mirrors[ parent ] ].begin(), analysis.children[ mirrors[ parent ] ].end() );
            }

            const TVector mirrored = analysis.positions[ a ] - lateral * ( 2.0f * offsets[ a ] );
            for ( size_t j=0; j<partners.size(); ++j )
            {
                const UInt32 b = partners[ j ];
                if ( offsets[ b ] >= -sideTolerance )
                    continue;
                const Float32 distance = Distance( mirrored, analysis.positions[ b ] );
                if ( distance <= tolerance )
                {
                    SPairCandidate candidate;
                    candidate.distance = distance;
                    candidate.left = a;
                    candidate.right = b;
                    candidates.push_back( candidate );
                }
            }
        }

        std::sort( candidates.begin(), candidates.end() );
        for ( size_t c=0; c<candidates.size(); ++c )
        {
            const SPairCandidate& candidate = candidates[ c ];
            if ( mirrors[ candidate.left ] >= 0 || mirrors[ candidate.right ] >= 0 )
                continue;
            mirrors[ candidate.left ] = static_cast< Int32 >( candidate.right );
            mirrors[ candidate.right ] = static_cast< Int32 >( candidate.left );
            ++pairs;
        }
    }

    if ( keep )
    {
        analysis.mirrors = mirrors;
        analysis.symmetricPairs = pairs;
    }
    return pairs;
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonTopologyAnalyzer::GetLowEndPointing( const SAnalysis& analysis              ,
                                              const MATH::TFloat32Vector3D& up       ,
                                              const MATH::TFloat32Vector3D& forward  ,
                                              const TInt32Vector* pairedOnly         )
{GUCEF_TRACE;

    Float32 lowest = analysis.positions[ 0 ].Dot( up );
    Float32 highest = lowest;
    for ( size_t b=1; b<analysis.positions.size(); ++b )
    {
        const Float32 h = analysis.positions[ b ].Dot( up );
        lowest = h < lowest ? h : lowest;
        highest = h > highest ? h : highest;
    }
    Float32 pointing = 0.0f;
    for ( size_t i=0; i<analysis.leaves.size(); ++i )
    {
        const UInt32 leaf = analysis.leaves[ i ];
        const Int32 parent = analysis.parents[ leaf ];
        if ( parent < 0 || ( GUCEF_NULL != pairedOnly && (*pairedOnly)[ leaf ] < 0 ) )
            continue;
        if ( analysis.positions[ leaf ].Dot( up ) - lowest <= LowLeafShare * ( highest - lowest ) )
            pointing += ( analysis.positions[ leaf ] - analysis.positions[ parent ] ).Dot( forward );
    }
    return pointing;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonTopologyAnalyzer::Analyze( const CSkeletonDefinition& skeleton, SAnalysis& analysis ) const
{GUCEF_TRACE;

    analysis.Clear();
    const UInt32 boneCount = skeleton.GetBoneCount();
    if ( 0 == boneCount )
        return false;

    // hierarchy
    analysis.parents.resize( boneCount, -1 );
    analysis.children.resize( boneCount );
    analysis.depths.resize( boneCount, 0 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        analysis.parents[ b ] = parent;
        if ( parent >= 0 )
        {
            analysis.children[ parent ].push_back( b );
            analysis.depths[ b ] = analysis.depths[ parent ] + 1;
        }
        else
        {
            analysis.roots.push_back( b );
        }
    }
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( analysis.children[ b ].empty() )
            analysis.leaves.push_back( b );
        else
        if ( analysis.children[ b ].size() > 1 )
            analysis.branchPoints.push_back( b );
    }

    // joint positions at bind
    GUCEF::vector< MATH::TFloat32Transform3D > model( boneCount );
    analysis.positions.resize( boneCount );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Int32 parent = analysis.parents[ b ];
        model[ b ] = parent < 0 ? skeleton.GetBone( b ).bindLocal : MATH::TFloat32Transform3D::Combine( model[ parent ], skeleton.GetBone( b ).bindLocal );
        analysis.positions[ b ] = TVector( model[ b ].position.x, model[ b ].position.y, model[ b ].position.z );
    }

    // bounds
    TVector low = analysis.positions[ 0 ];
    TVector high = analysis.positions[ 0 ];
    for ( UInt32 b=1; b<boneCount; ++b )
    {
        const TVector& p = analysis.positions[ b ];
        low = TVector( p.x < low.x ? p.x : low.x, p.y < low.y ? p.y : low.y, p.z < low.z ? p.z : low.z );
        high = TVector( p.x > high.x ? p.x : high.x, p.y > high.y ? p.y : high.y, p.z > high.z ? p.z : high.z );
    }
    const TVector extent = high - low;
    analysis.size = extent.x;
    if ( extent.y > analysis.size )
        analysis.size = extent.y;
    if ( extent.z > analysis.size )
        analysis.size = extent.z;
    UInt32 spanned = 0;
    if ( extent.x > m_settings.flatTolerance * analysis.size )
        ++spanned;
    if ( extent.y > m_settings.flatTolerance * analysis.size )
        ++spanned;
    if ( extent.z > m_settings.flatTolerance * analysis.size )
        ++spanned;
    analysis.hasGeometry = analysis.size > 0.0f && spanned >= 2;

    // axes: the convention, unless the bones are clearly symmetric across another plane
    TVector up = UnitOr( m_settings.up, TVector( 0.0f, 1.0f, 0.0f ) );
    TVector forward = m_settings.forward - up * m_settings.forward.Dot( up );
    forward = UnitOr( forward, up.GetAnyPerpendicular() );
    TVector left = up.Cross( forward );
    analysis.axesFromConvention = true;
    if ( analysis.hasGeometry && m_settings.checkAxes )
    {
        const UInt32 conventional = FindPairs( analysis, left, MedianAlong( analysis.positions, left ), false );
        const TVector others[ 2 ] = { forward, up };
        UInt32 best = conventional;
        Int32 bestAxis = -1;
        for ( Int32 a=0; a<2; ++a )
        {
            const UInt32 pairs = FindPairs( analysis, others[ a ], MedianAlong( analysis.positions, others[ a ] ), false );
            if ( pairs >= 2 && pairs > AxisOverruleFactor * conventional && pairs > best )
            {
                best = pairs;
                bestAxis = a;
            }
        }
        if ( bestAxis >= 0 )
        {
            const TVector lateral = others[ bestAxis ];
            if ( 1 == bestAxis )
            {
                // the convention's up is the lateral axis: up becomes the remaining axis of the larger extent
                const Float32 alongForward = fabsf( extent.Dot( forward ) );
                const Float32 alongLeft = fabsf( extent.Dot( left ) );
                up = alongForward >= alongLeft ? TVector( fabsf( forward.x ), fabsf( forward.y ), fabsf( forward.z ) )
                                               : TVector( fabsf( left.x ), fabsf( left.y ), fabsf( left.z ) );
            }
            forward = UnitOr( lateral.Cross( up ), up.GetAnyPerpendicular() );

            if ( GetLowEndPointing( analysis, up, forward, GUCEF_NULL ) < 0.0f )
                forward = -forward;
            left = up.Cross( forward );
            analysis.axesFromConvention = false;
        }
        else
        {
            // the sides are where the convention has them, but the body can face the other way; a tail on the ground has no counterpart and does not count
            FindPairs( analysis, left, MedianAlong( analysis.positions, left ), true );
            if ( GetLowEndPointing( analysis, up, forward, &analysis.mirrors ) < -BackwardShare * analysis.size )
            {
                forward = -forward;
                left = up.Cross( forward );
                analysis.axesFromConvention = false;
            }
        }
    }
    analysis.up = up;
    analysis.forward = forward;
    analysis.left = left;
    analysis.middle = MedianAlong( analysis.positions, left );
    if ( analysis.hasGeometry )
        FindPairs( analysis, left, analysis.middle, true );
    else
        analysis.mirrors.resize( boneCount, -1 );

    // heights
    analysis.heights.resize( boneCount, 0.0f );
    Float32 lowest = analysis.positions[ 0 ].Dot( up );
    Float32 highest = lowest;
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Float32 h = analysis.positions[ b ].Dot( up );
        analysis.heights[ b ] = h;
        lowest = h < lowest ? h : lowest;
        highest = h > highest ? h : highest;
    }
    for ( UInt32 b=0; b<boneCount; ++b )
        analysis.heights[ b ] -= lowest;
    analysis.height = highest - lowest;

    // sides
    const Float32 sideTolerance = m_settings.sideTolerance * analysis.size;
    analysis.sides.resize( boneCount, ROLESIDE_CENTER );
    for ( UInt32 b=0; b<boneCount && analysis.hasGeometry; ++b )
    {
        const Float32 lateral = analysis.GetLateral( analysis.positions[ b ] );
        if ( analysis.mirrors[ b ] >= 0 || fabsf( lateral ) > UnpairedSideFactor * sideTolerance )
            analysis.sides[ b ] = lateral > 0.0f ? ROLESIDE_LEFT : ROLESIDE_RIGHT;
    }

    // unbranched chains
    analysis.chainOfBone.resize( boneCount, -1 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Int32 parent = analysis.parents[ b ];
        if ( parent >= 0 && 1 == analysis.children[ parent ].size() )
            continue;
        SChain chain;
        chain.parent = parent;
        UInt32 bone = b;
        TVector previous = parent >= 0 ? analysis.positions[ parent ] : analysis.positions[ b ];
        const TVector start = previous;
        while ( true )
        {
            chain.bones.push_back( bone );
            analysis.chainOfBone[ bone ] = static_cast< Int32 >( analysis.chains.size() );
            chain.length += Distance( previous, analysis.positions[ bone ] );
            previous = analysis.positions[ bone ];
            if ( 1 != analysis.children[ bone ].size() )
                break;
            bone = analysis.children[ bone ][ 0 ];
        }
        chain.direction = UnitOr( previous - start, TVector() );
        analysis.chains.push_back( chain );
    }

    // reaches and the height range below every bone
    analysis.reaches.resize( boneCount, 0.0f );
    analysis.subtreeLowest = analysis.heights;
    analysis.subtreeHighest = analysis.heights;
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        Int32 ancestor = analysis.parents[ b ];
        while ( ancestor >= 0 )
        {
            const Float32 distance = Distance( analysis.positions[ b ], analysis.positions[ ancestor ] );
            if ( distance > analysis.reaches[ ancestor ] )
                analysis.reaches[ ancestor ] = distance;
            if ( analysis.heights[ b ] < analysis.subtreeLowest[ ancestor ] )
                analysis.subtreeLowest[ ancestor ] = analysis.heights[ b ];
            if ( analysis.heights[ b ] > analysis.subtreeHighest[ ancestor ] )
                analysis.subtreeHighest[ ancestor ] = analysis.heights[ b ];
            ancestor = analysis.parents[ ancestor ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

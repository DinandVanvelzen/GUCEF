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

#include "gucefANIMATION_CSkeletonSimilarity.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CSkeletonSignature::TUInt32Vector TIndices;

/** The matching of two trees: per pair of canonical bones the size of the best matching of their subtrees */
class CTreeMatcher
{
    public:

    CTreeMatcher( const CSkeletonSignature& a, const CSkeletonSignature& b )
        : m_a( a )
        , m_b( b )
        , m_countB( b.GetBoneCount() )
        , m_sizes( (size_t) a.GetBoneCount() * b.GetBoneCount(), 0 )
    {
        for ( UInt32 i=a.GetBoneCount(); i>0; --i )
            for ( UInt32 j=b.GetBoneCount(); j>0; --j )
            {
                TPairs pairs;
                m_sizes[ Index( i - 1, j - 1 ) ] = 1 + Assign( a.GetChildren( i - 1 ), b.GetChildren( j - 1 ), pairs );
            }
    }

    typedef GUCEF::vector< std::pair< UInt32, UInt32 > > TPairs;

    /** Pairs the bones of two sibling lists, largest matching first; the sum of the matchings of the pairs */
    UInt32 Assign( const TIndices& listA, const TIndices& listB, TPairs& pairs ) const
    {
        pairs.clear();
        if ( listA.empty() || listB.empty() )
            return 0;
        typedef std::pair< Float32, std::pair< UInt32, UInt32 > > TCandidate;
        GUCEF::vector< TCandidate > candidates;
        candidates.reserve( listA.size() * listB.size() );
        for ( size_t x=0; x<listA.size(); ++x )
            for ( size_t y=0; y<listB.size(); ++y )
                candidates.push_back( TCandidate( -Weight( listA[ x ], listB[ y ] ), std::pair< UInt32, UInt32 >( (UInt32) x, (UInt32) y ) ) );
        std::sort( candidates.begin(), candidates.end() );
        GUCEF::vector< UInt8 > usedA( listA.size(), 0 );
        GUCEF::vector< UInt8 > usedB( listB.size(), 0 );
        UInt32 total = 0;
        for ( size_t c=0; c<candidates.size(); ++c )
        {
            const UInt32 x = candidates[ c ].second.first;
            const UInt32 y = candidates[ c ].second.second;
            if ( 0 != usedA[ x ] || 0 != usedB[ y ] )
                continue;
            usedA[ x ] = usedB[ y ] = 1;
            pairs.push_back( std::pair< UInt32, UInt32 >( listA[ x ], listB[ y ] ) );
            total += GetSize( listA[ x ], listB[ y ] );
        }
        return total;
    }

    UInt32 GetSize( UInt32 i, UInt32 j ) const
    {
        return m_sizes[ Index( i, j ) ];
    }

    private:

    size_t Index( UInt32 i, UInt32 j ) const
    {
        return (size_t) i * m_countB + j;
    }

    /** The size of the matching first; the ties go to the same term, the same side and the nearest offset */
    Float32 Weight( UInt32 i, UInt32 j ) const
    {
        const CSkeletonSignature::SBone& a = m_a.GetBone( i );
        const CSkeletonSignature::SBone& b = m_b.GetBone( j );
        Float32 weight = 16.0f * (Float32) GetSize( i, j );
        if ( !a.term.IsNULLOrEmpty() && a.term == b.term )
            weight += 8.0f;
        if ( a.side == b.side )
            weight += 4.0f;
        const Float32 distance = ( a.offset - b.offset ).GetLength();
        weight += 3.0f * ( 1.0f - ( distance < 1.0f ? distance : 1.0f ) );
        return weight;
    }

    const CSkeletonSignature& m_a;
    const CSkeletonSignature& m_b;
    size_t m_countB;
    GUCEF::vector< UInt32 > m_sizes;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonSimilarity::SSettings::SSettings( void )
    : treeWeight( 0.5f )
    , nameWeight( 0.3f )
    , lengthWeight( 0.2f )
    , threshold( 0.8f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonSimilarity::SResult::SResult( void )
    : relation( RELATION_DIFFERENT )
    , score( 0.0f )
    , treeSimilarity( 0.0f )
    , nameSimilarity( -1.0f )
    , lengthSimilarity( 0.0f )
    , matchedBones( 0 )
    , correspondence()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkeletonSimilarity::SResult::Clear( void )
{GUCEF_TRACE;

    *this = SResult();
}

/*-------------------------------------------------------------------------*/

CSkeletonSimilarity::CSkeletonSimilarity( void )
    : m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonSimilarity::CSkeletonSimilarity( const SSettings& settings )
    : m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonSimilarity::SSettings&
CSkeletonSimilarity::GetSettings( void )
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CSkeletonSimilarity::SSettings&
CSkeletonSimilarity::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonSimilarity::Compare( const CSkeletonSignature& a, const CSkeletonSignature& b, SResult& result ) const
{GUCEF_TRACE;

    result.Clear();
    if ( a.IsEmpty() || b.IsEmpty() )
        return;

    // the matching, top-down from the roots
    const CTreeMatcher matcher( a, b );
    result.correspondence.assign( a.GetBoneCount(), -1 );
    CTreeMatcher::TPairs pairs;
    matcher.Assign( a.GetRoots(), b.GetRoots(), pairs );
    Float32 lengthDifference = 0.0f;
    Float32 lengthTotal = 0.0f;
    while ( !pairs.empty() )
    {
        const std::pair< UInt32, UInt32 > pair = pairs.back();
        pairs.pop_back();
        const CSkeletonSignature::SBone& boneA = a.GetBone( pair.first );
        const CSkeletonSignature::SBone& boneB = b.GetBone( pair.second );
        result.correspondence[ boneA.bone ] = (Int32) boneB.bone;
        ++result.matchedBones;
        lengthDifference += fabsf( boneA.lengthRatio - boneB.lengthRatio );
        lengthTotal += boneA.lengthRatio > boneB.lengthRatio ? boneA.lengthRatio : boneB.lengthRatio;
        CTreeMatcher::TPairs below;
        matcher.Assign( a.GetChildren( pair.first ), b.GetChildren( pair.second ), below );
        pairs.insert( pairs.end(), below.begin(), below.end() );
    }
    result.treeSimilarity = 2.0f * (Float32) result.matchedBones / (Float32) ( a.GetBoneCount() + b.GetBoneCount() );
    result.lengthSimilarity = lengthTotal > 0.0f ? 1.0f - lengthDifference / lengthTotal : 1.0f;
    if ( result.lengthSimilarity < 0.0f )
        result.lengthSimilarity = 0.0f;

    // the terms
    CORE::CString::StringSet termsA;
    CORE::CString::StringSet termsB;
    for ( UInt32 i=0; i<a.GetBoneCount(); ++i )
        if ( !a.GetBone( i ).term.IsNULLOrEmpty() )
            termsA.insert( a.GetBone( i ).term );
    for ( UInt32 i=0; i<b.GetBoneCount(); ++i )
        if ( !b.GetBone( i ).term.IsNULLOrEmpty() )
            termsB.insert( b.GetBone( i ).term );
    Float32 weights = m_settings.treeWeight + m_settings.lengthWeight;
    Float32 score = m_settings.treeWeight * result.treeSimilarity + m_settings.lengthWeight * result.lengthSimilarity;
    if ( !termsA.empty() && !termsB.empty() )
    {
        UInt32 shared = 0;
        for ( CORE::CString::StringSet::const_iterator t=termsA.begin(); t!=termsA.end(); ++t )
            if ( termsB.find( *t ) != termsB.end() )
                ++shared;
        const UInt32 joined = (UInt32) ( termsA.size() + termsB.size() ) - shared;
        result.nameSimilarity = joined > 0 ? (Float32) shared / (Float32) joined : 0.0f;
        weights += m_settings.nameWeight;
        score += m_settings.nameWeight * result.nameSimilarity;
    }
    result.score = weights > 0.0f ? score / weights : 0.0f;

    if ( a.GetTopology() == b.GetTopology() )
        result.relation = a.HasSameNames( b ) ? RELATION_IDENTICAL : RELATION_STRUCTURALLY_EQUAL;
    else
        result.relation = result.score >= m_settings.threshold ? RELATION_SIMILAR : RELATION_DIFFERENT;
}

/*-------------------------------------------------------------------------*/

const char*
CSkeletonSimilarity::RelationToString( TRelation relation )
{GUCEF_TRACE;

    switch ( relation )
    {
        case RELATION_SIMILAR: return "similar";
        case RELATION_STRUCTURALLY_EQUAL: return "structurally-equal";
        case RELATION_IDENTICAL: return "identical";
        default: return "different";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */

#ifndef GUCEF_ANIMATION_CBONENAMENORMALIZER_H
#include "gucefANIMATION_CBoneNameNormalizer.h"
#define GUCEF_ANIMATION_CBONENAMENORMALIZER_H
#endif /* GUCEF_ANIMATION_CBONENAMENORMALIZER_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#include "gucefANIMATION_CSkeletonSignature.h"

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

typedef MATH::TFloat32Vector3D TVector;

/** The order of sides among siblings of the same shape */
UInt32
SideRank( TRoleSide side )
{
    switch ( side )
    {
        case ROLESIDE_LEFT: return 0;
        case ROLESIDE_CENTER: return 1;
        default: return 2;
    }
}

/** What the order of siblings looks at, per bone of the skeleton */
struct SSortData
{
    const CSkeletonDefinition::TUInt32Vector* sizes;
    const CORE::CString::StringVector* shapes;
    const GUCEF::vector< TRoleSide >* sides;
    const CORE::CString::StringVector* names;
};

/** Sorts bone indices: larger subtrees first, then by shape, side and name */
struct SSiblingOrder
{
    const SSortData* data;

    explicit SSiblingOrder( const SSortData* sortData ) : data( sortData ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const UInt32 sizeA = (*data->sizes)[ a ];
        const UInt32 sizeB = (*data->sizes)[ b ];
        if ( sizeA != sizeB )
            return sizeA > sizeB;
        const CORE::CString& shapeA = (*data->shapes)[ a ];
        const CORE::CString& shapeB = (*data->shapes)[ b ];
        if ( shapeA != shapeB )
            return shapeA < shapeB;
        const UInt32 sideA = SideRank( (*data->sides)[ a ] );
        const UInt32 sideB = SideRank( (*data->sides)[ b ] );
        if ( sideA != sideB )
            return sideA < sideB;
        const CORE::CString& nameA = (*data->names)[ a ];
        const CORE::CString& nameB = (*data->names)[ b ];
        if ( nameA != nameB )
            return nameA < nameB;
        return a < b;
    }
};

/** Orders bone indices by their shape only, which keeps the topology string free of names */
struct SShapeOrder
{
    const SSortData* data;

    explicit SShapeOrder( const SSortData* sortData ) : data( sortData ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const UInt32 sizeA = (*data->sizes)[ a ];
        const UInt32 sizeB = (*data->sizes)[ b ];
        if ( sizeA != sizeB )
            return sizeA > sizeB;
        return (*data->shapes)[ a ] < (*data->shapes)[ b ];
    }
};

const char*
SideWord( TRoleSide side )
{
    switch ( side )
    {
        case ROLESIDE_LEFT: return "left:";
        case ROLESIDE_RIGHT: return "right:";
        default: return "";
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonSignature::SBone::SBone( void )
    : bone( 0 )
    , parent( -1 )
    , subtreeSize( 1 )
    , depth( 0 )
    , name()
    , term()
    , side( ROLESIDE_CENTER )
    , lengthRatio( 0.0f )
    , offset()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonSignature::CSkeletonSignature( void )
    : m_topology()
    , m_bones()
    , m_canonicalOfBone()
    , m_children()
    , m_roots()
    , m_chainDirections()
    , m_chainCount( 0 )
    , m_longestChain( 0.0f )
    , m_skeletonId()
    , m_skeletonHash( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkeletonSignature::Clear( void )
{GUCEF_TRACE;

    m_topology.Clear();
    m_bones.clear();
    m_canonicalOfBone.clear();
    m_children.clear();
    m_roots.clear();
    m_chainDirections.clear();
    m_chainCount = 0;
    m_longestChain = 0.0f;
    m_skeletonId.Clear();
    m_skeletonHash = 0;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonSignature::Compute( const CSkeletonDefinition& skeleton, const CRigMappingProposal* roles )
{GUCEF_TRACE;

    Clear();
    const UInt32 count = skeleton.GetBoneCount();
    if ( 0 == count )
        return false;

    CSkeletonTopologyAnalyzer analyzer;
    CSkeletonTopologyAnalyzer::SAnalysis analysis;
    analyzer.Analyze( skeleton, analysis );

    // the roles of the proposal by bone name
    CORE::CString::StringMap roleOfBone;
    if ( GUCEF_NULL != roles )
    {
        for ( size_t r=0; r<roles->roles.size(); ++r )
        {
            const CRigMappingProposal::SRole& role = roles->roles[ r ];
            for ( size_t b=0; b<role.bones.size(); ++b )
            {
                CORE::CString term = role.profileId + "/" + role.role;
                if ( role.bones.size() > 1 )
                    term += "#" + CORE::UInt32ToString( (UInt32) b );
                roleOfBone[ role.bones[ b ] ] = term;
            }
        }
    }

    // per bone: names, sides, segment lengths
    CBoneNameNormalizer normalizer;
    CORE::CString::StringVector names( count );
    CORE::CString::StringVector terms( count );
    GUCEF::vector< TRoleSide > sides( count, ROLESIDE_CENTER );
    GUCEF::vector< Float32 > segments( count, 0.0f );
    for ( UInt32 b=0; b<count; ++b )
    {
        const CSkeletonDefinition::SBone& bone = skeleton.GetBone( b );
        CBoneNameNormalizer::SBoneName normalized;
        normalizer.Normalize( bone.name, normalized );
        names[ b ] = normalized.strippedName.Lowercase();
        sides[ b ] = analysis.hasGeometry && b < analysis.sides.size() ? analysis.sides[ b ] : normalized.side;
        CORE::CString::StringMap::const_iterator role = roleOfBone.find( bone.name );
        if ( role != roleOfBone.end() )
            terms[ b ] = (*role).second;
        else
        if ( !normalized.isGeneric && !normalized.key.IsNULLOrEmpty() )
            terms[ b ] = CORE::CString( SideWord( normalized.side ) ) + normalized.key;
        if ( bone.parent >= 0 && b < analysis.positions.size() )
            segments[ b ] = ( analysis.positions[ b ] - analysis.positions[ bone.parent ] ).GetLength();
    }

    // subtree sizes and shapes, children before parents (the definition is parent-first)
    TUInt32VectorVector children( count );
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        if ( parent >= 0 )
            children[ parent ].push_back( b );
    }
    CSkeletonDefinition::TUInt32Vector sizes( count, 1 );
    CORE::CString::StringVector shapes( count );
    SSortData sortData;
    sortData.sizes = &sizes;
    sortData.shapes = &shapes;
    sortData.sides = &sides;
    sortData.names = &names;
    for ( UInt32 i=count; i>0; --i )
    {
        const UInt32 b = i - 1;
        TUInt32Vector byShape = children[ b ];
        std::sort( byShape.begin(), byShape.end(), SShapeOrder( &sortData ) );
        CORE::CString shape = "(";
        for ( size_t c=0; c<byShape.size(); ++c )
        {
            sizes[ b ] += sizes[ byShape[ c ] ];
            shape += shapes[ byShape[ c ] ];
        }
        shape += ")";
        shapes[ b ] = shape;
        std::sort( children[ b ].begin(), children[ b ].end(), SSiblingOrder( &sortData ) );
    }
    TUInt32Vector roots;
    for ( UInt32 b=0; b<count; ++b )
        if ( skeleton.GetBone( b ).parent < 0 )
            roots.push_back( b );
    TUInt32Vector rootsByShape = roots;
    std::sort( rootsByShape.begin(), rootsByShape.end(), SShapeOrder( &sortData ) );
    for ( size_t r=0; r<rootsByShape.size(); ++r )
        m_topology += shapes[ rootsByShape[ r ] ];
    std::sort( roots.begin(), roots.end(), SSiblingOrder( &sortData ) );

    // the longest root-to-leaf chain
    GUCEF::vector< Float32 > reach( count, 0.0f );
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        reach[ b ] = ( parent >= 0 ? reach[ parent ] : 0.0f ) + segments[ b ];
        if ( children[ b ].empty() && reach[ b ] > m_longestChain )
            m_longestChain = reach[ b ];
    }
    const Float32 scale = m_longestChain > 0.0f ? 1.0f / m_longestChain : 0.0f;

    // the canonical order: pre-order over the sorted tree
    m_canonicalOfBone.assign( count, -1 );
    m_bones.reserve( count );
    TUInt32Vector stack;
    for ( size_t r=roots.size(); r>0; --r )
        stack.push_back( roots[ r - 1 ] );
    while ( !stack.empty() )
    {
        const UInt32 b = stack.back();
        stack.pop_back();
        const CSkeletonDefinition::SBone& source = skeleton.GetBone( b );
        SBone bone;
        bone.bone = b;
        bone.parent = source.parent >= 0 ? m_canonicalOfBone[ source.parent ] : -1;
        bone.subtreeSize = sizes[ b ];
        bone.depth = bone.parent >= 0 ? m_bones[ bone.parent ].depth + 1 : 0;
        bone.name = names[ b ];
        bone.term = terms[ b ];
        bone.side = sides[ b ];
        bone.lengthRatio = segments[ b ] * scale;
        if ( source.parent >= 0 && b < analysis.positions.size() )
            bone.offset = ( analysis.positions[ b ] - analysis.positions[ source.parent ] ) * scale;
        m_canonicalOfBone[ b ] = (Int32) m_bones.size();
        m_bones.push_back( bone );
        for ( size_t c=children[ b ].size(); c>0; --c )
            stack.push_back( children[ b ][ c - 1 ] );
    }
    m_children.assign( count, TUInt32Vector() );
    for ( UInt32 c=0; c<count; ++c )
    {
        if ( m_bones[ c ].parent >= 0 )
            m_children[ m_bones[ c ].parent ].push_back( c );
        else
            m_roots.push_back( c );
    }

    // chains, in the canonical order of their first bone
    m_chainCount = (UInt32) analysis.chains.size();
    GUCEF::vector< std::pair< Int32, UInt32 > > chainOrder;
    for ( size_t c=0; c<analysis.chains.size(); ++c )
        if ( !analysis.chains[ c ].bones.empty() )
            chainOrder.push_back( std::pair< Int32, UInt32 >( m_canonicalOfBone[ analysis.chains[ c ].bones[ 0 ] ], (UInt32) c ) );
    std::sort( chainOrder.begin(), chainOrder.end() );
    for ( size_t c=0; c<chainOrder.size(); ++c )
        m_chainDirections.push_back( analysis.chains[ chainOrder[ c ].second ].direction );

    m_skeletonId = skeleton.GetId();
    m_skeletonHash = skeleton.GetContentHash();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonSignature::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_bones.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonSignature::GetBoneCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_bones.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonSignature::GetChainCount( void ) const
{GUCEF_TRACE;

    return m_chainCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonSignature::GetTopology( void ) const
{GUCEF_TRACE;

    return m_topology;
}

/*-------------------------------------------------------------------------*/

const CSkeletonSignature::SBone&
CSkeletonSignature::GetBone( UInt32 canonicalIndex ) const
{GUCEF_TRACE;

    return m_bones[ canonicalIndex ];
}

/*-------------------------------------------------------------------------*/

const CSkeletonSignature::TBoneVector&
CSkeletonSignature::GetBones( void ) const
{GUCEF_TRACE;

    return m_bones;
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonSignature::GetCanonicalIndex( UInt32 boneIndex ) const
{GUCEF_TRACE;

    return boneIndex < m_canonicalOfBone.size() ? m_canonicalOfBone[ boneIndex ] : -1;
}

/*-------------------------------------------------------------------------*/

const CSkeletonSignature::TUInt32Vector&
CSkeletonSignature::GetChildren( UInt32 canonicalIndex ) const
{GUCEF_TRACE;

    return m_children[ canonicalIndex ];
}

/*-------------------------------------------------------------------------*/

const CSkeletonSignature::TUInt32Vector&
CSkeletonSignature::GetRoots( void ) const
{GUCEF_TRACE;

    return m_roots;
}

/*-------------------------------------------------------------------------*/

const CSkeletonSignature::TVector3DVector&
CSkeletonSignature::GetChainDirections( void ) const
{GUCEF_TRACE;

    return m_chainDirections;
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonSignature::GetLongestChainLength( void ) const
{GUCEF_TRACE;

    return m_longestChain;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonSignature::GetSkeletonId( void ) const
{GUCEF_TRACE;

    return m_skeletonId;
}

/*-------------------------------------------------------------------------*/

UInt64
CSkeletonSignature::GetSkeletonHash( void ) const
{GUCEF_TRACE;

    return m_skeletonHash;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonSignature::HasSameNames( const CSkeletonSignature& other ) const
{GUCEF_TRACE;

    if ( m_bones.size() != other.m_bones.size() )
        return false;
    for ( size_t i=0; i<m_bones.size(); ++i )
        if ( m_bones[ i ].name != other.m_bones[ i ].name )
            return false;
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

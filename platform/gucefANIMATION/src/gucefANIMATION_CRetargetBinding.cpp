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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CSWINGTWIST_H
#include "gucefANIMATION_CSwingTwist.h"
#define GUCEF_ANIMATION_CSWINGTWIST_H
#endif /* GUCEF_ANIMATION_CSWINGTWIST_H ? */

#ifndef GUCEF_ANIMATION_CCHAINRESAMPLER_H
#include "gucefANIMATION_CChainResampler.h"
#define GUCEF_ANIMATION_CCHAINRESAMPLER_H
#endif /* GUCEF_ANIMATION_CCHAINRESAMPLER_H ? */

#include "gucefANIMATION_CRetargetBinding.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Transform3D TTransform;
typedef MATH::TFloat32DirectionVector3D TDirection;

/* vectors shorter than this have no direction */
static const Float32 MinimumLength = 1.0e-6f;

/* heights below this are not usable for scaling */
static const Float32 MinimumHeight = 1.0e-4f;

/*-------------------------------------------------------------------------*/

static TVector
ToVector( const TTransform::TPositionVector& p )
{
    return TVector( p.x, p.y, p.z );
}

/*-------------------------------------------------------------------------*/

/*
 *  The quaternion product and normalisation of Apply() inline, through the SIMD backend of CTQuaternionOps that the
 *  exported members of TQuaternion use: the same results without a call into gucefMATH per bone
 */
typedef MATH::CTQuaternionOps< Float32 > TQuaternionOps;

static GUCEF_MATH_FORCE_INLINE TQuaternion
MultiplyInline( const TQuaternion& a, const TQuaternion& b ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 ca[ 4 ] = { a.x, a.y, a.z, a.w };
    const Float32 cb[ 4 ] = { b.x, b.y, b.z, b.w };
    Float32 out[ 4 ];
    TQuaternionOps::Multiply( ca, cb, out );
    return TQuaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
}

/*-------------------------------------------------------------------------*/

/** As TQuaternion::Normalized(): the identity for a zero or non-finite quaternion */
static GUCEF_MATH_FORCE_INLINE TQuaternion
NormalizedInline( const TQuaternion& q ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 in[ 4 ] = { q.x, q.y, q.z, q.w };
    Float32 out[ 4 ];
    if ( !TQuaternionOps::Normalize( in, out ) )
        return TQuaternion();
    return TQuaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
}

/*-------------------------------------------------------------------------*/

static bool
ShortestArc( const TVector& from, const TVector& to, TQuaternion& out )
{GUCEF_TRACE;

    TVector f;
    TVector t;
    if ( !from.TryNormalize( f, MinimumLength ) || !to.TryNormalize( t, MinimumLength ) )
        return false;
    out = TQuaternion::FromTo( TDirection::FromNormalized( f ), TDirection::FromNormalized( t ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The share 'fraction' of the twist of 'rotation' about the unit 'axis' */
static TQuaternion
PartialTwist( const TQuaternion& rotation, const TVector& axis, Float32 fraction ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TQuaternion swing;
    TQuaternion twist;
    if ( !CSwingTwist::Decompose( rotation, axis, swing, twist ) )
        return TQuaternion();
    const Float32 half = 0.5f * fraction * CSwingTwist::GetTwistAngle( twist, axis );
    const Float32 s = sinf( half );
    return TQuaternion::FromXYZW( axis.x * s, axis.y * s, axis.z * s, cosf( half ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CRetargetBinding::LeglessHeightRatio = 1.6f;

/*-------------------------------------------------------------------------*/

CRetargetBinding::SSlot::SSlot( void )
    : role()
    , chainIndex( -1 )
    , arcFraction( 0.0f )
    , derived( false )
    , parent( -1 )
    , bone( -1 )
    , deriveFrom( -1 )
    , twistFraction( 0.0f )
    , direction()
    , limit()
    , preparedLimit()
    , translation( ROLETRANSLATION_NONE )
{
}

/*-------------------------------------------------------------------------*/

CRetargetBinding::SBone::SBone( void )
    : parent( -1 )
    , slot( -1 )
    , translationSlot( -1 )
    , translation( ROLETRANSLATION_NONE )
    , constantParent( true )
    , reference()
    , local()
    , referencePosition()
    , parentInverse()
{
}

/*-------------------------------------------------------------------------*/

CRetargetBinding::CRetargetBinding( void )
    : m_slots()
    , m_bones()
    , m_roleSlots()
    , m_roleSlotCounts()
    , m_profileId()
    , m_skeletonHash( 0 )
    , m_axes()
    , m_axesInverse()
    , m_height( 1.0f )
    , m_horizontalScale( 1.0f )
    , m_verticalScale( 1.0f )
    , m_mappedBoneCount( 0 )
    , m_limits( false )
    , m_needsPositions( false )
    , m_valid( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargetBinding::CRetargetBinding( const CRetargetBinding& src )
    : m_slots( src.m_slots )
    , m_bones( src.m_bones )
    , m_roleSlots( src.m_roleSlots )
    , m_roleSlotCounts( src.m_roleSlotCounts )
    , m_profileId( src.m_profileId )
    , m_skeletonHash( src.m_skeletonHash )
    , m_axes( src.m_axes )
    , m_axesInverse( src.m_axesInverse )
    , m_height( src.m_height )
    , m_horizontalScale( src.m_horizontalScale )
    , m_verticalScale( src.m_verticalScale )
    , m_mappedBoneCount( src.m_mappedBoneCount )
    , m_limits( src.m_limits )
    , m_needsPositions( src.m_needsPositions )
    , m_valid( src.m_valid )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargetBinding::~CRetargetBinding()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargetBinding&
CRetargetBinding::operator=( const CRetargetBinding& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_slots = src.m_slots;
        m_bones = src.m_bones;
        m_roleSlots = src.m_roleSlots;
        m_roleSlotCounts = src.m_roleSlotCounts;
        m_profileId = src.m_profileId;
        m_skeletonHash = src.m_skeletonHash;
        m_axes = src.m_axes;
        m_axesInverse = src.m_axesInverse;
        m_height = src.m_height;
        m_horizontalScale = src.m_horizontalScale;
        m_verticalScale = src.m_verticalScale;
        m_mappedBoneCount = src.m_mappedBoneCount;
        m_limits = src.m_limits;
        m_needsPositions = src.m_needsPositions;
        m_valid = src.m_valid;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRetargetBinding::Clear( void )
{GUCEF_TRACE;

    *this = CRetargetBinding();
}

/*-------------------------------------------------------------------------*/

Float32
CRetargetBinding::ComputeHeight( const CReferencePoseSolver::TTransformVector& model ,
                                 Int32 heightBone                                    ,
                                 const TVector& up                                   )
{GUCEF_TRACE;

    if ( heightBone < 0 || static_cast< size_t >( heightBone ) >= model.size() )
        return 0.0f;
    Float32 lowest = 0.0f;
    for ( size_t i=0; i<model.size(); ++i )
    {
        const Float32 h = ToVector( model[ i ].position ).Dot( up );
        if ( 0 == i || h < lowest )
            lowest = h;
    }
    return ToVector( model[ heightBone ].position ).Dot( up ) - lowest;
}

/*-------------------------------------------------------------------------*/

TQuaternion
CRetargetBinding::ComputeAxesRotation( const SAxes& axes )
{GUCEF_TRACE;

    TVector up;
    if ( !axes.up.TryNormalize( up, MinimumLength ) )
        up = TVector( 0.0f, 1.0f, 0.0f );
    TVector forward;
    if ( !( axes.forward - up * axes.forward.Dot( up ) ).TryNormalize( forward, MinimumLength ) )
        forward = up.GetAnyPerpendicular().Normalized();

    // up onto +Y, then about +Y until forward is +Z
    TQuaternion first;
    if ( up.Dot( TVector( 0.0f, 1.0f, 0.0f ) ) < -0.9999f )
        first = TQuaternion::FromXYZW( 0.0f, 0.0f, 1.0f, 0.0f );        // half a turn about Z
    else
    if ( !ShortestArc( up, TVector( 0.0f, 1.0f, 0.0f ), first ) )
        first = TQuaternion();
    const TVector turned = first.Rotate( forward );
    const TVector flat( turned.x, 0.0f, turned.z );
    TQuaternion second;
    if ( flat.Dot( TVector( 0.0f, 0.0f, 1.0f ) ) < -0.9999f * flat.GetLength() )
        second = TQuaternion::FromXYZW( 0.0f, 1.0f, 0.0f, 0.0f );       // half a turn about Y
    else
    if ( !ShortestArc( flat, TVector( 0.0f, 0.0f, 1.0f ), second ) )
        second = TQuaternion();
    return ( second * first ).Normalized();
}

/*-------------------------------------------------------------------------*/

bool
CRetargetBinding::Build( const CRigProfile& profile          ,
                         const CSkeletonDefinition& skeleton ,
                         const CRigMapping& mapping          ,
                         const SAxes& axes                   )
{GUCEF_TRACE;

    Clear();
    if ( !profile.IsFinalized() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargetBinding: Profile \"" << profile.id << "\" is not finalised" );
        return false;
    }
    const CRigMapping::SBinding* binding = mapping.FindBinding( profile.id );
    if ( GUCEF_NULL == binding )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargetBinding: The mapping of \"" << skeleton.GetId() << "\" has no binding of profile \"" << profile.id << "\"" );
        return false;
    }

    CRetargetBinding made;
    made.m_profileId = profile.id;
    made.m_skeletonHash = skeleton.GetContentHash();
    made.m_axes = ComputeAxesRotation( axes );
    made.m_axesInverse = made.m_axes.Inverse().Normalized();
    made.m_limits = mapping.limits;

    const UInt32 boneCount = skeleton.GetBoneCount();
    const UInt32 roleCount = profile.GetRoleCount();

    // the bones of every role of this profile
    GUCEF::vector< GUCEF::vector< Int32 > > bonesOfRole( roleCount );
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        CRigMapping::TStringVector names;
        CRigMapping::TRoleToBoneMap::const_iterator single = binding->roles.find( role.id );
        CRigMapping::TChainMap::const_iterator chain = binding->chains.find( role.id );
        if ( single != binding->roles.end() && ROLEKIND_CHAIN != role.kind )
            names.push_back( (*single).second );
        else
        if ( chain != binding->chains.end() && ROLEKIND_CHAIN == role.kind )
            names = (*chain).second;
        for ( size_t i=0; i<names.size(); ++i )
        {
            const Int32 bone = skeleton.FindBone( names[ i ] );
            if ( bone < 0 )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargetBinding: Bone \"" << names[ i ] << "\" of role \"" << role.id << "\" is not in \"" << skeleton.GetId() << "\"" );
                return false;
            }
            bonesOfRole[ r ].push_back( bone );
        }
    }

    // slots in role order, which is parent-first
    GUCEF::vector< Int32 > firstSlot( roleCount, -1 );
    GUCEF::vector< Int32 > lastSlot( roleCount, -1 );
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        Int32 parentSlot = -1;
        Int32 p = profile.GetParentIndex( r );
        while ( p >= 0 && parentSlot < 0 )
        {
            parentSlot = lastSlot[ p ];
            p = profile.GetParentIndex( static_cast< UInt32 >( p ) );
        }

        const UInt32 count = ROLEKIND_CHAIN == role.kind ? static_cast< UInt32 >( bonesOfRole[ r ].size() ) : 1;
        made.m_roleSlotCounts[ role.id ] = count;
        if ( 0 == count )
            continue;
        firstSlot[ r ] = static_cast< Int32 >( made.m_slots.size() );
        made.m_roleSlots[ role.id ] = firstSlot[ r ];
        for ( UInt32 j=0; j<count; ++j )
        {
            SSlot slot;
            slot.parent = 0 == j ? parentSlot : static_cast< Int32 >( made.m_slots.size() ) - 1;
            slot.role = role.id;
            slot.chainIndex = ROLEKIND_CHAIN == role.kind ? static_cast< Int32 >( j ) : -1;
            slot.derived = ROLEKIND_DERIVED == role.kind;
            slot.bone = j < bonesOfRole[ r ].size() ? bonesOfRole[ r ][ j ] : -1;
            slot.limit = role.limit;
            slot.translation = ROLEKIND_CHAIN == role.kind ? ROLETRANSLATION_NONE : role.translation;
            const TVector d = ROLEKIND_CHAIN == role.kind && count > 1 ?
                              role.GetChainDirection( static_cast< Float32 >( j ) / static_cast< Float32 >( count - 1 ) ) : role.direction;
            if ( !d.TryNormalize( slot.direction, MinimumLength ) )
            {
                slot.direction = TVector();
                slot.limit.enabled = false;
            }
            made.m_slots.push_back( slot );
        }
        lastSlot[ r ] = static_cast< Int32 >( made.m_slots.size() ) - 1;
    }

    // derived roles share the twist of a bone role about its direction
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        if ( ROLEKIND_DERIVED != role.kind || firstSlot[ r ] < 0 )
            continue;
        SSlot& slot = made.m_slots[ firstSlot[ r ] ];
        slot.limit.enabled = false;
        const Int32 from = profile.FindRole( role.deriveFrom );
        if ( from >= 0 && ROLEKIND_BONE == profile.GetRole( static_cast< UInt32 >( from ) ).kind && firstSlot[ from ] >= 0 &&
             made.m_slots[ firstSlot[ from ] ].direction.GetLength() > 0.5f )
        {
            slot.deriveFrom = firstSlot[ from ];
            slot.twistFraction = role.twistFraction;
            slot.direction = made.m_slots[ firstSlot[ from ] ].direction;
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RetargetBinding: Derived role \"" << role.id << "\" of \"" << profile.id << "\" has no source role with a direction; it keeps its parent's rotation" );
        }
    }

    // the reference pose
    CReferencePoseSolver::TTransformVector reference;
    CReferencePoseSolver::GetReferenceModelPose( skeleton, mapping.referenceCorrections, reference );

    // chains: the arc fractions of their bones
    for ( UInt32 s=0; s<made.m_slots.size(); ++s )
    {
        if ( 0 != made.m_slots[ s ].chainIndex )
            continue;
        UInt32 count = 1;
        while ( s + count < made.m_slots.size() && made.m_slots[ s + count ].chainIndex == static_cast< Int32 >( count ) )
            ++count;
        GUCEF::vector< TVector > positions( count );
        GUCEF::vector< Float32 > fractions( count, 0.0f );
        for ( UInt32 j=0; j<count; ++j )
            positions[ j ] = ToVector( reference[ made.m_slots[ s + j ].bone ].position );
        CChainResampler::ComputeArcFractions( &positions[ 0 ], count, &fractions[ 0 ] );
        for ( UInt32 j=0; j<count; ++j )
            made.m_slots[ s + j ].arcFraction = fractions[ j ];
    }

    TVector up;
    if ( !axes.up.TryNormalize( up, MinimumLength ) )
        up = TVector( 0.0f, 1.0f, 0.0f );
    Int32 heightBone = -1;
    const Int32 heightRole = profile.heightRole.IsNULLOrEmpty() ? -1 : profile.FindRole( profile.heightRole );
    if ( heightRole >= 0 && !bonesOfRole[ heightRole ].empty() )
        heightBone = bonesOfRole[ heightRole ][ 0 ];
    Float32 height = ComputeHeight( reference, heightBone, up );
    if ( heightBone >= 0 )
    {
        // without the roles that hold the height role up (legs) the height above the lowest joint means nothing
        bool hasSupports = false;
        bool supported = false;
        Float32 top = 0.0f;
        const Float32 base = ToVector( reference[ heightBone ].position ).Dot( up );
        for ( UInt32 r=0; r<roleCount; ++r )
        {
            Int32 a = profile.GetParentIndex( r );
            while ( a >= 0 && a != heightRole )
                a = profile.GetParentIndex( static_cast< UInt32 >( a ) );
            if ( a != heightRole )
                continue;
            const CRigRole& role = profile.GetRole( r );
            const TVector d = ROLEKIND_CHAIN == role.kind ? role.GetChainDirection( 0.0f ) : role.direction;
            if ( d.y < -0.5f )
            {
                hasSupports = true;
                supported = supported || !bonesOfRole[ r ].empty();
            }
            else
            if ( d.y > 0.5f )
            {
                for ( size_t i=0; i<bonesOfRole[ r ].size(); ++i )
                {
                    const Float32 h = ToVector( reference[ bonesOfRole[ r ][ i ] ].position ).Dot( up ) - base;
                    top = h > top ? h : top;
                }
            }
        }
        if ( hasSupports && !supported && top * LeglessHeightRatio >= MinimumHeight )
        {
            const Float32 estimate = top * LeglessHeightRatio;
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "RetargetBinding: \"" << skeleton.GetId() << "\" maps no role below the height role of \"" << profile.id <<
                "\"; its height is estimated from the body above it: " << estimate << " instead of " << height );
            height = estimate;
        }
    }
    if ( heightBone < 0 || height < MinimumHeight )
    {
        // the extent along up instead
        Float32 lowest = 0.0f;
        Float32 highest = 0.0f;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const Float32 h = ToVector( reference[ b ].position ).Dot( up );
            lowest = 0 == b || h < lowest ? h : lowest;
            highest = 0 == b || h > highest ? h : highest;
        }
        height = highest - lowest;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RetargetBinding: \"" << skeleton.GetId() << "\" has no usable height role for \"" << profile.id << "\"; the height of the skeleton (" << height << ") is used" );
    }
    if ( height < MinimumHeight )
        height = 1.0f;
    made.m_height = height;
    made.m_horizontalScale = height * mapping.rootScaleHorizontal;
    made.m_verticalScale = height * mapping.rootScaleVertical;

    // the bones
    made.m_bones.resize( boneCount );
    for ( UInt32 s=0; s<made.m_slots.size(); ++s )
    {
        const Int32 bone = made.m_slots[ s ].bone;
        if ( bone < 0 )
            continue;
        SBone& entry = made.m_bones[ bone ];
        entry.slot = static_cast< Int32 >( s );
        if ( ROLETRANSLATION_NONE != made.m_slots[ s ].translation )
        {
            entry.translationSlot = static_cast< Int32 >( s );
            entry.translation = made.m_slots[ s ].translation;
        }
    }
    GUCEF::vector< UInt8 > moving( boneCount, 0 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const CSkeletonDefinition::SBone& source = skeleton.GetBone( b );
        SBone& entry = made.m_bones[ b ];
        entry.parent = source.parent;
        entry.local = source.bindLocal;
        if ( UNMAPPEDBONEMODE_REFERENCE == mapping.unmappedBones || entry.slot >= 0 )
        {
            CRigMapping::TCorrectionMap::const_iterator c = mapping.referenceCorrections.find( source.name );
            if ( c != mapping.referenceCorrections.end() )
                entry.local.rotation = ( source.bindLocal.rotation * (*c).second ).Normalized();
        }
        entry.reference = ( made.m_axes * reference[ b ].rotation ).Normalized();
        entry.referencePosition = ToVector( reference[ b ].position );
        entry.constantParent = source.parent < 0 || 0 == moving[ source.parent ];
        if ( entry.translationSlot >= 0 )
        {
            if ( source.parent >= 0 )
                entry.parentInverse = reference[ source.parent ].Inverse();
            if ( !entry.constantParent )
                made.m_needsPositions = true;
        }
        moving[ b ] = ( source.parent >= 0 && 0 != moving[ source.parent ] ) || entry.slot >= 0 || entry.translationSlot >= 0 ? 1 : 0;
        if ( entry.slot >= 0 )
            ++made.m_mappedBoneCount;
    }

    // the limits prepared for the quick test of Apply()
    for ( UInt32 slotIndex=0; slotIndex<made.m_slots.size(); ++slotIndex )
    {
        SSlot& slot = made.m_slots[ slotIndex ];
        CSwingTwist::PrepareLimit( slot.direction, CSwingTwist::GetDefaultSwingReference( slot.direction ), slot.limit, slot.preparedLimit );
    }

    made.m_valid = true;
    *this = made;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRetargetBinding::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRetargetBinding::GetProfileId( void ) const
{GUCEF_TRACE;

    return m_profileId;
}

/*-------------------------------------------------------------------------*/

UInt64
CRetargetBinding::GetSkeletonHash( void ) const
{GUCEF_TRACE;

    return m_skeletonHash;
}

/*-------------------------------------------------------------------------*/

UInt32
CRetargetBinding::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_bones.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRetargetBinding::GetSlotCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_slots.size() );
}

/*-------------------------------------------------------------------------*/

Int32
CRetargetBinding::FindSlot( const CORE::CString& roleId ) const
{GUCEF_TRACE;

    TRoleSlotMap::const_iterator i = m_roleSlots.find( roleId );
    return i == m_roleSlots.end() ? -1 : (*i).second;
}

/*-------------------------------------------------------------------------*/

UInt32
CRetargetBinding::GetSlotCountOfRole( const CORE::CString& roleId ) const
{GUCEF_TRACE;

    TRoleSlotCountMap::const_iterator i = m_roleSlotCounts.find( roleId );
    return i == m_roleSlotCounts.end() ? 0 : (*i).second;
}

/*-------------------------------------------------------------------------*/

Int32
CRetargetBinding::GetBoneOfSlot( UInt32 slot ) const
{GUCEF_TRACE;

    return slot < m_slots.size() ? m_slots[ slot ].bone : -1;
}

/*-------------------------------------------------------------------------*/

Float32
CRetargetBinding::GetArcFractionOfSlot( UInt32 slot ) const
{GUCEF_TRACE;

    return slot < m_slots.size() ? m_slots[ slot ].arcFraction : 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CRetargetBinding::GetMappedBoneCount( void ) const
{GUCEF_TRACE;

    return m_mappedBoneCount;
}

/*-------------------------------------------------------------------------*/

Float32
CRetargetBinding::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

const TQuaternion&
CRetargetBinding::GetAxesRotation( void ) const
{GUCEF_TRACE;

    return m_axes;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRetargetBinding::ScaleRootMotion( const SRootMotionSample& roleSpace ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample out;
    out.x = roleSpace.x * m_horizontalScale;
    out.y = roleSpace.y * m_verticalScale;
    out.z = roleSpace.z * m_horizontalScale;
    out.yaw = roleSpace.yaw;
    return out;
}

/*-------------------------------------------------------------------------*/

TVector
CRetargetBinding::ScaleRoleOffset( const TVector& roleSpace ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_axesInverse.Rotate( TVector( roleSpace.x * m_horizontalScale, roleSpace.y * m_verticalScale, roleSpace.z * m_horizontalScale ) );
}

/*-------------------------------------------------------------------------*/

void
CRetargetBinding::GetRestPose( CPose& pose ) const
{GUCEF_TRACE;

    const UInt32 boneCount = GetBoneCount();
    if ( pose.GetBoneCount() != boneCount )
        pose.Reserve( boneCount );
    pose.ClearFlags();
    for ( UInt32 b=0; b<boneCount; ++b )
        pose.SetTransform( b, m_bones[ b ].local );
}

/*-------------------------------------------------------------------------*/

void
CRetargetBinding::PrepareWorkPoses( CPose& roleModel, CPose& boneModel ) const
{GUCEF_TRACE;

    if ( roleModel.GetBoneCount() != GetSlotCount() )
        roleModel.Reserve( GetSlotCount() );
    if ( boneModel.GetBoneCount() != GetBoneCount() )
        boneModel.Reserve( GetBoneCount() );
}

/*-------------------------------------------------------------------------*/

bool
CRetargetBinding::Apply( const CPose& roleLocals ,
                         CPose& roleModel        ,
                         CPose& boneModel        ,
                         CPose& out              ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 slotCount = static_cast< UInt32 >( m_slots.size() );
    const UInt32 boneCount = static_cast< UInt32 >( m_bones.size() );
    const bool sized = m_valid && roleLocals.GetBoneCount() >= slotCount && roleModel.GetBoneCount() == slotCount &&
                       boneModel.GetBoneCount() == boneCount && out.GetBoneCount() == boneCount && &roleLocals != &roleModel;
    GUCEF_ANIMATION_ASSERT( sized );
    if ( !sized )
        return false;

    // the role hierarchy
    const TQuaternion* q = roleLocals.GetRotations();
    const UInt8* written = roleLocals.GetFlagArray();
    TQuaternion* Q = roleModel.GetRotations();
    for ( UInt32 s=0; s<slotCount; ++s )
    {
        const SSlot& slot = m_slots[ s ];
        TQuaternion local;
        if ( slot.deriveFrom >= 0 )
        {
            if ( 0 != ( written[ slot.deriveFrom ] & CPose::POSEFLAG_WRITTEN ) )
                local = PartialTwist( q[ slot.deriveFrom ], slot.direction, slot.twistFraction );
        }
        else
        if ( 0 != ( written[ s ] & CPose::POSEFLAG_WRITTEN ) )
        {
            local = q[ s ];
            if ( m_limits && slot.limit.enabled )
                local = CSwingTwist::Clamp( local, slot.preparedLimit, slot.limit );
        }
        Q[ s ] = slot.parent < 0 ? local : MultiplyInline( Q[ slot.parent ], local );
    }

    // the bones; model rotations in the profile frame, in which the axes rotation cancels between parent and child
    TQuaternion* G = boneModel.GetRotations();
    TQuaternion* rotations = out.GetRotations();
    MATH::TFloat32Vector4D* translations = out.GetTranslations();
    MATH::TFloat32Vector4D* scales = out.GetScales();
    UInt8* flags = out.GetFlagArray();
    MATH::TFloat32Vector4D* modelTranslations = boneModel.GetTranslations();
    MATH::TFloat32Vector4D* modelScales = boneModel.GetScales();
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const SBone& bone = m_bones[ b ];
        if ( bone.slot >= 0 )
            G[ b ] = MultiplyInline( Q[ bone.slot ], bone.reference );
        else
            G[ b ] = MultiplyInline( bone.parent < 0 ? m_axes : G[ bone.parent ], bone.local.rotation );
        const TQuaternion local = MultiplyInline( bone.parent < 0 ? m_axesInverse : G[ bone.parent ].Conjugate(), G[ b ] );
        rotations[ b ] = NormalizedInline( local );
        TVector position = ToVector( bone.local.position );
        flags[ b ] = bone.slot >= 0 ? static_cast< UInt8 >( CPose::POSEFLAG_WRITTEN ) : static_cast< UInt8 >( 0 );

        if ( bone.translationSlot >= 0 && 0 != ( written[ bone.translationSlot ] & CPose::POSEFLAG_WRITTEN ) )
        {
            const MATH::TFloat32Vector4D& offset4 = roleLocals.GetTranslations()[ bone.translationSlot ];
            const TVector offset( offset4.x, offset4.y, offset4.z );
            const TVector model = bone.referencePosition +
                                  ( ROLETRANSLATION_SCALED == bone.translation ? ScaleRoleOffset( offset ) : m_axesInverse.Rotate( offset ) );
            if ( bone.parent < 0 )
                position = model;
            else
            if ( !m_needsPositions || bone.constantParent )
                position = ToVector( bone.parentInverse.TransformPoint( TTransform::TPoint( model.x, model.y, model.z ) ).ToPositionVector() );
            else
            {
                const MATH::TFloat32Vector4D& pp = modelTranslations[ bone.parent ];
                const MATH::TFloat32Vector4D& ps = modelScales[ bone.parent ];
                const TTransform parentModel( TTransform::TPositionVector( pp.x, pp.y, pp.z ), m_axesInverse * G[ bone.parent ], TVector( ps.x, ps.y, ps.z ) );
                position = ToVector( parentModel.InverseTransformPoint( TTransform::TPoint( model.x, model.y, model.z ) ).ToPositionVector() );
            }
            flags[ b ] = static_cast< UInt8 >( CPose::POSEFLAG_WRITTEN );
        }
        translations[ b ] = MATH::TFloat32Vector4D( position.x, position.y, position.z, 0.0f );
        scales[ b ] = MATH::TFloat32Vector4D( bone.local.scale.x, bone.local.scale.y, bone.local.scale.z, 0.0f );

        if ( m_needsPositions )
        {
            // model translations and scales for translated bones below driven ones
            if ( bone.parent < 0 )
            {
                modelTranslations[ b ] = translations[ b ];
                modelScales[ b ] = scales[ b ];
            }
            else
            {
                const MATH::TFloat32Vector4D& pp = modelTranslations[ bone.parent ];
                const MATH::TFloat32Vector4D& ps = modelScales[ bone.parent ];
                const TTransform parentModel( TTransform::TPositionVector( pp.x, pp.y, pp.z ), m_axesInverse * G[ bone.parent ], TVector( ps.x, ps.y, ps.z ) );
                const TVector p = ToVector( parentModel.TransformPoint( TTransform::TPoint( position.x, position.y, position.z ) ).ToPositionVector() );
                modelTranslations[ b ] = MATH::TFloat32Vector4D( p.x, p.y, p.z, 0.0f );
                modelScales[ b ] = MATH::TFloat32Vector4D( ps.x * bone.local.scale.x, ps.y * bone.local.scale.y, ps.z * bone.local.scale.z, 0.0f );
            }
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

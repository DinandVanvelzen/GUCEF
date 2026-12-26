/*
 *  AssetConverterLib: the muscle space clips of a scene as role space clips of gucefANIMATION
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#include "gucefANIMATION_CReferencePoseSolver.h"
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H ? */

#include "AssetConverterLib_CAssetMuscleClipBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetMuscleClipBuilder::FactsName = "humanoid";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ANIMATION::CMuscleSpaceDecoder::SCurve TCurve;
typedef ANIMATION::CMuscleSpaceDecoder::TFloat32Vector TNumberVector;

/** Times closer than this are the same time */
const Float32 TimeTolerance = 1.0e-5f;

/** The cosine of the angle within which a bone points along the direction of its role */
const Float32 AlongDirection = 0.99999f;

bool
IsFiniteNumber( Float32 value )
{
    return value == value && value < 1e30f && value > -1e30f;
}

/** The numbers of an array node; empty when there is no node */
void
ReadNumberArray( const CORE::CDataNode* node, TNumberVector& numbers )
{
    numbers.clear();
    if ( GUCEF_NULL == node )
        return;
    for ( CORE::CDataNode::const_iterator i = node->ConstBegin(); i != node->ConstEnd(); ++i )
        numbers.push_back( (*i)->GetValue().AsFloat32( 0.0f, true ) );
}

/** A curve of the facts; false when it has no name or its keys do not fit together */
bool
ReadCurve( const CORE::CDataNode& node, TCurve& curve )
{
    curve = TCurve();
    curve.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    ReadNumberArray( node.FindChild( "times" ), curve.times );
    ReadNumberArray( node.FindChild( "values" ), curve.values );
    ReadNumberArray( node.FindChild( "inSlopes" ), curve.inSlopes );
    ReadNumberArray( node.FindChild( "outSlopes" ), curve.outSlopes );
    const size_t keys = curve.times.size();
    if ( curve.name.IsNULLOrEmpty() || 0 == keys || curve.values.size() != keys || curve.inSlopes.size() != keys || curve.outSlopes.size() != keys )
        return false;
    for ( size_t k=0; k<keys; ++k )
        if ( !IsFiniteNumber( curve.times[ k ] ) || !IsFiniteNumber( curve.values[ k ] ) || ( k > 0 && curve.times[ k ] <= curve.times[ k-1 ] ) )
            return false;
    TNumberVector stepped;
    ReadNumberArray( node.FindChild( "stepped" ), stepped );
    if ( !stepped.empty() )
    {
        curve.stepped.assign( keys, 0 );
        for ( size_t i=0; i<stepped.size(); ++i )
            if ( stepped[ i ] >= 0.0f && stepped[ i ] < (Float32) keys )
                curve.stepped[ (size_t) stepped[ i ] ] = 1;
    }
    return true;
}

/** The value and slope of a curve at a time, and whether the value holds from there to the next key */
void
SampleCurve( const TCurve& curve, Float32 time, Float32& value, Float32& slope, bool& held )
{
    const UInt32 count = curve.GetKeyCount();
    value = curve.Evaluate( time );
    slope = 0.0f;
    held = true;
    if ( time < curve.times[ 0 ] || time >= curve.times[ count-1 ] )
        return;
    UInt32 low = 0;
    while ( low + 2 < count && curve.times[ low+1 ] <= time )
        ++low;
    const Float32 span = curve.times[ low+1 ] - curve.times[ low ];
    const Float32 outSlope = curve.outSlopes[ low ];
    const Float32 inSlope = curve.inSlopes[ low+1 ];
    if ( span <= 0.0f || curve.IsStepped( low ) || !IsFiniteNumber( outSlope ) || !IsFiniteNumber( inSlope ) )
        return;
    const Float32 s = ( time - curve.times[ low ] ) / span;
    const Float32 s2 = s * s;
    slope = ( 6.0f * s2 - 6.0f * s ) / span * ( curve.values[ low ] - curve.values[ low+1 ] ) +
            ( 3.0f * s2 - 4.0f * s + 1.0f ) * outSlope + ( 3.0f * s2 - 2.0f * s ) * inSlope;
    held = false;
}

void
PushKey( TCurve& curve, Float32 time, Float32 value, Float32 inSlope, Float32 outSlope, bool held )
{
    curve.times.push_back( time );
    curve.values.push_back( value );
    curve.inSlopes.push_back( inSlope );
    curve.outSlopes.push_back( outSlope );
    curve.stepped.push_back( held ? 1 : 0 );
}

/** The key of the curve at a time, -1 when there is none */
Int32
FindKey( const TCurve& curve, Float32 time )
{
    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
        if ( curve.times[ k ] > time - TimeTolerance && curve.times[ k ] < time + TimeTolerance )
            return (Int32) k;
    return -1;
}

void
CopyKey( const TCurve& source, UInt32 key, Float32 time, TCurve& result )
{
    PushKey( result, time, source.values[ key ], source.inSlopes[ key ], source.outSlopes[ key ], source.IsStepped( key ) );
}

/** Three finite numbers of a member; false, leaving 'numbers' unchanged, for anything else */
bool
ReadNumbers( const CORE::CDataNode& node, const char* name, Float32* numbers, UInt32 count )
{GUCEF_TRACE;

    TNumberVector read;
    ReadNumberArray( node.FindChild( name ), read );
    if ( read.size() != count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( !IsFiniteNumber( read[ i ] ) )
            return false;
    for ( UInt32 i=0; i<count; ++i )
        numbers[ i ] = read[ i ];
    return true;
}

/** The role a bone entry of an avatar states, or else the hint of the scene for the bone */
CORE::CString
RoleOfBone( const CORE::CDataNode& bone, const CORE::CDataNode* roleHints )
{GUCEF_TRACE;

    const CORE::CString role = bone.GetAttributeValueOrChildValueByName( "role" ).AsString();
    if ( !role.IsNULLOrEmpty() || GUCEF_NULL == roleHints )
        return role;
    return roleHints->GetAttributeValueOrChildValueByName( bone.GetAttributeValueOrChildValueByName( "bone" ).AsString() ).AsString();
}

/** The pose of an avatar as a skeleton in the right-handed space whose X axis is mirrored against the source */
bool
ReadAvatarSkeleton( const CORE::CDataNode& entries, ANIMATION::CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    typedef GUCEF::map< CORE::CString, UInt32 > TNameMap;
    TNameMap indices;
    UInt32 count = 0;
    for ( CORE::CDataNode::const_iterator e = entries.ConstBegin(); e != entries.ConstEnd(); ++e, ++count )
        if ( !indices.insert( TNameMap::value_type( (*e)->GetAttributeValueOrChildValueByName( "name" ).AsString(), count ) ).second )
            return false;
    ANIMATION::CSkeletonDefinitionBuilder builder;
    builder.SetId( "avatar" );
    for ( CORE::CDataNode::const_iterator e = entries.ConstBegin(); e != entries.ConstEnd(); ++e )
    {
        Float32 position[ 3 ];
        Float32 rotation[ 4 ];
        Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
        if ( !ReadNumbers( *(*e), "position", position, 3 ) || !ReadNumbers( *(*e), "rotation", rotation, 4 ) )
            return false;
        ReadNumbers( *(*e), "scale", scale, 3 );
        MATH::TFloat32Transform3D local;
        local.position = MATH::TFloat32Vector3D( -position[ 0 ], position[ 1 ], position[ 2 ] );
        local.rotation = MATH::TFloat32Quaternion::FromXYZW( rotation[ 0 ], -rotation[ 1 ], -rotation[ 2 ], rotation[ 3 ] );
        local.scale = MATH::TFloat32Vector3D( scale[ 0 ], scale[ 1 ], scale[ 2 ] );
        TNameMap::const_iterator parent = indices.find( (*e)->GetAttributeValueOrChildValueByName( "parent" ).AsString() );
        builder.AddBone( (*e)->GetAttributeValueOrChildValueByName( "name" ).AsString(), parent != indices.end() ? (Int32) (*parent).second : -1, local );
    }
    return builder.Build( skeleton );
}

/** Whether the curve of a name turns a muscle or places the body */
bool
IsPoseCurve( const ANIMATION::CMuscleTable& table, const CORE::CString& name )
{
    if ( table.FindMuscle( name ) >= 0 )
        return true;
    static const char* const components[] = { ".x", ".y", ".z", ".w" };
    for ( UInt32 i=0; i<4; ++i )
        if ( ( i < 3 && name == table.GetRootPositionCurve() + components[ i ] ) || name == table.GetRootRotationCurve() + components[ i ] )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CDataNode*
CAssetMuscleClipBuilder::FindClips( const CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* humanoid = scene.m_rig.FindChild( FactsName );
    return GUCEF_NULL != humanoid ? humanoid->FindChild( "clips" ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::HasClips( const CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* clips = FindClips( scene );
    return GUCEF_NULL != clips && clips->HasChildren();
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::CutCurve( const ANIMATION::CMuscleSpaceDecoder::SCurve& curve  ,
                                   Float32 begin                                        ,
                                   Float32 end                                          ,
                                   ANIMATION::CMuscleSpaceDecoder::SCurve& result       )
{GUCEF_TRACE;

    const UInt32 count = curve.GetKeyCount();
    if ( 0 == count || curve.inSlopes.size() < count || curve.outSlopes.size() < count || !( end - begin > TimeTolerance ) )
        return false;

    TCurve cut;
    cut.name = curve.name;
    Float32 value = 0.0f;
    Float32 slope = 0.0f;
    bool held = false;
    const Int32 first = FindKey( curve, begin );
    if ( first >= 0 )
    {
        CopyKey( curve, (UInt32) first, 0.0f, cut );
    }
    else
    {
        SampleCurve( curve, begin, value, slope, held );
        PushKey( cut, 0.0f, value, slope, slope, held );
    }
    for ( UInt32 k=0; k<count; ++k )
        if ( curve.times[ k ] >= begin + TimeTolerance && curve.times[ k ] <= end - TimeTolerance )
            CopyKey( curve, k, curve.times[ k ] - begin, cut );
    const Int32 last = FindKey( curve, end );
    if ( last >= 0 )
    {
        CopyKey( curve, (UInt32) last, end - begin, cut );
    }
    else
    {
        if ( end > curve.times[ count-1 ] )
        {
            // the value of the last key holds to the end
            cut.stepped.back() = 1;
        }
        SampleCurve( curve, end, value, slope, held );
        PushKey( cut, end - begin, value, slope, slope, false );
    }
    result = cut;
    return true;
}

/*-------------------------------------------------------------------------*/

CAssetMuscleClipBuilder::CAssetMuscleClipBuilder( void )
    : m_decoder()
    , m_profile()
    , m_avatarLimits( 0 )
    , m_hasAvatar( false )
    , m_hasAvatarPose( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::Bind( const CAssetScene& scene                         ,
                               const ANIMATION::CRigProfileRegistry& profiles   ,
                               CORE::CString& reason                            )
{GUCEF_TRACE;

    m_avatarLimits = 0;
    m_hasAvatar = false;
    m_hasAvatarPose = false;
    m_profile = ANIMATION::TRigProfilePtr();

    ANIMATION::CMuscleTable table;
    if ( !ANIMATION::CMuscleTable::CreateBuiltIn( ANIMATION::CMuscleTable::HumanoidId, table ) )
    {
        reason = "the humanoid muscle table is not available";
        return false;
    }
    ANIMATION::TRigProfilePtr profile;
    if ( !profiles.TryGetProfile( table.GetProfileId(), profile ) )
    {
        reason = "the rig profile \"" + table.GetProfileId() + "\" of the muscle table is not registered";
        return false;
    }
    if ( !m_decoder.Bind( table, *profile ) )
    {
        reason = "the muscle table does not fit the rig profile \"" + table.GetProfileId() + "\"";
        return false;
    }
    m_profile = profile;

    const CORE::CDataNode* humanoid = scene.m_rig.FindChild( FactsName );
    const CORE::CDataNode* avatar = GUCEF_NULL != humanoid ? humanoid->FindChild( "avatar" ) : GUCEF_NULL;
    if ( GUCEF_NULL == avatar )
        return true;
    m_hasAvatar = true;
    const CORE::CDataNode* bones = avatar->FindChild( "bones" );
    if ( GUCEF_NULL == bones )
        return true;
    const CORE::CDataNode* roleHints = scene.m_rig.FindChild( "roles" );
    m_hasAvatarPose = BindAvatarPose( *avatar, roleHints, profiles );
    for ( CORE::CDataNode::const_iterator b = bones->ConstBegin(); b != bones->ConstEnd(); ++b )
    {
        const CORE::CDataNode& bone = *(*b);
        const CORE::CDataNode* limit = bone.FindChild( "limit" );
        if ( GUCEF_NULL == limit )
            continue;
        const CORE::CString role = RoleOfBone( bone, roleHints );
        TNumberVector minimum, maximum, center;
        ReadNumberArray( limit->FindChild( "min" ), minimum );
        ReadNumberArray( limit->FindChild( "max" ), maximum );
        ReadNumberArray( limit->FindChild( "center" ), center );
        if ( role.IsNULLOrEmpty() || minimum.size() < 3 || maximum.size() < 3 )
            continue;
        for ( UInt32 m=0; m<m_decoder.GetTable().GetMuscleCount(); ++m )
        {
            const ANIMATION::CMuscleTable::SMuscle& muscle = m_decoder.GetTable().GetMuscle( m );
            if ( muscle.role != role || muscle.dof > 2 )
                continue;
            const Float32 low = minimum[ muscle.dof ];
            const Float32 high = maximum[ muscle.dof ];
            const Float32 middle = center.size() > muscle.dof ? center[ muscle.dof ] : 0.0f;
            if ( !IsFiniteNumber( low ) || !IsFiniteNumber( high ) || !IsFiniteNumber( middle ) || low > high )
                continue;
            if ( m_decoder.SetLimits( m, low, high, middle ) )
                ++m_avatarLimits;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::BindAvatarPose( const CORE::CDataNode& avatar                   ,
                                         const CORE::CDataNode* roleHints                ,
                                         const ANIMATION::CRigProfileRegistry& profiles  )
{GUCEF_TRACE;

    const CORE::CDataNode* entries = avatar.FindChild( "skeleton" );
    const CORE::CDataNode* bones = avatar.FindChild( "bones" );
    ANIMATION::CSkeletonDefinition skeleton;
    if ( GUCEF_NULL == entries || GUCEF_NULL == bones || !entries->HasChildren() || !ReadAvatarSkeleton( *entries, skeleton ) )
        return false;

    ANIMATION::CRigMapping mapping;
    ANIMATION::CRigMapping::SBinding& binding = mapping.GetOrAddBinding( m_profile->id );
    binding.partial = true;
    for ( CORE::CDataNode::const_iterator b = bones->ConstBegin(); b != bones->ConstEnd(); ++b )
    {
        const CORE::CString bone = (*b)->GetAttributeValueOrChildValueByName( "bone" ).AsString();
        const CORE::CString role = RoleOfBone( *(*b), roleHints );
        if ( m_profile->FindRole( role ) >= 0 && skeleton.FindBone( bone ) >= 0 )
            binding.roles[ role ] = bone;
    }
    ANIMATION::CReferencePoseSolver::SAxes axes;
    if ( binding.roles.empty() || !ANIMATION::CReferencePoseSolver().Solve( skeleton, profiles, axes, mapping ) )
        return false;
    ANIMATION::CReferencePoseSolver::TTransformVector bind;
    ANIMATION::CReferencePoseSolver::TTransformVector model;
    ANIMATION::CReferencePoseSolver::GetReferenceModelPose( skeleton, ANIMATION::CRigMapping::TCorrectionMap(), bind );
    ANIMATION::CReferencePoseSolver::GetReferenceModelPose( skeleton, mapping.referenceCorrections, model );

    // roles come parent-first: a role without a bone keeps the turn of the role above it
    const UInt32 roleCount = m_profile->GetRoleCount();
    ANIMATION::CMuscleBodyModel::TReferenceVector reference( roleCount );
    GUCEF::vector< Int32 > boneOfRole( roleCount, -1 );
    const ANIMATION::CRigMapping::TRoleToBoneMap& roles = mapping.bindings[ 0 ].roles;
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const ANIMATION::CRigRole& role = m_profile->GetRole( r );
        const Int32 above = role.parent.IsNULLOrEmpty() ? -1 : m_profile->FindRole( role.parent );
        ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator mapped = roles.find( role.id );
        if ( mapped == roles.end() )
        {
            if ( above >= 0 )
                reference[ r ].SetAlignment( reference[ above ].GetAlignment() );
            continue;
        }
        const UInt32 bone = (UInt32) skeleton.FindBone( (*mapped).second );
        boneOfRole[ r ] = (Int32) bone;
        reference[ r ].SetIsKnown( true );
        reference[ r ].SetPosition( MATH::TFloat32Vector3D( bind[ bone ].position.x, bind[ bone ].position.y, bind[ bone ].position.z ) );
        reference[ r ].SetAlignment( ( model[ bone ].rotation * bind[ bone ].rotation.Inverse() ).Normalized() );
        reference[ r ].SetIsAimed( mapping.referenceCorrections.find( (*mapped).second ) != mapping.referenceCorrections.end() );

        // a bone that needs no turn of its own has no correction, yet the bone above it points along its role
        for ( Int32 a = above; a >= 0; a = m_profile->GetRole( (UInt32) a ).parent.IsNULLOrEmpty() ? -1 : m_profile->FindRole( m_profile->GetRole( (UInt32) a ).parent ) )
        {
            if ( boneOfRole[ a ] < 0 )
                continue;
            const MATH::TFloat32Vector3D& from = model[ boneOfRole[ a ] ].position;
            const MATH::TFloat32Vector3D& to = model[ bone ].position;
            const MATH::TFloat32Vector3D pointing( to.x - from.x, to.y - from.y, to.z - from.z );
            const MATH::TFloat32Vector3D& direction = m_profile->GetRole( (UInt32) a ).direction;
            if ( pointing.Dot( direction ) > AlongDirection * pointing.GetLength() * direction.GetLength() )
                reference[ a ].SetIsAimed( true );
            break;
        }
    }
    return m_decoder.SetReferencePose( reference );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::HasAvatarPose( void ) const
{GUCEF_TRACE;

    return m_hasAvatarPose;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::HasAvatar( void ) const
{GUCEF_TRACE;

    return m_hasAvatar;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMuscleClipBuilder::GetAvatarLimitCount( void ) const
{GUCEF_TRACE;

    return m_avatarLimits;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CRigProfile*
CAssetMuscleClipBuilder::GetProfile( void ) const
{GUCEF_TRACE;

    return m_profile.IsNULL() ? GUCEF_NULL : m_profile.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CAssetMuscleClipBuilder::GetRootPlace( void ) const
{GUCEF_TRACE;

    MATH::TFloat32Vector3D place = m_decoder.GetTable().GetReferenceRootPosition();
    if ( m_decoder.GetTable().GetMirrorX() )
        place.x = -place.x;
    return place;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::Build( const CORE::CDataNode& entry                        ,
                                const CORE::CString& name                           ,
                                Float32 minimumSampleRate                           ,
                                ANIMATION::CAnimationClip& clip                     ,
                                CORE::CString::StringVector* scalarCurves           ,
                                CORE::CString& reason                               ) const
{GUCEF_TRACE;

    clip.Clear();
    if ( !m_decoder.IsBound() )
    {
        reason = "the muscle decoder is not prepared";
        return false;
    }
    ANIMATION::CMuscleSpaceDecoder::TCurveVector curves;
    const CORE::CDataNode* list = entry.FindChild( "curves" );
    bool pose = false;
    Float32 lastTime = 0.0f;
    if ( GUCEF_NULL != list )
    {
        for ( CORE::CDataNode::const_iterator c = list->ConstBegin(); c != list->ConstEnd(); ++c )
        {
            TCurve curve;
            if ( !ReadCurve( *(*c), curve ) )
                continue;
            pose = pose || IsPoseCurve( m_decoder.GetTable(), curve.name );
            if ( curve.times.back() > lastTime )
                lastTime = curve.times.back();
            curves.push_back( curve );
        }
    }
    if ( !pose )
    {
        reason = "it has no curve of a muscle or of the body";
        return false;
    }

    const Float32 start = entry.GetAttributeValueOrChildValueByName( "start" ).AsFloat32( 0.0f, true );
    const Float32 stop = entry.GetAttributeValueOrChildValueByName( "stop" ).AsFloat32( 0.0f, true );
    const bool ranged = stop - start > TimeTolerance;
    const Float32 begin = ranged ? start : 0.0f;
    const Float32 end = ranged ? stop : lastTime;
    if ( end - begin > TimeTolerance )
    {
        for ( size_t c=0; c<curves.size(); ++c )
        {
            TCurve cut;
            if ( !CutCurve( curves[ c ], begin, end, cut ) )
            {
                reason = "the curve \"" + curves[ c ].name + "\" cannot be restricted to the time of the clip";
                return false;
            }
            curves[ c ] = cut;
        }
    }

    Float32 rate = entry.GetAttributeValueOrChildValueByName( "sampleRate" ).AsFloat32( 0.0f, true );
    if ( rate < minimumSampleRate )
        rate = minimumSampleRate;
    if ( !m_decoder.DecodeClip( curves, name, rate, clip, scalarCurves ) )
    {
        clip.Clear();
        reason = "its curves cannot be decoded";
        return false;
    }
    clip.GetInfo().loop = entry.GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true );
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

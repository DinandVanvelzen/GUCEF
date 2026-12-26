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

#ifndef GUCEF_ANIMATION_CMUSCLETABLE_H
#include "gucefANIMATION_CMuscleTable.h"
#define GUCEF_ANIMATION_CMUSCLETABLE_H
#endif /* GUCEF_ANIMATION_CMUSCLETABLE_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#include "gucefANIMATION_CMuscleBodyModel.h"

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
typedef MATH::TFloat32Quaternion TQuaternion;

/** Heights and lengths below this are none */
const Float32 MinimumLength = 1.0e-6f;

const char* const CornerRoles[ 4 ] = { "LeftUpperLeg", "RightUpperLeg", "LeftUpperArm", "RightUpperArm" };

/** The turn of the axes +X, +Y and +Z to three perpendicular unit vectors */
TQuaternion
FromAxes( const TVector& x, const TVector& y )
{GUCEF_TRACE;

    const TQuaternion first = CProceduralSetup::FromTo( TVector( 0.0f, 1.0f, 0.0f ), y );
    const TVector turned = first.Rotate( TVector( 1.0f, 0.0f, 0.0f ) );
    const Float32 angle = atan2f( turned.Cross( x ).Dot( y ), turned.Dot( x ) );
    const TVector axis = y * sinf( 0.5f * angle );
    return ( TQuaternion::FromXYZW( axis.x, axis.y, axis.z, cosf( 0.5f * angle ) ) * first ).Normalized();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMuscleBodyModel::CPart::CPart( void )
    : m_role( 0 )
    , m_parent( -1 )
    , m_massPart( -1 )
    , m_mass( 0.0f )
    , m_position()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMuscleBodyModel::CMuscleBodyModel( void )
    : m_parts()
    , m_reference()
    , m_centerHeight( 1.0f )
    , m_orientation()
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        m_corners[ c ] = -1;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::Bind( const CMuscleTable& table, const CRigProfile& profile )
{GUCEF_TRACE;

    *this = CMuscleBodyModel();
    const UInt32 roleCount = profile.GetRoleCount();
    m_reference.assign( roleCount, CMuscleReferenceRole() );
    const CMuscleTable::TBodyPartVector& source = table.GetBodyParts();
    if ( source.empty() )
        return true;

    // the parts in the order of the roles, which is parent-first
    GUCEF::vector< Int32 > sourceOfRole( roleCount, -1 );
    GUCEF::vector< Int32 > partOfRole( roleCount, -1 );
    bool valid = source.size() <= MaxParts;
    for ( size_t s=0; s<source.size() && valid; ++s )
    {
        const Int32 role = profile.FindRole( source[ s ].GetRole() );
        valid = role >= 0 && sourceOfRole[ role ] < 0 && source[ s ].GetMass() >= 0.0f;
        if ( valid )
            sourceOfRole[ role ] = (Int32) s;
    }
    TPartVector parts;
    for ( UInt32 r=0; r<roleCount && valid; ++r )
    {
        if ( sourceOfRole[ r ] < 0 )
            continue;
        const CMuscleBodyPart& from = source[ sourceOfRole[ r ] ];
        CPart part;
        part.SetRole( r );
        part.SetMass( from.GetMass() );
        part.SetPosition( from.GetPosition() );
        const Int32 parentRole = profile.FindRole( profile.GetRole( r ).parent );
        part.SetParent( parentRole >= 0 ? partOfRole[ parentRole ] : -1 );
        valid = parts.empty() ? profile.GetRole( r ).id == profile.rootRole : part.GetParent() >= 0;
        partOfRole[ r ] = (Int32) parts.size();
        parts.push_back( part );
    }
    for ( size_t p=0; p<parts.size() && valid; ++p )
    {
        const CMuscleBodyPart& from = source[ sourceOfRole[ parts[ p ].GetRole() ] ];
        if ( !from.GetMassRole().IsNULLOrEmpty() )
        {
            const Int32 role = profile.FindRole( from.GetMassRole() );
            valid = role >= 0 && partOfRole[ role ] >= 0;
            if ( valid )
                parts[ p ].SetMassPart( partOfRole[ role ] );
        }
        CMuscleReferenceRole& reference = m_reference[ parts[ p ].GetRole() ];
        reference.SetIsKnown( true );
        reference.SetPosition( from.GetPosition() );
        const Int32 aim = from.GetAimRole().IsNULLOrEmpty() ? -1 : profile.FindRole( from.GetAimRole() );
        if ( aim >= 0 && sourceOfRole[ aim ] >= 0 )
        {
            const TVector pointing = source[ sourceOfRole[ aim ] ].GetPosition() - from.GetPosition();
            const TVector direction = profile.GetRole( parts[ p ].GetRole() ).direction;
            reference.SetIsAimed( pointing.GetLength() > MinimumLength && direction.GetLength() > MinimumLength );
            if ( reference.IsAimed() )
                reference.SetAlignment( CProceduralSetup::FromTo( pointing.Normalized(), direction.Normalized() ) );
        }
        else
        {
            valid = valid && from.GetAimRole().IsNULLOrEmpty();
        }
    }
    if ( valid )
    {
        // a role whose bone is not aimed keeps its place on the bone above it
        for ( UInt32 r=0; r<roleCount; ++r )
        {
            const Int32 parentRole = profile.FindRole( profile.GetRole( r ).parent );
            if ( !m_reference[ r ].IsAimed() && parentRole >= 0 )
                m_reference[ r ].SetAlignment( m_reference[ parentRole ].GetAlignment() );
        }
        m_parts = parts;
        for ( UInt32 c=0; c<4; ++c )
        {
            const Int32 role = profile.FindRole( CornerRoles[ c ] );
            m_corners[ c ] = role >= 0 ? partOfRole[ role ] : -1;
        }
        if ( Measure() )
            return true;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleBodyModel: The body parts of the muscle table \"" << table.GetId() << "\" do not form a body of the profile \"" << profile.id << "\"" );
    *this = CMuscleBodyModel();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::HasParts( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return !m_parts.empty();
}

/*-------------------------------------------------------------------------*/

const CMuscleBodyModel::TReferenceVector&
CMuscleBodyModel::GetReferencePose( void ) const
{GUCEF_TRACE;

    return m_reference;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::SetReferencePose( const TReferenceVector& reference )
{GUCEF_TRACE;

    if ( m_parts.empty() || reference.size() != m_reference.size() || !reference[ m_parts[ 0 ].GetRole() ].IsKnown() )
        return false;
    CMuscleBodyModel changed( *this );
    changed.m_reference = reference;
    for ( size_t p=0; p<changed.m_parts.size(); ++p )
    {
        CPart& part = changed.m_parts[ p ];
        const CMuscleReferenceRole& role = reference[ part.GetRole() ];
        part.SetPosition( role.IsKnown() || part.GetParent() < 0 ? role.GetPosition() : changed.m_parts[ part.GetParent() ].GetPosition() );
    }
    if ( !changed.Measure() )
        return false;
    *this = changed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMuscleBodyModel::Solve( const TQuaternion* roleRotations, CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // role space rotates against the reference pose of the profile, the alignment leads there from the pose of the avatar
    TQuaternion role[ MaxParts ];
    for ( size_t p=0; p<m_parts.size(); ++p )
    {
        const CPart& part = m_parts[ p ];
        if ( part.GetParent() < 0 )
        {
            pose.SetPosition( p, part.GetPosition() );
            role[ p ] = TQuaternion::Identity();
        }
        else
        {
            pose.SetPosition( p, pose.GetPosition( part.GetParent() ) + pose.GetRotation( part.GetParent() ).Rotate( part.GetPosition() - m_parts[ part.GetParent() ].GetPosition() ) );
            role[ p ] = ( role[ part.GetParent() ] * roleRotations[ part.GetRole() ] ).Normalized();
        }
        pose.SetRotation( p, ( role[ p ] * m_reference[ part.GetRole() ].GetAlignment() ).Normalized() );
    }
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CMuscleBodyModel::FindCenter( const CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVector sum( 0.0f, 0.0f, 0.0f );
    Float32 mass = 0.0f;
    for ( size_t p=0; p<m_parts.size(); ++p )
    {
        const CPart& part = m_parts[ p ];
        const TVector place = part.GetMassPart() < 0 ? pose.GetPosition( p ) : ( pose.GetPosition( p ) + pose.GetPosition( part.GetMassPart() ) ) * 0.5f;
        sum = sum + place * part.GetMass();
        mass += part.GetMass();
    }
    return mass > 0.0f ? sum * ( 1.0f / mass ) : sum;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CMuscleBodyModel::FindOrientation( const CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_corners[ 0 ] < 0 || m_corners[ 1 ] < 0 || m_corners[ 2 ] < 0 || m_corners[ 3 ] < 0 )
        return TQuaternion::Identity();
    const TVector& leftHip = pose.GetPosition( m_corners[ 0 ] );
    const TVector& rightHip = pose.GetPosition( m_corners[ 1 ] );
    const TVector& leftShoulder = pose.GetPosition( m_corners[ 2 ] );
    const TVector& rightShoulder = pose.GetPosition( m_corners[ 3 ] );
    TVector up = ( leftShoulder + rightShoulder ) - ( leftHip + rightHip );
    TVector left = ( leftHip - rightHip ) + ( leftShoulder - rightShoulder );
    if ( up.GetLength() < MinimumLength )
        return TQuaternion::Identity();
    up = up.Normalized();
    left = left - up * left.Dot( up );
    if ( left.GetLength() < MinimumLength )
        return TQuaternion::Identity();
    return FromAxes( left.Normalized(), up );
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::Measure( void )
{GUCEF_TRACE;

    CPartPose pose;
    Float32 mass = 0.0f;
    for ( size_t p=0; p<m_parts.size(); ++p )
    {
        pose.SetPosition( p, m_parts[ p ].GetPosition() );
        mass += m_parts[ p ].GetMass();
    }
    m_centerHeight = FindCenter( pose ).y;
    m_orientation = FindOrientation( pose );
    return mass > 0.0f && m_centerHeight > MinimumLength && m_parts[ 0 ].GetPosition().y > MinimumLength;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::FindHips( const TVector& bodyPosition       ,
                            const TQuaternion& bodyRotation   ,
                            const TQuaternion* roleRotations  ,
                            UInt32 roleCount                  ,
                            TVector& hipsOffset               ,
                            TQuaternion& hipsRotation         ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_parts.empty() || GUCEF_NULL == roleRotations || roleCount != m_reference.size() )
        return false;
    CPartPose pose;
    Solve( roleRotations, pose );
    const TQuaternion turned = FindOrientation( pose ) * m_orientation.Inverse();
    hipsRotation = ( bodyRotation * turned.Inverse() ).Normalized();
    const TVector& reference = m_parts[ 0 ].GetPosition();
    const TVector hips = bodyPosition * m_centerHeight - hipsRotation.Rotate( FindCenter( pose ) - reference );
    hipsOffset = ( hips - reference ) * ( 1.0f / reference.y );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleBodyModel::FindFootOffset( UInt32 footRole                   ,
                                  const TVector& goal               ,
                                  const TVector& bodyPosition       ,
                                  const TQuaternion& bodyRotation   ,
                                  const TQuaternion* roleRotations  ,
                                  UInt32 roleCount                  ,
                                  TVector& footOffset               ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_parts.empty() || GUCEF_NULL == roleRotations || roleCount != m_reference.size() )
        return false;
    for ( size_t p=0; p<m_parts.size(); ++p )
    {
        if ( m_parts[ p ].GetRole() != footRole )
            continue;
        CPartPose pose;
        Solve( roleRotations, pose );
        const TQuaternion turned = FindOrientation( pose ) * m_orientation.Inverse();
        const TQuaternion foot = bodyRotation * turned.Inverse() * pose.GetRotation( p );
        const TVector sole = ( bodyPosition + bodyRotation.Rotate( goal ) ) * m_centerHeight;
        const TVector joint = sole + foot.Rotate( TVector( 0.0f, m_parts[ p ].GetPosition().y, 0.0f ) );
        const TVector& reference = m_parts[ 0 ].GetPosition();
        footOffset = ( joint - reference ) * ( 1.0f / reference.y );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

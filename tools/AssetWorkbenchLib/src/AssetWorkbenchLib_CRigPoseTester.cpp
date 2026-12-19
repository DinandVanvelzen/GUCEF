/*
 *  AssetWorkbenchLib: the test strip of the rig: bend, twist and stretch of a joint or a chain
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

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#include "AssetWorkbenchLib_CRigPoseTester.h"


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

typedef MATH::CTTransform3D< Float32 > TJointTransform;
typedef GUCEF::vector< GUCEF::vector< UInt32 > > TChildren;

/** The children of every joint of the skeleton */
void
GetChildren( const ANIMATION::CSkeletonDefinition& skeleton, TChildren& children )
{
    children.assign( skeleton.GetBoneCount(), GUCEF::vector< UInt32 >() );
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        if ( parent >= 0 && (UInt32) parent < children.size() )
            children[ (size_t) parent ].push_back( b );
    }
}

/** The length of the longest chain below a joint, in joints */
UInt32
GetDepth( const TChildren& children, UInt32 joint )
{
    UInt32 depth = 0;
    for ( size_t c=0; c<children[ joint ].size(); ++c )
    {
        const UInt32 below = 1 + GetDepth( children, children[ joint ][ c ] );
        depth = below > depth ? below : depth;
    }
    return depth;
}

/** The child of a joint with the longest chain below it, -1 for a leaf */
Int32
GetMainChild( const TChildren& children, UInt32 joint )
{
    Int32 best = -1;
    UInt32 depth = 0;
    for ( size_t c=0; c<children[ joint ].size(); ++c )
    {
        const UInt32 below = 1 + GetDepth( children, children[ joint ][ c ] );
        if ( below > depth )
        {
            depth = below;
            best = (Int32) children[ joint ][ c ];
        }
    }
    return best;
}

/** A turn of an angle in degrees about an axis of any length but zero */
MATH::CTQuaternion< Float32 >
MakeTurn( Float32 degrees, const MATH::CTVector3D< Float32 >& axis )
{
    MATH::CTDirectionVector3D< Float32 > direction;
    if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( axis, direction ) )
        return MATH::CTQuaternion< Float32 >();
    return MATH::CTQuaternion< Float32 >::FromAxisAngle( direction, MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( degrees ) ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigPoseTester::SSettings::SSettings( void )
    : wholeChain( true )
    , bendDegrees( 0.0f )
    , twistDegrees( 0.0f )
    , stretch( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigPoseTester::SSettings::Clamp( void )
{GUCEF_TRACE;

    bendDegrees = bendDegrees > 90.0f ? 90.0f : ( bendDegrees < -90.0f ? -90.0f : bendDegrees );
    twistDegrees = twistDegrees > 90.0f ? 90.0f : ( twistDegrees < -90.0f ? -90.0f : twistDegrees );
    stretch = stretch > 2.0f ? 2.0f : ( stretch > 0.5f ? stretch : 0.5f );
}

/*-------------------------------------------------------------------------*/

bool
CRigPoseTester::SSettings::IsRest( void ) const
{GUCEF_TRACE;

    return 0.0f == bendDegrees && 0.0f == twistDegrees && stretch > 0.9999f && stretch < 1.0001f;
}

/*-------------------------------------------------------------------------*/

CRigPoseTester::CRigPoseTester( void )
    : m_settings()
    , m_joint()
    , m_bones()
    , m_moved()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigPoseTester::Reset( CIStageModel* model )
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr skeleton = GUCEF_NULL != model ? model->GetSkeletonDefinition() : ANIMATION::TSkeletonDefinitionPtr();
    if ( !skeleton.IsNULL() )
    {
        for ( size_t i=0; i<m_moved.size(); ++i )
        {
            const Int32 joint = skeleton->FindBone( m_moved[ i ] );
            if ( joint < 0 )
                continue;
            TJointTransform rest;
            if ( model->GetJointTransform( (UInt32) joint, STAGEJOINTSPACE_BIND_LOCAL, rest ) )
                model->SetJointTransform( (UInt32) joint, STAGEJOINTSPACE_POSED_LOCAL, rest );
            // a joint handed back says nothing of itself: the mesh is skinned again
            model->SetJointPosedByHand( (UInt32) joint, false );
        }
    }
    m_moved.clear();
    m_bones.clear();
    m_settings.bendDegrees = 0.0f;
    m_settings.twistDegrees = 0.0f;
    m_settings.stretch = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CRigPoseTester::Apply( CIStageModel& model, const CORE::CString& joint, const SSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    Reset( &model );
    SSettings wanted = settings;
    wanted.Clamp();
    m_settings = wanted;
    m_joint = joint;
    const ANIMATION::TSkeletonDefinitionPtr skeleton = model.GetSkeletonDefinition();
    const Int32 first = skeleton.IsNULL() || joint.IsNULLOrEmpty() ? -1 : skeleton->FindBone( joint );
    if ( first < 0 )
    {
        problem = joint.IsNULLOrEmpty() ? CORE::CString( "Select a joint to test" ) : "The skeleton has no joint " + joint;
        return false;
    }
    if ( wanted.IsRest() )
        return true;
    TChildren children;
    GetChildren( *skeleton, children );
    GUCEF::vector< UInt32 > chain;
    chain.push_back( (UInt32) first );
    for ( Int32 next = GetMainChild( children, chain.back() ); wanted.wholeChain && next >= 0; next = GetMainChild( children, chain.back() ) )
        chain.push_back( (UInt32) next );

    const Float32 bend = wanted.bendDegrees / (Float32) chain.size();
    const Float32 twist = wanted.twistDegrees / (Float32) chain.size();
    for ( size_t i=0; i<chain.size(); ++i )
    {
        const UInt32 current = chain[ i ];
        TJointTransform initial;
        TJointTransform initialModel;
        if ( !model.GetJointTransform( current, STAGEJOINTSPACE_BIND_LOCAL, initial ) || !model.GetJointTransform( current, STAGEJOINTSPACE_BIND_MODEL, initialModel ) )
            continue;
        // the axis of the bone, in its own space: towards the next joint of the chain, for the last one on from its parent
        MATH::CTVector3D< Float32 > axis;
        const Int32 next = i + 1 < chain.size() ? (Int32) chain[ i + 1 ] : GetMainChild( children, current );
        TJointTransform nextInitial;
        if ( next >= 0 && model.GetJointTransform( (UInt32) next, STAGEJOINTSPACE_BIND_LOCAL, nextInitial ) )
            axis = nextInitial.position;
        if ( axis.GetSquaredLength() < 1e-12f && skeleton->GetBone( current ).parent >= 0 )
            axis = initial.rotation.Inverse().Rotate( initial.position );
        if ( axis.GetSquaredLength() < 1e-12f )
            axis = MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f );
        axis = axis.Normalized();
        // the side axis: level, across the bone; a positive turn about it lifts the bone
        const MATH::CTQuaternion< Float32 >& rest = initialModel.rotation;
        const MATH::CTVector3D< Float32 > along = rest.Rotate( axis );
        MATH::CTVector3D< Float32 > side = along.Cross( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ) );
        if ( side.GetSquaredLength() < 0.01f )
            side = along.Cross( MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ) );
        side = side.Normalized();
        const MATH::CTVector3D< Float32 > localSide = rest.Inverse().Rotate( side );
        TJointTransform posed;
        model.GetJointTransform( current, STAGEJOINTSPACE_POSED_LOCAL, posed );
        model.SetJointPosedByHand( current, true );
        posed.rotation = initial.rotation * MakeTurn( bend, localSide ) * MakeTurn( twist, axis );
        model.SetJointTransform( current, STAGEJOINTSPACE_POSED_LOCAL, posed );
        const CORE::CString& name = skeleton->GetBone( current ).name;
        m_bones.push_back( name );
        m_moved.push_back( name );
        // the stretch moves the joints further along: the next of the chain, or the children of a joint on its own
        if ( wanted.stretch > 0.9999f && wanted.stretch < 1.0001f )
            continue;
        if ( i > 0 )
        {
            posed.position = initial.position * wanted.stretch;
            model.SetJointTransform( current, STAGEJOINTSPACE_POSED_LOCAL, posed );
        }
        if ( 1 == chain.size() || ( i + 1 == chain.size() && wanted.wholeChain ) )
        {
            for ( size_t c=0; c<children[ current ].size(); ++c )
            {
                const UInt32 child = children[ current ][ c ];
                TJointTransform childInitial;
                TJointTransform childPosed;
                if ( !model.GetJointTransform( child, STAGEJOINTSPACE_BIND_LOCAL, childInitial ) || !model.GetJointTransform( child, STAGEJOINTSPACE_POSED_LOCAL, childPosed ) )
                    continue;
                model.SetJointPosedByHand( child, true );
                childPosed.position = childInitial.position * wanted.stretch;
                model.SetJointTransform( child, STAGEJOINTSPACE_POSED_LOCAL, childPosed );
                m_moved.push_back( skeleton->GetBone( child ).name );
            }
        }
    }
    // bringing the transforms up to date must not take away the mark the model skins the mesh again by
    TJointTransform updated;
    model.GetJointTransform( (UInt32) first, STAGEJOINTSPACE_POSED_MODEL, updated );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigPoseTester::IsPosed( void ) const
{GUCEF_TRACE;

    return !m_moved.empty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigPoseTester::GetBones( void ) const
{GUCEF_TRACE;

    return m_bones;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigPoseTester::GetJoint( void ) const
{GUCEF_TRACE;

    return m_joint;
}

/*-------------------------------------------------------------------------*/

const CRigPoseTester::SSettings&
CRigPoseTester::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

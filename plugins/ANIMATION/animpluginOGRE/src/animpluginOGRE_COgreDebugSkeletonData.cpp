/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#include "OgreSkeleton.h"
#include "OgreBone.h"

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#include "animpluginOGRE_COgrePoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H ? */

#include "animpluginOGRE_COgreDebugSkeletonData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreDebugSkeletonData::COgreDebugSkeletonData( void )
    : m_modelPose()
    , m_joints()
    , m_valid()
    , m_segments()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreDebugSkeletonData::Resize( const ANIMATION::CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    if ( m_modelPose.GetBoneCount() != boneCount )
        m_modelPose.Reserve( boneCount );
    if ( (UInt32) m_joints.size() != boneCount )
    {
        m_joints.resize( boneCount );
        m_valid.resize( boneCount, false );
        m_segments.reserve( boneCount );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreDebugSkeletonData::BuildSegments( const ANIMATION::CSkeletonDefinition& skeleton ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    m_segments.clear();
    const UInt32 boneCount = skeleton.GetBoneCount();
    const Int32* parents = skeleton.GetParentArray();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        if ( parents[ i ] < 0 || !m_valid[ i ] || !m_valid[ (UInt32) parents[ i ] ] )
            continue;
        SSegment segment;
        segment.parentJoint = (UInt32) parents[ i ];
        segment.childJoint = i;
        m_segments.push_back( segment );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugSkeletonData::Update( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    if ( localPose.GetBoneCount() != boneCount )
        return false;
    Resize( skeleton );
    if ( !ANIMATION::CTransformHierarchySolver::LocalToModel( skeleton, localPose, m_modelPose ) )
        return false;
    const MATH::TFloat32Vector4D* translations = m_modelPose.GetTranslations();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        m_joints[ i ] = MATH::TFloat32Vector3D( translations[ i ].x, translations[ i ].y, translations[ i ].z );
        m_valid[ i ] = true;
    }
    BuildSegments( skeleton );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugSkeletonData::Update( const COgrePoseApplier& applier ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( !applier.IsBound() || applier.GetDefinition().IsNULL() )
        return false;
    const ANIMATION::CSkeletonDefinition& skeleton = *applier.GetDefinition();
    const UInt32 boneCount = skeleton.GetBoneCount();
    Resize( skeleton );
    // the derived transforms of children of moved bones are only brought up to date by an update of the hierarchy
    applier.GetSkeleton()->_updateTransforms();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        const Ogre::Bone* bone = applier.GetOgreBone( i );
        m_valid[ i ] = GUCEF_NULL != bone;
        m_joints[ i ] = GUCEF_NULL != bone ? ToMathVector( bone->_getDerivedPosition() ) : MATH::TFloat32Vector3D();
    }
    BuildSegments( skeleton );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugSkeletonData::GetJointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_joints.size();
}

/*-------------------------------------------------------------------------*/

const COgreDebugSkeletonData::TVectorVector&
COgreDebugSkeletonData::GetJointPositions( void ) const
{GUCEF_TRACE;

    return m_joints;
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugSkeletonData::IsJointValid( UInt32 joint ) const
{GUCEF_TRACE;

    return joint < (UInt32) m_valid.size() && m_valid[ joint ];
}

/*-------------------------------------------------------------------------*/

const COgreDebugSkeletonData::TSegmentVector&
COgreDebugSkeletonData::GetSegments( void ) const
{GUCEF_TRACE;

    return m_segments;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreBone.h"
#include "Animation/OgreSkeletonDef.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#include "animpluginOGRENEXT_COgreNextPoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H ? */

#include "animpluginOGRENEXT_COgreNextDebugSkeletonData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Brings the derived transforms of the bones of one skeleton instance up to date from their local transforms, level
 *  by level, as the scene manager does for all instances in its animation update: the bones hold derived transforms
 *  only after such an update
 */
static void
UpdateDerivedTransforms( Ogre::SkeletonInstance& instance )
{GUCEF_TRACE;

    const Ogre::SkeletonDef& definition = *instance.getDefinition();
    const Ogre::SkeletonDef::DepthLevelInfoVec& levels = definition.getDepthLevelInfo();
    const Ogre::TransformArray& transforms = instance._getTransformArray();
    const Ogre::ArrayMatrixAf4x3* reverseBind = definition.getReverseBindPose().get();
    for ( size_t level=0; level<transforms.size(); ++level )
    {
        const size_t bonesInLevel = levels[ level ].numBonesInLevel;
        Ogre::Bone::updateAllTransforms( transforms[ level ].mIndex + bonesInLevel, transforms[ level ], reverseBind, bonesInLevel );
        reverseBind += ( bonesInLevel - 1 + ARRAY_PACKED_REALS ) / ARRAY_PACKED_REALS;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextDebugSkeletonData::CSegment::CSegment( void )
    : m_parentJoint( 0 )
    , m_childJoint( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDebugSkeletonData::CSegment::CSegment( UInt32 parentJoint, UInt32 childJoint )
    : m_parentJoint( parentJoint )
    , m_childJoint( childJoint )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugSkeletonData::CSegment::GetParentJoint( void ) const
{GUCEF_TRACE;

    return m_parentJoint;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugSkeletonData::CSegment::GetChildJoint( void ) const
{GUCEF_TRACE;

    return m_childJoint;
}

/*-------------------------------------------------------------------------*/

COgreNextDebugSkeletonData::COgreNextDebugSkeletonData( void )
    : m_modelPose()
    , m_joints()
    , m_valid()
    , m_segments()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugSkeletonData::Resize( const ANIMATION::CSkeletonDefinition& skeleton )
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
COgreNextDebugSkeletonData::BuildSegments( const ANIMATION::CSkeletonDefinition& skeleton ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    m_segments.clear();
    const UInt32 boneCount = skeleton.GetBoneCount();
    const Int32* parents = skeleton.GetParentArray();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        if ( parents[ i ] < 0 || !m_valid[ i ] || !m_valid[ (UInt32) parents[ i ] ] )
            continue;
        m_segments.push_back( CSegment( (UInt32) parents[ i ], i ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugSkeletonData::Update( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT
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
COgreNextDebugSkeletonData::Update( const COgreNextPoseApplier& applier ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( !applier.IsBound() || applier.GetDefinition().IsNULL() )
        return false;
    const ANIMATION::CSkeletonDefinition& skeleton = *applier.GetDefinition();
    const UInt32 boneCount = skeleton.GetBoneCount();
    Resize( skeleton );

    UpdateDerivedTransforms( *applier.GetSkeletonInstance() );

    // the derived transform of a bone is a 4x3 matrix of SIMD registers: stored into an aligned 4x4 matrix it gives the position
    OGRE_ALIGNED_DECL( Ogre::Matrix4, derived, OGRE_SIMD_ALIGNMENT );
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        Ogre::Bone* bone = applier.GetOgreBone( i );
        m_valid[ i ] = GUCEF_NULL != bone;
        if ( GUCEF_NULL != bone )
        {
            bone->_getLocalSpaceTransform().store( &derived );
            m_joints[ i ] = ToMathVector( derived.getTrans() );
        }
        else
        {
            m_joints[ i ] = MATH::TFloat32Vector3D();
        }
    }
    BuildSegments( skeleton );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugSkeletonData::GetJointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_joints.size();
}

/*-------------------------------------------------------------------------*/

const COgreNextDebugSkeletonData::TVectorVector&
COgreNextDebugSkeletonData::GetJointPositions( void ) const
{GUCEF_TRACE;

    return m_joints;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugSkeletonData::IsJointValid( UInt32 joint ) const
{GUCEF_TRACE;

    return joint < (UInt32) m_valid.size() && m_valid[ joint ];
}

/*-------------------------------------------------------------------------*/

const COgreNextDebugSkeletonData::TSegmentVector&
COgreNextDebugSkeletonData::GetSegments( void ) const
{GUCEF_TRACE;

    return m_segments;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

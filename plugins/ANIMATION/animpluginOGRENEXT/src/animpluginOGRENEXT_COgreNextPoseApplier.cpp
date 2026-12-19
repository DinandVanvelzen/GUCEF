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
#include "Animation/OgreSkeletonDef.h"
#include "Animation/OgreBone.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "animpluginOGRENEXT_COgreNextPoseApplier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextPoseApplier::COgreNextPoseApplier( void )
    : m_definition()
    , m_skeleton( GUCEF_NULL )
    , m_bones()
    , m_bindingBones()
    , m_held()
    , m_nextHeld()
    , m_heldCount( 0 )
    , m_boundCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextPoseApplier::~COgreNextPoseApplier()
{GUCEF_TRACE;

    // the skeleton instance may be gone already: forget the bones without touching them
    m_bones.clear();
    m_skeleton = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseApplier::Bind( const ANIMATION::TSkeletonDefinitionPtr& definition, Ogre::SkeletonInstance* skeleton )
{GUCEF_TRACE;

    Unbind( false );
    if ( definition.IsNULL() || GUCEF_NULL == skeleton || GUCEF_NULL == skeleton->getDefinition() )
        return false;

    const ANIMATION::CSkeletonDefinition& def = *definition;
    const Ogre::SkeletonDef::BoneDataVec& ogreBoneData = skeleton->getDefinition()->getBones();
    const UInt32 boneCount = def.GetBoneCount();
    TBoneVector bones( boneCount, (Ogre::Bone*) GUCEF_NULL );
    TUInt32Vector bindingBones( boneCount, 0 );
    UInt32 boundCount = 0;
    UInt32 refused = 0;
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        const ANIMATION::CSkeletonDefinition::SBone& bone = def.GetBone( i );
        const Ogre::IdString boneId( bone.name.STL_String() );
        Ogre::Bone* candidate = skeleton->hasBone( boneId ) ? skeleton->getBone( boneId ) : GUCEF_NULL;
        if ( GUCEF_NULL == candidate )
        {
            ++refused;
            continue;
        }

        // a bone of the skeleton drives one bone of the definition
        bool taken = false;
        for ( UInt32 b=0; b<i && !taken; ++b )
            taken = bones[ b ] == candidate;

        // the parent in Ogre-Next must be the bone that drives the parent in the definition
        const Ogre::Bone* expectedParent = bone.parent >= 0 ? bones[ (UInt32) bone.parent ] : GUCEF_NULL;
        if ( taken || candidate->getParent() != expectedParent || ( bone.parent >= 0 && GUCEF_NULL == expectedParent ) )
        {
            ++refused;
            continue;
        }

        bool found = false;
        for ( size_t d=0; d<ogreBoneData.size() && !found; ++d )
        {
            if ( ogreBoneData[ d ].name == candidate->getName() )
            {
                bindingBones[ i ] = (UInt32) d;
                found = true;
            }
        }
        if ( !found )
        {
            ++refused;
            continue;
        }
        bones[ i ] = candidate;
        ++boundCount;
    }
    if ( 0 == boundCount )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPoseApplier: no bone of the definition \"" << def.GetId()
            << "\" matches a bone of the Ogre-Next skeleton \"" << skeleton->getDefinition()->getNameStr() << "\"" );
        return false;
    }
    if ( refused > 0 )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreNextPoseApplier: " << refused << " of the " << boneCount << " bones of the definition \""
            << def.GetId() << "\" drive no bone of the Ogre-Next skeleton \"" << skeleton->getDefinition()->getNameStr() << "\" (not there or another parent)" );
    }

    for ( UInt32 i=0; i<boneCount; ++i )
    {
        if ( GUCEF_NULL != bones[ i ] )
            skeleton->setManualBone( bones[ i ], true );
    }
    m_bones.swap( bones );
    m_bindingBones.swap( bindingBones );
    m_held.assign( boneCount, 0 );
    m_nextHeld.assign( boneCount, 0 );
    m_heldCount = 0;
    m_definition = definition;
    m_skeleton = skeleton;
    m_boundCount = boundCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextPoseApplier::SetToBindingPose( UInt32 definitionBone )
{GUCEF_TRACE;

    Ogre::Bone* bone = m_bones[ definitionBone ];
    if ( GUCEF_NULL == bone || GUCEF_NULL == m_skeleton )
        return;
    const Ogre::SkeletonDef::BoneData& data = m_skeleton->getDefinition()->getBones()[ m_bindingBones[ definitionBone ] ];
    bone->setPosition( data.vPos );
    bone->setOrientation( data.qRot );
    bone->setScale( data.vScale );
}

/*-------------------------------------------------------------------------*/

void
COgreNextPoseApplier::Unbind( bool resetBones )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_skeleton )
    {
        const UInt32 boneCount = (UInt32) m_bones.size();
        for ( UInt32 i=0; i<boneCount; ++i )
        {
            if ( GUCEF_NULL != m_bones[ i ] )
            {
                m_skeleton->setManualBone( m_bones[ i ], false );
                if ( resetBones )
                    SetToBindingPose( i );
            }
        }
    }
    m_bones.clear();
    m_bindingBones.clear();
    m_held.clear();
    m_nextHeld.clear();
    m_heldCount = 0;
    m_definition.Unlink();
    m_skeleton = GUCEF_NULL;
    m_boundCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseApplier::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_skeleton;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::TSkeletonDefinitionPtr&
COgreNextPoseApplier::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

Ogre::SkeletonInstance*
COgreNextPoseApplier::GetSkeletonInstance( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextPoseApplier::GetBoundBoneCount( void ) const
{GUCEF_TRACE;

    return m_boundCount;
}

/*-------------------------------------------------------------------------*/

Ogre::Bone*
COgreNextPoseApplier::GetOgreBone( UInt32 definitionBone ) const
{GUCEF_TRACE;

    return definitionBone < (UInt32) m_bones.size() ? m_bones[ definitionBone ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextPoseApplier::SetHeldBones( const ANIMATION::CSkeletonDefinition::TUInt32Vector& bones )
{GUCEF_TRACE;

    const UInt32 boneCount = (UInt32) m_held.size();
    for ( UInt32 i=0; i<boneCount; ++i )
        m_nextHeld[ i ] = 0;
    for ( size_t b=0; b<bones.size(); ++b )
        if ( bones[ b ] < boneCount )
            m_nextHeld[ bones[ b ] ] = 1;

    m_heldCount = 0;
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        if ( 0 != m_nextHeld[ i ] && 0 == m_held[ i ] )
            SetToBindingPose( i );
        m_held[ i ] = m_nextHeld[ i ];
        m_heldCount += m_held[ i ];
    }
    return m_heldCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextPoseApplier::GetHeldBoneCount( void ) const
{GUCEF_TRACE;

    return m_heldCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseApplier::Apply( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    const UInt32 boneCount = (UInt32) m_bones.size();
    if ( GUCEF_NULL == m_skeleton || pose.GetBoneCount() != boneCount )
        return false;

    const MATH::TFloat32Quaternion* rotations = pose.GetRotations();
    const MATH::TFloat32Vector4D* translations = pose.GetTranslations();
    const MATH::TFloat32Vector4D* scales = pose.GetScales();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        Ogre::Bone* bone = m_bones[ i ];
        if ( GUCEF_NULL == bone || 0 != m_held[ i ] )
            continue;
        bone->setPosition( ToOgreVector( translations[ i ] ) );
        bone->setOrientation( ToOgreQuaternion( rotations[ i ] ) );
        bone->setScale( ToOgreVector( scales[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

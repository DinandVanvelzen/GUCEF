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

#include "AssetWorkbenchLib_CRigPoseTester.h"

#include <OgreBone.h>
#include <OgreSkeletonInstance.h>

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

/** The length of the longest chain below a bone, in bones */
UInt32
GetDepth( const Ogre::Node& node )
{
    UInt32 depth = 0;
    for ( unsigned short c=0; c<node.numChildren(); ++c )
    {
        const UInt32 below = 1 + GetDepth( *node.getChild( c ) );
        depth = below > depth ? below : depth;
    }
    return depth;
}

/** The child of a bone with the longest chain below it, NULL for a leaf */
Ogre::Bone*
GetMainChild( Ogre::Bone& bone )
{
    Ogre::Bone* best = GUCEF_NULL;
    UInt32 depth = 0;
    for ( unsigned short c=0; c<bone.numChildren(); ++c )
    {
        Ogre::Bone* child = static_cast< Ogre::Bone* >( bone.getChild( c ) );
        const UInt32 below = 1 + GetDepth( *child );
        if ( below > depth )
        {
            depth = below;
            best = child;
        }
    }
    return best;
}

/** The rest orientation of a bone in the space of the model */
Ogre::Quaternion
GetRestOrientation( const Ogre::Bone& bone )
{
    Ogre::Quaternion orientation = bone.getInitialOrientation();
    const Ogre::Node* parent = bone.getParent();
    while ( GUCEF_NULL != parent )
    {
        orientation = static_cast< const Ogre::Bone* >( parent )->getInitialOrientation() * orientation;
        parent = parent->getParent();
    }
    return orientation;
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
CRigPoseTester::Reset( Ogre::Entity* entity )
{GUCEF_TRACE;

    if ( GUCEF_NULL != entity && entity->hasSkeleton() )
    {
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        for ( size_t i=0; i<m_moved.size(); ++i )
        {
            const Ogre::String name = m_moved[ i ].STL_String();
            if ( !skeleton->hasBone( name ) )
                continue;
            Ogre::Bone* bone = skeleton->getBone( name );
            bone->setManuallyControlled( false );
            bone->reset();
        }
        // a bone handed back says nothing of itself: the mesh is skinned again
        if ( !m_moved.empty() )
            skeleton->_notifyManualBonesDirty();
    }
    m_moved.clear();
    m_bones.clear();
    m_settings.bendDegrees = 0.0f;
    m_settings.twistDegrees = 0.0f;
    m_settings.stretch = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CRigPoseTester::Apply( Ogre::Entity& entity, const CORE::CString& joint, const SSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    Reset( &entity );
    SSettings wanted = settings;
    wanted.Clamp();
    m_settings = wanted;
    m_joint = joint;
    if ( !entity.hasSkeleton() || joint.IsNULLOrEmpty() || !entity.getSkeleton()->hasBone( joint.STL_String() ) )
    {
        problem = joint.IsNULLOrEmpty() ? CORE::CString( "Select a joint to test" ) : "The skeleton has no joint " + joint;
        return false;
    }
    if ( wanted.IsRest() )
        return true;
    GUCEF::vector< Ogre::Bone* > chain;
    Ogre::Bone* bone = entity.getSkeleton()->getBone( joint.STL_String() );
    chain.push_back( bone );
    while ( wanted.wholeChain && GUCEF_NULL != ( bone = GetMainChild( *bone ) ) )
        chain.push_back( bone );

    const Ogre::Radian bend( Ogre::Degree( wanted.bendDegrees / (Ogre::Real) chain.size() ) );
    const Ogre::Radian twist( Ogre::Degree( wanted.twistDegrees / (Ogre::Real) chain.size() ) );
    for ( size_t i=0; i<chain.size(); ++i )
    {
        Ogre::Bone& current = *chain[ i ];
        // the axis of the bone, in its own space: towards the next joint of the chain, for the last one on from its parent
        Ogre::Vector3 axis = Ogre::Vector3::ZERO;
        Ogre::Bone* next = i + 1 < chain.size() ? chain[ i + 1 ] : GetMainChild( current );
        if ( GUCEF_NULL != next )
            axis = next->getInitialPosition();
        if ( axis.squaredLength() < 1e-12f && GUCEF_NULL != current.getParent() )
            axis = current.getInitialOrientation().Inverse() * current.getInitialPosition();
        if ( axis.squaredLength() < 1e-12f )
            axis = Ogre::Vector3::UNIT_Y;
        axis.normalise();
        // the side axis: level, across the bone; a positive turn about it lifts the bone
        const Ogre::Quaternion rest = GetRestOrientation( current );
        const Ogre::Vector3 along = rest * axis;
        Ogre::Vector3 side = along.crossProduct( Ogre::Vector3::UNIT_Y );
        if ( side.squaredLength() < 0.01f )
            side = along.crossProduct( Ogre::Vector3::UNIT_X );
        side.normalise();
        const Ogre::Vector3 localSide = rest.Inverse() * side;
        current.setManuallyControlled( true );
        current.setOrientation( current.getInitialOrientation() * Ogre::Quaternion( bend, localSide ) * Ogre::Quaternion( twist, axis ) );
        m_bones.push_back( current.getName() );
        m_moved.push_back( current.getName() );
        // the stretch moves the joints further along: the next of the chain, or the children of a joint on its own
        if ( wanted.stretch > 0.9999f && wanted.stretch < 1.0001f )
            continue;
        if ( i > 0 )
            current.setPosition( current.getInitialPosition() * wanted.stretch );
        if ( 1 == chain.size() || ( i + 1 == chain.size() && wanted.wholeChain ) )
        {
            for ( unsigned short c=0; c<current.numChildren(); ++c )
            {
                Ogre::Bone* child = static_cast< Ogre::Bone* >( current.getChild( c ) );
                child->setManuallyControlled( true );
                child->setPosition( child->getInitialPosition() * wanted.stretch );
                m_moved.push_back( child->getName() );
            }
        }
    }
    entity.getSkeleton()->_updateTransforms();
    // the update of the transforms cleared the mark the entity skins the mesh again by
    entity.getSkeleton()->_notifyManualBonesDirty();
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

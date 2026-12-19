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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "animpluginOGRE_COgrePoseApplier.h"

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

COgrePoseApplier::COgrePoseApplier( void )
    : m_definition()
    , m_skeleton( GUCEF_NULL )
    , m_bones()
    , m_held()
    , m_nextHeld()
    , m_heldCount( 0 )
    , m_boundCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgrePoseApplier::~COgrePoseApplier()
{GUCEF_TRACE;

    // the skeleton may be gone already: forget the bones without touching them
    m_bones.clear();
    m_skeleton = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgrePoseApplier::Bind( const ANIMATION::TSkeletonDefinitionPtr& definition, Ogre::Skeleton* skeleton )
{GUCEF_TRACE;

    Unbind( false );
    if ( definition.IsNULL() || GUCEF_NULL == skeleton )
        return false;

    const ANIMATION::CSkeletonDefinition& def = *definition;
    const UInt32 boneCount = def.GetBoneCount();
    const UInt32 ogreBoneCount = (UInt32) skeleton->getNumBones();
    TBoneVector bones( boneCount, (Ogre::Bone*) GUCEF_NULL );
    GUCEF::vector< bool > used( ogreBoneCount, false );
    UInt32 boundCount = 0;
    UInt32 refused = 0;
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        const ANIMATION::CSkeletonDefinition::SBone& bone = def.GetBone( i );
        Ogre::Bone* candidate = skeleton->hasBone( bone.name.STL_String() ) ? skeleton->getBone( bone.name.STL_String() ) : GUCEF_NULL;
        if ( GUCEF_NULL == candidate && i < ogreBoneCount )
            candidate = skeleton->getBone( (unsigned short) i );
        if ( GUCEF_NULL == candidate || used[ candidate->getHandle() ] )
        {
            ++refused;
            continue;
        }

        // the parent in Ogre must be the bone that drives the parent in the definition
        const Ogre::Node* ogreParent = candidate->getParent();
        const Ogre::Node* expectedParent = bone.parent >= 0 ? bones[ (UInt32) bone.parent ] : GUCEF_NULL;
        if ( ogreParent != expectedParent || ( bone.parent >= 0 && GUCEF_NULL == expectedParent ) )
        {
            ++refused;
            continue;
        }
        used[ candidate->getHandle() ] = true;
        bones[ i ] = candidate;
        ++boundCount;
    }
    if ( 0 == boundCount )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgrePoseApplier: no bone of the definition \"" << def.GetId()
            << "\" matches a bone of the Ogre skeleton \"" << skeleton->getName() << "\"" );
        return false;
    }
    if ( refused > 0 )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgrePoseApplier: " << refused << " of the " << boneCount << " bones of the definition \""
            << def.GetId() << "\" drive no bone of the Ogre skeleton \"" << skeleton->getName() << "\" (not there or another parent)" );
    }

    for ( UInt32 i=0; i<boneCount; ++i )
    {
        if ( GUCEF_NULL != bones[ i ] )
            bones[ i ]->setManuallyControlled( true );
    }
    m_bones.swap( bones );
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
COgrePoseApplier::Unbind( bool resetBones )
{GUCEF_TRACE;

    for ( TBoneVector::iterator i = m_bones.begin(); i != m_bones.end(); ++i )
    {
        if ( GUCEF_NULL != (*i) )
        {
            (*i)->setManuallyControlled( false );
            if ( resetBones )
                (*i)->reset();
        }
    }
    m_bones.clear();
    m_held.clear();
    m_nextHeld.clear();
    m_heldCount = 0;
    m_definition.Unlink();
    m_skeleton = GUCEF_NULL;
    m_boundCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgrePoseApplier::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_skeleton;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::TSkeletonDefinitionPtr&
COgrePoseApplier::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

Ogre::Skeleton*
COgrePoseApplier::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

UInt32
COgrePoseApplier::GetBoundBoneCount( void ) const
{GUCEF_TRACE;

    return m_boundCount;
}

/*-------------------------------------------------------------------------*/

Ogre::Bone*
COgrePoseApplier::GetOgreBone( UInt32 definitionBone ) const
{GUCEF_TRACE;

    return definitionBone < (UInt32) m_bones.size() ? m_bones[ definitionBone ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgrePoseApplier::SetHeldBones( const ANIMATION::CSkeletonDefinition::TUInt32Vector& bones )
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
        if ( 0 != m_nextHeld[ i ] && 0 == m_held[ i ] && GUCEF_NULL != m_bones[ i ] )
            m_bones[ i ]->reset();
        m_held[ i ] = m_nextHeld[ i ];
        m_heldCount += m_held[ i ];
    }
    return m_heldCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgrePoseApplier::GetHeldBoneCount( void ) const
{GUCEF_TRACE;

    return m_heldCount;
}

/*-------------------------------------------------------------------------*/

bool
COgrePoseApplier::Apply( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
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

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

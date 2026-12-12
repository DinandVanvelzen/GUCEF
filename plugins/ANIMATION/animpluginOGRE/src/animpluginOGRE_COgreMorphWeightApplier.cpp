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

#include <map>

#include "OgreEntity.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgrePose.h"
#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreKeyFrame.h"
#include "OgreAnimationState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreMorphWeightApplier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The appliers that use the manual animation of one mesh */
struct SMeshUse
{
    UInt32 count;
    bool created;       /**< the animation was made by an applier, not found on the mesh */
};
typedef GUCEF::map< Ogre::Mesh*, SMeshUse > TMeshUseMap;

TMeshUseMap&
GetMeshUses( void )
{GUCEF_TRACE;

    static TMeshUseMap uses;
    return uses;
}

}

const char* const COgreMorphWeightApplier::ManualAnimationName = "gucef/morphWeights";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreMorphWeightApplier::COgreMorphWeightApplier( void )
    : m_entity( GUCEF_NULL )
    , m_mesh( GUCEF_NULL )
    , m_state( GUCEF_NULL )
    , m_slots()
    , m_names()
    , m_weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreMorphWeightApplier::~COgreMorphWeightApplier()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreMorphWeightApplier::Attach( Ogre::Entity* entity )
{GUCEF_TRACE;

    Detach();
    if ( GUCEF_NULL == entity )
        return false;
    Ogre::Mesh* mesh = entity->getMesh().get();
    if ( GUCEF_NULL == mesh || 0 == mesh->getPoseCount() )
        return false;

    try
    {
        const Ogre::String animationName( ManualAnimationName );
        const size_t poseCount = mesh->getPoseCount();
        if ( poseCount > 0xFFFF )
            return false;

        // one weight per distinct pose name, in the order of the first pose index
        m_slots.clear();
        m_names.clear();
        m_weights.clear();
        m_slots.resize( poseCount );
        for ( size_t p=0; p<poseCount; ++p )
        {
            const Ogre::Pose* pose = mesh->getPose( p );
            const CORE::CString name( pose->getName().c_str() );
            UInt32 weight = 0;
            while ( weight < m_names.size() && !( m_names[ weight ] == name ) )
                ++weight;
            if ( weight == m_names.size() )
            {
                m_names.push_back( name );
                m_weights.push_back( 0.0f );
            }
            m_slots[ p ].keyFrame = GUCEF_NULL;
            m_slots[ p ].poseIndex = (UInt16) p;
            m_slots[ p ].weight = weight;
        }

        // the manual animation: a track per vertex data with poses, a key frame at time 0 that references each of its poses
        TMeshUseMap& uses = GetMeshUses();
        TMeshUseMap::iterator use = uses.find( mesh );
        const bool hadVertexAnimation = mesh->hasVertexAnimation();
        if ( !mesh->hasAnimation( animationName ) )
        {
            Ogre::Animation* animation = mesh->createAnimation( animationName, 1.0f );
            for ( size_t p=0; p<poseCount; ++p )
            {
                const Ogre::ushort target = mesh->getPose( p )->getTarget();
                Ogre::VertexAnimationTrack* track = animation->hasVertexTrack( target ) ? animation->getVertexTrack( target ) :
                                                    animation->createVertexTrack( target, Ogre::VAT_POSE );
                Ogre::VertexPoseKeyFrame* keyFrame = 0 == track->getNumKeyFrames() ? track->createVertexPoseKeyFrame( 0.0f ) :
                                                                                     track->getVertexPoseKeyFrame( 0 );
                keyFrame->addPoseReference( (Ogre::ushort) p, 0.0f );
            }
            if ( use == uses.end() )
            {
                SMeshUse fresh = { 0, true };
                use = uses.insert( TMeshUseMap::value_type( mesh, fresh ) ).first;
            }
            else
                use->second.created = true;
        }
        else
        if ( use == uses.end() )
        {
            SMeshUse found = { 0, false };
            use = uses.insert( TMeshUseMap::value_type( mesh, found ) ).first;
        }

        Ogre::Animation* animation = mesh->getAnimation( animationName );
        for ( size_t p=0; p<poseCount; ++p )
        {
            Ogre::VertexAnimationTrack* track = animation->hasVertexTrack( mesh->getPose( p )->getTarget() ) ?
                                                animation->getVertexTrack( mesh->getPose( p )->getTarget() ) : GUCEF_NULL;
            if ( GUCEF_NULL == track || 0 == track->getNumKeyFrames() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreMorphWeightApplier: the manual animation of mesh \"" << mesh->getName() << "\" has no key frame for pose " << p );
                if ( 0 == use->second.count && use->second.created )
                {
                    mesh->removeAnimation( animationName );
                    uses.erase( use );
                }
                return false;
            }
            m_slots[ p ].keyFrame = track->getVertexPoseKeyFrame( 0 );
        }
        ++use->second.count;
        m_mesh = mesh;
        m_entity = entity;

        // an entity made before the mesh had vertex animation has none of the buffers for it
        if ( GUCEF_NULL == entity->getAllAnimationStates() || !hadVertexAnimation )
            entity->_initialise( true );
        entity->refreshAvailableAnimationState();
        m_state = entity->getAnimationState( animationName );
        m_state->setEnabled( true );
        m_state->setWeight( 1.0f );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreMorphWeightApplier: attach failed: " << e.getDescription() );
        Detach();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreMorphWeightApplier::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_mesh )
    {
        try
        {
            if ( GUCEF_NULL != m_state )
                m_state->setEnabled( false );
            TMeshUseMap& uses = GetMeshUses();
            TMeshUseMap::iterator use = uses.find( m_mesh );
            if ( use != uses.end() )
            {
                if ( use->second.count > 0 )
                    --use->second.count;
                if ( 0 == use->second.count )
                {
                    const Ogre::String animationName( ManualAnimationName );
                    if ( use->second.created && m_mesh->hasAnimation( animationName ) )
                    {
                        m_mesh->removeAnimation( animationName );
                        if ( GUCEF_NULL != m_entity && GUCEF_NULL != m_entity->getAllAnimationStates() )
                            m_entity->refreshAvailableAnimationState();
                    }
                    uses.erase( use );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreMorphWeightApplier: detach failed: " << e.getDescription() );
        }
    }
    m_entity = GUCEF_NULL;
    m_mesh = GUCEF_NULL;
    m_state = GUCEF_NULL;
    m_slots.clear();
    m_names.clear();
    m_weights.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreMorphWeightApplier::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreMorphWeightApplier::GetWeightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_names.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreMorphWeightApplier::GetWeightName( UInt32 index ) const
{GUCEF_TRACE;

    static const CORE::CString empty;
    return index < m_names.size() ? m_names[ index ] : empty;
}

/*-------------------------------------------------------------------------*/

Int32
COgreMorphWeightApplier::FindWeight( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_names.size(); ++i )
        if ( m_names[ i ] == name )
            return (Int32) i;

    const char* text = name.C_String();
    const char* tail = text;
    for ( const char* c = text; GUCEF_NULL != c && '\0' != *c; ++c )
        if ( '/' == *c || '.' == *c )
            tail = c + 1;
    if ( tail != text && '\0' != *tail )
    {
        const CORE::CString shortName( tail );
        for ( UInt32 i=0; i<m_names.size(); ++i )
            if ( m_names[ i ] == shortName )
                return (Int32) i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
COgreMorphWeightApplier::SetWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    if ( index >= m_weights.size() )
        return false;
    m_weights[ index ] = weight;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreMorphWeightApplier::GetWeight( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_weights.size() ? m_weights[ index ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreMorphWeightApplier::SampleMeshAnimation( const CORE::CString& clipName, Float32 time )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_mesh )
        return false;
    try
    {
        const Ogre::String name( clipName.C_String() );
        if ( clipName == ManualAnimationName || !m_mesh->hasAnimation( name ) )
            return false;
        Ogre::Animation* animation = m_mesh->getAnimation( name );

        bool sampled = false;
        const Ogre::Animation::VertexTrackList& tracks = animation->_getVertexTrackList();
        for ( Ogre::Animation::VertexTrackList::const_iterator t = tracks.begin(); t != tracks.end(); ++t )
        {
            if ( Ogre::VAT_POSE != t->second->getAnimationType() )
                continue;
            if ( !sampled )
            {
                for ( UInt32 w=0; w<m_weights.size(); ++w )
                    m_weights[ w ] = 0.0f;
                sampled = true;
            }
            Ogre::VertexPoseKeyFrame interpolated( t->second, time );
            t->second->getInterpolatedKeyFrame( animation->_getTimeIndex( time ), &interpolated );
            const Ogre::VertexPoseKeyFrame::PoseRefList& refs = interpolated.getPoseReferences();
            for ( Ogre::VertexPoseKeyFrame::PoseRefList::const_iterator r = refs.begin(); r != refs.end(); ++r )
                if ( r->poseIndex < m_slots.size() )
                    m_weights[ m_slots[ r->poseIndex ].weight ] = r->influence;
        }
        return sampled;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreMorphWeightApplier: sampling \"" << clipName << "\" failed: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreMorphWeightApplier::Apply( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_state )
        return;
    for ( size_t s=0; s<m_slots.size(); ++s )
        m_slots[ s ].keyFrame->updatePoseReference( m_slots[ s ].poseIndex, m_weights[ m_slots[ s ].weight ] );
    if ( GUCEF_NULL != m_entity->getAllAnimationStates() )
        m_entity->getAllAnimationStates()->_notifyDirty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

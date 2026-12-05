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

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#include "gucefANIMATION_CRetargeter.h"
#define GUCEF_ANIMATION_CRETARGETER_H
#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */

#include "gucefANIMATION_CMirrorPoseCommand.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
InRange( Float32 time, Float32 from, Float32 to )
{
    return time >= from - CAnimationClipEditor::KeyTimeTolerance && time <= to + CAnimationClipEditor::KeyTimeTolerance;
}

/** The track of a target, channel and chain sample in a track list, -1 when there is none */
Int32
FindIn( const CAnimationClipEditor::TTrackVector& tracks, const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample )
{
    for ( size_t i=0; i<tracks.size(); ++i )
    {
        const CAnimationClipEditor::STrack& track = *tracks[ i ];
        if ( track.channel == channel && track.chainSample == chainSample && track.target == target )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/** The mirror-pair role of a role, the role itself when it has none or is not in the profile */
CORE::CString
PartnerOf( const CRigProfile& profile, const CORE::CString& role )
{
    const Int32 index = profile.FindRole( role );
    if ( index < 0 )
        return role;
    const Int32 mirror = profile.GetMirrorIndex( static_cast< UInt32 >( index ) );
    return mirror >= 0 ? profile.GetRole( static_cast< UInt32 >( mirror ) ).id : role;
}

CAnimationClipEditor::TTrackPtr
Share( CAnimationClipEditor::STrack* track )
{
    return CAnimationClipEditor::TTrackPtr( CORE::CTSharedPtr< CAnimationClipEditor::STrack, MT::CMutex >( track ) );
}

/** Appends the mirrors of the keys of 'source' in the range to 'out' */
void
AppendMirroredKeys( const CAnimationClipEditor::STrack& source, Float32 from, Float32 to, CAnimationClipEditor::STrack& out )
{
    for ( size_t k=0; k<source.keys.size(); ++k )
    {
        const CAnimationClipEditor::SKey& key = source.keys[ k ];
        if ( !InRange( key.time, from, to ) )
            continue;
        CAnimationClipEditor::SKey mirrored = key;
        CMirrorPoseCommand::MirrorValue( source.channel, key.value, mirrored.value );
        CMirrorPoseCommand::MirrorValue( source.channel, key.inTangent, mirrored.inTangent );
        CMirrorPoseCommand::MirrorValue( source.channel, key.outTangent, mirrored.outTangent );
        out.SetKey( mirrored );
    }
}

/** Whether the track has a key in the range */
bool
HasKeyIn( const CAnimationClipEditor::STrack& track, Float32 from, Float32 to )
{
    for ( size_t k=0; k<track.keys.size(); ++k )
    {
        if ( InRange( track.keys[ k ].time, from, to ) )
            return true;
    }
    return false;
}

}  /* namespace */

/*-------------------------------------------------------------------------*/

CMirrorPoseCommand::CMirrorPoseCommand( Float32 from, Float32 to )
    : CIAnimationEditCommand()
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_skeleton()
    , m_mapping()
    , m_done( false )
    , m_before()
    , m_rootMotionBefore()
    , m_rootMotionMirrored( false )
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMirrorPoseCommand::CMirrorPoseCommand( Float32 from, Float32 to, const TSkeletonDefinitionPtr& skeleton, const TRigMappingPtr& mapping )
    : CIAnimationEditCommand()
    , m_from( from < to ? from : to )
    , m_to( from < to ? to : from )
    , m_skeleton( skeleton )
    , m_mapping( mapping )
    , m_done( false )
    , m_before()
    , m_rootMotionBefore()
    , m_rootMotionMirrored( false )
    , m_changed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMirrorPoseCommand::~CMirrorPoseCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMirrorPoseCommand::MirrorValue( TAnimationTrackChannel channel, const Float32* in, Float32* out )
{GUCEF_TRACE;

    switch ( channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION:
        {
            const Float32 x = in[ 0 ], y = in[ 1 ], z = in[ 2 ], w = in[ 3 ];
            out[ 0 ] = x;
            out[ 1 ] = -y;
            out[ 2 ] = -z;
            out[ 3 ] = w;
            break;
        }
        case ANIMATIONTRACKCHANNEL_TRANSLATION:
        {
            const Float32 x = in[ 0 ], y = in[ 1 ], z = in[ 2 ];
            out[ 0 ] = -x;
            out[ 1 ] = y;
            out[ 2 ] = z;
            break;
        }
        case ANIMATIONTRACKCHANNEL_SCALE:
        {
            const Float32 x = in[ 0 ], y = in[ 1 ], z = in[ 2 ];
            out[ 0 ] = x;
            out[ 1 ] = y;
            out[ 2 ] = z;
            break;
        }
        default:
        {
            out[ 0 ] = in[ 0 ];
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMirrorPoseCommand::MirrorRoleTracks( CAnimationClipEditor& editor, const CRigProfile& profile, Float32 from, Float32 to, CORE::CString::StringSet* changed )
{GUCEF_TRACE;

    const CAnimationClipEditor::TTrackVector before = editor.GetTracks();
    CAnimationClipEditor::TTrackVector after;

    // every track: its keys outside the range and the mirrors of its partner's keys in the range
    for ( size_t t=0; t<before.size(); ++t )
    {
        const CAnimationClipEditor::STrack& track = *before[ t ];
        if ( ANIMATIONTRACKCHANNEL_SCALAR == track.channel )
        {
            after.push_back( before[ t ] );
            continue;
        }
        const Int32 partner = FindIn( before, PartnerOf( profile, track.target ), track.channel, track.chainSample );
        const bool partnerKeys = partner >= 0 && HasKeyIn( *before[ partner ], from, to );
        if ( !HasKeyIn( track, from, to ) && !partnerKeys )
        {
            after.push_back( before[ t ] );
            continue;
        }
        CAnimationClipEditor::STrack* result = GUCEF_NEW CAnimationClipEditor::STrack( track );
        CAnimationClipEditor::TTrackPtr resultPtr = Share( result );
        result->keys.clear();
        for ( size_t k=0; k<track.keys.size(); ++k )
        {
            if ( !InRange( track.keys[ k ].time, from, to ) )
                result->keys.push_back( track.keys[ k ] );
        }
        if ( partner >= 0 )
            AppendMirroredKeys( *before[ partner ], from, to, *result );
        if ( GUCEF_NULL != changed )
            changed->insert( track.target );
        if ( !result->keys.empty() )
            after.push_back( resultPtr );
    }

    // tracks whose partner has none get one
    for ( size_t t=0; t<before.size(); ++t )
    {
        const CAnimationClipEditor::STrack& track = *before[ t ];
        if ( ANIMATIONTRACKCHANNEL_SCALAR == track.channel || !HasKeyIn( track, from, to ) )
            continue;
        const CORE::CString partner = PartnerOf( profile, track.target );
        if ( FindIn( before, partner, track.channel, track.chainSample ) >= 0 )
            continue;
        CAnimationClipEditor::STrack* result = GUCEF_NEW CAnimationClipEditor::STrack();
        CAnimationClipEditor::TTrackPtr resultPtr = Share( result );
        result->target = partner;
        result->channel = track.channel;
        result->chainSample = track.chainSample;
        result->interpolation = track.interpolation;
        AppendMirroredKeys( track, from, to, *result );
        if ( GUCEF_NULL != changed )
            changed->insert( partner );
        after.push_back( resultPtr );
    }
    editor.SetTracks( after );
}

/*-------------------------------------------------------------------------*/

void
CMirrorPoseCommand::MirrorRootMotion( CAnimationClipEditor& editor ) const
{GUCEF_TRACE;

    CRootMotionTrack& rootMotion = editor.GetRootMotion();
    if ( rootMotion.IsEmpty() )
        return;
    CRootMotionTrack::TFloat32Vector xz = rootMotion.GetXZ();
    CRootMotionTrack::TFloat32Vector yaw = rootMotion.GetYaw();
    const CRootMotionTrack::TFloat32Vector y = rootMotion.GetY();
    for ( size_t i=0; i<xz.size(); i+=2 )
        xz[ i ] = -xz[ i ];
    for ( size_t i=0; i<yaw.size(); ++i )
        yaw[ i ] = -yaw[ i ];
    rootMotion.Set( rootMotion.GetRate(), rootMotion.GetSampleCount(), xz.empty() ? GUCEF_NULL : &xz[ 0 ], y.empty() ? GUCEF_NULL : &y[ 0 ],
                    yaw.empty() ? GUCEF_NULL : &yaw[ 0 ], rootMotion.GetFlags() );
}

/*-------------------------------------------------------------------------*/

bool
CMirrorPoseCommand::DoSkeletonSpace( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( m_skeleton.IsNULL() || m_mapping.IsNULL() || m_mapping->bindings.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MirrorPoseCommand: A skeleton space clip mirrors through a skeleton and its rig mapping" );
        return false;
    }
    const CRigProfileRegistry& profiles = CAnimationGlobal::Instance()->GetRigProfileRegistry();
    const CORE::CString profileId = m_mapping->bindings[ 0 ].profileId;
    TRigProfilePtr profile;
    if ( !profiles.TryGetProfile( profileId, profile ) || profile.IsNULL() )
        return false;

    // to role space, mirrored there whole, baked back
    CAnimationClip current;
    CAnimationClip role;
    CAnimationClip mirrored;
    CAnimationClip baked;
    CORE::CString reason;
    CRetargeter retargeter( profiles );
    if ( !editor.BuildClip( current, &reason ) || !retargeter.ToRoleSpace( current, *m_skeleton, *m_mapping, profileId, role ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MirrorPoseCommand: The clip does not go to role space through the mapping " << reason );
        return false;
    }
    CAnimationClipEditor roleEditor;
    if ( !roleEditor.Open( role ) )
        return false;
    MirrorRoleTracks( roleEditor, *profile, 0.0f, role.GetInfo().duration, GUCEF_NULL );
    if ( !roleEditor.BuildClip( mirrored, &reason ) || !retargeter.Bake( mirrored, *m_skeleton, *m_mapping, baked ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MirrorPoseCommand: The mirrored clip does not bake to the skeleton " << reason );
        return false;
    }
    CAnimationClipEditor bakedEditor;
    if ( !bakedEditor.Open( baked ) )
        return false;

    // the baked keys in the range replace the keys of the clip in the range
    for ( UInt32 b=0; b<bakedEditor.GetTrackCount(); ++b )
    {
        const CAnimationClipEditor::STrack& source = bakedEditor.GetTrack( b );
        if ( ANIMATIONTRACKCHANNEL_SCALAR == source.channel )
            continue;
        Int32 index = editor.FindTrack( source.target, source.channel, source.chainSample );
        const bool sourceKeys = HasKeyIn( source, m_from, m_to );
        if ( index < 0 && !sourceKeys )
            continue;
        if ( index < 0 )
            index = static_cast< Int32 >( editor.AddTrack( source.target, source.channel, source.chainSample ) );
        CAnimationClipEditor::STrack& track = editor.EditTrack( static_cast< UInt32 >( index ) );
        size_t k = 0;
        while ( k < track.keys.size() )
        {
            if ( InRange( track.keys[ k ].time, m_from, m_to ) )
                track.keys.erase( track.keys.begin() + k );
            else
                ++k;
        }
        for ( size_t s=0; s<source.keys.size(); ++s )
        {
            if ( InRange( source.keys[ s ].time, m_from, m_to ) )
                track.SetKey( source.keys[ s ] );
        }
        m_changed.insert( source.target );
        if ( track.keys.empty() )
            editor.RemoveTrack( static_cast< UInt32 >( index ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMirrorPoseCommand::NoteChanges( CAnimationClipEditor& editor ) const
{GUCEF_TRACE;

    CORE::CString::StringSet::const_iterator i = m_changed.begin();
    while ( i != m_changed.end() )
    {
        editor.NoteChange( (*i), m_from, m_to );
        ++i;
    }
    if ( m_rootMotionMirrored )
        editor.NoteInfoChange();
}

/*-------------------------------------------------------------------------*/

bool
CMirrorPoseCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    m_before = editor.GetTracks();
    m_rootMotionBefore = editor.GetRootMotion();
    m_changed.clear();
    m_rootMotionMirrored = false;

    bool done = false;
    if ( ANIMATIONCLIPSPACE_ROLE == editor.GetInfo().space )
    {
        TRigProfilePtr profile;
        if ( CAnimationGlobal::Instance()->GetRigProfileRegistry().TryGetProfile( editor.GetInfo().profileId, profile ) && !profile.IsNULL() )
        {
            MirrorRoleTracks( editor, *profile, m_from, m_to, &m_changed );
            done = true;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MirrorPoseCommand: No rig profile \"" << editor.GetInfo().profileId << "\" for the role space clip" );
        }
    }
    else
    {
        done = DoSkeletonSpace( editor );
    }
    if ( !done )
    {
        editor.SetTracks( m_before );
        return false;
    }
    if ( m_from <= CAnimationClipEditor::KeyTimeTolerance && m_to >= editor.GetInfo().duration - CAnimationClipEditor::KeyTimeTolerance )
    {
        MirrorRootMotion( editor );
        m_rootMotionMirrored = !m_rootMotionBefore.IsEmpty();
    }
    m_done = true;
    NoteChanges( editor );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMirrorPoseCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.SetTracks( m_before );
    editor.GetRootMotion() = m_rootMotionBefore;
    NoteChanges( editor );
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMirrorPoseCommand::GetDescription( void ) const
{GUCEF_TRACE;

    return "Mirror the pose from " + CORE::ToString( m_from ) + " to " + CORE::ToString( m_to );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

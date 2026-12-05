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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#define GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H
#include "gucefANIMATION_CAnimationClipChangedEventData.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPCHANGEDEVENTDATA_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBAKER_H
#include "gucefANIMATION_CClipBaker.h"
#define GUCEF_ANIMATION_CCLIPBAKER_H
#endif /* GUCEF_ANIMATION_CCLIPBAKER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIAnimationEditCommand;

/**
 *  An edit session on a clip. Open() takes a copy of the clip as keyed tracks: constant and
 *  sampled tracks become linear keyed tracks with a key per sample (or the keys CClipBaker's key reduction keeps, on
 *  request), keyed tracks keep their keys, interpolation and tangents. Every change is a CIAnimationEditCommand
 *  executed through Execute() and Undo(); the caller's command stack keeps the commands for undo and redo. After each
 *  the editor publishes a new immutable clip (GetClip()) and notifies ClipChangedEvent (CAnimationClipChangedEventData:
 *  the clip, the changed targets and time range); players of the clip rebind on that event.
 *
 *  The tracks of the session are shared, immutable STrack objects: a command that changes a track replaces it by a
 *  changed copy (EditTrack(), copy on write), so a command keeps the previous state of the tracks it changes as the
 *  list of track pointers it found, and the unchanged tracks are shared by the states of the whole command history.
 *  Save() writes the published clip through the codec registry (.gucanim, .gucanim.json) and the VFS. One thread at
 *  a time; not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClipEditor : public CORE::CNotifier
{
    public:

    static const CORE::CEvent ClipChangedEvent;

    static void RegisterEvents( void );

    /** Keys closer in time than this are at the same time */
    static const Float32 KeyTimeTolerance;

    /** A key of a track: up to four components (a quaternion x, y, z, w; a vector x, y, z; a scalar) */
    struct GUCEF_ANIMATION_PUBLIC_CPP SKey
    {
        Float32 time;
        Float32 value[ 4 ];
        Float32 inTangent[ 4 ];         /**< slopes per second of cubic tracks */
        Float32 outTangent[ 4 ];

        SKey( void );
    };
    typedef GUCEF::vector< SKey > TKeyVector;

    /** A keyed track of the session; its keys are sorted by time */
    struct GUCEF_ANIMATION_PUBLIC_CPP STrack
    {
        CORE::CString target;
        Int32 chainSample;
        TAnimationTrackChannel channel;
        TAnimationTrackEncoding interpolation;  /**< ANIMATIONTRACKENCODING_KEYED_LINEAR, _STEP or _CUBIC */
        TKeyVector keys;

        STrack( void );

        /** 4 for rotations, 3 for translations and scales, 1 for scalar curves */
        UInt32 GetComponentCount( void ) const;

        /** The key at 'time' within KeyTimeTolerance, -1 when there is none */
        Int32 FindKey( Float32 time ) const;

        /** Sets the key at the time of 'key' or inserts it in order; returns its index */
        UInt32 SetKey( const SKey& key );
    };
    typedef CORE::CTSharedPtr< const STrack, MT::CMutex > TTrackPtr;
    typedef GUCEF::vector< TTrackPtr > TTrackVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SEvent
    {
        Float32 time;
        CORE::CString name;
        Int32 intValue;
        Float32 floatValue;
        CORE::CString stringValue;

        SEvent( void );
    };
    typedef GUCEF::vector< SEvent > TEventVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SMarker
    {
        Float32 time;
        CORE::CString name;

        SMarker( void );
    };
    typedef GUCEF::vector< SMarker > TMarkerVector;

    CAnimationClipEditor( void );

    virtual ~CAnimationClipEditor() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Starts a session on a copy of the clip and publishes it as converted.
     *
     *  @param reduceSampledTracks  NULL: a key per sample of constant and sampled tracks; else the settings of the
     *                              key reduction of CClipBaker for those tracks
     *  @return false, leaving the session as it was, for an invalid clip
     */
    bool Open( const CAnimationClip& clip, const CClipBaker::SSettings* reduceSampledTracks = GUCEF_NULL );

    void Close( void );

    bool IsOpen( void ) const;

    /** The clip of the current state; NULL when no session is open */
    const TAnimationClipPtr& GetClip( void ) const;

    /** Does the command, publishes and notifies; false, changing nothing, when the command refuses */
    bool Execute( CIAnimationEditCommand& command );

    /** Undoes the command, publishes and notifies */
    bool Undo( CIAnimationEditCommand& command );

    /** Writes the published clip to the VFS with the codec the extension of the path selects */
    bool Save( const CORE::CString& vfsPath, CORE::CString* reason = GUCEF_NULL ) const;

    /*---------------------------------------------------------------------*/
    /*  The state, for commands                                            */
    /*---------------------------------------------------------------------*/

    CAnimationClipInfo& GetInfo( void );
    const CAnimationClipInfo& GetInfo( void ) const;

    CRootMotionTrack& GetRootMotion( void );

    TEventVector& GetEvents( void );
    const TEventVector& GetEvents( void ) const;

    TMarkerVector& GetMarkers( void );
    const TMarkerVector& GetMarkers( void ) const;

    /** Orders the events and markers by time, keeping the order of equal times */
    void SortEventsAndMarkers( void );

    const TTrackVector& GetTracks( void ) const;

    /** Replaces the track list, as Undo() of a command restores it */
    void SetTracks( const TTrackVector& tracks );

    UInt32 GetTrackCount( void ) const;

    /** 'index' must be below GetTrackCount() */
    const STrack& GetTrack( UInt32 index ) const;

    /** The index of the track of a target and channel, -1 when there is none */
    Int32 FindTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample = -1 ) const;

    /** Replaces track 'index' by a copy and returns it for changes (copy on write) */
    STrack& EditTrack( UInt32 index );

    /** Appends an empty track with linear interpolation and returns its index */
    UInt32 AddTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample = -1 );

    void RemoveTrack( UInt32 index );

    /**
     *  Sets or inserts a key with the values of 'value' (GetComponentCount() floats of the channel), adding the track
     *  when the target has none; the tangents of a replaced key stay. Notes the change.
     */
    bool SetKey( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, Float32 time, const Float32* value );

    /** Commands tell the editor what they changed, for the event data of ClipChangedEvent */
    void NoteChange( const CORE::CString& target, Float32 from, Float32 to );

    void NoteInfoChange( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Builds a clip of the current state; false for a state that does not make a valid clip */
    bool BuildClip( CAnimationClip& clip, CORE::CString* reason = GUCEF_NULL ) const;

    /** The component count of a channel */
    static UInt32 GetComponentCount( TAnimationTrackChannel channel );

    private:

    bool Publish( bool undo );

    CAnimationClipEditor( const CAnimationClipEditor& src );            /**< not implemented */
    CAnimationClipEditor& operator=( const CAnimationClipEditor& src ); /**< not implemented */

    private:

    bool m_open;
    CAnimationClip m_base;                  /**< the opened clip without tracks, events and markers: chains, extras, opaque chunks */
    CAnimationClipInfo m_info;
    CRootMotionTrack m_rootMotion;
    TTrackVector m_tracks;
    TEventVector m_events;
    TMarkerVector m_markers;
    TAnimationClipPtr m_clip;
    CAnimationClipChangedEventData m_change;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H ? */

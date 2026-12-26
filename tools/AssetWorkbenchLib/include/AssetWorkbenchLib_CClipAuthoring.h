/*
 *  AssetWorkbenchLib: authoring of animation clips on the skeleton of a model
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

#ifndef ASSETWORKBENCHLIB_CCLIPAUTHORING_H
#define ASSETWORKBENCHLIB_CCLIPAUTHORING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#include "gucefANIMATION_CAnimationClipEditor.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A clip authored on the skeleton of a model: an edit session of
 *  ANIMATION::CAnimationClipEditor on a skeleton space clip with the undo and redo history of its commands. A new clip starts
 *  empty; a copy of another clip starts with its keys (a role space clip is baked onto the skeleton first, sampled tracks become
 *  reduced keys). Keys come from a pose (the pose the model shows: what plays and what was posed with the joint gizmo), for all
 *  bones or some; keys are moved and deleted by track and time, eased, a pose or a time range is mirrored, copied poses are
 *  pasted, events added and removed, the name, length, loop and tags set. Every change is one step of the history (one step may
 *  run several commands, such as an ease of several keys). ChangedEvent follows every change of the clip, of the history and
 *  of the saved state.
 *
 *  For the library MakeClipsToSave() makes what games use: with a rig mapping one role space clip per profile whose bones the
 *  clip moves (a humanoid arm raise and a serpent tail curl authored together give two clips of the same name), else the
 *  skeleton space clip. On the thread of the renderer; not for the hot path.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CClipAuthoring : public CORE::CNotifier
{
    public:

    static const CORE::CEvent ChangedEvent;
    static void RegisterEvents( void );

    /** The sample rate of role space clips made for the library */
    static const Float32 RoleSpaceSampleRate;

    /** A key of the clip: its track and its time */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SKeyId
    {
        public:

        CORE::CString target;
        ANIMATION::TAnimationTrackChannel channel;
        Float32 time;

        SKeyId( void );
        SKeyId( const CORE::CString& keyTarget, ANIMATION::TAnimationTrackChannel keyChannel, Float32 keyTime );
    };
    typedef GUCEF::vector< SKeyId > TKeyIdVector;
    typedef GUCEF::vector< ANIMATION::CAnimationClip > TClipVector;
    typedef GUCEF::vector< ANIMATION::CIAnimationEditCommand* > TCommandVector;

    CClipAuthoring( void );

    virtual ~CClipAuthoring() GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  The session
     */

    /** Starts a new empty clip of the skeleton: its name and length in seconds. Drops the clip that was open */
    bool New( const ANIMATION::TSkeletonDefinitionPtr& skeleton, const CORE::CString& name, Float32 duration, CORE::CString& problem );

    /**
     *  Starts on a copy of a clip under another name: a skeleton space clip of the skeleton as it is, a role space clip baked onto
     *  the skeleton through the mapping. Sampled tracks become keys within the tolerances of the key reduction
     */
    bool EditCopy( const ANIMATION::CAnimationClip& clip, const ANIMATION::TSkeletonDefinitionPtr& skeleton, const ANIMATION::TRigMappingPtr& mapping,
                   const CORE::CString& name, CORE::CString& problem );

    /** Ends the session; what was not saved is dropped */
    void Close( void );

    bool IsOpen( void ) const;

    /** Changes that are not saved: the history differs from where the clip was saved (or started) */
    bool IsModified( void ) const;

    /** The clip as it was saved now */
    void MarkSaved( void );

    /** The clip as it is now; NULL when no session is open */
    const ANIMATION::TAnimationClipPtr& GetClip( void ) const;

    const ANIMATION::CAnimationClipEditor& GetEditor( void ) const;

    const ANIMATION::TSkeletonDefinitionPtr& GetSkeleton( void ) const;

    /** The skeleton the keys are made for from now on, the same model rebuilt (the keys go by bone name) */
    void SetSkeleton( const ANIMATION::TSkeletonDefinitionPtr& skeleton );

    /** Where the clip is authored (the model), to tell another model from a rebuild of the same one */
    void SetModelPath( const CORE::CString& path );
    const CORE::CString& GetModelPath( void ) const;

    /** The VFS paths the clip was last saved to */
    const CORE::CString::StringVector& GetSavedPaths( void ) const;
    void SetSavedPaths( const CORE::CString::StringVector& paths );

    /*
     *  Keys
     */

    /**
     *  Keys a pose of the skeleton at a time: the rotations of the bones (all when 'bones' is empty), their translations when one
     *  of them is moved from its bind place
     */
    bool KeyPose( const ANIMATION::CPose& pose, const CORE::CString::StringVector& bones, Float32 time, CORE::CString& problem );

    /** Keeps a pose to paste (copy pose) */
    void CopyPose( const ANIMATION::CPose& pose );
    bool HasCopiedPose( void ) const;

    /** Keys the copied pose at a time, for the bones (all when empty) */
    bool PastePose( const CORE::CString::StringVector& bones, Float32 time, CORE::CString& problem );

    /** Deletes keys */
    bool RemoveKeys( const TKeyIdVector& keys, CORE::CString& problem );

    /** Deletes the keys of every track from 'from' to 'to' */
    bool RemoveKeysInRange( Float32 from, Float32 to, CORE::CString& problem );

    /** Moves keys by an offset in seconds; keys are moved in the order that keeps them from landing on each other */
    bool MoveKeys( const TKeyIdVector& keys, Float32 offset, CORE::CString& problem );

    /** Moves the keys of every track from 'from' to 'to' */
    bool MoveKeysInRange( Float32 from, Float32 to, Float32 offset, CORE::CString& problem );

    /**
     *  The curve from keys on: an easing function name ("EaseInOutQuad", "EaseOutCubic", "Linear", ...) for the segment that starts
     *  at each key, "Step" or "Smooth" (cubic with automatic tangents) for the whole tracks of the keys
     */
    bool SetEase( const TKeyIdVector& keys, const CORE::CString& ease, CORE::CString& problem );

    /** Mirrors the keys from 'from' to 'to' (a pose: the same time twice) across the middle of the model */
    bool Mirror( Float32 from, Float32 to, const ANIMATION::TRigMappingPtr& mapping, CORE::CString& problem );

    /*
     *  The clip
     */

    /** The name, length (seconds; the keys must fit), loop and tags of the clip */
    bool SetInfo( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags, CORE::CString& problem );

    bool AddEvent( Float32 time, const CORE::CString& name, CORE::CString& problem );

    /** An event with a string and an integer payload ("fx.play" with "<effect id>[@<socket>]" and its slot) */
    bool AddEvent( Float32 time, const CORE::CString& name, const CORE::CString& stringValue, Int32 intValue, CORE::CString& problem );

    /** Deletes an event by its index in time order */
    bool RemoveEvent( UInt32 index, CORE::CString& problem );

    /** Adds a sync marker of a name at a time */
    bool AddSyncMarker( Float32 time, const CORE::CString& name, CORE::CString& problem );

    /** Deletes a sync marker by its index in time order */
    bool RemoveSyncMarker( UInt32 index, CORE::CString& problem );

    /** Runs commands of the clip editor as one step (all of them or, when one refuses, none); takes them over */
    bool RunCommands( TCommandVector& commands, const CORE::CString& description, CORE::CString& problem );

    /** The pose of the clip at a time, bone by bone of the skeleton; bones without a track keep their bind transform */
    bool SamplePose( Float32 time, ANIMATION::CPose& pose, CORE::CString& problem ) const;

    /*
     *  Groups: the steps run from BeginGroup() to EndGroup() become one step of the history
     */

    /** False when a group is open already or no clip is being authored */
    bool BeginGroup( void );

    /** The steps of the group become one step with this description; a group without steps leaves the history as it was */
    void EndGroup( const CORE::CString& description );

    /** Takes the steps of the group back; the history is as it was before the group */
    void CancelGroup( void );

    bool IsGroupOpen( void ) const;

    /*
     *  History
     */

    bool Undo( void );
    bool Redo( void );
    bool CanUndo( void ) const;
    bool CanRedo( void ) const;
    CORE::CString GetUndoDescription( void ) const;
    CORE::CString GetRedoDescription( void ) const;

    /** The author of the step Undo() takes back, of the step Redo() applies again; empty when there is none */
    CORE::CString GetUndoAuthor( void ) const;
    CORE::CString GetRedoAuthor( void ) const;

    /** The serial of the step Undo() takes back, unique among the steps of the process; 0 when there is nothing to undo */
    UInt64 GetUndoSerial( void ) const;

    /** Whether the step of a serial applies: it can be undone */
    bool IsApplied( UInt64 serial ) const;

    /** Whether a step of the history that can be undone is of another author than 'author' */
    bool HasStepsOfOtherAuthors( const CORE::CString& author ) const;

    /** Goes up with every change of the clip, of the history and of the saved state */
    UInt32 GetRevision( void ) const;

    /** The author the steps from now on are kept with: CRigEditHistory::UserAuthor by default, empty sets that */
    void SetAuthor( const CORE::CString& author );
    const CORE::CString& GetAuthor( void ) const;

    /*
     *  Saving
     */

    /** The clip as it is, in the space of the skeleton it is authored on, with a licence when it has none. False with the reason */
    bool MakeSkeletonClip( ANIMATION::CAnimationClip& clip, CORE::CString& problem ) const;

    /**
     *  The clips to save: with a mapping one role space clip per profile whose bones the clip keys (tags without a profile
     *  prefix get it), else the skeleton space clip. 'kinds' receives the profile of each, "skeleton" for skeleton space
     */
    bool MakeClipsToSave( const ANIMATION::TRigMappingPtr& mapping, TClipVector& clips, CORE::CString::StringVector& kinds, CORE::CString& problem ) const;

    /** The keyed bones of the clip */
    void GetKeyedTargets( CORE::CString::StringSet& targets ) const;

    /** The clip in words: name, length, loop, tracks, keys, events, saved state */
    CORE::CString Describe( void ) const;

    /** A short name of a channel: rotation, position, scale, curve */
    static const char* GetChannelName( ANIMATION::TAnimationTrackChannel channel );

    /** The channel of a short name; false for another name */
    static bool ParseChannelName( const CORE::CString& name, ANIMATION::TAnimationTrackChannel& channel );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** A step of the history: the commands it ran, in order */
    class SStep
    {
        public:

        TCommandVector commands;
        CORE::CString description;
        CORE::CString author;
        UInt64 serial;

        SStep( void ) : commands(), description(), author(), serial( 0 ) {}
    };
    typedef GUCEF::vector< SStep > TStepVector;

    /** Runs the commands as one step (all of them or, when one refuses, none); takes them over */
    bool Run( TCommandVector& commands, const CORE::CString& description, CORE::CString& problem );

    bool Start( const ANIMATION::CAnimationClip& clip, const ANIMATION::TSkeletonDefinitionPtr& skeleton, bool reduce, CORE::CString& problem );

    bool MakePasteCommands( const ANIMATION::CPose& pose, const CORE::CString::StringVector& bones, Float32 time, TCommandVector& commands, CORE::CString& problem ) const;

    static void DeleteSteps( TStepVector& steps );

    void Changed( void );

    CClipAuthoring( const CClipAuthoring& src );
    CClipAuthoring& operator=( const CClipAuthoring& src );

    private:

    ANIMATION::CAnimationClipEditor m_editor;
    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    TStepVector m_undo;
    TStepVector m_redo;
    Int32 m_savedDepth;                     /**< the undo depth of the saved state, -1 when it cannot be reached */
    ANIMATION::CPose m_copied;
    bool m_hasCopied;
    CORE::CString m_modelPath;
    CORE::CString::StringVector m_savedPaths;
    CORE::CString m_author;                 /**< the author of the steps run now */
    Int32 m_groupDepth;                     /**< the undo depth where the open group started, -1 without a group */
    Int32 m_groupSavedDepth;                /**< the saved depth when the group started */
    TStepVector m_groupRedo;                /**< the steps to redo when the group started, kept aside */
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCLIPAUTHORING_H ? */

/*
 *  AssetWorkbenchLib: the typed automation facade of the workbench session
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H
#include "AssetWorkbenchLib_CWorkbenchAutomationResult.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H
#include "gucefANIMATION_CClipQualityAnalyzer.h"
#define GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H
#endif /* GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H ? */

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
 *  The typed facade over the session of the workbench: the asset that is open, the mode, the selection of joints, the rig edit
 *  session and its history, and pictures of the 3D view. The developer console (CWorkbenchConsoleCommands) and automation
 *  callers work through it, so that both take the same path.
 *
 *  Every method is synchronous and for the main thread, the thread that made the facade; on another thread it does nothing
 *  and answers STATUS_WRONG_THREAD (other threads post a CWorkbenchAutomationCommand to a CWorkbenchAutomationInbox). Each
 *  answers a status of CWorkbenchAutomationResult with a message for a person, and fills typed values where it has them.
 *  Work that goes on after the call (automatic weights, a cook, a photo) answers STATUS_STARTED.
 *
 *  Edits are made with the author of the facade (SetAuthor(), CAuthorScope): the person at the workbench by default, an agent
 *  through MakeAgentAuthor(). The rig edit history and the clip history keep it per step. An agent undoes and redoes only its
 *  own steps (STATUS_NOT_OWN_CHANGE otherwise); the person undoes whatever is on top.
 *
 *  Animation: the rig mapping of the model that is shown (the auto mapper's proposal, changes by role, the mapping file) and
 *  clips by id: "authored" for the clip being authored (the draft that generating, retargeting and editing make), "source:<name>"
 *  for a source of the time line, "library:<VFS path>" for a clip of the clip library.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAutomation
{
    public:

    typedef CWorkbenchAutomationResult::EStatus TStatus;
    typedef MATH::CTPoint3D< Float32 > TPoint;
    typedef MATH::CTVector3D< Float32 > TVector;

    /** The rig edit session */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SRigEditState
    {
        public:

        bool active;
        bool loading;
        bool busy;                          /**< loading, weighting, cooking or exporting */
        CRigEditSession::EMode mode;
        UInt32 revision;                    /**< raised by every change of the scene of the session */
        UInt32 appliedCount;                /**< the operations that apply */
        UInt32 historyCount;                /**< the operations kept, those to redo included */
        bool modified;
        bool canUndo;
        bool canRedo;
        CORE::CString undoAuthor;
        CORE::CString redoAuthor;
        CORE::CString documentLocation;

        SRigEditState( void );
    };

    /** The session as a whole */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SSessionInfo
    {
        public:

        CORE::CString openAsset;            /**< the VFS path of what is shown, empty for nothing */
        CORE::CString mode;                 /**< the id of the mode (workspace) that is shown */
        CORE::CString::StringVector modes;  /**< the ids of the modes */
        bool busy;
        bool rigDirty;
        bool clipDirty;
        bool hasSkeleton;
        UInt32 jointCount;                  /**< the nodes of the skeleton shown, an armature node above the joints included */
        Int32 boneCount;                    /**< the joints of the skins of the rig edit, -1 without a rig edit */
        CORE::CString::StringVector selectedJoints;
        SRigEditState rig;
        CORE::CString author;

        SSessionInfo( void );
    };

    /** A joint of the skeleton that is shown */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SJointInfo
    {
        public:

        CORE::CString name;
        CORE::CString parent;               /**< empty for a root */
        UInt32 childCount;
        TPoint position;                    /**< as posed, in the space of the model */
        TPoint bindPosition;
        UInt32 influencedVertices;

        SJointInfo( void );
    };
    typedef GUCEF::vector< SJointInfo > TJointInfoVector;

    /** An operation of the rig edit history */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SRigEditEntry
    {
        public:

        CORE::CString op;
        CORE::CString bone;
        CORE::CString author;
        bool applied;                       /**< before the cursor; false for an operation that was undone */

        SRigEditEntry( void );
    };
    typedef GUCEF::vector< SRigEditEntry > TRigEditEntryVector;

    /** A role of the rig mapping in use */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SMappingEntry
    {
        public:

        CORE::CString profile;
        CORE::CString role;
        CORE::CString::StringVector bones;  /**< one; for a chain role its bones in order */
        Float32 confidence;                 /**< of the proposal for the bones it proposed, 1 for bones someone chose */
        CORE::CString source;               /**< auto (as proposed), user or agent */
        bool required;

        SMappingEntry( void );
    };
    typedef GUCEF::vector< SMappingEntry > TMappingEntryVector;

    /** The rig mapping in use */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SMappingInfo
    {
        public:

        bool mapped;                                /**< a mapping is in use */
        CORE::CString description;
        TMappingEntryVector entries;
        CORE::CString::StringVector unmappedRequired;   /**< "<profile>.<role>" of required roles without a bone */
        CORE::CString::StringVector warnings;       /**< of the proposal */
        Float32 fit;                                /**< of the proposal */
        CORE::CString document;                     /**< where SaveRigMapping() writes, empty when the model has no place */

        SMappingInfo( void );
    };

    /** A change of the rig mapping: a role ("<profile>.<role>") and its bone, "<first>..<last>" for a chain, empty to clear it */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SMappingChange
    {
        public:

        CORE::CString role;
        CORE::CString bone;

        SMappingChange( void );
        SMappingChange( const CORE::CString& roleName, const CORE::CString& boneName );
    };
    typedef GUCEF::vector< SMappingChange > TMappingChangeVector;

    /** A clip as the session knows it */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SClipInfo
    {
        public:

        CORE::CString id;                   /**< authored, source:<name> or library:<VFS path> */
        CORE::CString name;
        CORE::CString source;               /**< model (a clip of the model), placeholder (a stand-in motion every humanoid mapping gets), library or draft (the clip being authored) */
        Float32 seconds;
        bool loop;
        bool rootMotion;
        CORE::CString::StringVector tags;
        CORE::CString profile;              /**< of a role space clip, empty in skeleton space */
        CORE::CString licence;
        CORE::CString origin;               /**< where the clip came from */
        CORE::CString path;                 /**< the VFS path of a library clip */

        SClipInfo( void );
    };
    typedef GUCEF::vector< SClipInfo > TClipInfoVector;

    /** The filters of SearchClips(); every one that is set has to hold */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SClipQuery
    {
        public:

        CORE::CString text;                 /**< words in the name, path, tags or origin */
        CORE::CString::StringVector tags;   /**< tag prefixes, each one has to match */
        CORE::CString profile;
        Int32 loop;                         /**< -1 any, 0 one-shot, 1 looping */
        Float32 minSeconds;                 /**< below 0: no bound */
        Float32 maxSeconds;
        CORE::CString source;               /**< model, placeholder, library, draft or empty for all */

        SClipQuery( void );
    };

    /** A change of the clip being authored; the members each kind uses are named with it */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SClipEdit
    {
        public:

        enum EKind
        {
            KIND_SET_KEY = 0            ,   /**< bone, channel, time, values: rotation as 3 degrees about x, y, z from the bind rotation or a quaternion x, y, z, w; position or scale 3 */
            KIND_MOVE_KEYS              ,   /**< from, to, offset; bone and channel optional */
            KIND_REMOVE_KEYS            ,   /**< from, to; bone and channel optional */
            KIND_SET_TANGENT            ,   /**< bone, channel, text (Linear, Step, Smooth or an easing function name); time optional */
            KIND_MIRROR_POSE            ,   /**< from, to; both below 0 for the whole clip */
            KIND_PASTE_POSE             ,   /**< sourceTime, time, bones (empty: all) */
            KIND_SET_INFO               ,   /**< text (name, empty keeps it), seconds (0 keeps it), loop (-1 keeps it), tags (hasTags) */
            KIND_SET_EVENT              ,   /**< time, text */
            KIND_REMOVE_EVENT           ,   /**< index */
            KIND_SET_SYNC_MARKER        ,   /**< time, text */
            KIND_REMOVE_SYNC_MARKER         /**< index */
        };

        EKind kind;
        CORE::CString bone;
        CORE::CString channel;              /**< rotation (default), position or scale */
        Float32 time;
        Float32 from;
        Float32 to;
        Float32 offset;
        Float32 sourceTime;
        Float32 values[ 4 ];
        UInt32 valueCount;
        CORE::CString text;
        CORE::CString::StringVector bones;
        CORE::CString::StringVector tags;
        bool hasTags;
        Float32 seconds;
        Int32 loop;
        UInt32 index;

        SClipEdit( void );
    };
    typedef GUCEF::vector< SClipEdit > TClipEditVector;

    /** Gives the facade an author for the time of a scope */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CAuthorScope
    {
        public:

        CAuthorScope( CWorkbenchAutomation& automation, const CORE::CString& author );
        ~CAuthorScope();

        private:

        CAuthorScope( const CAuthorScope& src );
        CAuthorScope& operator=( const CAuthorScope& src );

        CWorkbenchAutomation& m_automation;
        CORE::CString m_previous;
    };

    /** On the main thread: the thread that makes it is the one its methods work on */
    explicit CWorkbenchAutomation( CWorkbenchShell& shell );

    ~CWorkbenchAutomation();

    CWorkbenchShell& GetShell( void );

    bool IsOnMainThread( void ) const;

    /*
     *  Author
     */

    /** The author of the edits from now on; empty is CRigEditHistory::UserAuthor */
    void SetAuthor( const CORE::CString& author );
    const CORE::CString& GetAuthor( void ) const;
    bool IsAgent( void ) const;

    /** The author of the edits of an agent: CRigEditHistory::AgentAuthorPrefix and the name of its client */
    static CORE::CString MakeAgentAuthor( const CORE::CString& clientName );

    /*
     *  Session
     */

    TStatus GetSessionInfo( SSessionInfo& info, CORE::CString& message );

    /** Shows an asset of the VFS */
    TStatus OpenAsset( const CORE::CString& vfsPath, CORE::CString& message );

    /**
     *  Opens a window on the line of a cook target (ogre, ogrenext) that shows the asset ("show in target"): an asset of the VFS, or
     *  the asset that is shown when 'vfsPath' is empty. STATUS_INVALID_ARGUMENT for a name that is no cook target, STATUS_FAILED when
     *  the window cannot be made
     */
    TStatus ShowInTarget( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& message );

    /** Mounts and shows a folder, archive or file of the disk */
    TStatus OpenLocation( const CORE::CString& diskPath, CORE::CString& message );

    /** Shows a mode: catalog, import, photobooth, animator, rigging */
    TStatus SetMode( const CORE::CString& modeId, CORE::CString& message );

    TStatus GetSelection( CORE::CString::StringVector& joints, CORE::CString& message );

    /** Selects joints of the skeleton that is shown (none clears the selection); every name has to be a joint */
    TStatus SetSelection( const CORE::CString::StringVector& joints, CORE::CString& message );

    /*
     *  Rig
     */

    TStatus GetJoints( TJointInfoVector& joints, CORE::CString& message );

    /** Where a joint is, posed and in its bind pose, in the space of the model */
    TStatus GetJointPosition( const CORE::CString& joint, TPoint& posed, TPoint& rest, CORE::CString& message );

    TStatus GetRigEditState( SRigEditState& state, CORE::CString& message );

    /** Starts the rig edit session in a mode (STATUS_STARTED while the rig is read) */
    TStatus StartRigEdit( CRigEditSession::EMode mode, CORE::CString& message );

    /** Ends the rig edit session; without 'discard' edits that are not saved refuse it */
    TStatus StopRigEdit( bool discard, CORE::CString& message );

    /** Moves a joint by an offset, turns it about an axis, places it at a point: in the space of the model */
    TStatus MoveJoint( const CORE::CString& joint, const TVector& offset, CORE::CString& message );
    TStatus RotateJoint( const CORE::CString& joint, const TVector& axis, Float32 degrees, CORE::CString& message );
    TStatus PlaceJoint( const CORE::CString& joint, const TPoint& position, CORE::CString& message );

    /** Every joint back in its rest pose (the pose, not the rig) */
    TStatus ResetPose( CORE::CString& message );

    /** Sets the bind transform of a bone, in the space of the model */
    TStatus SetBind( const CORE::CString& bone, const MATH::TFloat32Matrix4D& bindWorld, bool childrenFollow, CORE::CString& message );

    /** Applies operations of a rig edit document (CRigEditOperations makes them) as one step of the history */
    TStatus ApplyRigOperations( const CRigEditHistory::TOperationVector& operations, CORE::CString& message );

    TStatus InsertBone( const CORE::CString& bone, CORE::CString& message );
    TStatus DeleteBones( const CORE::CString::StringVector& bones, CORE::CString& message );
    TStatus RenameBone( const CORE::CString& from, const CORE::CString& to, CORE::CString& message );
    /** An empty parent makes the bone a root */
    TStatus ReparentBone( const CORE::CString& bone, const CORE::CString& parent, CORE::CString& message );
    TStatus MirrorBones( const CORE::CString::StringVector& bones, CORE::CString& message );
    /** Automatic weights for bones (the selection when empty); STATUS_STARTED */
    TStatus AutoWeights( const CORE::CString::StringVector& bones, CORE::CString& message );
    /** As above, the new weights blended into those of 'attach' (empty: the parent of the first bone) */
    TStatus AutoWeights( const CORE::CString::StringVector& bones, const CORE::CString& attach, CORE::CString& message );
    /** Stops the automatic weights that run, nothing of them is committed; STATUS_NOT_POSSIBLE when none run */
    TStatus CancelAutoWeights( CORE::CString& message );

    /** Undoes or redoes up to 'steps' steps; 'done' says how many. An agent stops at a step of another author */
    TStatus UndoRig( UInt32 steps, UInt32& done, CORE::CString& message );
    TStatus RedoRig( UInt32 steps, UInt32& done, CORE::CString& message );

    TStatus SaveRig( CORE::CString& message );

    /** Applies the rig edits and cooks the model with them; STATUS_STARTED */
    TStatus CookRig( CORE::CString& message );

    TStatus GetRigEdits( TRigEditEntryVector& entries, CORE::CString& message );

    /*
     *  Rig mapping
     */

    /** The mapping in use on the model that is shown, by role with confidence and source */
    TStatus GetRigMapping( SMappingInfo& info, CORE::CString& message );

    /** The proposal of the auto mapper (ASSETCONVERTER::CRigMappingLookup), for one primary profile when one is named; applies nothing */
    TStatus ProposeRigMapping( const CORE::CString& profile, ANIMATION::CRigMappingProposal& proposal, CORE::CString& message );

    /**
     *  Changes the mapping in use: starts from the proposal (of 'profile' when named) with 'acceptProposal', else from the mapping in
     *  use, then applies the changes in order; all or nothing. The roles changed are kept with the author of the facade
     */
    TStatus SetRigMapping( const CORE::CString& profile, bool acceptProposal, const TMappingChangeVector& changes, CORE::CString& message );

    /** Writes the mapping in use as the mapping file of the model (CWorkbenchAnimation::SaveMapping()); STATUS_STARTED while it reads the skeleton */
    TStatus SaveRigMapping( CORE::CString& message );

    /*
     *  Clips
     */

    /** The clips of the model (sources of the time line), of the clip library and the clip being authored that pass the filters */
    TStatus SearchClips( const SClipQuery& query, TClipInfoVector& clips, CORE::CString& message );

    /** A clip by id */
    TStatus GetClip( const CORE::CString& id, ANIMATION::TAnimationClipPtr& clip, SClipInfo& info, CORE::CString& message );

    /** Poses the model with a clip at a time, paused; "none" shows the bind pose */
    TStatus ShowClip( const CORE::CString& id, Float32 seconds, CORE::CString& message );

    /** What the model shows: the id of the clip ("none" for nothing) and the time */
    TStatus GetShownClip( CORE::CString& id, Float32& seconds, CORE::CString& message );

    /**
     *  A clip of another skeleton or of a profile baked onto the model (ANIMATION::CRetargeter) as the clip being authored under a
     *  new name; it replaces the clip being authored unless that has steps of another author that are not saved. 'rootMotion': keep (default) or inplace (the root motion is dropped). 'unmapped' receives the roles the clip moves
     *  that the mapping has no bone for
     */
    TStatus RetargetClip( const CORE::CString& sourceId, const CORE::CString& name, const CORE::CString& rootMotion,
                          CORE::CString::StringVector& unmapped, CORE::CString& message );

    /**
     *  A clip of a procedural generator of ANIMATION::CProceduralClipGeneratorRegistry baked for the model as the clip being
     *  authored (replaced as by RetargetClip()): whole cycles, as many as come closest to 'seconds' (one when 0); 'loop' -1 keeps the
     *  generator's (looping).
     *  'used' receives the settings as the generator took them, the cycles and the length
     */
    TStatus GenerateClip( const CORE::CString& generator, const CORE::CDataNode& parameters, const CORE::CString& name, Float32 seconds,
                          Int32 loop, CORE::CDataNode& used, CORE::CString& message );

    /** Changes the clip being authored as one step of the clip history: all of the edits or, when one is refused, none */
    TStatus EditClip( const TClipEditVector& edits, CORE::CString& message );

    /** Checks a clip on the skeleton of the model with its mapping (ANIMATION::CClipQualityAnalyzer) */
    TStatus CheckClip( const CORE::CString& id, const ANIMATION::CClipQualityAnalyzer::SSettings& settings,
                       ANIMATION::CClipQualityAnalyzer::SResult& result, CORE::CString& message );

    /** Saves the clip being authored into the clip library, with a new name or tags first when given; 'written' receives the VFS paths */
    TStatus SaveClip( const CORE::CString& name, const CORE::CString::StringVector* tags, CORE::CString::StringVector& written, CORE::CString& message );

    /** Undoes or redoes up to 'steps' steps of the clip history; an agent stops at a step of another author */
    TStatus UndoClip( UInt32 steps, UInt32& done, CORE::CString& message );
    TStatus RedoClip( UInt32 steps, UInt32& done, CORE::CString& message );

    /*
     *  Capture
     */

    /** The settings of a picture of the 3D view: those of the photobooth with another size */
    CPhotoboothSettings MakeCaptureSettings( UInt32 width, UInt32 height ) const;

    /** A picture of the 3D view as it is, in memory only; the scene and the view stay as they are */
    TStatus CaptureView( const CPhotoboothSettings& settings, CPhotoboothResult& result, CORE::CString& message );

    /**
     *  A picture in memory from the camera of the settings (yaw, pitch, the frame: auto frames the model, keep takes the target and
     *  distance); the names of joints face that camera. The view of the person is put back afterwards
     */
    TStatus CaptureCamera( const CPhotoboothSettings& settings, CPhotoboothResult& result, CORE::CString& message );

    /** Takes a photo with the photobooth, whose files it writes; STATUS_STARTED */
    TStatus TakePhoto( const CPhotoboothSettings& settings, CORE::CString& message );

    /*
     *  The changes of store assets that are not published, and the revisions of the service (the controller of the shell):
     *  the console and the session tools ask through these, the requests to the service run on a pool
     */

    /** A changed entry of a working copy; a copy that is publishing without a change left is one entry without a key */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SChangeEntry
    {
        public:

        CORE::CString servicePath;
        CORE::CString assetPath;
        CORE::CString assetId;
        CORE::CString packId;
        Int64 baseRevision;                 /**< -1 while it is not known */
        CORE::CString entryKey;
        CORE::CString kind;
        CORE::CString tier;
        CORE::CString targetId;
        CORE::CString change;               /**< new, modified or removed */
        UInt64 sizeBytes;
        CORE::CString state;                /**< editing or publishing */
        CORE::CString problem;              /**< of the last publication that failed */

        SChangeEntry( void );
    };
    typedef GUCEF::vector< SChangeEntry > TChangeEntryVector;

    TStatus ListChanges( TChangeEntryVector& entries, CORE::CString& message );

    /** The diff of an entry (empty key: the first changed entry) of the copy of an asset: its id, its service path, its path in the pack or its file name */
    TStatus DiffChange( const CORE::CString& asset, const CORE::CString& entryKey, CORE::CString& diff, CORE::CString& message );

    /** Discards entries (none named: all) of the copy of an asset */
    TStatus DiscardChanges( const CORE::CString& asset, const CORE::CString::StringVector& entryKeys, CORE::CString::StringVector& discarded, CORE::CString& message );

    /** Starts a preview or a publication with the notes of the assets named (none: every copy with changes); STATUS_STARTED */
    TStatus PublishChanges( const CORE::CString& notes, const CORE::CString::StringVector& assets, bool apply, CORE::CString& message );

    /** Whether a publication runs, and the result of the last one that ended */
    TStatus GetPublishState( bool& busy, CWorkbenchChangeSet::SPublishResult& result, bool& wasApply, CORE::CString& message );

    /** Reads the history of an asset; STATUS_STARTED, the answer by GetAssetHistory() */
    TStatus RequestAssetHistory( const CORE::CString& assetId, CORE::CString& message );

    /** The history as GetAssetRevisions() of the service gave it; STATUS_NOT_POSSIBLE while it is read */
    TStatus GetAssetHistory( const CORE::CString& assetId, CORE::CDataNode& history, CORE::CString& message );

    /** Makes a revision of an asset current again with notes; STATUS_STARTED, the outcome by GetMakeCurrentState() */
    TStatus MakeRevisionCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& notes, CORE::CString& message );

    TStatus GetMakeCurrentState( bool& busy, CWorkbenchChangeSet::SPackPublication& outcome, CORE::CString& message );

    /** Fetches a revision and the current revision of an asset to compare them; STATUS_STARTED, the text by GetComparison() */
    TStatus CompareRevision( const CORE::CString& assetId, Int64 revision, CORE::CString& message );

    /** Whether a comparison runs, and the comparison that ended last for people (CAssetHistoryForm::DescribeComparison()) */
    TStatus GetComparison( bool& busy, CORE::CString& text, CORE::CString& message );

    /**
     *  Puts the files of a revision into the working copy of the asset, based on the current revision (Edit from this revision of
     *  the History tab). Any asset of the store, named by its id. Pending changes of the copy are only
     *  replaced with 'replacePending'; STATUS_NOT_POSSIBLE without it. STATUS_STARTED, the outcome by GetEditFromRevisionState()
     */
    TStatus EditFromRevision( const CORE::CString& assetId, Int64 revision, bool replacePending, CORE::CString& message );

    /** Whether an edit from a revision is being started, and how the last one ended: 'baseRevision' -1 when it failed */
    TStatus GetEditFromRevisionState( bool& busy, bool& succeeded, Int64& baseRevision, CORE::CString& message );

    private:

    bool FindChangedCopy( const CORE::CString& asset, CAssetWorkingCopy& copy, CORE::CString& message ) const;

    bool RefuseOffMainThread( CORE::CString& message ) const;
    static TStatus Answer( bool done );
    CPhotoboothMode* GetPhotobooth( CORE::CString& message ) const;
    CWorkbenchAnimation* GetAnimation( CORE::CString& message ) const;
    bool ApplyClipEdit( const SClipEdit& edit, CORE::CString& problem );
    void ForgetMappingAuthorsOfOtherModels( void );

    CWorkbenchAutomation( const CWorkbenchAutomation& src );
    CWorkbenchAutomation& operator=( const CWorkbenchAutomation& src );

    private:

    CWorkbenchShell& m_shell;
    TThreadId m_mainThreadId;
    CORE::CString m_author;
    CORE::CString::StringMap m_mappingAuthors;      /**< "<profile>.<role>" to the author that set it last */
    UInt32 m_mappingSerial;                         /**< the attach serial of the animator the authors are of */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

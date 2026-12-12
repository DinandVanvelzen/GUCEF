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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#include "AssetWorkbenchLib_CRigEditHistory.h"
#define ASSETWORKBENCHLIB_CRIGEDITHISTORY_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITHISTORY_H ? */

#include "AssetWorkbenchLib_CClipAuthoring.h"

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CClipAuthoring::ChangedEvent = "GUCEF::ASSETWORKBENCH::CClipAuthoring::ChangedEvent";
const Float32 CClipAuthoring::RoleSpaceSampleRate = 30.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

MT::CTAtomic< UInt32 > g_clipStepSerial( 0 );

UInt64
NextStepSerial( void )
{
    return (UInt64) ++g_clipStepSerial;
}

/** Half the room around the time of a key that finds it */
const Float32 KeyMargin = 0.0005f;

/** A translation that differs more than this from the bind place is keyed */
const Float32 MovedDistance = 1.0e-4f;

const char* const ChannelNames[ ANIMATION::ANIMATIONTRACKCHANNEL_COUNT ] = { "rotation", "position", "scale", "curve" };

/** Orders keys by time, earliest first */
bool
EarlierKey( const CClipAuthoring::SKeyId& a, const CClipAuthoring::SKeyId& b )
{
    return a.time < b.time;
}

bool
LaterKey( const CClipAuthoring::SKeyId& a, const CClipAuthoring::SKeyId& b )
{
    return a.time > b.time;
}

bool
Refuse( CORE::CString& problem, const CORE::CString& reason )
{
    problem = reason;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipAuthoring::SKeyId::SKeyId( void )
    : target()
    , channel( ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION )
    , time( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipAuthoring::SKeyId::SKeyId( const CORE::CString& keyTarget, ANIMATION::TAnimationTrackChannel keyChannel, Float32 keyTime )
    : target( keyTarget )
    , channel( keyChannel )
    , time( keyTime )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CClipAuthoring::CClipAuthoring( void )
    : CORE::CNotifier()
    , m_editor()
    , m_skeleton()
    , m_undo()
    , m_redo()
    , m_savedDepth( 0 )
    , m_copied()
    , m_hasCopied( false )
    , m_modelPath()
    , m_savedPaths()
    , m_author( CRigEditHistory::UserAuthor )
    , m_groupDepth( -1 )
    , m_groupSavedDepth( 0 )
    , m_groupRedo()
    , m_revision( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CClipAuthoring::~CClipAuthoring()
{GUCEF_TRACE;

    DeleteSteps( m_undo );
    DeleteSteps( m_redo );
    DeleteSteps( m_groupRedo );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CClipAuthoring::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CClipAuthoring";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::DeleteSteps( TStepVector& steps )
{GUCEF_TRACE;

    for ( size_t s=0; s<steps.size(); ++s )
        for ( size_t c=0; c<steps[ s ].commands.size(); ++c )
            GUCEF_DELETE steps[ s ].commands[ c ];
    steps.clear();
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::Changed( void )
{GUCEF_TRACE;

    ++m_revision;
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::Start( const ANIMATION::CAnimationClip& clip, const ANIMATION::TSkeletonDefinitionPtr& skeleton, bool reduce, CORE::CString& problem )
{GUCEF_TRACE;

    const ANIMATION::CClipBaker::SSettings settings;
    // a clip that does not open leaves the session as it was
    if ( !m_editor.Open( clip, reduce ? &settings : GUCEF_NULL ) )
        return Refuse( problem, "the clip cannot be opened for editing (the log says why)" );
    m_skeleton = skeleton;
    DeleteSteps( m_undo );
    DeleteSteps( m_redo );
    DeleteSteps( m_groupRedo );
    m_groupDepth = -1;
    m_savedPaths.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::New( const ANIMATION::TSkeletonDefinitionPtr& skeleton, const CORE::CString& name, Float32 duration, CORE::CString& problem )
{GUCEF_TRACE;

    if ( skeleton.IsNULL() )
        return Refuse( problem, "no model with a skeleton is shown" );
    if ( !( duration > 0.0f && duration <= 600.0f ) )
        return Refuse( problem, "the length has to be above 0 and at most 600 seconds" );
    ANIMATION::CAnimationClip clip;
    ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    info.name = name.IsNULLOrEmpty() ? CORE::CString( "new clip" ) : name;
    info.duration = duration;
    info.frameRate = RoleSpaceSampleRate;
    info.loop = false;
    info.space = ANIMATION::ANIMATIONCLIPSPACE_SKELETON;
    info.skeletonId = skeleton->GetId();
    info.skeletonHash = skeleton->GetContentHash();
    info.source = "authored in the AssetWorkbench";
    if ( !Start( clip, skeleton, false, problem ) )
        return false;
    m_savedDepth = 0;
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::EditCopy( const ANIMATION::CAnimationClip& clip, const ANIMATION::TSkeletonDefinitionPtr& skeleton, const ANIMATION::TRigMappingPtr& mapping,
                          const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    if ( skeleton.IsNULL() )
        return Refuse( problem, "no model with a skeleton is shown" );
    ANIMATION::CAnimationClip copy;
    if ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space )
    {
        // on the skeleton through the mapping, as it plays
        if ( mapping.IsNULL() || GUCEF_NULL == mapping->FindBinding( clip.GetInfo().profileId ) )
            return Refuse( problem, "the clip is for the profile " + clip.GetInfo().profileId + ", which the rig mapping does not bind" );
        const ANIMATION::CRetargeter retargeter( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        if ( !retargeter.Bake( clip, *skeleton, *mapping, copy, RoleSpaceSampleRate ) )
            return Refuse( problem, "the clip cannot be baked onto the skeleton" );
    }
    else
        copy = clip;
    ANIMATION::CAnimationClipInfo& info = copy.GetInfo();
    const CORE::CString from = info.name;
    info.name = name.IsNULLOrEmpty() ? from + " copy" : name;
    info.space = ANIMATION::ANIMATIONCLIPSPACE_SKELETON;
    info.profileId.Clear();
    info.skeletonId = skeleton->GetId();
    info.skeletonHash = skeleton->GetContentHash();
    info.source = "authored in the AssetWorkbench from " + from + ( info.source.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + info.source + ")" );
    // tags with the prefix of the profile of the copy lose it: the save gives each clip that of its profile
    const CORE::CString prefix = clip.GetInfo().profileId + "/";
    for ( size_t t=0; t<info.tags.size(); ++t )
        if ( !clip.GetInfo().profileId.IsNULLOrEmpty() && info.tags[ t ].StartsWith( prefix ) )
            info.tags[ t ] = info.tags[ t ].SubstrFromRange( prefix.Length(), info.tags[ t ].Length() );
    if ( !Start( copy, skeleton, true, problem ) )
        return false;
    // a copy is new: not saved until it is
    m_savedDepth = -1;
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::Close( void )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
        return;
    m_editor.Close();
    m_skeleton = ANIMATION::TSkeletonDefinitionPtr();
    DeleteSteps( m_undo );
    DeleteSteps( m_redo );
    DeleteSteps( m_groupRedo );
    m_groupDepth = -1;
    m_savedDepth = 0;
    m_savedPaths.clear();
    m_modelPath.Clear();
    Changed();
}

/*-------------------------------------------------------------------------*/

bool CClipAuthoring::IsOpen( void ) const { return m_editor.IsOpen(); }
bool CClipAuthoring::IsModified( void ) const { return m_editor.IsOpen() && m_savedDepth != (Int32) m_undo.size(); }
const ANIMATION::TAnimationClipPtr& CClipAuthoring::GetClip( void ) const { return m_editor.GetClip(); }
const ANIMATION::CAnimationClipEditor& CClipAuthoring::GetEditor( void ) const { return m_editor; }
const ANIMATION::TSkeletonDefinitionPtr& CClipAuthoring::GetSkeleton( void ) const { return m_skeleton; }
void CClipAuthoring::SetModelPath( const CORE::CString& path ) { m_modelPath = path; }
void CClipAuthoring::SetSkeleton( const ANIMATION::TSkeletonDefinitionPtr& skeleton ) { if ( !skeleton.IsNULL() ) m_skeleton = skeleton; }
const CORE::CString& CClipAuthoring::GetModelPath( void ) const { return m_modelPath; }
const CORE::CString::StringVector& CClipAuthoring::GetSavedPaths( void ) const { return m_savedPaths; }
void CClipAuthoring::SetSavedPaths( const CORE::CString::StringVector& paths ) { m_savedPaths = paths; }
bool CClipAuthoring::HasCopiedPose( void ) const { return m_hasCopied; }
bool CClipAuthoring::CanUndo( void ) const { return !m_undo.empty(); }
bool CClipAuthoring::CanRedo( void ) const { return !m_redo.empty(); }
CORE::CString CClipAuthoring::GetUndoDescription( void ) const { return m_undo.empty() ? CORE::CString::Empty : m_undo.back().description; }
CORE::CString CClipAuthoring::GetRedoDescription( void ) const { return m_redo.empty() ? CORE::CString::Empty : m_redo.back().description; }
CORE::CString CClipAuthoring::GetUndoAuthor( void ) const { return m_undo.empty() ? CORE::CString::Empty : m_undo.back().author; }
CORE::CString CClipAuthoring::GetRedoAuthor( void ) const { return m_redo.empty() ? CORE::CString::Empty : m_redo.back().author; }
UInt64 CClipAuthoring::GetUndoSerial( void ) const { return m_undo.empty() ? 0 : m_undo.back().serial; }

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::IsApplied( UInt64 serial ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_undo.size(); ++i )
        if ( m_undo[ i ].serial == serial )
            return true;
    return false;
}
void CClipAuthoring::SetAuthor( const CORE::CString& author ) { m_author = author.IsNULLOrEmpty() ? CRigEditHistory::UserAuthor : author; }
const CORE::CString& CClipAuthoring::GetAuthor( void ) const { return m_author; }
UInt32 CClipAuthoring::GetRevision( void ) const { return m_revision; }

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::MarkSaved( void )
{GUCEF_TRACE;

    m_savedDepth = (Int32) m_undo.size();
    Changed();
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::Run( TCommandVector& commands, const CORE::CString& description, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
    {
        for ( size_t c=0; c<commands.size(); ++c )
            GUCEF_DELETE commands[ c ];
        commands.clear();
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    }
    if ( commands.empty() )
        return Refuse( problem, "there is nothing to change" );
    for ( size_t c=0; c<commands.size(); ++c )
    {
        if ( m_editor.Execute( *commands[ c ] ) )
            continue;
        // all or nothing
        problem = "the change is refused: " + commands[ c ]->GetDescription();
        for ( size_t u=c; u>0; --u )
            m_editor.Undo( *commands[ u-1 ] );
        for ( size_t d=0; d<commands.size(); ++d )
            GUCEF_DELETE commands[ d ];
        commands.clear();
        return false;
    }
    // a new change after undo: what was undone is gone, and so is a saved state that was undone
    DeleteSteps( m_redo );
    if ( m_savedDepth > (Int32) m_undo.size() )
        m_savedDepth = -1;
    SStep step;
    step.commands = commands;
    step.description = description;
    step.author = m_author;
    step.serial = NextStepSerial();
    m_undo.push_back( step );
    commands.clear();
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::Undo( void )
{GUCEF_TRACE;

    if ( m_undo.empty() || m_groupDepth >= 0 )
        return false;
    SStep step = m_undo.back();
    m_undo.pop_back();
    for ( size_t c=step.commands.size(); c>0; --c )
        m_editor.Undo( *step.commands[ c-1 ] );
    m_redo.push_back( step );
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::Redo( void )
{GUCEF_TRACE;

    if ( m_redo.empty() || m_groupDepth >= 0 )
        return false;
    SStep step = m_redo.back();
    m_redo.pop_back();
    for ( size_t c=0; c<step.commands.size(); ++c )
        m_editor.Execute( *step.commands[ c ] );
    m_undo.push_back( step );
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::MakePasteCommands( const ANIMATION::CPose& pose, const CORE::CString::StringVector& bones, Float32 time, TCommandVector& commands, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() || m_skeleton.IsNULL() )
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    if ( pose.GetBoneCount() != m_skeleton->GetBoneCount() )
        return Refuse( problem, "the pose is not one of this skeleton" );
    if ( !( time >= 0.0f && time <= m_editor.GetInfo().duration + KeyMargin ) )
        return Refuse( problem, "the time lies outside the clip (" + CORE::FloatToString( m_editor.GetInfo().duration ) + " s); make the clip longer first" );
    const UInt32 count = m_skeleton->GetBoneCount();
    ANIMATION::CBoneMask mask( count, bones.empty() ? 1.0f : 0.0f );
    for ( size_t b=0; b<bones.size(); ++b )
    {
        const Int32 bone = m_skeleton->FindBone( bones[ b ] );
        if ( bone < 0 )
            return Refuse( problem, "the skeleton has no bone " + bones[ b ] );
        mask.SetWeight( (UInt32) bone, 1.0f );
    }
    // translations only when a keyed bone is away from its bind place
    ANIMATION::CPose bind;
    m_skeleton->GetBindPose( bind );
    bool moved = false;
    for ( UInt32 b=0; b<count && !moved; ++b )
    {
        if ( !( mask.GetWeight( b ) > 0.0f ) )
            continue;
        const MATH::TFloat32Vector3D a = pose.GetTranslation( b );
        const MATH::TFloat32Vector3D c = bind.GetTranslation( b );
        moved = fabsf( a.x - c.x ) > MovedDistance || fabsf( a.y - c.y ) > MovedDistance || fabsf( a.z - c.z ) > MovedDistance;
    }
    commands.push_back( GUCEF_NEW ANIMATION::CPastePoseCommand( pose, *m_skeleton, time, &mask, moved, false ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::KeyPose( const ANIMATION::CPose& pose, const CORE::CString::StringVector& bones, Float32 time, CORE::CString& problem )
{GUCEF_TRACE;

    TCommandVector commands;
    if ( !MakePasteCommands( pose, bones, time, commands, problem ) )
        return false;
    const CORE::CString what = bones.empty() ? CORE::CString( "all bones" ) : ( 1 == bones.size() ? bones[ 0 ] : CORE::UInt32ToString( (UInt32) bones.size() ) + " bones" );
    return Run( commands, "Key " + what + " at " + CORE::FloatToString( time ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::CopyPose( const ANIMATION::CPose& pose )
{GUCEF_TRACE;

    m_copied = pose;
    m_hasCopied = true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::PastePose( const CORE::CString::StringVector& bones, Float32 time, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasCopied )
        return Refuse( problem, "no pose was copied" );
    TCommandVector commands;
    if ( !MakePasteCommands( m_copied, bones, time, commands, problem ) )
        return false;
    return Run( commands, "Paste pose at " + CORE::FloatToString( time ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::RemoveKeys( const TKeyIdVector& keys, CORE::CString& problem )
{GUCEF_TRACE;

    TCommandVector commands;
    for ( size_t k=0; k<keys.size(); ++k )
        commands.push_back( GUCEF_NEW ANIMATION::CRemoveKeyCommand( keys[ k ].target, keys[ k ].channel, keys[ k ].time - KeyMargin, keys[ k ].time + KeyMargin ) );
    return Run( commands, "Delete " + CORE::UInt32ToString( (UInt32) keys.size() ) + ( 1 == keys.size() ? " key" : " keys" ), problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::RemoveKeysInRange( Float32 from, Float32 to, CORE::CString& problem )
{GUCEF_TRACE;

    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CRemoveKeyCommand( from - KeyMargin, to + KeyMargin ) );
    return Run( commands, "Delete the keys from " + CORE::FloatToString( from ) + " to " + CORE::FloatToString( to ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::MoveKeys( const TKeyIdVector& keys, Float32 offset, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    const Float32 duration = m_editor.GetInfo().duration;
    for ( size_t k=0; k<keys.size(); ++k )
        if ( keys[ k ].time + offset < -KeyMargin || keys[ k ].time + offset > duration + KeyMargin )
            return Refuse( problem, "a key would move outside the clip" );
    // the keys that move ahead first when moving later, so none lands on one that still has to move
    TKeyIdVector ordered = keys;
    std::sort( ordered.begin(), ordered.end(), offset > 0.0f ? &LaterKey : &EarlierKey );
    TCommandVector commands;
    for ( size_t k=0; k<ordered.size(); ++k )
        commands.push_back( GUCEF_NEW ANIMATION::CMoveKeysCommand( ordered[ k ].target, ordered[ k ].channel, ordered[ k ].time - KeyMargin, ordered[ k ].time + KeyMargin, offset ) );
    return Run( commands, "Move " + CORE::UInt32ToString( (UInt32) keys.size() ) + ( 1 == keys.size() ? " key" : " keys" ) + " by " + CORE::FloatToString( offset ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::MoveKeysInRange( Float32 from, Float32 to, Float32 offset, CORE::CString& problem )
{GUCEF_TRACE;

    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CMoveKeysCommand( from - KeyMargin, to + KeyMargin, offset ) );
    return Run( commands, "Move the keys from " + CORE::FloatToString( from ) + " to " + CORE::FloatToString( to ) + " s by " + CORE::FloatToString( offset ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::SetEase( const TKeyIdVector& keys, const CORE::CString& ease, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    if ( keys.empty() )
        return Refuse( problem, "no keys are selected" );
    const bool wholeTrack = ease.Equals( "Step", false ) || ease.Equals( "Smooth", false ) || ease.Equals( "Linear", false );
    MATH::TEasingFunction function = MATH::EASING_LINEAR;
    if ( !wholeTrack && !ANIMATION::EasingFromString( ease, function ) )
        return Refuse( problem, "there is no ease " + ease + " (Linear, Step, Smooth, EaseInQuad, EaseOutQuad, EaseInOutQuad, EaseInOutCubic, ...)" );
    TCommandVector commands;
    CORE::CString::StringSet done;
    for ( size_t k=0; k<keys.size(); ++k )
    {
        const Int32 index = m_editor.FindTrack( keys[ k ].target, keys[ k ].channel );
        if ( index < 0 )
            continue;
        const ANIMATION::CAnimationClipEditor::STrack& track = m_editor.GetTrack( (UInt32) index );
        if ( wholeTrack )
        {
            const CORE::CString id = keys[ k ].target + "/" + GetChannelName( keys[ k ].channel );
            if ( done.end() != done.find( id ) )
                continue;
            done.insert( id );
            const ANIMATION::TAnimationTrackEncoding encoding = ease.Equals( "Step", false ) ? ANIMATION::ANIMATIONTRACKENCODING_KEYED_STEP :
                                                                ( ease.Equals( "Smooth", false ) ? ANIMATION::ANIMATIONTRACKENCODING_KEYED_CUBIC : ANIMATION::ANIMATIONTRACKENCODING_KEYED_LINEAR );
            commands.push_back( GUCEF_NEW ANIMATION::CSetTangentCommand( keys[ k ].target, keys[ k ].channel, encoding ) );
            continue;
        }
        // the segment from the key on: the last key of a track has none
        const Int32 key = track.FindKey( keys[ k ].time );
        if ( key < 0 || (size_t) key + 1 >= track.keys.size() )
            continue;
        commands.push_back( GUCEF_NEW ANIMATION::CSetTangentCommand( keys[ k ].target, keys[ k ].channel, track.keys[ key ].time, ease ) );
    }
    if ( commands.empty() )
        return Refuse( problem, "the ease applies to the segment after a key: the selected keys are the last of their tracks" );
    return Run( commands, "Ease " + ease, problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::Mirror( Float32 from, Float32 to, const ANIMATION::TRigMappingPtr& mapping, CORE::CString& problem )
{GUCEF_TRACE;

    if ( mapping.IsNULL() || m_skeleton.IsNULL() )
        return Refuse( problem, "mirroring needs a rig mapping that names the left and right bones (Rig, Map rig...)" );
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CMirrorPoseCommand( from - KeyMargin, to + KeyMargin, m_skeleton, mapping ) );
    return Run( commands, from == to ? "Mirror the pose at " + CORE::FloatToString( from ) + " s" : "Mirror from " + CORE::FloatToString( from ) + " to " + CORE::FloatToString( to ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::SetInfo( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    if ( name.IsNULLOrEmpty() )
        return Refuse( problem, "the clip needs a name" );
    if ( !( duration > 0.0f && duration <= 600.0f ) )
        return Refuse( problem, "the length has to be above 0 and at most 600 seconds" );
    ANIMATION::CAnimationClipInfo info = m_editor.GetInfo();
    if ( info.name == name && info.duration == duration && info.loop == loop && info.tags == tags )
        return Refuse( problem, "the clip already has these settings" );
    // the keys and events have to fit
    if ( duration < info.duration )
    {
        for ( UInt32 t=0; t<m_editor.GetTrackCount(); ++t )
        {
            const ANIMATION::CAnimationClipEditor::STrack& track = m_editor.GetTrack( t );
            if ( !track.keys.empty() && track.keys.back().time > duration + KeyMargin )
                return Refuse( problem, "keys lie after " + CORE::FloatToString( duration ) + " s: delete or move them first" );
        }
        const ANIMATION::CAnimationClipEditor::TEventVector& events = m_editor.GetEvents();
        for ( size_t e=0; e<events.size(); ++e )
            if ( events[ e ].time > duration + KeyMargin )
                return Refuse( problem, "an event lies after " + CORE::FloatToString( duration ) + " s" );
    }
    info.name = name;
    info.duration = duration;
    info.loop = loop;
    info.tags = tags;
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CSetClipInfoCommand( info ) );
    return Run( commands, "Clip settings", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::AddEvent( Float32 time, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    return AddEvent( time, name, CORE::CString::Empty, 0, problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::AddEvent( Float32 time, const CORE::CString& name, const CORE::CString& stringValue, Int32 intValue, CORE::CString& problem )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return Refuse( problem, "the event needs a name" );
    if ( m_editor.IsOpen() && !( time >= 0.0f && time <= m_editor.GetInfo().duration + KeyMargin ) )
        return Refuse( problem, "the time lies outside the clip" );
    ANIMATION::CAnimationClipEditor::SEvent event;
    event.time = time;
    event.name = name;
    event.stringValue = stringValue;
    event.intValue = intValue;
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CSetEventCommand( event ) );
    return Run( commands, "Event " + name + " at " + CORE::FloatToString( time ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::RemoveEvent( UInt32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() || index >= (UInt32) m_editor.GetEvents().size() )
        return Refuse( problem, "there is no such event" );
    const CORE::CString name = m_editor.GetEvents()[ index ].name;
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CSetEventCommand( index ) );
    return Run( commands, "Delete the event " + name, problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::AddSyncMarker( Float32 time, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return Refuse( problem, "the sync marker needs a name" );
    if ( m_editor.IsOpen() && !( time >= 0.0f && time <= m_editor.GetInfo().duration + KeyMargin ) )
        return Refuse( problem, "the time lies outside the clip" );
    ANIMATION::CAnimationClipEditor::SMarker marker;
    marker.time = time;
    marker.name = name;
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CSetSyncMarkerCommand( marker ) );
    return Run( commands, "Sync marker " + name + " at " + CORE::FloatToString( time ) + " s", problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::RemoveSyncMarker( UInt32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() || index >= (UInt32) m_editor.GetMarkers().size() )
        return Refuse( problem, "there is no such sync marker" );
    const CORE::CString name = m_editor.GetMarkers()[ index ].name;
    TCommandVector commands;
    commands.push_back( GUCEF_NEW ANIMATION::CSetSyncMarkerCommand( index ) );
    return Run( commands, "Delete the sync marker " + name, problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::RunCommands( TCommandVector& commands, const CORE::CString& description, CORE::CString& problem )
{GUCEF_TRACE;

    return Run( commands, description, problem );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::SamplePose( Float32 time, ANIMATION::CPose& pose, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() || m_skeleton.IsNULL() || m_editor.GetClip().IsNULL() )
        return Refuse( problem, "no clip is being authored (anim clip new, or edit a copy)" );
    ANIMATION::CClipBinding binding;
    if ( !binding.Bind( m_editor.GetClip(), m_skeleton ) )
        return Refuse( problem, "the clip cannot be bound to the skeleton" );
    ANIMATION::CClipBinding::SState state;
    binding.PrepareState( state );
    pose.Reserve( m_skeleton->GetBoneCount() );
    if ( !binding.Sample( time, state, pose ) )
        return Refuse( problem, "the clip cannot be sampled" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::HasStepsOfOtherAuthors( const CORE::CString& author ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_undo.size(); ++i )
        if ( m_undo[ i ].author != author )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::BeginGroup( void )
{GUCEF_TRACE;

    if ( m_groupDepth >= 0 || !m_editor.IsOpen() )
        return false;
    m_groupDepth = (Int32) m_undo.size();
    m_groupSavedDepth = m_savedDepth;
    // what can be redone stays when the group runs nothing
    m_groupRedo = m_redo;
    m_redo.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::EndGroup( const CORE::CString& description )
{GUCEF_TRACE;

    if ( m_groupDepth < 0 )
        return;
    const size_t first = (size_t) m_groupDepth;
    m_groupDepth = -1;
    if ( m_undo.size() <= first )
    {
        m_redo = m_groupRedo;
        m_groupRedo.clear();
        return;
    }
    DeleteSteps( m_groupRedo );
    SStep merged;
    merged.description = description;
    merged.author = m_author;
    merged.serial = NextStepSerial();
    for ( size_t i=first; i<m_undo.size(); ++i )
        merged.commands.insert( merged.commands.end(), m_undo[ i ].commands.begin(), m_undo[ i ].commands.end() );
    m_undo.resize( first );
    m_undo.push_back( merged );
    if ( m_savedDepth > (Int32) first )
        m_savedDepth = -1;
    Changed();
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::CancelGroup( void )
{GUCEF_TRACE;

    if ( m_groupDepth < 0 )
        return;
    const size_t first = (size_t) m_groupDepth;
    m_groupDepth = -1;
    const bool changed = m_undo.size() > first;
    while ( m_undo.size() > first )
    {
        SStep& step = m_undo.back();
        for ( size_t c=step.commands.size(); c>0; --c )
            m_editor.Undo( *step.commands[ c-1 ] );
        for ( size_t c=0; c<step.commands.size(); ++c )
            GUCEF_DELETE step.commands[ c ];
        m_undo.pop_back();
    }
    DeleteSteps( m_redo );
    m_redo = m_groupRedo;
    m_groupRedo.clear();
    m_savedDepth = m_groupSavedDepth;
    if ( changed )
        Changed();
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::IsGroupOpen( void ) const
{GUCEF_TRACE;

    return m_groupDepth >= 0;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoring::GetKeyedTargets( CORE::CString::StringSet& targets ) const
{GUCEF_TRACE;

    targets.clear();
    if ( !m_editor.IsOpen() )
        return;
    for ( UInt32 t=0; t<m_editor.GetTrackCount(); ++t )
        if ( !m_editor.GetTrack( t ).keys.empty() )
            targets.insert( m_editor.GetTrack( t ).target );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::MakeSkeletonClip( ANIMATION::CAnimationClip& clip, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() || m_skeleton.IsNULL() )
        return Refuse( problem, "no clip is being authored" );
    CORE::CString reason;
    if ( !m_editor.BuildClip( clip, &reason ) )
        return Refuse( problem, "the clip is not valid: " + reason );
    if ( clip.GetInfo().licence.IsNULLOrEmpty() )
        clip.GetInfo().licence = "own-work";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::MakeClipsToSave( const ANIMATION::TRigMappingPtr& mapping, TClipVector& clips, CORE::CString::StringVector& kinds, CORE::CString& problem ) const
{GUCEF_TRACE;

    clips.clear();
    kinds.clear();
    ANIMATION::CAnimationClip clip;
    if ( !MakeSkeletonClip( clip, problem ) )
        return false;

    CORE::CString::StringSet keyed;
    GetKeyedTargets( keyed );
    if ( !mapping.IsNULL() && !keyed.empty() )
    {
        // a role space clip per profile whose bones are keyed
        const ANIMATION::CRetargeter retargeter( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        for ( size_t b=0; b<mapping->bindings.size(); ++b )
        {
            const ANIMATION::CRigMapping::SBinding& binding = mapping->bindings[ b ];
            bool touched = false;
            ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator r = binding.roles.begin();
            for ( ; r != binding.roles.end() && !touched; ++r )
                touched = keyed.end() != keyed.find( (*r).second );
            ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.begin();
            for ( ; c != binding.chains.end() && !touched; ++c )
                for ( size_t i=0; i<(*c).second.size() && !touched; ++i )
                    touched = keyed.end() != keyed.find( (*c).second[ i ] );
            if ( !touched )
                continue;
            ANIMATION::CAnimationClip role;
            if ( !retargeter.ToRoleSpace( clip, *m_skeleton, *mapping, binding.profileId, role, RoleSpaceSampleRate ) )
                return Refuse( problem, "the clip cannot be made into a role space clip of the profile " + binding.profileId );
            ANIMATION::CAnimationClipInfo& info = role.GetInfo();
            const ANIMATION::CAnimationClipInfo& source = clip.GetInfo();
            info.name = source.name;
            info.loop = source.loop;
            info.licence = source.licence;
            info.source = source.source;
            info.tags.clear();
            const CORE::CString prefix = binding.profileId + "/";
            for ( size_t t=0; t<source.tags.size(); ++t )
                info.tags.push_back( source.tags[ t ].StartsWith( prefix ) ? source.tags[ t ] : prefix + source.tags[ t ] );
            clips.push_back( role );
            kinds.push_back( binding.profileId );
        }
    }
    if ( clips.empty() )
    {
        clips.push_back( clip );
        kinds.push_back( "skeleton" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipAuthoring::Describe( void ) const
{GUCEF_TRACE;

    if ( !m_editor.IsOpen() )
        return "No clip is being authored";
    const ANIMATION::CAnimationClipInfo& info = m_editor.GetInfo();
    UInt32 keys = 0, tracks = 0;
    for ( UInt32 t=0; t<m_editor.GetTrackCount(); ++t )
    {
        if ( m_editor.GetTrack( t ).keys.empty() )
            continue;
        ++tracks;
        keys += (UInt32) m_editor.GetTrack( t ).keys.size();
    }
    CORE::CString text = "Clip " + info.name + ": " + CORE::FloatToString( info.duration ) + " s" + ( info.loop ? ", loops" : ", plays once" ) +
                         ", " + CORE::UInt32ToString( tracks ) + " tracks, " + CORE::UInt32ToString( keys ) + " keys, " +
                         CORE::UInt32ToString( (UInt32) m_editor.GetEvents().size() ) + " events";
    if ( !info.tags.empty() )
    {
        text += ", tags";
        for ( size_t t=0; t<info.tags.size(); ++t )
            text += ( 0 == t ? " " : ", " ) + info.tags[ t ];
    }
    text += IsModified() ? "; not saved" : "; saved";
    return text;
}

/*-------------------------------------------------------------------------*/

const char*
CClipAuthoring::GetChannelName( ANIMATION::TAnimationTrackChannel channel )
{GUCEF_TRACE;

    return (Int32) channel >= 0 && channel < ANIMATION::ANIMATIONTRACKCHANNEL_COUNT ? ChannelNames[ channel ] : "?";
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoring::ParseChannelName( const CORE::CString& name, ANIMATION::TAnimationTrackChannel& channel )
{GUCEF_TRACE;

    for ( Int32 c=0; c<(Int32) ANIMATION::ANIMATIONTRACKCHANNEL_COUNT; ++c )
        if ( name.Equals( ChannelNames[ c ], false ) )
        {
            channel = (ANIMATION::TAnimationTrackChannel) c;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

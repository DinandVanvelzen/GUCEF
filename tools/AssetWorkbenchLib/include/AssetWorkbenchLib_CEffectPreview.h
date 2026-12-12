/*
 *  AssetWorkbenchLib: plays effect definitions (.gupvfx) on the stage of the workbench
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

#ifndef ASSETWORKBENCHLIB_CEFFECTPREVIEW_H
#define ASSETWORKBENCHLIB_CEFFECTPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#include "pluginglueOGRE_CSpecialEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class Camera;
}

namespace GUCEF {
namespace ASSETWORKBENCH {

class CModelAnimator;
class CAssetMounter;
class CAudioPreview;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The effect preview of the workbench: an effect library and one effect player on the scene manager of the stage, shared by
 *  the Effects and the Animator workspaces.
 *
 *  It plays one selected effect (from the library by id, or an unsaved definition of an editor) on its host: nothing (at
 *  the host position on the ground, the stage origin by default) or the character the model view shows (the effect target
 *  the model animator registers in the player, with the sockets of the character). The Animator workspace connects the
 *  animator to the player so the "fx.*" events of the clips that play start their effects (SetAnimatorEffects()); the host
 *  "character" connects it too.
 *
 *  Time comes from the time line of the shell (OnTimelineTime()): while it plays the player advances by the difference; a
 *  scrub, a step or a jump back (a loop) plays the selected effect again with the time as its start age, so the picture is
 *  that of playing up to the time. The time line is the clip of the character when one with clips is shown, else the
 *  preview's own "effect" clip of GetEffectLengthInMs() (SetOwnClip(), started by the shell: CWorkbenchShell::StartEffectClip()).
 *
 *  The selected effect is one of three kinds: a visual effect (.gupvfx), a special effect (.gupsfx: visual and audio
 *  parts on one time line, through a special effect player over the effect player and the audio player of the audio
 *  preview) or an audio effect (.gupafx, at the host position). Without an audio preview (SetAudio()) the audio parts
 *  stay silent and audio effects do not play. The sound is muted while the time line is scrubbed or stepped, and plays
 *  while it runs; the audio preview's own Update() (every pulse of the shell) advances the sounds in real time.
 *
 *  Use it on the thread that renders. Shutdown() before the scene manager of the stage is destroyed.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CEffectPreview
{
    public:

    enum EHost
    {
        HOST_NONE = 0   ,   /**< at the host position (the stage origin), no target */
        HOST_CHARACTER      /**< on the character of the model view, through the model animator's target */
    };

    enum EEffectKind
    {
        EFFECTKIND_ANY = 0  ,   /**< for SetEffect(): the special effect of the id, else the visual one, else the audio one */
        EFFECTKIND_VISUAL   ,   /**< .gupvfx */
        EFFECTKIND_SPECIAL  ,   /**< .gupsfx */
        EFFECTKIND_AUDIO        /**< .gupafx */
    };

    /** The kind of an effect file by its extension; EFFECTKIND_ANY for a file that is none */
    static EEffectKind KindOfFile( const CORE::CString& path );

    /** The name of the time line clip of the preview */
    static const char* const ClipName;

    CEffectPreview( void );

    ~CEffectPreview();

    /**
     *  Binds the player to the scene manager of the stage and its camera (LOD, cull distances and icons), and keeps the
     *  animator of the model view for the host "character". False without a scene manager or when it is initialized already
     */
    bool Initialize( Ogre::SceneManager* sceneManager, Ogre::Camera* camera, CModelAnimator* animator );

    /** Disconnects the animator, stops everything and destroys the Ogre objects of the player */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    /**
     *  The audio preview that plays the audio parts and audio effects (not owned, it outlives this preview); NULL plays
     *  without sound. Call it before or after Initialize()
     */
    void SetAudio( CAudioPreview* audio );
    CAudioPreview* GetAudio( void ) const;

    /*
     *  Library
     */

    PLUGINGLUE::OGRE::CEffectLibrary& GetLibrary( void );
    const PLUGINGLUE::OGRE::CEffectLibrary& GetLibrary( void ) const;

    /** The special effects (.gupsfx) */
    PLUGINGLUE::OGRE::CSpecialEffectLibrary& GetSpecialLibrary( void );
    const PLUGINGLUE::OGRE::CSpecialEffectLibrary& GetSpecialLibrary( void ) const;

    /**
     *  Reads an effect file of the VFS into the library of its kind (.gupvfx, .gupsfx, .gupafx); 'id' receives the effect
     *  id. A special effect also reads the visual and audio effects of its folder, where its parts are. The definition of
     *  the selected effect is replayed when it changed
     */
    bool LoadFile( const CORE::CString& vfsPath, CORE::CString& id );

    /** The ids of every effect in the libraries, each once, sorted (the kind SetEffect() takes for one is EFFECTKIND_ANY's) */
    void GetEffectIds( CORE::CString::StringVector& ids ) const;

    /** The VFS paths of the .gupvfx, .gupsfx and .gupafx files below the mounts of the mounter (at most 'maxFiles'), sorted */
    static void FindEffectFiles( const CAssetMounter& mounter, CORE::CString::StringVector& vfsPaths, UInt32 maxFiles = 4096 );

    /** Reads every file of FindEffectFiles() and parses the particle and material scripts next to each; the number read */
    UInt32 LoadMountedEffects( CAssetMounter& mounter );

    /** The effect file an effect id was last read from or saved to; empty for one that has none */
    CORE::CString GetPathOf( const CORE::CString& id ) const;

    /**
     *  Puts a definition in the library (replacing the one of its id) without saving it, and plays it again at the current
     *  time when it is the selected effect: for live edits of an editor. False for an invalid definition (logged)
     */
    bool ApplyDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition );

    /** Writes a definition as a .gupvfx file of the VFS, and puts it in the library; the path is kept for GetPathOf() */
    bool SaveDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition, const CORE::CString& vfsPath );

    /*
     *  Selected effect
     */

    /** Selects an effect of the libraries and plays it from the current time; false for an unknown id */
    bool SetEffect( const CORE::CString& id, EEffectKind kind = EFFECTKIND_ANY );

    /** Selects a definition that need not be in the library (an editor's unsaved one) */
    bool SetEffect( const PLUGINGLUE::OGRE::TEffectDefinitionPtr& definition );

    void ClearEffect( void );

    /** Whether an effect of any kind is selected */
    bool HasEffect( void ) const;

    /** The kind of the selected effect; EFFECTKIND_ANY when none is selected */
    EEffectKind GetEffectKind( void ) const;

    /** The selected visual definition; NULL when none is selected or the selected effect is of another kind */
    const PLUGINGLUE::OGRE::TEffectDefinitionPtr& GetEffect( void ) const;

    /** The selected special effect; NULL for the other kinds */
    const PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr& GetSpecialEffect( void ) const;

    /** The selected audio effect; NULL for the other kinds */
    const AUDIO::TAudioFxDefinitionPtr& GetAudioEffect( void ) const;

    /** The id of the selected definition; empty when none is selected */
    CORE::CString GetEffectId( void ) const;

    /**
     *  The time line length for the selected effect: the definition's length, plus the life of the particles its particle
     *  layers emit last where the template is known to Ogre; for a special effect its duration or the end of its last
     *  part, for an audio effect the length of its sound; at least a second, at most a minute. 0 without an effect
     */
    UInt32 GetEffectLengthInMs( void ) const;

    /*
     *  Host
     */

    void SetHost( EHost host );
    EHost GetHost( void ) const;

    /** Where the effect plays for the host "none" (and for "character" while no character is there) */
    void SetHostPosition( const Ogre::Vector3& position );
    const Ogre::Vector3& GetHostPosition( void ) const;

    /** The target of the character for the host "character": 0 while no character is there or the animator is not connected */
    PLUGINGLUE::OGRE::TEffectTargetId GetCharacterTarget( void ) const;

    /** Whether the clip events of the animator play their effects (the Effects toggle of the Animator workspace) */
    void SetAnimatorEffects( bool on );
    bool IsAnimatorEffects( void ) const;

    /** Whether the animator is connected to the player: for the Animator toggle or for the host "character" */
    bool IsAnimatorConnected( void ) const;

    /*
     *  Play
     */

    /** Plays the selected effect from the current time (stopping the one that played) */
    void Play( void );

    /** Stops the selected effect; it stays selected */
    void Stop( bool immediate = true );

    /** Plays the selected effect from its start */
    void Restart( void );

    /** Whether the selected effect plays (or fades out) */
    bool IsPlaying( void ) const;

    /** The play parameters of the selected effect (kept for the next plays too) */
    void SetStacks( UInt32 stacks );
    UInt32 GetStacks( void ) const;
    void SetRadius( Float32 radius );
    Float32 GetRadius( void ) const;

    /**
     *  The game parameters the selected effect reads: those of an audio effect, or those of the audio effects a
     *  special effect plays, each name once
     */
    void GetParameters( AUDIO::CAudioFxDefinition::TParameterVector& parameters ) const;

    /** Sets a game parameter for every play of the audio player: the effect that plays hears it at once; false without audio */
    bool SetParameter( const CORE::CString& name, Float32 value );

    /** The value SetParameter() set, else the default of the parameter in the selected effect; false when there is neither */
    bool GetParameter( const CORE::CString& name, Float32& value ) const;

    /** The quality level of the audio player: QUALITY_LEVEL nodes play the child of the level */
    void SetQualityLevel( UInt32 level );
    UInt32 GetQualityLevel( void ) const;

    /** BEAM layers run to this point (kept for the next plays) */
    void SetBeamTargetPosition( const Ogre::Vector3& position );
    void ClearBeamTarget( void );
    bool HasBeamTarget( void ) const;
    const Ogre::Vector3& GetBeamTargetPosition( void ) const;

    /*
     *  Time
     */

    /**
     *  The time line moved: 'continuous' when it plays and this time follows the last one (the player advances by the
     *  difference, across the loop of 'clipLengthInMs'), else (a scrub, a step, a pause) the selected effect plays again
     *  with the time as its start age. A jump back while playing (the loop) plays it again from the time too
     */
    void OnTimelineTime( UInt32 timeInMs, bool continuous, UInt32 clipLengthInMs );

    /** Plays the selected effect at a time from its start: stop and play again with the time as start age */
    void SetTime( Float32 seconds );

    /** Advances the player (every effect, those of the animator's clip events included) by the time */
    void Advance( Float32 seconds );

    /** Seconds of the time line the preview is at */
    Float32 GetTime( void ) const;

    /** Whether the time line shows the preview's own "effect" clip (see CWorkbenchShell::StartEffectClip()) */
    void SetOwnClip( bool ownClip );
    bool HasOwnClip( void ) const;

    /** Every pulse of the application: plays the selected effect again when the character target changed (a character was loaded) */
    void Update( void );

    /*
     *  Information
     */

    PLUGINGLUE::OGRE::CEffectPlayer& GetPlayer( void );
    const PLUGINGLUE::OGRE::CEffectPlayer& GetPlayer( void ) const;

    const PLUGINGLUE::OGRE::CEffectPlayer::SStats& GetStats( void ) const;

    PLUGINGLUE::OGRE::CSpecialEffectPlayer& GetSpecialPlayer( void );

    /** The handles of the parts of the selected special effect as it plays (CSpecialEffectPlayer::GetPartHandles()); false when it does not play */
    bool GetPartHandles( GUCEF::vector< UInt32 >& handles ) const;

    /** One line for a status strip: what plays, Ogre objects, tint materials, lights */
    CORE::CString DescribeStats( void ) const;

    /** "Effect": the selected effect, its host, time and the statistics of the player */
    void WriteInspectorData( CORE::CDataNode& root ) const;

    private:

    CEffectPreview( const CEffectPreview& src );
    CEffectPreview& operator=( const CEffectPreview& src );

    void ConnectAnimator( void );
    void PlayAt( Float32 startAge );
    void StopPlayed( void );
    void InitializeSpecialPlayer( void );
    void SetMuted( bool muted );
    void Forget( void );
    Float32 GetVisualLength( const PLUGINGLUE::OGRE::CEffectDefinition& definition, bool withParticleLife ) const;
    Float32 GetSpecialLength( const PLUGINGLUE::OGRE::CSpecialEffectDefinition& definition ) const;
    Float32 GetAudioLength( const AUDIO::CAudioFxDefinition& definition ) const;
    bool HasPlayed( void ) const;

    typedef GUCEF::map< CORE::CString, CORE::CString > TPathMap;

    PLUGINGLUE::OGRE::CEffectLibrary m_library;
    PLUGINGLUE::OGRE::CEffectPlayer m_player;
    CModelAnimator* m_animator;
    TPathMap m_paths;
    PLUGINGLUE::OGRE::CSpecialEffectLibrary m_specialLibrary;
    PLUGINGLUE::OGRE::CSpecialEffectPlayer m_specialPlayer;
    CAudioPreview* m_audio;
    EEffectKind m_kind;
    PLUGINGLUE::OGRE::TEffectDefinitionPtr m_effect;
    PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr m_special;
    AUDIO::TAudioFxDefinitionPtr m_audioEffect;
    PLUGINGLUE::OGRE::TEffectHandle m_handle;
    PLUGINGLUE::OGRE::CSpecialEffectPlayer::THandle m_specialHandle;
    UInt32 m_audioHandle;
    PLUGINGLUE::OGRE::TEffectTargetId m_playedTarget;
    EHost m_host;
    Ogre::Vector3 m_hostPosition;
    Ogre::Vector3 m_beamTarget;
    bool m_hasBeamTarget;
    UInt32 m_stacks;
    Float32 m_radius;
    Float32 m_time;
    UInt32 m_timeInMs;
    bool m_hasTime;
    bool m_ownClip;
    bool m_animatorEffects;
    GUCEF::map< CORE::CString, Float32 > m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CEFFECTPREVIEW_H ? */

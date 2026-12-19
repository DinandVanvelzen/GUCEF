/*
 *  AssetWorkbenchStageOGRE: plays effect definitions (.gupvfx) on the stage of the workbench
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#include "gucefSFX_CSpecialEffectLibrary.h"
#define GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CSPECIALEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#include "pluginglueOGRE_CSpecialEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchLib_CIStageEffectPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#include "AssetWorkbenchStageOGRE_ogreline.h"
#define ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_OGRELINE_H ? */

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
}
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {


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
class ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP COgreStageEffectPreview : public ASSETWORKBENCH::CIStageEffectPreview
{
    public:

    COgreStageEffectPreview( void );
    virtual ~COgreStageEffectPreview() GUCEF_VIRTUAL_OVERRIDE;



    /**
     *  Binds the player to the scene of the stage and its camera (LOD, cull distances and icons), and keeps the animator of the
     *  model view for the host "character". False for a stage of another line or when it is initialized already
     */
    virtual bool Initialize( ASSETWORKBENCH::CIWorkbenchStage& stage, ASSETWORKBENCH::CModelAnimator* animator ) GUCEF_VIRTUAL_OVERRIDE;

    /** Disconnects the animator, stops everything and destroys the engine objects of the player */
    virtual void Shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsInitialized( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The audio preview that plays the audio parts and audio effects (not owned, it outlives this preview); NULL plays
     *  without sound. Call it before or after Initialize()
     */
    virtual void SetAudio( ASSETWORKBENCH::CAudioPreview* audio ) GUCEF_VIRTUAL_OVERRIDE;
    virtual ASSETWORKBENCH::CAudioPreview* GetAudio( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Library
     */

    virtual SFX::CEffectLibrary& GetLibrary( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const SFX::CEffectLibrary& GetLibrary( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads an effect file of the VFS into the library of its kind (.gupvfx, .gupsfx, .gupafx); 'id' receives the effect
     *  id. A special effect also reads the visual and audio effects of its folder, where its parts are. The definition of
     *  the selected effect is replayed when it changed
     */
    virtual bool LoadFile( const CORE::CString& vfsPath, CORE::CString& id ) GUCEF_VIRTUAL_OVERRIDE;

    /** The ids of every effect in the libraries, each once, sorted (the kind SetEffect() takes for one is EFFECTKIND_ANY's) */
    virtual void GetEffectIds( CORE::CString::StringVector& ids ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads every file of FindEffectFiles() and parses the particle and material scripts next to each; the number read */
    virtual UInt32 LoadMountedEffects( ASSETWORKBENCH::CAssetMounter& mounter ) GUCEF_VIRTUAL_OVERRIDE;

    /** The effect file an effect id was last read from or saved to; empty for one that has none */
    virtual CORE::CString GetPathOf( const CORE::CString& id ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Puts a definition in the library (replacing the one of its id) without saving it, and plays it again at the current
     *  time when it is the selected effect: for live edits of an editor. False for an invalid definition (logged)
     */
    virtual bool ApplyDefinition( const SFX::CEffectDefinition& definition ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes a definition as a .gupvfx file of the VFS, and puts it in the library; the path is kept for GetPathOf() */
    virtual bool SaveDefinition( const SFX::CEffectDefinition& definition, const CORE::CString& vfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Selected effect
     */

    /** Selects an effect of the libraries and plays it from the current time; false for an unknown id */
    virtual bool SetEffect( const CORE::CString& id, EEffectKind kind = EFFECTKIND_ANY ) GUCEF_VIRTUAL_OVERRIDE;

    /** Selects a definition that need not be in the library (an editor's unsaved one) */
    virtual bool SetEffect( const SFX::TEffectDefinitionPtr& definition ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ClearEffect( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether an effect of any kind is selected */
    virtual bool HasEffect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The kind of the selected effect; EFFECTKIND_ANY when none is selected */
    virtual EEffectKind GetEffectKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The selected visual definition; NULL when none is selected or the selected effect is of another kind */
    virtual const SFX::TEffectDefinitionPtr& GetEffect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The selected special effect; NULL for the other kinds */
    virtual const SFX::TSpecialEffectDefinitionPtr& GetSpecialEffect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The selected audio effect; NULL for the other kinds */
    virtual const AUDIO::TAudioFxDefinitionPtr& GetAudioEffect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The id of the selected definition; empty when none is selected */
    virtual CORE::CString GetEffectId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The time line length for the selected effect: the definition's length, plus the life of the particles its particle
     *  layers emit last where the template is known to the engine; for a special effect its duration or the end of its last
     *  part, for an audio effect the length of its sound; at least a second, at most a minute. 0 without an effect
     */
    virtual UInt32 GetEffectLengthInMs( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Host
     */

    virtual void SetHost( EHost host ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EHost GetHost( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Where the effect plays for the host "none" (and for "character" while no character is there) */
    virtual void SetHostPosition( const MATH::CTVector3D< Float32 >& position ) GUCEF_VIRTUAL_OVERRIDE;
    virtual MATH::CTVector3D< Float32 > GetHostPosition( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The target of the character for the host "character": 0 while no character is there or the animator is not connected */
    virtual UInt32 GetCharacterTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the clip events of the animator play their effects (the Effects toggle of the Animator workspace) */
    virtual void SetAnimatorEffects( bool on ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAnimatorEffects( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the animator is connected to the player: for the Animator toggle or for the host "character" */
    virtual bool IsAnimatorConnected( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Play
     */

    /** Plays the selected effect from the current time (stopping the one that played) */
    virtual void Play( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Stops the selected effect; it stays selected */
    virtual void Stop( bool immediate = true ) GUCEF_VIRTUAL_OVERRIDE;

    /** Plays the selected effect from its start */
    virtual void Restart( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the selected effect plays (or fades out) */
    virtual bool IsPlaying( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The play parameters of the selected effect (kept for the next plays too) */
    virtual void SetStacks( UInt32 stacks ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetStacks( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetRadius( Float32 radius ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Float32 GetRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The game parameters the selected effect reads: those of an audio effect, or those of the audio effects a
     *  special effect plays, each name once
     */
    virtual void GetParameters( AUDIO::CAudioFxDefinition::TParameterVector& parameters ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Sets a game parameter for every play of the audio player: the effect that plays hears it at once; false without audio */
    virtual bool SetParameter( const CORE::CString& name, Float32 value ) GUCEF_VIRTUAL_OVERRIDE;

    /** The value SetParameter() set, else the default of the parameter in the selected effect; false when there is neither */
    virtual bool GetParameter( const CORE::CString& name, Float32& value ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The quality level of the audio player: QUALITY_LEVEL nodes play the child of the level */
    virtual void SetQualityLevel( UInt32 level ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetQualityLevel( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** BEAM layers run to this point (kept for the next plays) */
    virtual void SetBeamTargetPosition( const MATH::CTVector3D< Float32 >& position ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ClearBeamTarget( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasBeamTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual MATH::CTVector3D< Float32 > GetBeamTargetPosition( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Time
     */

    /**
     *  The time line moved: 'continuous' when it plays and this time follows the last one (the player advances by the
     *  difference, across the loop of 'clipLengthInMs'), else (a scrub, a step, a pause) the selected effect plays again
     *  with the time as its start age. A jump back while playing (the loop) plays it again from the time too
     */
    virtual void OnTimelineTime( UInt32 timeInMs, bool continuous, UInt32 clipLengthInMs ) GUCEF_VIRTUAL_OVERRIDE;

    /** Plays the selected effect at a time from its start: stop and play again with the time as start age */
    virtual void SetTime( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** Advances the player (every effect, those of the animator's clip events included) by the time */
    virtual void Advance( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** Seconds of the time line the preview is at */
    virtual Float32 GetTime( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the time line shows the preview's own "effect" clip (see CWorkbenchShell::StartEffectClip()) */
    virtual void SetOwnClip( bool ownClip ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasOwnClip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Every pulse of the application: plays the selected effect again when the character target changed (a character was loaded) */
    virtual void Update( void ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Information
     */

    /** The handles of the parts of the selected special effect as it plays (CSpecialEffectPlayer::GetPartHandles()); false when it does not play */
    virtual bool GetPartHandles( GUCEF::vector< UInt32 >& handles ) const GUCEF_VIRTUAL_OVERRIDE;

    /** One line for a status strip: what plays, engine objects, tint materials, lights */
    virtual CORE::CString DescribeStats( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "Effect": the selected effect, its host, time and the statistics of the player */
    virtual void WriteInspectorData( CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Engine objects
     */

    /** The special effects (.gupsfx) */
    SFX::CSpecialEffectLibrary& GetSpecialLibrary( void );
    const SFX::CSpecialEffectLibrary& GetSpecialLibrary( void ) const;

    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer& GetPlayer( void );
    const PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer& GetPlayer( void ) const;

    const PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer::SStats& GetStats( void ) const;

    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CSpecialEffectPlayer& GetSpecialPlayer( void );

    /**
     *  One line per PARTICLE layer of the selected visual effect whose particles are meshes (SEffectLayer::meshes):
     *  "mesh particles: <layer>: <mesh>, <mesh>". Empty when no layer draws meshes.
     */
    void GetMeshParticleLines( CORE::CString::StringVector& lines ) const;

    /** The meshes of the selected visual effect that could not be loaded when it was last played, by name */
    const CORE::CString::StringVector& GetMissingMeshes( void ) const;

    private:

    COgreStageEffectPreview( const COgreStageEffectPreview& src );
    COgreStageEffectPreview& operator=( const COgreStageEffectPreview& src );

    void ConnectAnimator( void );
    void PlayAt( Float32 startAge );
    void StopPlayed( void );
    void InitializeSpecialPlayer( void );
    void SetMuted( bool muted );
    void Forget( void );
    Float32 GetVisualLength( const SFX::CEffectDefinition& definition, bool withParticleLife ) const;
    Float32 GetSpecialLength( const SFX::CSpecialEffectDefinition& definition ) const;
    Float32 GetAudioLength( const AUDIO::CAudioFxDefinition& definition ) const;
    bool HasPlayed( void ) const;

    typedef GUCEF::map< CORE::CString, CORE::CString > TPathMap;

    SFX::CEffectLibrary m_library;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer m_player;
    ASSETWORKBENCH::CModelAnimator* m_animator;
    TPathMap m_paths;
    SFX::CSpecialEffectLibrary m_specialLibrary;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CSpecialEffectPlayer m_specialPlayer;
    ASSETWORKBENCH::CAudioPreview* m_audio;
    EEffectKind m_kind;
    SFX::TEffectDefinitionPtr m_effect;
    CORE::CString::StringVector m_missingMeshes;
    SFX::TSpecialEffectDefinitionPtr m_special;
    AUDIO::TAudioFxDefinitionPtr m_audioEffect;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle m_handle;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CSpecialEffectPlayer::THandle m_specialHandle;
    UInt32 m_audioHandle;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId m_playedTarget;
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

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

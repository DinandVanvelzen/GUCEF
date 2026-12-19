/*
 *  AssetWorkbenchLib: the effect preview of the workbench behind an interface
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

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#define ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#include "pluginglueOGRE_CSpecialEffectDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class CModelAnimator;
class CAssetMounter;
class CAudioPreview;

/**
 *  The effect preview of the workbench: an effect library and one effect player on the scene of the stage, shared by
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
 *  Made by CIStageEffectsFeature::CreateEffectPreview(); use it on the thread that renders. Shutdown() before the stage is destroyed.
 */

class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageEffectPreview
{
    public:

    virtual ~CIStageEffectPreview();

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



    /**
     *  Binds the player to the scene of the stage and its camera (LOD, cull distances and icons), and keeps the animator of the
     *  model view for the host "character". False for a stage of another line or when it is initialized already
     */
    virtual bool Initialize( CIWorkbenchStage& stage, CModelAnimator* animator ) = 0;

    /** Disconnects the animator, stops everything and destroys the engine objects of the player */
    virtual void Shutdown( void ) = 0;

    virtual bool IsInitialized( void ) const = 0;

    /**
     *  The audio preview that plays the audio parts and audio effects (not owned, it outlives this preview); NULL plays
     *  without sound. Call it before or after Initialize()
     */
    virtual void SetAudio( CAudioPreview* audio ) = 0;
    virtual CAudioPreview* GetAudio( void ) const = 0;

    /*
     *  Library
     */

    virtual PLUGINGLUE::OGRE::CEffectLibrary& GetLibrary( void ) = 0;
    virtual const PLUGINGLUE::OGRE::CEffectLibrary& GetLibrary( void ) const = 0;

    /**
     *  Reads an effect file of the VFS into the library of its kind (.gupvfx, .gupsfx, .gupafx); 'id' receives the effect
     *  id. A special effect also reads the visual and audio effects of its folder, where its parts are. The definition of
     *  the selected effect is replayed when it changed
     */
    virtual bool LoadFile( const CORE::CString& vfsPath, CORE::CString& id ) = 0;

    /** The ids of every effect in the libraries, each once, sorted (the kind SetEffect() takes for one is EFFECTKIND_ANY's) */
    virtual void GetEffectIds( CORE::CString::StringVector& ids ) const = 0;

    /** The VFS paths of the .gupvfx, .gupsfx and .gupafx files below the mounts of the mounter (at most 'maxFiles'), sorted */
    static void FindEffectFiles( const CAssetMounter& mounter, CORE::CString::StringVector& vfsPaths, UInt32 maxFiles = 4096 );

    /** Reads every file of FindEffectFiles() and parses the particle and material scripts next to each; the number read */
    virtual UInt32 LoadMountedEffects( CAssetMounter& mounter ) = 0;

    /** The effect file an effect id was last read from or saved to; empty for one that has none */
    virtual CORE::CString GetPathOf( const CORE::CString& id ) const = 0;

    /**
     *  Puts a definition in the library (replacing the one of its id) without saving it, and plays it again at the current
     *  time when it is the selected effect: for live edits of an editor. False for an invalid definition (logged)
     */
    virtual bool ApplyDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition ) = 0;

    /** Writes a definition as a .gupvfx file of the VFS, and puts it in the library; the path is kept for GetPathOf() */
    virtual bool SaveDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition, const CORE::CString& vfsPath ) = 0;

    /*
     *  Selected effect
     */

    /** Selects an effect of the libraries and plays it from the current time; false for an unknown id */
    virtual bool SetEffect( const CORE::CString& id, EEffectKind kind = EFFECTKIND_ANY ) = 0;

    /** Selects a definition that need not be in the library (an editor's unsaved one) */
    virtual bool SetEffect( const PLUGINGLUE::OGRE::TEffectDefinitionPtr& definition ) = 0;

    virtual void ClearEffect( void ) = 0;

    /** Whether an effect of any kind is selected */
    virtual bool HasEffect( void ) const = 0;

    /** The kind of the selected effect; EFFECTKIND_ANY when none is selected */
    virtual EEffectKind GetEffectKind( void ) const = 0;

    /** The selected visual definition; NULL when none is selected or the selected effect is of another kind */
    virtual const PLUGINGLUE::OGRE::TEffectDefinitionPtr& GetEffect( void ) const = 0;

    /** The selected special effect; NULL for the other kinds */
    virtual const PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr& GetSpecialEffect( void ) const = 0;

    /** The selected audio effect; NULL for the other kinds */
    virtual const AUDIO::TAudioFxDefinitionPtr& GetAudioEffect( void ) const = 0;

    /** The id of the selected definition; empty when none is selected */
    virtual CORE::CString GetEffectId( void ) const = 0;

    /**
     *  The time line length for the selected effect: the definition's length, plus the life of the particles its particle
     *  layers emit last where the template is known to the engine; for a special effect its duration or the end of its last
     *  part, for an audio effect the length of its sound; at least a second, at most a minute. 0 without an effect
     */
    virtual UInt32 GetEffectLengthInMs( void ) const = 0;

    /*
     *  Host
     */

    virtual void SetHost( EHost host ) = 0;
    virtual EHost GetHost( void ) const = 0;

    /** Where the effect plays for the host "none" (and for "character" while no character is there) */
    virtual void SetHostPosition( const MATH::CTVector3D< Float32 >& position ) = 0;
    virtual MATH::CTVector3D< Float32 > GetHostPosition( void ) const = 0;

    /** The target of the character for the host "character": 0 while no character is there or the animator is not connected */
    virtual UInt32 GetCharacterTarget( void ) const = 0;

    /** Whether the clip events of the animator play their effects (the Effects toggle of the Animator workspace) */
    virtual void SetAnimatorEffects( bool on ) = 0;
    virtual bool IsAnimatorEffects( void ) const = 0;

    /** Whether the animator is connected to the player: for the Animator toggle or for the host "character" */
    virtual bool IsAnimatorConnected( void ) const = 0;

    /*
     *  Play
     */

    /** Plays the selected effect from the current time (stopping the one that played) */
    virtual void Play( void ) = 0;

    /** Stops the selected effect; it stays selected */
    virtual void Stop( bool immediate = true ) = 0;

    /** Plays the selected effect from its start */
    virtual void Restart( void ) = 0;

    /** Whether the selected effect plays (or fades out) */
    virtual bool IsPlaying( void ) const = 0;

    /** The play parameters of the selected effect (kept for the next plays too) */
    virtual void SetStacks( UInt32 stacks ) = 0;
    virtual UInt32 GetStacks( void ) const = 0;
    virtual void SetRadius( Float32 radius ) = 0;
    virtual Float32 GetRadius( void ) const = 0;

    /**
     *  The game parameters the selected effect reads: those of an audio effect, or those of the audio effects a
     *  special effect plays, each name once
     */
    virtual void GetParameters( AUDIO::CAudioFxDefinition::TParameterVector& parameters ) const = 0;

    /** Sets a game parameter for every play of the audio player: the effect that plays hears it at once; false without audio */
    virtual bool SetParameter( const CORE::CString& name, Float32 value ) = 0;

    /** The value SetParameter() set, else the default of the parameter in the selected effect; false when there is neither */
    virtual bool GetParameter( const CORE::CString& name, Float32& value ) const = 0;

    /** The quality level of the audio player: QUALITY_LEVEL nodes play the child of the level */
    virtual void SetQualityLevel( UInt32 level ) = 0;
    virtual UInt32 GetQualityLevel( void ) const = 0;

    /** BEAM layers run to this point (kept for the next plays) */
    virtual void SetBeamTargetPosition( const MATH::CTVector3D< Float32 >& position ) = 0;
    virtual void ClearBeamTarget( void ) = 0;
    virtual bool HasBeamTarget( void ) const = 0;
    virtual MATH::CTVector3D< Float32 > GetBeamTargetPosition( void ) const = 0;

    /*
     *  Time
     */

    /**
     *  The time line moved: 'continuous' when it plays and this time follows the last one (the player advances by the
     *  difference, across the loop of 'clipLengthInMs'), else (a scrub, a step, a pause) the selected effect plays again
     *  with the time as its start age. A jump back while playing (the loop) plays it again from the time too
     */
    virtual void OnTimelineTime( UInt32 timeInMs, bool continuous, UInt32 clipLengthInMs ) = 0;

    /** Plays the selected effect at a time from its start: stop and play again with the time as start age */
    virtual void SetTime( Float32 seconds ) = 0;

    /** Advances the player (every effect, those of the animator's clip events included) by the time */
    virtual void Advance( Float32 seconds ) = 0;

    /** Seconds of the time line the preview is at */
    virtual Float32 GetTime( void ) const = 0;

    /** Whether the time line shows the preview's own "effect" clip (see CWorkbenchShell::StartEffectClip()) */
    virtual void SetOwnClip( bool ownClip ) = 0;
    virtual bool HasOwnClip( void ) const = 0;

    /** Every pulse of the application: plays the selected effect again when the character target changed (a character was loaded) */
    virtual void Update( void ) = 0;

    /*
     *  Information
     */

    /** The handles of the parts of the selected special effect as it plays (CSpecialEffectPlayer::GetPartHandles()); false when it does not play */
    virtual bool GetPartHandles( GUCEF::vector< UInt32 >& handles ) const = 0;

    /** One line for a status strip: what plays, engine objects, tint materials, lights */
    virtual CORE::CString DescribeStats( void ) const = 0;

    /** "Effect": the selected effect, its host, time and the statistics of the player */
    virtual void WriteInspectorData( CORE::CDataNode& root ) const = 0;

    protected:

    CIStageEffectPreview( void );

    private:

    CIStageEffectPreview( const CIStageEffectPreview& src );
    CIStageEffectPreview& operator=( const CIStageEffectPreview& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H ? */

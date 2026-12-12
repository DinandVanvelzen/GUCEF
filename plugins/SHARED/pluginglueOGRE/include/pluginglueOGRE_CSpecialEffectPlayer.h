/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUDIO_CAUDIOFXPLAYER_H
#include "gucefAUDIO_CAudioFxPlayer.h"
#define GUCEF_AUDIO_CAUDIOFXPLAYER_H
#endif /* GUCEF_AUDIO_CAUDIOFXPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#include "pluginglueOGRE_CSpecialEffectDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reads audio clips through the VFS: the codec is picked by the file extension, as CAudioFxFileClipLoader does */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CVfsAudioFxClipLoader : public AUDIO::CIAudioFxClipLoader
{
    public:

    virtual bool LoadClip( const CORE::CString& path, AUDIO::TAudioClipPtr& clip ) GUCEF_VIRTUAL_OVERRIDE;
};

/**
 *  Special effect definitions by id, and the loading of a folder of effects through the VFS: ".gupsfx" into this
 *  library, ".gupvfx" into a CEffectLibrary and ".gupafx" into a CAudioFxLibrary (with the clips resolved to VFS paths
 *  next to the file). A later definition with the same id replaces the earlier one.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSpecialEffectLibrary
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;

    CSpecialEffectLibrary( void );
    virtual ~CSpecialEffectLibrary();

    bool Add( const CSpecialEffectDefinition& definition, bool* replaced = GUCEF_NULL );
    bool Remove( const CORE::CString& id );
    void Clear( void );

    TSpecialEffectDefinitionPtr Find( const CORE::CString& id ) const;
    bool Contains( const CORE::CString& id ) const;
    void GetIds( TStringVector& ids ) const;

    /** Reads a ".gupsfx" through the VFS */
    bool LoadFile( const CORE::CString& vfsPath, bool* replaced = GUCEF_NULL );

    /** Reads a ".gupafx" through the VFS into 'audio', its clips resolved against the folder of the file */
    static bool LoadAudioFile( const CORE::CString& vfsPath, AUDIO::CAudioFxLibrary& audio, bool* replaced = GUCEF_NULL );

    /**
     *  Reads every ".gupsfx", ".gupvfx" and ".gupafx" of a VFS folder into this library, 'visual' and 'audio' (either
     *  may be NULL to skip its kind). The count of definitions read; the paths that failed go into 'failed'
     */
    UInt32 LoadDirectory( const CORE::CString& vfsDir, bool recursive, CEffectLibrary* visual, AUDIO::CAudioFxLibrary* audio,
                          TStringVector* failed = GUCEF_NULL );

    static bool ReadDefinition( const CORE::CDataNode& document, CSpecialEffectDefinition& definition );
    static bool ReadDefinitionFromJson( const CORE::CString& json, CSpecialEffectDefinition& definition );
    static bool WriteDefinitionToJson( const CSpecialEffectDefinition& definition, CORE::CString& json );

    private:

    typedef GUCEF::map< CORE::CString, TSpecialEffectDefinitionPtr > TDefinitionMap;

    TDefinitionMap m_definitions;
};

/**
 *  Plays special effects: every part starts at its start time, the visual parts on a CEffectPlayer (on the target of
 *  the play, or at a world point), the audio parts on a CAudioFxPlayer at the attach point of their part, moved to
 *  where the target is on every Update() when the part follows. A play with a start age starts the parts that are due
 *  with the age they would have, so an editor timeline seeks; Stop() stops every part.
 *
 *  Stopping phase: Stop() without 'immediate', and the natural end of a play with a duration, put a play in a stopping
 *  phase when a started audio part has volumeAfterStop keys. The visual parts stop as usual and the audio parts without
 *  the curve stop their sounds. The sounds of the other audio parts keep playing, every Update() with the volume
 *  base * volumeAfterStop( seconds since the stop ) (a PERSISTENT sound also times volumeOverTime( age of the play )), and
 *  stop at the last key time of the curves. Nothing new starts in this phase and IsPlaying() is true. Stop() with
 *  'immediate', StopAll( true ) and Shutdown() end the phase at once. A loop pass restarts the parts without it.
 *
 *  The effect player and the audio effect player are not owned: the special effects share them with the plays of
 *  plain visual and audio effects, and the budgets of the effect player apply to the visual parts. The audio player may
 *  be NULL (no audio device, a headless capture): the audio parts are then skipped.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSpecialEffectPlayer
{
    public:

    typedef UInt32 THandle;                     /**< 0 is never a valid handle */

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SPlayParams
    {
        CEffectPlayer::SPlayParams visual;      /**< for the visual parts; its startAge is the start age of the special effect */
        Float32 volume;                         /**< multiplies the volume of every audio part */
        UInt32 seed;                            /**< variations, volume and pitch of the audio parts; 0: from the effect id */

        SPlayParams( void );
    };

    CSpecialEffectPlayer( void );
    virtual ~CSpecialEffectPlayer();

    /** The libraries and players outlive this player; 'audioPlayer' may be NULL */
    bool Initialize( const CSpecialEffectLibrary* library, CEffectPlayer* visualPlayer,
                     const AUDIO::CAudioFxLibrary* audioLibrary, AUDIO::CAudioFxPlayer* audioPlayer );

    /** Stops every play and lets go of the players */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    /** On a target of the effect player; 0 for an unknown id or target */
    THandle Play( const CORE::CString& effectId, TEffectTargetId target, const SPlayParams& params = SPlayParams() );
    THandle Play( const TSpecialEffectDefinitionPtr& definition, TEffectTargetId target, const SPlayParams& params = SPlayParams() );

    /** At a world point, without a target */
    THandle PlayAt( const CORE::CString& effectId, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY,
                    const SPlayParams& params = SPlayParams() );
    THandle PlayAt( const TSpecialEffectDefinitionPtr& definition, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY,
                    const SPlayParams& params = SPlayParams() );

    /** Stops every part: the visual ones fade out unless 'immediate', the audio ones stop, or fade out over their volumeAfterStop first unless 'immediate' */
    bool Stop( THandle handle, bool immediate = false );
    void StopAll( bool immediate = true );

    /** True while a part is waiting for its start time or playing */
    bool IsPlaying( THandle handle ) const;

    /** Seconds since the play started, the start age included; < 0 for an unknown handle */
    Float32 GetAge( THandle handle ) const;

    /** The handles of the parts started so far, for tests and editors; 0 for a part that did not start (yet) */
    bool GetPartHandles( THandle handle, GUCEF::vector< UInt32 >& partHandles ) const;

    /**
     *  The audio plays of an audio part that are playing: the one of a START part, the ones of a PER_PARTICLE part that
     *  did not end, one per live particle of a PERSISTENT part. For tests and editors
     */
    bool GetPartSounds( THandle handle, UInt32 partIndex, GUCEF::vector< UInt32 >& sounds ) const;

    /**
     *  Starts the parts that are due, moves the sounds that follow, plays the sounds of the particles born and alive in
     *  the layers the audio parts listen to (as of the last CEffectPlayer::Update(), with their age), restarts looping
     *  plays and forgets ended ones. Call it before CEffectPlayer::Update() and CAudioFxPlayer::Update() with the same delta.
     */
    void Update( Float32 deltaSeconds );

    private:

    struct SPartState
    {
        bool started;
        UInt32 handle;                          /**< TEffectHandle or CAudioFxPlayer::THandle by the kind of the part */
        Ogre::Vector3 anchor;                   /**< AFX that do not follow: where they started */
        AUDIO::TAudioFxDefinitionPtr audio;     /**< AFX: the audio effect, with the overrides of the part */
        GUCEF::vector< UInt32 > sounds;         /**< PER_PARTICLE: the plays that may still sound */
        GUCEF::map< UInt64, UInt32 > persistent;/**< PERSISTENT: the play of each live particle, by particle id */
        UInt32 plays;                           /**< sounds started, for their seeds */
        GUCEF::map< UInt32, Float32 > baseVolumes; /**< AFX with volumeAfterStop keys: the volume of each sound without that curve (and, for PERSISTENT, without volumeOverTime) */

        SPartState( void );
    };

    struct SPlay
    {
        TSpecialEffectDefinitionPtr definition;
        SPlayParams params;
        TEffectTargetId target;                 /**< 0: a play at a world point */
        Ogre::Vector3 position;                 /**< the world point of a play without a target */
        Ogre::Quaternion orientation;
        Float32 age;
        Float32 totalAge;                       /**< seconds since the play started, the start age included, not wrapped by loop passes */
        bool stopping;                          /**< the stopping phase */
        Float32 stopAge;                        /**< seconds since the stopping phase began */
        Float32 stopLength;                     /**< the last key time of the volumeAfterStop curves of the started audio parts */
        UInt32 loops;                           /**< passes of a looping play that are over */
        GUCEF::vector< SPartState > parts;
    };

    typedef GUCEF::map< THandle, SPlay > TPlayMap;

    CSpecialEffectPlayer( const CSpecialEffectPlayer& src );                /**< not implemented */
    CSpecialEffectPlayer& operator=( const CSpecialEffectPlayer& src );     /**< not implemented */

    THandle Start( const TSpecialEffectDefinitionPtr& definition, TEffectTargetId target, const Ogre::Vector3& position,
                   const Ogre::Quaternion& orientation, const SPlayParams& params );
    void StartDueParts( SPlay& play );
    bool StartPart( SPlay& play, size_t index, Float32 partAge );
    bool PartPosition( const SPlay& play, const SSpecialEffectPart& part, Ogre::Vector3& position ) const;
    bool IsPartPlaying( const SPlay& play, size_t index ) const;
    void UpdateParticleParts( SPlay& play );
    UInt32 PlaySound( SPlay& play, size_t index, const Ogre::Vector3& position, Float32 startAge, Float32 volume, Float32 pitch );
    void StopParts( SPlay& play, bool immediate, bool keepFadingAudio = false );
    bool HasFadingAudio( const SPlay& play ) const;
    void BeginStop( SPlay& play );
    bool UpdateStopping( SPlay& play, Float32 deltaSeconds );

    const CSpecialEffectLibrary* m_library;
    CEffectPlayer* m_visualPlayer;
    const AUDIO::CAudioFxLibrary* m_audioLibrary;
    AUDIO::CAudioFxPlayer* m_audioPlayer;
    TPlayMap m_plays;
    THandle m_nextHandle;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTPLAYER_H ? */

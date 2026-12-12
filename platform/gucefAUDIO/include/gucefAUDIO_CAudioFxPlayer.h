/*
 *  gucefAUDIO: GUCEF module providing audio playback and processing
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

#ifndef GUCEF_AUDIO_CAUDIOFXPLAYER_H
#define GUCEF_AUDIO_CAUDIOFXPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCLIP_H
#include "gucefAUDIO_CAudioClip.h"
#define GUCEF_AUDIO_CAUDIOCLIP_H
#endif /* GUCEF_AUDIO_CAUDIOCLIP_H ? */

#ifndef GUCEF_AUDIO_CAUDIOVOICE_H
#include "gucefAUDIO_CAudioVoice.h"
#define GUCEF_AUDIO_CAUDIOVOICE_H
#endif /* GUCEF_AUDIO_CAUDIOVOICE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOEMITTER_H
#include "gucefAUDIO_CAudioEmitter.h"
#define GUCEF_AUDIO_CAUDIOEMITTER_H
#endif /* GUCEF_AUDIO_CAUDIOEMITTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAudioEngine;
class CAudioBus;

/**
 *  Gives the decoded clips an audio effect names. The player asks once per path and keeps what it gets; the path is
 *  the clip of the variation resolved against the folder of the definition (CAudioFxLibrary does that when it loads).
 */
class GUCEF_AUDIO_PUBLIC_CPP CIAudioFxClipLoader
{
    public:

    virtual ~CIAudioFxClipLoader();

    /** Decodes the audio file at 'path'; false when it cannot be read or decoded */
    virtual bool LoadClip( const CString& path, TAudioClipPtr& clip ) = 0;
};

/**
 *  Reads clips from the file system: the codec is picked by the file extension (wav, flac, ogg, opus, ...) through
 *  CAudioClip::Decode() and the codecs registered with the module.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxFileClipLoader : public CIAudioFxClipLoader
{
    public:

    virtual bool LoadClip( const CString& path, TAudioClipPtr& clip ) GUCEF_VIRTUAL_OVERRIDE;
};

/**
 *  Plays audio effects on a CAudioEngine: picks the variations and the volume and pitch of each play from its seed,
 *  places spatial plays with an emitter, keeps to the instance limits of the definitions, and plays sequences and
 *  delays as time passes in Update(). Decoded clips are kept, by path, for the life of the player (or until
 *  ClearClipCache()).
 *
 *  A play with a start age begins as if it had been playing that long: the delay is counted off, then the sound
 *  starts at that point of its clip (of the sequence, of its repeats). That is how an editor timeline seeks.
 *
 *  Owner thread only: Play(), Stop(), SetPosition() and Update() are called from the thread that drives the game or
 *  the editor; the engine mixes on its own thread.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxPlayer
{
    public:

    typedef UInt32 THandle;                     /**< 0 is never a valid handle */
    typedef CAudioEmitter::TPoint3 TPoint3;
    typedef CAudioEmitter::TVector3 TVector3;

    struct GUCEF_AUDIO_PUBLIC_CPP SPlayParams
    {
        Float32 startAge;                       /**< seconds the play is already into; >= 0 */
        UInt32 seed;                            /**< picks the variation, volume and pitch; the same seed, the same pick */
        Float32 volume;                         /**< multiplies the picked volume */
        Float32 pitch;                          /**< multiplies the picked pitch */
        bool hasPosition;                       /**< false: a spatial definition plays at the listener (2D) */
        TPoint3 position;

        SPlayParams( void );
    };

    struct GUCEF_AUDIO_PUBLIC_CPP SStats
    {
        UInt32 plays;                           /**< plays that are delayed or sounding */
        UInt32 voices;                          /**< engine voices of those plays */
        UInt32 refused;                         /**< plays refused at an instance limit, since the start */
        UInt32 stolen;                          /**< plays stopped for a newer one, since the start */
        UInt32 failedClips;                     /**< clip paths that could not be loaded, since the start */

        SStats( void );
    };

    CAudioFxPlayer( void );
    virtual ~CAudioFxPlayer();

    /**
     *  'engine' plays the voices, 'loader' gives the clips (NULL: CAudioFxFileClipLoader); both outlive the player.
     *  'bus' is the bus the voices play into, NULL for the master bus of the engine.
     */
    bool Initialize( CAudioEngine* engine, CIAudioFxClipLoader* loader = GUCEF_NULL, CAudioBus* bus = GUCEF_NULL );

    /** Stops all plays and lets go of the engine */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    /** 0 when the definition is invalid, no clip could be loaded, or the instance limit refuses it */
    THandle Play( const TAudioFxDefinitionPtr& definition, const SPlayParams& params = SPlayParams() );

    /** Moves a spatial play (each Update() of a play that follows something) */
    bool SetPosition( THandle handle, const TPoint3& position );

    /** Stops a play now; false for an unknown or ended handle */
    bool Stop( THandle handle );

    void StopAll( void );

    /** Mutes or unmutes every play (an editor scrubbing its timeline); the plays go on in silence */
    void SetMuted( bool muted );
    bool IsMuted( void ) const;

    /** Starts the delayed and the next sounds of sequences, and forgets the plays that have ended */
    void Update( Float32 deltaSeconds );

    /** True while the play is delayed or sounding */
    bool IsPlaying( THandle handle ) const;

    /** Seconds since the play started, its start age included; < 0 for an unknown handle */
    Float32 GetAge( THandle handle ) const;

    /** The variation a play picked (AUDIOFXPLAYMODE_RANDOM), -1 for the other modes or an unknown handle */
    Int32 GetVariation( THandle handle ) const;

    /** The voices sounding for a play now: what the engine plays, for tests and editors */
    UInt32 GetVoices( THandle handle, GUCEF::vector< TAudioVoicePtr >& voices ) const;

    SStats GetStats( void ) const;

    void ClearClipCache( void );

    private:

    struct SPlay
    {
        TAudioFxDefinitionPtr definition;
        SPlayParams params;
        Float32 age;                            /**< seconds since the start, the start age included */
        Float32 volume;                         /**< picked, params included */
        Float32 pitch;
        Int32 variation;                        /**< RANDOM: the picked one */
        UInt32 nextInSequence;                  /**< SEQUENCE: the variation to start next */
        UInt32 loopsDone;                       /**< SEQUENCE: the passes of the sequence that finished */
        bool started;                           /**< the delay is over and the first sounds were started */
        TAudioEmitterPtr emitter;               /**< spatial plays */
        GUCEF::vector< TAudioVoicePtr > voices;
        UInt64 order;                           /**< start order, for stealing the oldest */
    };

    typedef GUCEF::map< THandle, SPlay > TPlayMap;
    typedef GUCEF::map< CString, TAudioClipPtr > TClipMap;

    CAudioFxPlayer( const CAudioFxPlayer& src );                /**< not implemented */
    CAudioFxPlayer& operator=( const CAudioFxPlayer& src );     /**< not implemented */

    bool GetClip( const CString& path, TAudioClipPtr& clip );
    bool StartVariation( SPlay& play, UInt32 variation, Float32 offsetSeconds, UInt32 loopCount );
    void StartDue( SPlay& play );
    void StopPlay( SPlay& play );
    UInt32 CountPlaysOf( const CAudioFxDefinition* definition, THandle& oldest ) const;

    CAudioEngine* m_engine;
    CIAudioFxClipLoader* m_loader;
    CAudioFxFileClipLoader m_fileLoader;
    CAudioBus* m_bus;
    TPlayMap m_plays;
    TClipMap m_clips;
    GUCEF::set< CString > m_failedClips;
    THandle m_nextHandle;
    UInt64 m_nextOrder;
    bool m_muted;
    SStats m_stats;
};

/**
 *  Audio effect definitions by id, read from ".gupafx" files. LoadFile() resolves the clips of the variations against
 *  the folder of the file, so the definitions it holds name their clips by full path. A later definition with the same
 *  id replaces the earlier one. Not thread safe: fill it on one thread, then read it.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxLibrary
{
    public:

    typedef GUCEF::vector< CString > TStringVector;

    CAudioFxLibrary( void );
    virtual ~CAudioFxLibrary();

    /** Adds or replaces by the id of the definition; false for an invalid definition */
    bool Add( const CAudioFxDefinition& definition, bool* replaced = GUCEF_NULL );

    bool Remove( const CString& id );
    void Clear( void );

    TAudioFxDefinitionPtr Find( const CString& id ) const;
    bool Contains( const CString& id ) const;
    void GetIds( TStringVector& ids ) const;

    /** Reads a ".gupafx" from the file system; clips become paths relative to its folder made absolute */
    bool LoadFile( const CString& path, bool* replaced = GUCEF_NULL );

    /** Reads a definition from its stand-alone DataNode form ("format": "gupafx") */
    static bool ReadDefinition( const CORE::CDataNode& document, CAudioFxDefinition& definition );
    static bool ReadDefinitionFromJson( const CString& json, CAudioFxDefinition& definition );
    static bool WriteDefinitionToJson( const CAudioFxDefinition& definition, CString& json );

    /** Prefixes the clips of the variations that are relative with 'folder' */
    static void ResolveClips( CAudioFxDefinition& definition, const CString& folder );

    private:

    typedef GUCEF::map< CString, TAudioFxDefinitionPtr > TDefinitionMap;

    TDefinitionMap m_definitions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_CAUDIOFXPLAYER_H ? */

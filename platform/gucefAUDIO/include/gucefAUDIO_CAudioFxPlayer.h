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

    /** The length of the audio file at 'path' in seconds; the default loads it with LoadClip() */
    virtual bool GetClipLength( const CString& path, Float32& seconds );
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
 *  Tells the player how much of the direct path from a source to the listener is blocked, for the plays whose
 *  attenuation responds to occlusion. Called on the owner thread from CAudioFxPlayer::Update().
 */
class GUCEF_AUDIO_PUBLIC_CPP CIAudioFxOcclusionSource
{
    public:

    typedef CAudioSpatialMath::TPoint3 TPoint3;

    virtual ~CIAudioFxOcclusionSource();

    /** 0 (clear) .. 1 (fully blocked) between the two points */
    virtual Float32 GetOcclusion( const TPoint3& listener, const TPoint3& source ) = 0;
};

/**
 *  Plays audio effects on a CAudioEngine. Every play walks the graph of its effect (CAudioFxDefinition::ToGraph()):
 *  the clips of the graph become voices, the nodes above them pick, sequence, loop, delay and shape their volume and
 *  pitch as time passes in Update(), and the game parameters of the play steer the branches, switches, crossfades and
 *  continuous modulators. Picks come from the seed of the play, so a replay with the same seed sounds the same.
 *
 *  Spatial plays are placed with emitters: the attenuation shape moves the emitter to the point of the shape nearest
 *  to the listener, listener focus, low pass over distance, occlusion, reverb send, stereo spread and the
 *  non-spatialized radius follow the listener every Update().
 *
 *  LIMITER nodes limit each voice of their subtree (CDynamicsLimiterEffect); the gains below a limiter are applied
 *  before it, the gains above it after it.
 *
 *  A play with a start age begins as if it had been playing that long: the graph is run ahead without sound, then the
 *  sounding clips start at their point. That is how an editor timeline seeks.
 *
 *  Decoded clips are kept, by path, for the life of the player (or until ClearClipCache()).
 *
 *  Owner thread only: every member is called from the thread that drives the game or the editor; the engine mixes on
 *  its own thread.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxPlayer
{
    public:

    typedef UInt32 THandle;                     /**< 0 is never a valid handle */
    typedef CAudioEmitter::TPoint3 TPoint3;
    typedef CAudioEmitter::TVector3 TVector3;
    typedef GUCEF::map< CString, Float32 > TParameterMap;

    class GUCEF_AUDIO_PUBLIC_CPP SPlayParams
    {
        public:

        Float32 startAge;                       /**< seconds the play is already into; >= 0 */
        UInt32 seed;                            /**< picks the variations, volumes, pitches and delays; the same seed, the same picks */
        Float32 volume;                         /**< multiplies the volume of the effect */
        Float32 pitch;                          /**< multiplies the pitch of the effect */
        bool hasPosition;                       /**< false: a spatial definition plays at the listener (2D) */
        TPoint3 position;
        bool hasOrientation;                    /**< false: forward -Z, up +Y (the shapes and cones of the attenuation use it) */
        TVector3 forward;
        TVector3 up;
        TParameterMap parameters;               /**< the game parameters of this play at its start */
        UInt64 owner;                           /**< whose play it is (an actor, an emitter); the groups that are per owner count, scale and retrigger the plays of one owner apart; 0: the global owner */

        SPlayParams( void );
    };

    class GUCEF_AUDIO_PUBLIC_CPP SStats
    {
        public:

        UInt32 plays;                           /**< plays that are delayed or sounding */
        UInt32 voices;                          /**< engine voices of those plays */
        UInt32 refused;                         /**< plays refused at an instance limit or within the retrigger time, since the start */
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

    /** The bus the reverb sends of the attenuations go to; NULL (default): no sends */
    void SetReverbBus( CAudioBus* bus );

    /** What reports occlusion for the attenuations that respond to it; NULL (default): only SetOcclusion() */
    void SetOcclusionSource( CIAudioFxOcclusionSource* source );

    /** The child QUALITY_LEVEL nodes play; default 0, the highest quality */
    void SetQualityLevel( UInt32 level );
    UInt32 GetQualityLevel( void ) const;

    /** 0 when the definition is invalid, no clip could be loaded, or the concurrency refuses it */
    THandle Play( const TAudioFxDefinitionPtr& definition, const SPlayParams& params = SPlayParams() );

    /** Moves a spatial play (each Update() of a play that follows something) */
    bool SetPosition( THandle handle, const TPoint3& position );

    /** Moves and turns a spatial play */
    bool SetPlacement( THandle handle, const TPoint3& position, const TVector3& forward, const TVector3& up );

    /** Sets a game parameter of one play; the branches, switches, crossfades and modulators follow at the next Update() */
    bool SetParameter( THandle handle, const CString& name, Float32 value );
    bool ClearParameter( THandle handle, const CString& name );

    /** A game parameter for every play that does not set it itself */
    void SetGlobalParameter( const CString& name, Float32 value );
    void ClearGlobalParameter( const CString& name );

    /** The occlusion of a play, 0 .. 1, used when no occlusion source is set */
    /** The volume and pitch factors of a play (SPlayParams::volume, pitch), changed while it plays */
    bool SetVolume( THandle handle, Float32 volume );
    bool SetPitch( THandle handle, Float32 pitch );

    bool SetOcclusion( THandle handle, Float32 occlusion );

    /** Stops a play now; false for an unknown or ended handle */
    bool Stop( THandle handle );

    void StopAll( void );

    /** Mutes or unmutes every play (an editor scrubbing its timeline); the plays go on in silence */
    void SetMuted( bool muted );
    bool IsMuted( void ) const;

    /** Runs the graphs of the plays on, follows the listener, and forgets the plays that have ended */
    void Update( Float32 deltaSeconds );

    /** True while the play is delayed or sounding */
    bool IsPlaying( THandle handle ) const;

    /** Seconds since the play started, its start age included; < 0 for an unknown handle */
    Float32 GetAge( THandle handle ) const;

    /** The child the first random node of the play picked (the variation of the flat form), -1 when it has none or for an unknown handle */
    Int32 GetVariation( THandle handle ) const;

    /** The voices sounding for a play now: what the engine plays, for tests and editors */
    UInt32 GetVoices( THandle handle, GUCEF::vector< TAudioVoicePtr >& voices ) const;

    /** The volume of a play's voices now, before the distance attenuation of the engine; < 0 for an unknown handle */
    Float32 GetVolume( THandle handle ) const;

    /** The priority of a play now (the definition's, scaled by focus and priority attenuation); 0 for an unknown handle */
    Float32 GetPriority( THandle handle ) const;

    /**
     *  The length of an effect played with 'seed' and the default parameters, in seconds: < 0 when it plays until
     *  stopped, 0 when it cannot be played. The lengths of the clips come from 'loader', or else from the loader of
     *  the player; no audio plays, and the player need not be initialized when 'loader' is given.
     */
    Float32 GetLength( const TAudioFxDefinitionPtr& definition, UInt32 seed = 0, CIAudioFxClipLoader* loader = GUCEF_NULL );

    /** The longest of the lengths of 'definition' over the seeds 0 .. seeds - 1: < 0 when one of them plays until stopped */
    Float32 GetLongestLength( const TAudioFxDefinitionPtr& definition, UInt32 seeds, CIAudioFxClipLoader* loader = GUCEF_NULL );

    SStats GetStats( void ) const;

    void ClearClipCache( void );

    private:

    struct SContext;
    struct SInstance;
    struct SPlay;

    typedef GUCEF::map< THandle, SPlay* > TPlayMap;
    typedef GUCEF::map< CString, TAudioClipPtr > TClipMap;

    CAudioFxPlayer( const CAudioFxPlayer& src );                /**< not implemented */
    CAudioFxPlayer& operator=( const CAudioFxPlayer& src );     /**< not implemented */

    bool GetClip( const CString& path, TAudioClipPtr& clip );
    bool GetChannelClip( const CString& path, const TAudioClipPtr& clip, UInt32 channel, TAudioClipPtr& mono );
    bool ResolveConcurrency( const CAudioFxDefinition& definition, const SPlayParams& params );
    void ApplyConcurrencyVolumes( void );
    void DeletePlay( SPlay* play );

    // the graph runtime
    Int32 StartInstance( SPlay& play, UInt32 node, Int32 parent, Int32 context );
    void StartChild( SPlay& play, Int32 instance, size_t childPosition );
    void StartClip( SPlay& play, Int32 instance );
    void StartVoices( SPlay& play, Int32 instance, Float32 offsetSeconds );
    void EndInstance( SPlay& play, Int32 instance );
    void StopInstance( SPlay& play, Int32 instance );
    void Advance( SPlay& play, Float32 deltaSeconds );
    Float32 NextEvent( const SPlay& play ) const;
    void Reselect( SPlay& play );
    Int32 Select( const SPlay& play, const SInstance& instance ) const;
    bool GetParameter( const SPlay& play, const CString& name, Float32& value ) const;
    Int32 ContextOf( SPlay& play, UInt32 node, Int32 parentContext );
    void Place( SPlay& play, Float32 deltaSeconds );
    void ApplyVoices( SPlay& play );
    /**
     *  The volume of a clip instance and its pitch. With 'limiterGains' the gains below each LIMITER ancestor (innermost
     *  first) are returned there, and the volume is that above the outermost limiter; without it the volume is the
     *  full product, with the input and output gain of every limiter on the path
     */
    Float32 InstanceGain( const SPlay& play, Int32 instance, Float32& pitch, GUCEF::vector< Float32 >* limiterGains = GUCEF_NULL ) const;
    static Float32 UnlimitedGain( Float32 gain, const GUCEF::vector< Float32 >& segments, size_t limiterCount );
    void AddLimiters( const SPlay& play, Int32 instance, CAudioVoice& voice, const GUCEF::vector< Float32 >& segments, GUCEF::vector< TAudioEffectPtr >& limiters ) const;
    Float32 Unit( const SPlay& play, UInt32 node, UInt32 counter, UInt32 salt ) const;
    bool PlayEnded( const SPlay& play ) const;

    CAudioEngine* m_engine;
    CIAudioFxClipLoader* m_loader;
    CAudioFxFileClipLoader m_fileLoader;
    CAudioBus* m_bus;
    CAudioBus* m_reverbBus;
    CIAudioFxOcclusionSource* m_occlusionSource;
    UInt32 m_qualityLevel;
    TPlayMap m_plays;
    TClipMap m_clips;
    GUCEF::set< CString > m_failedClips;
    GUCEF::map< CString, Float32 > m_clipLengths;   /**< of GetLength(), by path */
    TParameterMap m_globalParameters;
    GUCEF::map< CString, Float64 > m_lastStarts;        /**< per concurrency group key (the group id, with the owner for a group that is per owner): the player time of its last start */
    Float64 m_time;                                     /**< seconds the player has been updated */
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

    /** Prefixes the relative clips of the definition with 'folder' (CAudioFxDefinition::ResolveClips()) */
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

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

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_MATH_CTCURVE_H
#include "gucefMATH_CTCurve.h"
#define GUCEF_MATH_CTCURVE_H
#endif /* GUCEF_MATH_CTCURVE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOATTENUATION_H
#include "gucefAUDIO_CAudioAttenuation.h"
#define GUCEF_AUDIO_CAUDIOATTENUATION_H
#endif /* GUCEF_AUDIO_CAUDIOATTENUATION_H ? */

#ifndef GUCEF_AUDIO_CAUDIOSPATIALMATH_H
#include "gucefAUDIO_CAudioSpatialMath.h"
#define GUCEF_AUDIO_CAUDIOSPATIALMATH_H
#endif /* GUCEF_AUDIO_CAUDIOSPATIALMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the variations of the flat form play */
enum EAudioFxPlayMode
{
    AUDIOFXPLAYMODE_RANDOM = 0  ,   /**< one variation, picked by weight with the seed of the play */
    AUDIOFXPLAYMODE_SEQUENCE    ,   /**< all variations, one after the other, in order */
    AUDIOFXPLAYMODE_ALL         ,   /**< all variations at once, mixed */

    AUDIOFXPLAYMODE_COUNT
};
typedef enum EAudioFxPlayMode TAudioFxPlayMode;

/** What a node of the graph form does */
enum EAudioFxNodeKind
{
    AUDIOFXNODE_CLIP = 0                ,   /**< plays an audio file: the leaves of the graph */
    AUDIOFXNODE_RANDOM                  ,   /**< plays one child, picked by weight (optionally without replacement over the passes of a loop) */
    AUDIOFXNODE_MIXER                   ,   /**< plays all children at once, each at its input volume */
    AUDIOFXNODE_SEQUENCE                ,   /**< plays the children one after the other, each at its input volume */
    AUDIOFXNODE_MODULATOR               ,   /**< multiplies the volume and pitch of its child by values picked per play in a range */
    AUDIOFXNODE_CONTINUOUS_MODULATOR    ,   /**< volume and pitch of its child follow game parameters, all the time */
    AUDIOFXNODE_LOOPING                 ,   /**< plays its child again when it ends, a number of times or until stopped; picks again every pass */
    AUDIOFXNODE_DELAY                   ,   /**< starts its child after a time picked per play in a range */
    AUDIOFXNODE_ENVELOPER               ,   /**< volume and pitch of its child follow curves over the time since it started */
    AUDIOFXNODE_OSCILLATOR              ,   /**< volume and/or pitch of its child follow a sine */
    AUDIOFXNODE_BRANCH                  ,   /**< plays child 0, 1 or 2 when a bool parameter is true, false or not set; follows changes */
    AUDIOFXNODE_SWITCH                  ,   /**< plays child 1 + the value of an int parameter, child 0 when it is not set or out of range; follows changes */
    AUDIOFXNODE_PARAM_CROSSFADE         ,   /**< plays all children, each faded in and out over ranges of a float parameter */
    AUDIOFXNODE_DISTANCE_CROSSFADE      ,   /**< plays all children, each faded in and out over ranges of the distance to the listener */
    AUDIOFXNODE_ATTENUATION             ,   /**< its subtree has its own attenuation, in place of the one of the effect */
    AUDIOFXNODE_DOPPLER                 ,   /**< its subtree has its own doppler factor */
    AUDIOFXNODE_QUALITY_LEVEL           ,   /**< plays the child of the quality level of the player (the last child for a level past the end) */
    AUDIOFXNODE_LIMITER                 ,   /**< limits the peaks of the audio of its subtree, each voice on its own (see SAudioFxLimiter) */

    AUDIOFXNODE_COUNT
};
typedef enum EAudioFxNodeKind TAudioFxNodeKind;

/** The value type of a game parameter of an audio effect */
enum EAudioFxParameterType
{
    AUDIOFXPARAMETER_FLOAT = 0  ,
    AUDIOFXPARAMETER_INT        ,
    AUDIOFXPARAMETER_BOOL       ,   /**< 0 is false, anything else true */

    AUDIOFXPARAMETER_COUNT
};
typedef enum EAudioFxParameterType TAudioFxParameterType;

/** How a continuous modulator maps a parameter value onto a volume or pitch factor */
enum EAudioFxParamMapMode
{
    AUDIOFXPARAMMAP_NORMAL = 0  ,   /**< the value is clamped to inputMin .. inputMax and mapped linearly onto outputMin .. outputMax */
    AUDIOFXPARAMMAP_ABSOLUTE    ,   /**< as NORMAL on the absolute value */
    AUDIOFXPARAMMAP_DIRECT      ,   /**< the value is the factor */

    AUDIOFXPARAMMAP_COUNT
};
typedef enum EAudioFxParamMapMode TAudioFxParamMapMode;

/** The volume in which the attenuation of an effect is full, measured outwards from the position of the play */
enum EAudioFxAttenuationShape
{
    AUDIOFXSHAPE_SPHERE = 0     ,   /**< the distance model over the distance to the position */
    AUDIOFXSHAPE_CAPSULE        ,   /**< extents: x = half height (along up), y = radius; the model over the distance to the capsule */
    AUDIOFXSHAPE_BOX            ,   /**< extents: half sizes along right, up and forward; the model over the distance to the box */
    AUDIOFXSHAPE_CONE           ,   /**< extents: x = radius, y = cone angle, z = falloff angle (degrees, half angles), around forward, from the position moved back by coneOffset */

    AUDIOFXSHAPE_COUNT
};
typedef enum EAudioFxAttenuationShape TAudioFxAttenuationShape;

/** What happens to a new play when the plays of its effect (or concurrency group) are at their limit */
enum EAudioFxResolution
{
    AUDIOFXRESOLUTION_PREVENT_NEW = 0                   ,
    AUDIOFXRESOLUTION_STOP_OLDEST                       ,
    AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_PREVENT_NEW    ,   /**< the farthest from the listener, when it is farther than the new one; else the new one is refused */
    AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_OLDEST         ,   /**< the farthest from the listener, the oldest when they are equally far */
    AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY              ,   /**< the one with the lowest priority, the oldest of those */
    AUDIOFXRESOLUTION_STOP_QUIETEST                     ,   /**< the one with the lowest volume now */
    AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY_THEN_PREVENT_NEW,/**< the one with the lowest priority when it is lower than the new one; else the new one is refused */

    AUDIOFXRESOLUTION_COUNT
};
typedef enum EAudioFxResolution TAudioFxResolution;

/** A keyframed curve with cubic Hermite segments (the curves of Unreal and Unity map onto it key by key) */
typedef MATH::CTCurve< Float32 > TAudioFxCurve;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One sound of the flat form */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxVariation
{
    public:

    CString clip;                               /**< the audio file, relative to the folder of the definition file
                                                     (a ".gupafx" next to its ".ogg" files names them by file name) */
    Float32 weight;                             /**< the relative chance in AUDIOFXPLAYMODE_RANDOM; > 0 */
    Float32 volume;                             /**< linear gain of this variation */
    Float32 pitch;                              /**< playback rate factor of this variation */

    SAudioFxVariation( void );
};

/**
 *  A concurrency group of an effect: the plays that name the same id count against one limit. An effect can be in several
 *  groups; a new play must be admitted by every one of them. The player keeps the plays of a group apart per owner when
 *  perOwner is set (CAudioFxPlayer::SPlayParams::owner).
 */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxConcurrencyGroup
{
    public:

    CString id;                                 /**< plays of all effects with the same id count together; empty: the plays of this effect alone */
    UInt32 maxInstances;                        /**< plays of the group at once; 0: no limit */
    TAudioFxResolution resolution;              /**< at the limit */
    Float32 volumeScale;                        /**< each older play of the group is scaled by this per newer play; 1: off */
    Float32 retriggerTime;                      /**< seconds a new play of the group waits after the last one; 0: off */
    bool perOwner;                              /**< the plays of one owner are counted, scaled and retriggered apart from those of the other owners */

    SAudioFxConcurrencyGroup( void );

    bool operator==( const SAudioFxConcurrencyGroup& other ) const;
    bool operator!=( const SAudioFxConcurrencyGroup& other ) const;

    /** Whether the resolution is known and the volume scale and the retrigger time are finite and not negative */
    bool IsValid( void ) const;
};

/** A game parameter an effect reads: set per play or for all plays on the player, else its default */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxParameter
{
    public:

    CString name;
    TAudioFxParameterType type;
    bool hasDefault;                            /**< false: the parameter is "not set" until the game sets it */
    Float32 defaultValue;

    SAudioFxParameter( void );
};

/** A parameter mapped onto a volume or pitch factor */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxParamMap
{
    public:

    CString parameter;                          /**< empty: the factor is that of defaultValue (1 with the default mapping) */
    Float32 defaultValue;                       /**< the value while the parameter is not set (or there is none) */
    Float32 inputMin;
    Float32 inputMax;
    Float32 outputMin;
    Float32 outputMax;
    TAudioFxParamMapMode mode;
    bool semitones;                             /**< the mapped value is a pitch shift in semitones: the factor is 2^(value/12) */

    SAudioFxParamMap( void );

    /** The factor for a parameter value */
    Float32 Map( Float32 value ) const;

    /** The mapped value before the semitone conversion */
    Float32 MapValue( Float32 value ) const;
};

/** How loud a child of a crossfade node is over the parameter (or distance): 0 below fadeInStart, rising to its volume at fadeInEnd, falling from fadeOutStart to 0 at fadeOutEnd */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxCrossFade
{
    public:

    Float32 fadeInStart;
    Float32 fadeInEnd;
    Float32 fadeOutStart;
    Float32 fadeOutEnd;
    Float32 volume;

    SAudioFxCrossFade( void );

    /** The gain at a parameter value or distance */
    Float32 Gain( Float32 value ) const;
};

/**
 *  A peak limiter over the audio of its subtree: a one pole peak detector per channel (the time in which it follows a
 *  step for 63.3 %: coefficient exp( -1.00239343 / ( time * rate ) ), 0 follows at once), a threshold with an optional
 *  soft knee, input gain before detection and output gain after. The gain from the detector applies to the audio
 *  delayed by the lookahead. Each channel is limited on its own.
 */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxLimiter
{
    public:

    Float32 inputGainDb;                        /**< dB, before detection; default 0 */
    Float32 thresholdDb;                        /**< dBFS; default 0 */
    Float32 attackTime;                         /**< seconds, >= 0; default 0 */
    Float32 releaseTime;                        /**< seconds, >= 0; default 0.1 */
    Float32 lookAheadTime;                      /**< seconds, >= 0; default 0 */
    Float32 kneeWidthDb;                        /**< dB, >= 0; 0: hard knee; default 0 */
    Float32 outputGainDb;                       /**< dB; default 0 */

    SAudioFxLimiter( void );

    bool operator==( const SAudioFxLimiter& other ) const;
    bool operator!=( const SAudioFxLimiter& other ) const;
};

/** Volume and pitch over the time since the node started, with a loop of the curve time */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxEnvelope
{
    public:

    TAudioFxCurve volume;                       /**< no keys: factor 1 */
    TAudioFxCurve pitch;                        /**< no keys: factor 1 */
    bool loop;                                  /**< the curve time runs from loopStart to loopEnd again ... */
    bool loopForever;                           /**< ... for ever, or ... */
    UInt32 loopCount;                           /**< ... this many times, then on for durationAfterLoop and holds */
    Float32 loopStart;
    Float32 loopEnd;
    Float32 durationAfterLoop;
    Float32 volumeMin;                          /**< the curve values are scaled by a factor picked per play in min .. max */
    Float32 volumeMax;
    Float32 pitchMin;
    Float32 pitchMax;

    SAudioFxEnvelope( void );

    /** The curve time for the seconds since the node started */
    Float32 CurveTime( Float32 seconds ) const;
};

/** A sine on volume and/or pitch: center + amplitude * sin( offset + 2 pi frequency t ), each picked per play in its range */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxOscillator
{
    public:

    bool modulateVolume;
    bool modulatePitch;
    Float32 amplitudeMin, amplitudeMax;
    Float32 centerMin, centerMax;
    Float32 frequencyMin, frequencyMax;         /**< Hz */
    Float32 offsetMin, offsetMax;               /**< radians */

    SAudioFxOscillator( void );
};

/**
 *  How a spatial play is heard over distance and direction. Distances are in world units: metres for the converted
 *  assets. The axes of the shapes are those of the play: right, up and forward.
 */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxAttenuation
{
    public:

    typedef CAudioSpatialMath::TVector3 TVector3;

    bool attenuate;                             /**< false: no loss over distance */
    CAudioAttenuation distance;                 /**< the model over the distance from the shape: minDistance is the edge of the shape for the sphere */
    TAudioFxAttenuationShape shape;
    TVector3 extents;                           /**< see TAudioFxAttenuationShape */
    Float32 coneOffset;

    bool spatialize;                            /**< false: heard without direction (the volume still attenuates) */
    Float32 nonSpatializedRadius;               /**< closer than this the sound has no direction; 0: off */
    Float32 nonSpatializedRadiusEnd;            /**< from nonSpatializedRadius to here the direction fades in; <= the radius: a hard edge */
    Float32 stereoSpread;                       /**< the distance between the left and right channel of a stereo clip, as two sources; 0: one source */
    Float32 spreadRadius;                       /**< the radius of the source (its size), see CAudioEmitter::SetSpreadRadius() */

    bool lowPass;                               /**< a low pass over distance */
    Float32 lowPassRadiusMin;
    Float32 lowPassRadiusMax;
    Float32 lowPassCutoffAtMin;                 /**< Hz */
    Float32 lowPassCutoffAtMax;                 /**< Hz */
    bool lowPassLogScale;                       /**< the cutoff moves logarithmically over the radius (else linearly) */

    bool focus;                                 /**< louder and nearer in front of the listener */
    Float32 focusAzimuth;                       /**< degrees from the forward of the listener in which the sound is in focus */
    Float32 nonFocusAzimuth;                    /**< degrees from which it is out of focus; in between it blends */
    Float32 focusDistanceScale;                 /**< the distance used for the attenuation is scaled by this in focus ... */
    Float32 nonFocusDistanceScale;              /**< ... and by this out of focus */
    Float32 focusVolume;                        /**< linear gain in focus ... */
    Float32 nonFocusVolume;                     /**< ... and out of focus */
    Float32 focusPriorityScale;
    Float32 nonFocusPriorityScale;

    bool occlusion;                             /**< responds to the occlusion the game reports (CAudioFxPlayer::SetOcclusion(), the occlusion source) */
    Float32 occlusionCutoff;                    /**< Hz of the low pass when fully occluded */
    Float32 occlusionVolume;                    /**< linear gain when fully occluded */
    Float32 occlusionInterpolationTime;         /**< seconds over which changes of the occlusion are smoothed */

    bool reverbSend;                            /**< a send to the reverb bus of the player that follows the distance */
    Float32 reverbWetMin;                       /**< send level at reverbDistanceMin ... */
    Float32 reverbWetMax;                       /**< ... and at reverbDistanceMax */
    Float32 reverbDistanceMin;
    Float32 reverbDistanceMax;

    bool priorityAttenuation;                   /**< the priority of the play falls with distance */
    Float32 priorityMin;                        /**< priority factor at priorityDistanceMax ... */
    Float32 priorityMax;                        /**< ... and at priorityDistanceMin */
    Float32 priorityDistanceMin;
    Float32 priorityDistanceMax;

    SAudioFxAttenuation( void );

    bool operator==( const SAudioFxAttenuation& other ) const;
    bool operator!=( const SAudioFxAttenuation& other ) const;

    /** Multiplies every distance (centimetres to metres: 0.01) */
    void ScaleDistances( Float32 factor );

    bool Validate( CString& problem ) const;
    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

/** A node of the graph form; the members a kind does not use keep their defaults */
class GUCEF_AUDIO_PUBLIC_CPP SAudioFxNode
{
    public:

    typedef GUCEF::vector< UInt32 > TIndexVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< SAudioFxCrossFade > TCrossFadeVector;

    TAudioFxNodeKind kind;
    CString name;                               /**< for editors and logs */
    TIndexVector children;                      /**< indices into CAudioFxDefinition::nodes; never the node itself or an ancestor */
    TFloatVector childWeights;                  /**< RANDOM: weights; MIXER, SEQUENCE: input volumes; one per child, missing ones are 1 */

    CString clip;                               /**< CLIP: the audio file, as in SAudioFxVariation */
    Float32 volume;                             /**< CLIP: linear gain */
    Float32 pitch;                              /**< CLIP: playback rate factor */
    UInt32 loopCount;                           /**< CLIP and LOOPING: times it plays; 0: until stopped */
    Int32 channel;                              /**< CLIP: -1: all channels of the clip; otherwise only this channel (0 = left), played as one channel. A clip with one channel plays that channel for any value */

    bool withoutReplacement;                    /**< RANDOM: a child is not picked again until all were, over the passes of a loop above */

    Float32 volumeMin, volumeMax;               /**< MODULATOR */
    Float32 pitchMin, pitchMax;                 /**< MODULATOR */

    SAudioFxParamMap volumeParam;               /**< CONTINUOUS_MODULATOR */
    SAudioFxParamMap pitchParam;                /**< CONTINUOUS_MODULATOR */

    Float32 delayMin, delayMax;                 /**< DELAY: seconds */

    SAudioFxEnvelope envelope;                  /**< ENVELOPER */
    SAudioFxOscillator oscillator;              /**< OSCILLATOR */

    CString parameter;                          /**< BRANCH, SWITCH, PARAM_CROSSFADE */
    TCrossFadeVector crossFades;                /**< PARAM_CROSSFADE, DISTANCE_CROSSFADE: one per child */

    SAudioFxAttenuation attenuation;            /**< ATTENUATION */
    bool spatial;                               /**< ATTENUATION: the subtree is placed in the world (false: 2D) */

    Float32 dopplerFactor;                      /**< DOPPLER */

    SAudioFxLimiter limiter;                    /**< LIMITER */

    SAudioFxNode( void );

    /** The weight or input volume of child 'index' */
    Float32 ChildWeight( size_t index ) const;
};

/**
 *  An audio effect: what plays when a game event wants "a sound". It is the counterpart of an Unreal SoundCue or
 *  MetaSound source, or a Unity AudioSource with its clips. Authored as data, in the stand-alone DataNode form
 *  ".gupafx" (JSON, "format": "gupafx"), and played by CAudioFxPlayer.
 *
 *  Two forms:
 *  - flat: 'variations' with a play mode, volume and pitch ranges, a delay and a loop count. Version 1 files are flat.
 *  - graph: 'nodes', root at index 0, the leaves are clips. The flat members other than the ones of the whole effect
 *    (attenuation, spatial, concurrency, priority, category, parameters) are then unused and 'variations' is empty.
 *  ToGraph() gives the graph of either form: the player plays that.
 *  Version 3 adds the limiter node. Version 4 adds the list of concurrency groups. A definition is written as the lowest
 *  version that holds it; every older version is read.
 *
 *  Distances are in world units: metres for the converted assets.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxDefinition : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< SAudioFxVariation > TVariationVector;
    typedef GUCEF::vector< SAudioFxNode > TNodeVector;
    typedef GUCEF::vector< SAudioFxParameter > TParameterVector;
    typedef GUCEF::vector< SAudioFxConcurrencyGroup > TConcurrencyGroupVector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;        /**< "gupafx" */
    static const UInt32 FormatVersion = 4;
    static const char* const FileExtension;     /**< "gupafx" */
    static const UInt32 MaxNodes = 4096;
    static const UInt32 MaxDepth = 64;

    CString id;

    // the flat form
    TAudioFxPlayMode playMode;
    TVariationVector variations;
    Float32 volumeMin;                          /**< linear gain, picked per play in volumeMin .. volumeMax */
    Float32 volumeMax;
    Float32 pitchMin;                           /**< playback rate factor, picked per play in pitchMin .. pitchMax */
    Float32 pitchMax;
    Float32 delay;                              /**< seconds from the play to the first sound */
    UInt32 loopCount;                           /**< times the sound (or the sequence) plays; 0: until stopped */

    // the graph form
    TNodeVector nodes;
    TParameterVector parameters;

    // the whole effect
    Float32 volume;                             /**< linear gain of every play (the sound class and the volume of the source multiplied in) */
    Float32 pitch;                              /**< playback rate factor of every play */
    UInt32 maxInstances;                        /**< plays of this effect (or of its concurrency group) at once; 0: no limit */
    TAudioFxResolution resolution;              /**< at the limit */
    CString concurrencyGroup;                   /**< plays of all effects of the same group count together; empty: this effect alone */
    Float32 concurrencyVolumeScale;             /**< each older play of the group is scaled by this per newer play; 1: off */
    Float32 retriggerTime;                      /**< seconds a new play of the group waits after the last one; 0: off */
    TConcurrencyGroupVector concurrencyGroups;  /**< the groups of the effect, all of which must admit a play; empty: the single group of the members above. The members above hold the first entry */
    bool spatial;                               /**< true: placed in the world, with the attenuation; false: 2D (UI) */
    SAudioFxAttenuation attenuation;            /**< of spatial plays */
    Float32 dopplerFactor;                      /**< of spatial plays: 0 off, 1 the physical shift; DOPPLER nodes set their own */
    Int32 priority;                             /**< higher wins when voices run short */
    CString category;                           /**< the bus or mixing group, such as "sfx", "ui", "ambient" */

    CAudioFxDefinition( void );
    CAudioFxDefinition( const CAudioFxDefinition& src );
    virtual ~CAudioFxDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CAudioFxDefinition& operator=( const CAudioFxDefinition& src );

    bool HasGraph( void ) const;

    /** The concurrency groups that apply: 'concurrencyGroups', or the single group of the members maxInstances, resolution, concurrencyGroup, concurrencyVolumeScale and retriggerTime */
    void GetConcurrencyGroups( TConcurrencyGroupVector& groups ) const;

    /** Replaces the groups: 'concurrencyGroups' becomes the list and the single members of the effect hold the first entry; an empty list resets both to the defaults of no limit */
    void SetConcurrencyGroups( const TConcurrencyGroupVector& groups );

    /**
     *  A non-empty id; flat: at least one variation, clips named, weights > 0, min <= max; graph: valid indices, no
     *  cycles, at most MaxDepth deep, clips named, parameters of the nodes declared; the attenuations valid
     */
    bool Validate( CString& problem ) const;

    /** The graph of the effect: 'nodes' when it has them, else the flat form as a graph (with the same picks for the same seed) */
    void ToGraph( TNodeVector& graph ) const;

    /** The clips of the effect, from the variations or the clip nodes, in order, each once */
    void GetClips( GUCEF::vector< CString >& clips ) const;

    /** Replaces the clip 'from' by 'to' in the variations and the clip nodes; the number of places replaced */
    UInt32 ReplaceClip( const CString& from, const CString& to );

    /** Prefixes every relative clip with 'folder' */
    void ResolveClips( const CString& folder );

    const SAudioFxParameter* FindParameter( const CString& name ) const;

    /**
     *  Picks the variation of AUDIOFXPLAYMODE_RANDOM of the flat form for a seed: the same seed gives the same
     *  variation, so a seek (play with a start age) and a replay pick what the first play picked. -1 without variations.
     */
    Int32 PickVariation( UInt32 seed ) const;

    /** The volume and the pitch of a play of the flat form for a seed, within their ranges */
    void PickVolumeAndPitch( UInt32 seed, Float32& volume, Float32& pitch ) const;

    /** Multiplies every distance of the effect and of its nodes (centimetres to metres: 0.01) */
    void ScaleDistances( Float32 factor );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* PlayModeToString( TAudioFxPlayMode mode );
    static bool StringToPlayMode( const CString& str, TAudioFxPlayMode& mode );
    static const char* NodeKindToString( TAudioFxNodeKind kind );
    static bool StringToNodeKind( const CString& str, TAudioFxNodeKind& kind );
    static const char* ParameterTypeToString( TAudioFxParameterType type );
    static bool StringToParameterType( const CString& str, TAudioFxParameterType& type );
    static const char* ParamMapModeToString( TAudioFxParamMapMode mode );
    static bool StringToParamMapMode( const CString& str, TAudioFxParamMapMode& mode );
    static const char* ShapeToString( TAudioFxAttenuationShape shape );
    static bool StringToShape( const CString& str, TAudioFxAttenuationShape& shape );
    static const char* ResolutionToString( TAudioFxResolution resolution );
    static bool StringToResolution( const CString& str, TAudioFxResolution& resolution );

    /** A curve as the child 'name' of 'node': an object with the wrap modes and an array "keys" of {time, value, in, out, mode}; nothing for a curve without keys */
    static bool WriteCurveNode( CORE::CDataNode& node, const char* name, const TAudioFxCurve& curve );

    /** The curve of WriteCurveNode(); a curve without keys when 'node' has no child 'name'; false for one that is not valid */
    static bool ReadCurveNode( const CORE::CDataNode& node, const char* name, TAudioFxCurve& curve );

    static bool CurvesAreEqual( const TAudioFxCurve& a, const TAudioFxCurve& b );
};

/** A shared, immutable audio effect definition */
typedef CORE::CTSharedPtr< const CAudioFxDefinition, MT::CMutex > TAudioFxDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

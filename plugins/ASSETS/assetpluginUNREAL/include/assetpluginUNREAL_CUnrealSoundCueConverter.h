/*
 *  assetpluginUNREAL: SoundWave, SoundCue and SoundAttenuation to audio effects and lossless audio files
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H
#include "assetpluginUNREAL_CUnrealSoundWaveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIUnrealSoundCueServices;

/**
 *  Makes audio effects of the sounds of Unreal: a SoundWave becomes a lossless audio file in the intermediate store
 *  (FLAC, else the WAV file as it is when no FLAC codec is registered) and an audio effect with that one variation; a
 *  SoundCue becomes an audio effect whose graph is the node graph of the cue (CUnrealSoundCueGraph), its waves
 *  converted as for a SoundWave. The settings of either sound (attenuation, sound class, concurrency, priority) apply
 *  to the whole effect. Distances stay in centimetres: the normalisation of the scene scales them
 *  (CAudioFxDefinition::ScaleDistances).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSoundConverter
{
    public:

    /**
     *  Writes the audio of an imported sound file (a WAV file) losslessly into a VFS folder: "<name>.flac", or
     *  "<name>.wav" as it is when no FLAC codec is registered or the file is not PCM the WAV codec decodes ('note' says
     *  so then). 'vfsPath' receives the path written.
     */
    static bool WriteLosslessAudio( const CORE::CDynamicBuffer& wavFile         ,
                                    const CORE::CString& folder                 ,
                                    const CORE::CString& name                   ,
                                    CORE::CString& vfsPath                      ,
                                    CORE::CString& note                         ,
                                    CORE::CString& error                        );

    /**
     *  Converts a SoundWave export: the lossless file into 'folder' and an audio effect with one variation (its clip the
     *  VFS path written), the looping, volume and pitch of the wave, and the settings of the sound (ReadSoundBase())
     *  through 'resolver' when it is given. 'unsupported' tells that the sound is in a form this reader does not take
     *  (cooked, not in the package); 'providerMissing' that it needs Oodle. What the settings cannot carry goes to
     *  'report' when it is given.
     */
    static bool ConvertSoundWave( const CUnrealObjectPathResolver* resolver   ,
                                  CUnrealPackage& package                     ,
                                  UInt32 exportIndex                          ,
                                  CIUnrealOodleProvider* provider             ,
                                  const CORE::CString& folder                 ,
                                  ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                  CORE::CString& error                        ,
                                  bool& unsupported                           ,
                                  bool& providerMissing                       ,
                                  ASSETCONVERTER::CConversionReport* report = GUCEF_NULL );

    /**
     *  Converts a SoundCue export into an audio effect: the node graph as the class says, every SoundWave it plays
     *  converted with ConvertSoundWave() (once per wave, through 'resolver'), approximations and failures in 'report'.
     *  False when no wave of the cue could be converted.
     */
    static bool ConvertSoundCue( const CUnrealObjectPathResolver& resolver   ,
                                 CUnrealPackage& package                     ,
                                 UInt32 exportIndex                          ,
                                 CIUnrealOodleProvider* provider             ,
                                 const CORE::CString& folder                 ,
                                 ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                 ASSETCONVERTER::CConversionReport& report   );

    /**
     *  Converts a MetaSoundSource export into an audio effect: its frontend document as CUnrealSoundCueGraph::MapMetaSound()
     *  says, every SoundWave it plays converted with ConvertSoundWave(), approximations and failures in 'report'.
     *  False when no wave of the MetaSound could be converted.
     */
    static bool ConvertMetaSound( const CUnrealObjectPathResolver& resolver   ,
                                  CUnrealPackage& package                     ,
                                  UInt32 exportIndex                          ,
                                  CIUnrealOodleProvider* provider             ,
                                  const CORE::CString& folder                 ,
                                  ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                  ASSETCONVERTER::CConversionReport& report   );

    /**
     *  FSoundAttenuationSettings (the struct "Attenuation" of a SoundAttenuation asset, or the "AttenuationOverrides"
     *  of a sound or a node) as the attenuation of an audio effect, in the units of the source (centimetres):
     *  - the distance model over DistanceAlgorithm: Linear exactly, NaturalSound exactly in decibels (with its
     *    FalloffMode), Logarithmic, Inverse, LogReverse and Custom (CustomAttenuationCurve) as a curve of
     *    CurveSamples points in decibels; silent past the falloff, as the source culls the sound there;
     *  - AttenuationShape with AttenuationShapeExtents (the axes of the source, forward x, right y, up z) and ConeOffset;
     *  - bAttenuate, bSpatialize, NonSpatializedRadiusStart/End (OmniRadius), StereoSpread, the low pass over
     *    distance, listener focus, occlusion, the reverb send and priority attenuation with their ranges.
     *  'notes' receive the settings that have no counterpart (a high pass over distance, submix sends, ...).
     */
    static void ReadAttenuation( const CORE::CDataNode& settings, AUDIO::SAudioFxAttenuation& out, CORE::CString::StringVector& notes );

    /** The property tree of an asset of class 'className' (SoundAttenuation, SoundConcurrency, ...) by object path; false when it is not in the pack or cannot be read */
    static bool ReadAssetProperties( const CUnrealObjectPathResolver& resolver, const CORE::CString& objectPath, const CORE::CString& className, CORE::CDataNode& properties );

    /** Points of the decibel curve of a distance model that is not linear */
    static const UInt32 CurveSamples = 32;

    /**
     *  The settings of a USoundBase (a SoundWave or a SoundCue) that apply to its whole effect: the attenuation
     *  (bOverrideAttenuation with AttenuationOverrides, else the AttenuationSettings asset; 'spatial' with it), the
     *  sound class (SoundClassObject: Volume and Pitch of the class and its parents multiplied into the effect, the
     *  name of the class as the category), the concurrency (bOverrideConcurrency with ConcurrencyOverrides, else every
     *  SoundConcurrency of ConcurrencySet or SoundConcurrencySettings: each is a group of the effect named by its
     *  object path) and the priority (Priority, times 100). The assets come from 'services'.
     */
    static void ReadSoundBase( const CORE::CDataNode& sound                 ,
                               CIUnrealSoundCueServices& services           ,
                               AUDIO::CAudioFxDefinition& out               ,
                               CORE::CString::StringVector& notes           ,
                               CORE::CString::StringVector& problems        );

    /** FSoundConcurrencySettings as a group: MaxCount, ResolutionRule, VolumeScale, RetriggerTime, bLimitToOwner (per owner); the id is left as it is */
    static void ReadConcurrencyGroup( const CORE::CDataNode& settings, AUDIO::SAudioFxConcurrencyGroup& group, CORE::CString::StringVector& notes );

    /** FSoundConcurrencySettings as the one group of the effect */
    static void ReadConcurrency( const CORE::CDataNode& settings, AUDIO::CAudioFxDefinition& out, CORE::CString::StringVector& notes );

    /** The groups of the effect: one group that is not per owner stays in the single members of the effect, anything else is the list */
    static void SetConcurrencyGroups( AUDIO::CAudioFxDefinition& out, const AUDIO::CAudioFxDefinition::TConcurrencyGroupVector& groups );

    /**
     *  The keys of an FRichCurve (a node with "Keys": interpMode, time, value, arriveTangent, leaveTangent) as a curve:
     *  cubic keys with their tangents, linear segments as straight lines, constant keys as steps. No keys: the
     *  "DefaultValue" as one key when it is there, else an empty curve.
     */
    static void ReadRichCurve( const CORE::CDataNode* curve, AUDIO::TAudioFxCurve& out );

    /**
     *  The audio effect of a sound an effect or a cue refers to by object path (a SoundCue, MetaSoundSource or SoundWave), converted
     *  and added to scene.audioEffects once per object path (CAssetAudioEffect::source; the name of the effect is the
     *  object name, made unique with a suffix). The index in
     *  'audioEffect', -1 when it could not be converted (a warning in 'report', or a skip for an unsupported form).
     */
    static bool AddToScene( const CUnrealObjectPathResolver& resolver   ,
                            const CORE::CString& soundObjectPath        ,
                            CIUnrealOodleProvider* provider             ,
                            const CORE::CString& folder                 ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   ,
                            Int32& audioEffect                          );
};

/*-------------------------------------------------------------------------*/

/** What the mapping of a sound asks of its surroundings: the converted waves and the assets the sound refers to */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CIUnrealSoundCueServices
{
    public:

    /** A converted SoundWave as a cue plays it */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SWave
    {
        public:

        CORE::CString clip;                         /**< the VFS path of the lossless audio file */
        Float32 volume;
        Float32 pitch;
        bool looping;

        SWave( void );
    };

    virtual ~CIUnrealSoundCueServices() {}

    /** The converted wave of an object path; false when it cannot be converted (the reason is the business of the implementation) */
    virtual bool GetWave( const CORE::CString& objectPath, SWave& wave ) = 0;

    /**
     *  The property tree of an asset of class 'className' (SoundAttenuation, SoundClass, SoundConcurrency) by object
     *  path; false when it cannot be read
     */
    virtual bool GetAsset( const CORE::CString& objectPath, const CORE::CString& className, CORE::CDataNode& properties ) = 0;
};

/**
 *  The mapping of the node graph of a cue onto an audio effect definition (see CUnrealSoundConverter for the rules),
 *  on property trees: no package is needed. The nodes are the property trees of the SoundNode exports, keyed by their
 *  package index (the value an object reference holds: the export index plus one) and marked with the attribute "class"
 *  (SoundNodeWavePlayer, ...). 'cue' is the property tree of the SoundCue (FirstNode, VolumeMultiplier, PitchMultiplier
 *  and the settings of CUnrealSoundConverter::ReadSoundBase()).
 *
 *  Each node of the cue is a node of the graph form: WavePlayer a clip (its looping and that of the wave), Random,
 *  Mixer, Concatenator (a sequence), Modulator, ModulatorContinuous, Looping, Delay, Enveloper, Oscillator, Branch,
 *  Switch, ParamCrossFade, DistanceCrossFade, Attenuation, Doppler and QualityLevel the node of that kind; the
 *  parameters they read are declared. A node of another class plays its first child, with a note.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSoundCueGraph
{
    public:

    typedef GUCEF::map< Int32, CORE::CDataNode > TNodeMap;

    /**
     *  Fills 'out': the nodes, the parameters and the settings of the whole effect. 'notes' receive the approximations,
     *  'problems' the nodes and waves that could not be taken. False when no wave of the graph is taken.
     */
    static bool Map( const CORE::CDataNode& cue                 ,
                     const TNodeMap& nodes                      ,
                     CIUnrealSoundCueServices& services         ,
                     AUDIO::CAudioFxDefinition& out             ,
                     CORE::CString::StringVector& notes         ,
                     CORE::CString::StringVector& problems      );

    /**
     *  Fills 'out' from the property tree of a MetaSoundSource ('source': RootMetasoundDocument, Volume, Pitch and the
     *  settings of CUnrealSoundConverter::ReadSoundBase()). The graph is read from the audio output back:
     *  - a Wave Player is a clip (Loop: forever) with its Pitch Shift in semitones, under a continuous modulator with a
     *    semitone pitch map when a parameter drives it;
     *  - a Crossfade (namespace Crossfade) is a parameter crossfade, each input k at full volume where the crossfade
     *    value is k and silent at k-1 and k+1 (the thresholds through the inverse of the map of the value); with a
     *    constant value a mixer;
     *  - an Audio Mixer (namespace AudioMixer) a mixer with its gains, a Limiter a fixed gain of its input and output gain;
     *  - a float input is a literal (of the node, else the default of its class), a graph input (a parameter of the
     *    effect with the default of the graph) or a MapRange of one (a parameter map).
     *  Other nodes pass their first audio input on, with a note; so do the limiting of a limiter, a single channel of a
     *  stereo wave player and the linear crossfade gains.
     */
    static bool MapMetaSound( const CORE::CDataNode& source             ,
                              CIUnrealSoundCueServices& services         ,
                              AUDIO::CAudioFxDefinition& out             ,
                              CORE::CString::StringVector& notes         ,
                              CORE::CString::StringVector& problems      );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

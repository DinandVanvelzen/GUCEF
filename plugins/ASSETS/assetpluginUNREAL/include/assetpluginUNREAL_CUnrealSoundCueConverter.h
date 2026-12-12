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

/**
 *  Makes audio effects of the sounds of Unreal: a SoundWave becomes a lossless audio file in the intermediate store
 *  (FLAC, else the WAV file as it is when no FLAC codec is registered) and an audio effect with that one variation; a
 *  SoundCue becomes an audio effect with the variations, ranges, looping and attenuation of its node graph, its
 *  waves converted as for a SoundWave; a SoundAttenuation asset (or the override in a cue or a wave) becomes the
 *  attenuation. Distances stay in centimetres: the normalisation of the scene scales them (CAudioFxDefinition::ScaleDistances).
 *
 *  The node graph of a cue, from FirstNode down the ChildNodes:
 *  - SoundNodeWavePlayer: a variation (its SoundWave); bLooping makes the effect loop.
 *  - SoundNodeRandom: the children are variations with the Weights of the node.
 *  - SoundNodeModulator: PitchMin/PitchMax and VolumeMin/VolumeMax multiply the ranges.
 *  - SoundNodeLooping: loopCount 0 (bLoopIndefinitely) or LoopCount.
 *  - SoundNodeDelay: DelayMin/DelayMax, the mean as the delay.
 *  - SoundNodeMixer: AUDIOFXPLAYMODE_ALL with the InputVolume per child as the variation volume.
 *  - SoundNodeConcatenator: AUDIOFXPLAYMODE_SEQUENCE.
 *  - SoundNodeAttenuation: its attenuation settings (asset or override).
 *  Other nodes (branches, switches, envelopes, distance cross-fades, ...) are passed through to their first child and
 *  reported as approximations. The VolumeMultiplier and PitchMultiplier of the cue multiply the ranges.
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
     *  VFS path written), the looping, volume and pitch of the wave, and its attenuation settings when it has them and
     *  'resolver' finds them. 'unsupported' tells that the sound is in a form this reader does not take (cooked, not in
     *  the package); 'providerMissing' that it needs Oodle.
     */
    static bool ConvertSoundWave( const CUnrealObjectPathResolver* resolver   ,
                                  CUnrealPackage& package                     ,
                                  UInt32 exportIndex                          ,
                                  CIUnrealOodleProvider* provider             ,
                                  const CORE::CString& folder                 ,
                                  ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                  CORE::CString& error                        ,
                                  bool& unsupported                           ,
                                  bool& providerMissing                       );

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
     *  The attenuation of FSoundAttenuationSettings (the struct "Attenuation" of a SoundAttenuation asset, or the
     *  "AttenuationOverrides" of a cue, wave or node): DistanceAlgorithm (ATTENUATION_Linear, _Logarithmic, _Inverse,
     *  _NaturalSound, _Custom), AttenuationShapeExtents (the inner radius, X of the vector), FalloffDistance (the
     *  outer radius is inner + falloff), dBAttenuationAtMax. False when 'settings' has no bAttenuate or it is off
     *  ('attenuates' false: the sound is not spatial).
     */
    static bool ReadAttenuation( const CORE::CDataNode& settings, AUDIO::CAudioAttenuation& out, bool& attenuates );

    /**
     *  The audio effect of a sound an effect or a cue refers to by object path (a SoundCue or a SoundWave), converted
     *  and added to scene.audioEffects once per object path (the name of the effect is the object name). The index in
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

/** What the walk of a sound cue graph asks of its surroundings: the converted sounds and the attenuation assets */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CIUnrealSoundCueServices
{
    public:

    /** A converted SoundWave as the walk uses it */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SWave
    {
        CORE::CString clip;                         /**< the VFS path of the lossless audio file */
        Float32 volume;
        Float32 pitch;
        bool looping;
        bool spatial;                               /**< the wave has attenuation settings of its own */
        AUDIO::CAudioAttenuation attenuation;

        SWave( void );
    };

    virtual ~CIUnrealSoundCueServices() {}

    /** The converted wave of an object path; false when it cannot be converted (the reason is the business of the implementation) */
    virtual bool GetWave( const CORE::CString& objectPath, SWave& wave ) = 0;

    /** The attenuation of a SoundAttenuation asset by object path; false when it cannot be read */
    virtual bool GetAttenuation( const CORE::CString& objectPath, AUDIO::CAudioAttenuation& out, bool& attenuates ) = 0;
};

/**
 *  The mapping of the node graph of a cue onto an audio effect definition (see CUnrealSoundConverter for the rules),
 *  on property trees: no package is needed. The nodes are the property trees of the SoundNode exports, keyed by their
 *  package index (the value an object reference holds: the export index plus one) and marked with the attribute "class"
 *  (SoundNodeWavePlayer, ...). 'cue' is the property tree of the SoundCue (FirstNode, VolumeMultiplier, PitchMultiplier,
 *  bOverrideAttenuation, AttenuationOverrides, bOverrideConcurrency, ConcurrencyOverrides).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSoundCueGraph
{
    public:

    typedef GUCEF::map< Int32, CORE::CDataNode > TNodeMap;

    /**
     *  Fills 'out' (variations, play mode, ranges, delay, looping, attenuation, concurrency). 'notes' receive the approximations,
     *  'problems' the nodes and waves that could not be taken. False when no wave of the graph is taken.
     */
    static bool Map( const CORE::CDataNode& cue                 ,
                     const TNodeMap& nodes                      ,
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

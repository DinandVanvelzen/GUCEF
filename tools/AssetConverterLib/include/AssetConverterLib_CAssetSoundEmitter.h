/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#define ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An audio effect of the scene: what a Unreal SoundCue or a Unity AudioSource with its clips is, with the clips as VFS
 *  paths of the audio files the import wrote (".flac" in the intermediate store). The special members are out of line
 *  so that the modules that use the scene without its audio do not link gucefAUDIO.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetAudioEffect
{
    public:

    typedef GUCEF::vector< CAssetAudioEffect > TAudioEffectVector;

    CORE::CString name;                         /**< unique within the scene; the cooked ".gupafx" is named after it */
    CORE::CString source;                       /**< what the source calls the sound (an object path, a file): one audio effect per source */
    AUDIO::CAudioFxDefinition definition;       /**< its id is set by the cooker */

    CAssetAudioEffect( void );
    CAssetAudioEffect( const CAssetAudioEffect& src );
    ~CAssetAudioEffect();
    CAssetAudioEffect& operator=( const CAssetAudioEffect& src );

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------*/

/** When a sound emitter plays its audio effect */
enum ESoundEmitterTrigger
{
    SOUNDEMITTERTRIGGER_START = 0,              /**< once, 'startTime' after the effect starts */
    SOUNDEMITTERTRIGGER_PER_PARTICLE,           /**< at each birth of a particle of 'particleSystem', where the particle is born */
    SOUNDEMITTERTRIGGER_PERSISTENT              /**< for each live particle of 'particleSystem': follows it, stops at its death */
};
typedef enum ESoundEmitterTrigger TSoundEmitterTrigger;

/*-------------------------------------------------------------------------*/

/**
 *  A sound an effect plays: an audio effect of the scene (CAssetScene::audioEffects), at a node or with the particles of
 *  a particle system, from a time on. The counterpart of a Niagara emitter with the PlayAudio or PlayPersistentAudio
 *  module, of a Unity AudioSource on a particle system. The cooker makes a special effect (".gupsfx") of the visual
 *  effect of the asset and its sound emitters.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSoundEmitter
{
    public:

    typedef GUCEF::vector< CAssetSoundEmitter > TSoundEmitterVector;

    CORE::CString name;                         /**< unique within the scene (the emitter of the source) */
    Int32 node;                                 /**< where the sound is; -1: the root of the asset */
    Int32 particleSystem;                       /**< index into CAssetScene::particleSystems: the sound is where that system
                                                     (START) or its particles are; -1: at 'node' (START only) */
    UInt32 audioEffect;                         /**< index into CAssetScene::audioEffects */
    TSoundEmitterTrigger trigger;
    Float32 startTime;                          /**< seconds after the effect starts */
    Float32 clipStart;                          /**< seconds into the audio effect each sound starts at */
    UInt32 maxPlaysPerUpdate;                   /**< PER_PARTICLE: sounds started per update (frame, tick) at most; 0: no limit */
    Float32 volume;                             /**< multiplies the volume of the audio effect */
    Float32 pitch;                              /**< multiplies the pitch of the audio effect */
    bool follow;                                /**< the sound moves with the node; false: it stays where it started */
    AUDIO::TAudioFxCurve volumeOverAge;         /**< PERSISTENT: volume factor over the normalised age of the particle; no keys: 1 */
    AUDIO::TAudioFxCurve pitchOverAge;          /**< PERSISTENT: pitch factor over the normalised age of the particle; no keys: 1 */
    AUDIO::TAudioFxCurve volumeOverTime;        /**< volume factor over the age of the effect in seconds (not wrapped by loops):
                                                     PERSISTENT every update, START and PER_PARTICLE when the sound starts; no keys: 1 */
    AUDIO::TAudioFxCurve pitchOverTime;         /**< pitch factor, as volumeOverTime */
    AUDIO::TAudioFxCurve volumeAfterStop;       /**< volume factor over the seconds since the effect was stopped; the sounds end
                                                     at the last key; no keys: the sounds stop with the effect */
    bool overrideAttenuation;                   /**< 'attenuation' replaces the one of the audio effect */
    AUDIO::SAudioFxAttenuation attenuation;     /**< in the units of the scene: the normaliser scales its distances */
    bool overrideConcurrency;                   /**< maxInstances and resolution replace the ones of the audio effect */
    UInt32 maxInstances;                        /**< 0: no limit */
    AUDIO::TAudioFxResolution resolution;

    CAssetSoundEmitter( void );

    /** The name of the trigger in the sidecar: "start", "perParticle", "persistent" */
    static const char* TriggerToString( TSoundEmitterTrigger trigger );
    static bool StringToTrigger( const CORE::CString& str, TSoundEmitterTrigger& trigger );

    /** Writes the attributes and the children "volumeOverAge", "pitchOverAge", "volumeOverTime", "pitchOverTime", "volumeAfterStop" and "attenuation" (the last only when overridden) */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; "perParticle": true without a "trigger" reads as SOUNDEMITTERTRIGGER_PER_PARTICLE */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H ? */

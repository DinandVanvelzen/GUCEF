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

#ifndef GUCEF_AUDIO_CAUDIOATTENUATION_H
#include "gucefAUDIO_CAudioAttenuation.h"
#define GUCEF_AUDIO_CAUDIOATTENUATION_H
#endif /* GUCEF_AUDIO_CAUDIOATTENUATION_H ? */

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

/** How the variations of an audio effect play */
enum EAudioFxPlayMode
{
    AUDIOFXPLAYMODE_RANDOM = 0  ,   /**< one variation, picked by weight with the seed of the play */
    AUDIOFXPLAYMODE_SEQUENCE    ,   /**< all variations, one after the other, in order */
    AUDIOFXPLAYMODE_ALL         ,   /**< all variations at once, mixed */

    AUDIOFXPLAYMODE_COUNT
};
typedef enum EAudioFxPlayMode TAudioFxPlayMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One sound an audio effect can play */
struct GUCEF_AUDIO_PUBLIC_CPP SAudioFxVariation
{
    CString clip;                               /**< the audio file, relative to the folder of the definition file
                                                     (a ".gupafx" next to its ".ogg" files names them by file name) */
    Float32 weight;                             /**< the relative chance in AUDIOFXPLAYMODE_RANDOM; > 0 */
    Float32 volume;                             /**< linear gain of this variation */
    Float32 pitch;                              /**< playback rate factor of this variation */

    SAudioFxVariation( void );
};

/**
 *  An audio effect: what plays when a game event wants "a sound": a set of variations, how they are picked, the
 *  random ranges of volume and pitch, looping, and how the loudness falls with distance. It is the counterpart of an
 *  Unreal SoundCue or a Unity AudioSource with its clips. Authored as data, in the stand-alone DataNode form
 *  ".gupafx" (JSON, "format": "gupafx"), and played by CAudioFxPlayer.
 *
 *  Distances are in world units: metres for the converted assets.
 */
class GUCEF_AUDIO_PUBLIC_CPP CAudioFxDefinition : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< SAudioFxVariation > TVariationVector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;        /**< "gupafx" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupafx" */

    CString id;
    TAudioFxPlayMode playMode;
    TVariationVector variations;
    Float32 volumeMin;                          /**< linear gain, picked per play in volumeMin .. volumeMax */
    Float32 volumeMax;
    Float32 pitchMin;                           /**< playback rate factor, picked per play in pitchMin .. pitchMax */
    Float32 pitchMax;
    Float32 delay;                              /**< seconds from the play to the first sound */
    UInt32 loopCount;                           /**< times the sound (or the sequence) plays; 0: until stopped */
    UInt32 maxInstances;                        /**< plays of this effect at once; 0: no limit */
    bool stealOldest;                           /**< at the limit: stop the oldest play (true) or refuse the new one */
    bool spatial;                               /**< true: placed in the world, with the attenuation; false: 2D (UI) */
    CAudioAttenuation attenuation;              /**< distance model of spatial plays */
    Int32 priority;                             /**< higher wins when voices run short */
    CString category;                           /**< the bus or mixing group, such as "sfx", "ui", "ambient" */

    CAudioFxDefinition( void );
    CAudioFxDefinition( const CAudioFxDefinition& src );
    virtual ~CAudioFxDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CAudioFxDefinition& operator=( const CAudioFxDefinition& src );

    /** A non-empty id, at least one variation, clips named, weights > 0, min <= max, attenuation distances min <= max */
    bool Validate( CString& problem ) const;

    /**
     *  Picks the variation of AUDIOFXPLAYMODE_RANDOM for a seed: the same seed gives the same variation, so a seek
     *  (play with a start age) and a replay pick what the first play picked. -1 without variations.
     */
    Int32 PickVariation( UInt32 seed ) const;

    /** The volume and the pitch of a play for a seed, within their ranges; the same seed gives the same values */
    void PickVolumeAndPitch( UInt32 seed, Float32& volume, Float32& pitch ) const;

    /** Multiplies the attenuation distances by 'factor' (centimetres to metres: 0.01) */
    void ScaleDistances( Float32 factor );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* PlayModeToString( TAudioFxPlayMode mode );
    static bool StringToPlayMode( const CString& str, TAudioFxPlayMode& mode );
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

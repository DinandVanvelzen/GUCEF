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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H
#include "pluginglueOGRE_CEffectDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a part of a special effect plays */
enum ESpecialEffectPartKind
{
    SPECIALEFFECTPART_VFX = 0   ,   /**< a visual effect (.gupvfx) on the effect player */
    SPECIALEFFECTPART_AFX       ,   /**< an audio effect (.gupafx) on the audio effect player */

    SPECIALEFFECTPART_COUNT
};
typedef enum ESpecialEffectPartKind TSpecialEffectPartKind;

/** When an audio part plays */
enum ESpecialEffectTrigger
{
    SPECIALEFFECTTRIGGER_START = 0      ,   /**< once, at the start time of the part */
    SPECIALEFFECTTRIGGER_PER_PARTICLE   ,   /**< once for every particle born in the layer, where it was born */
    SPECIALEFFECTTRIGGER_PERSISTENT     ,   /**< one sound per live particle of the layer, which follows it and stops when it dies */

    SPECIALEFFECTTRIGGER_COUNT
};
typedef enum ESpecialEffectTrigger TSpecialEffectTrigger;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One part of a special effect: a visual or an audio effect, when it starts and where it is */
struct GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SSpecialEffectPart
{
    CORE::CString name;                         /**< unique within the special effect, for editors and logs */
    TSpecialEffectPartKind kind;
    CORE::CString effect;                       /**< the id of the visual or audio effect */
    Float32 startTime;                          /**< seconds after the special effect starts */
    TEffectAttach attach;                       /**< AFX: where the sound is; VFX: unused (its layers place themselves) */
    CORE::CString socket;                       /**< AFX with EFFECTATTACH_SOCKET; VFX: overrides the socket of its socket layers when set */
    MATH::TFloat32Vector3D offset;              /**< AFX: from the attach point, in the world axes */
    Float32 volume;                             /**< AFX: multiplies the volume of the audio effect */
    Float32 pitch;                              /**< AFX: multiplies the pitch of the audio effect */
    bool follow;                                /**< AFX: the sound moves with the target; false: it stays where it started */

    CORE::CString vfxPart;                      /**< AFX with a layer: the VFX part of that layer; empty: the first VFX part */
    CORE::CString layer;                        /**< AFX: a layer of the visual effect of vfxPart: the sound is where the layer is
                                                     (START) or where its particles are; empty: at the attach point (START only) */
    TSpecialEffectTrigger trigger;              /**< AFX */
    UInt32 maxPlaysPerUpdate;                   /**< AFX, PER_PARTICLE: sounds started per update at most, the oldest births first; 0: no limit */
    Float32 clipStart;                          /**< AFX: seconds into the audio effect each sound starts at */
    AUDIO::TAudioFxCurve volumeOverAge;         /**< AFX, PERSISTENT: volume factor over the normalised age of the particle
                                                     (0: born, 1: dies); no keys: 1 */
    AUDIO::TAudioFxCurve pitchOverAge;          /**< AFX, PERSISTENT: pitch factor, as volumeOverAge */
    AUDIO::TAudioFxCurve volumeOverTime;        /**< AFX: volume factor over the age of the play in seconds, its start age included and
                                                     not wrapped by loop passes; PERSISTENT every update, START and PER_PARTICLE when the
                                                     sound starts; no keys: 1; evaluated with the constant (clamp) wrap of the curve */
    AUDIO::TAudioFxCurve pitchOverTime;         /**< AFX: pitch factor, as volumeOverTime */
    AUDIO::TAudioFxCurve volumeAfterStop;       /**< AFX: volume factor over the seconds since the play was stopped (Stop() without
                                                     'immediate', or the natural end of a play with a duration); the sounds of the part
                                                     keep playing until the last key; no keys: they stop with the play */
    bool overrideAttenuation;                   /**< AFX: 'attenuation' replaces the one of the audio effect */
    AUDIO::SAudioFxAttenuation attenuation;
    bool overrideConcurrency;                   /**< AFX: maxInstances and resolution replace the ones of the audio effect */
    UInt32 maxInstances;                        /**< 0: no limit */
    AUDIO::TAudioFxResolution resolution;

    SSpecialEffectPart( void );
};

/**
 *  A special effect: visual and audio effects played together, each part at its own time and place. A spell cast is
 *  one: a charge-up glow on the hand with its hum, then the burst with its bang. The parts refer to the visual effects
 *  (".gupvfx") and the audio effects (".gupafx") by id, so neither is copied. Authored as data, in the stand-alone
 *  DataNode form ".gupsfx" (JSON, "format": "gupsfx"), and played by CSpecialEffectPlayer. Version 3 adds the curves
 *  volumeOverTime, pitchOverTime and volumeAfterStop to the audio parts; versions 1 and 2 read with those curves empty.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CSpecialEffectDefinition : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< SSpecialEffectPart > TPartVector;

    static const char* const FormatName;        /**< "gupsfx" */
    static const UInt32 FormatVersion = 3;
    static const char* const FileExtension;     /**< "gupsfx" */

    CORE::CString id;
    Float32 duration;                           /**< seconds; <= 0: until the last part ends (or until stopped when one loops) */
    bool looping;                               /**< restarts every part after duration; needs duration > 0 */
    UInt32 loopCount;                           /**< looping: times the effect plays in all; 0: until stopped */
    TPartVector parts;

    CSpecialEffectDefinition( void );
    CSpecialEffectDefinition( const CSpecialEffectDefinition& src );
    virtual ~CSpecialEffectDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CSpecialEffectDefinition& operator=( const CSpecialEffectDefinition& src );

    const SSpecialEffectPart* FindPart( const CORE::CString& name ) const;

    /**
     *  A non-empty id, at least one part, unique part names, effect ids set, start times >= 0, looping with a duration,
     *  particle triggers with a layer, VFX parts that exist, valid overrides
     */
    bool Validate( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* PartKindToString( TSpecialEffectPartKind kind );
    static bool StringToPartKind( const CORE::CString& str, TSpecialEffectPartKind& kind );
    static const char* TriggerToString( TSpecialEffectTrigger trigger );
    static bool StringToTrigger( const CORE::CString& str, TSpecialEffectTrigger& trigger );

    /** The VFX part an AFX part with a layer belongs to: its vfxPart, else the first VFX part; NULL when there is none */
    const SSpecialEffectPart* FindLayerPart( const SSpecialEffectPart& part ) const;
};

/** A shared, immutable special effect definition */
typedef CORE::CTSharedPtr< const CSpecialEffectDefinition, MT::CMutex > TSpecialEffectDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H ? */

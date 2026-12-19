/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#define GUCEF_SFX_CEFFECTDEFINITION_H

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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTLINEARCOLOUR_H
#include "gucefMATH_CTLinearColour.h"
#define GUCEF_MATH_CTLINEARCOLOUR_H
#endif /* GUCEF_MATH_CTLINEARCOLOUR_H ? */

#ifndef GUCEF_MATH_CTPIECEWISELINEARCURVE_H
#include "gucefMATH_CTPiecewiseLinearCurve.h"
#define GUCEF_MATH_CTPIECEWISELINEARCURVE_H
#endif /* GUCEF_MATH_CTPIECEWISELINEARCURVE_H ? */

#ifndef GUCEF_SFX_CGASDEFINITION_H
#include "gucefSFX_CGasDefinition.h"
#define GUCEF_SFX_CGASDEFINITION_H
#endif /* GUCEF_SFX_CGASDEFINITION_H ? */

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a layer of an effect draws */
enum EEffectLayerKind
{
    EFFECTLAYERKIND_PARTICLE = 0    ,   /**< a particle system from a named template */
    EFFECTLAYERKIND_BEAM            ,   /**< a jittering BillboardChain from the attach point to one or more targets */
    EFFECTLAYERKIND_TRAIL           ,   /**< a RibbonTrail following the attach point */
    EFFECTLAYERKIND_GROUNDDECAL     ,   /**< a flat quad on the ground: rings, fields, area markers */
    EFFECTLAYERKIND_ICON            ,   /**< a camera facing billboard from an atlas, with an optional stack count */
    EFFECTLAYERKIND_TINT            ,   /**< colours the target's own entity: tint, rim, flash, dissolve */
    EFFECTLAYERKIND_MESHSHELL       ,   /**< a mesh around the target: a block, a bubble, a cage */
    EFFECTLAYERKIND_LIGHT           ,   /**< a point light with optional flicker */
    EFFECTLAYERKIND_GAS             ,   /**< a simulated gas volume (smoke, fire) drawn by ray marching */

    EFFECTLAYERKIND_COUNT
};
typedef enum EEffectLayerKind TEffectLayerKind;

/** Where a layer is placed */
enum EEffectAttach
{
    EFFECTATTACH_SOCKET = 0     ,   /**< on a socket of the target (its base node when the socket is empty or unknown), following it */
    EFFECTATTACH_GROUND         ,   /**< on the ground point of the target, following it in the ground plane */
    EFFECTATTACH_WORLD          ,   /**< where the target was when the effect started; does not follow */

    EFFECTATTACH_COUNT
};
typedef enum EEffectAttach TEffectAttach;

/**
 *  Which way a layer points: the frame its offset is in and its rotation is applied to. Particle emitters, meshes and
 *  icons point along the axes of that frame; an effect authored "up" emits along +Y of it.
 */
enum EEffectOrient
{
    EFFECTORIENT_ATTACH = 0     ,   /**< the attach point's: the socket (bone and socket rotation), the yaw of the target
                                         for ground layers, the orientation at the start for world layers */
    EFFECTORIENT_WORLD          ,   /**< the world axes: up stays up however the socket turns (a bolt that points to the sky) */
    EFFECTORIENT_FACING         ,   /**< the heading (yaw) of the target: its front, whatever the pose of the socket */
    EFFECTORIENT_AIM            ,   /**< -Z toward the aim point of the play, else the first beam target, with +Y as
                                         close to world up as it gets; the attach point's when there is neither */

    EFFECTORIENT_COUNT
};
typedef enum EEffectOrient TEffectOrient;

/** A response curve over normalized layer time [0, 1]; an empty curve means a constant 1 */
typedef MATH::CTPiecewiseLinearCurve< Float32, 8 > TEffectCurve;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One layer of an effect. The common members apply to every kind; the kind members only to their kind and are kept
 *  (and serialized) only when they differ from their defaults.
 *  A struct, not a class: a plain record of data with public members and no invariants, which editors change field by
 *  field and the definition serializes as a whole.
 */
struct GUCEF_SFX_PUBLIC_CPP SEffectLayer
{
    CORE::CString name;                         /**< unique within the effect, for editors and logs */
    TEffectLayerKind kind;
    TEffectAttach attach;
    CORE::CString socket;                       /**< for EFFECTATTACH_SOCKET; may be overridden per play */
    TEffectOrient orient;                       /**< the frame of the offset and the rotation */
    MATH::TFloat32Vector3D offset;              /**< in the orient frame, before the rotation */
    MATH::TFloat32Vector3D rotation;            /**< degrees about X, Y and Z of the orient frame, applied as Y (yaw),
                                                     then X (pitch), then Z (roll) */
    bool worldSpace;                            /**< particles and trails stay where they were emitted; after a seek
                                                     (play with a start age) their history is approximate: it is emitted
                                                     at the current attach point */
    Float32 startTime;                          /**< seconds after the effect starts */
    Float32 duration;                           /**< seconds; <= 0: until the effect ends */
    CORE::CString material;                     /**< beam, trail, decal, icon and shell material; tint: unused */
    MATH::TFloat32LinearColour colour;          /**< multiplies the material; tint: the tint colour; mesh shell: only its alpha is used */
    Float32 size;                               /**< beam and trail width, decal radius, icon size, shell and particle scale */
    bool scaleWithTarget;                       /**< size is in units of the target's bounding radius */
    TEffectCurve scaleCurve;                    /**< size factor over layer time */
    TEffectCurve alphaCurve;                    /**< alpha factor over layer time */

    // EFFECTLAYERKIND_PARTICLE
    CORE::CString particleTemplate;
    Float32 particlePrewarm;                    /**< seconds the system is advanced when the layer starts, as if it
                                                     had been emitting that long; 0: none */
    CORE::CString::StringVector meshes;         /**< the .mesh files that the particle template draws (a gucef_mesh renderer),
                                                     loaded with the layer's effect so that they are there when it plays */

    // EFFECTLAYERKIND_BEAM
    UInt32 beamSegments;                        /**< per hop */
    Float32 beamJitter;                         /**< sideways amplitude, in world units */
    Float32 beamJitterRate;                     /**< noise speed, in noise cells per second */
    UInt32 beamMaxHops;                         /**< chained beams: the targets it jumps to in order, at most this many */

    // EFFECTLAYERKIND_TRAIL
    Float32 trailLength;                        /**< world units */
    UInt32 trailElements;

    // EFFECTLAYERKIND_GROUNDDECAL
    bool decalUsePlayRadius;                    /**< the radius comes from the play parameters (the radius of the application) */
    CORE::CString fillMaterial;                 /**< area marker fill: a second, inner quad of this material whose radius is
                                                     fillCurve times the decal radius; empty: no fill quad */
    TEffectCurve fillCurve;                     /**< fill over layer time, 0..1 */

    // EFFECTLAYERKIND_ICON (all icons of one atlas material share one billboard set; the icons of a target form a
    // row above the socket, ordered by the effect priority)
    UInt32 iconCell;                            /**< cell index in the atlas of the material, row major */
    UInt32 iconColumns;
    UInt32 iconRows;
    bool iconShowStacks;                        /**< shows the stack count of the play parameters next to the icon */
    UInt32 iconDigitCell;                       /**< the atlas cell of the digit 0; 1..9 follow it */

    // EFFECTLAYERKIND_TINT (one tint per entity at a time: of the playing tint layers on a target the one with the
    // highest tintPriority wins, the latest on a tie; the entity's own materials come back when none is left)
    Float32 tintStrength;                       /**< 0..1, how far the target's colour moves to the tint colour */
    Float32 tintFlashRate;                      /**< pulses per second, on a phase shared by the whole player; 0: steady */
    Int32 tintPriority;
    TEffectCurve tintDissolveCurve;             /**< 0..1 dissolve over layer time (a fade out of the target); empty: none */

    // EFFECTLAYERKIND_MESHSHELL
    CORE::CString mesh;

    // EFFECTLAYERKIND_LIGHT
    Float32 lightRange;
    Float32 lightFlicker;                       /**< 0..1 of the intensity */
    Float32 lightFlickerRate;                   /**< noise cells per second */

    // EFFECTLAYERKIND_GAS
    CGasDefinition gas;

    SEffectLayer( void );

    /** The size at a normalized layer time, with the scale curve applied */
    Float32 GetSizeAt( Float32 normalizedTime ) const;

    /** The alpha factor at a normalized layer time */
    Float32 GetAlphaAt( Float32 normalizedTime ) const;
};

/**
 *  An effect: a list of layers with a lifetime and the information the player's budget and LOD use. Authored as
 *  data, in the stand-alone DataNode form ".gupvfx" (JSON), and played by CEffectPlayer.
 */
class GUCEF_SFX_PUBLIC_CPP CEffectDefinition : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< SEffectLayer > TLayerVector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;
    static const UInt32 FormatVersion = 2;   /**< what is written; versions 1 up to this one are read */
    static const char* const FileExtension;     /**< "gupvfx" */

    CORE::CString id;
    Float32 duration;                           /**< seconds; <= 0: plays until stopped */
    bool looping;                               /**< restarts after duration */
    Float32 fadeOutTime;                        /**< seconds a non-immediate stop takes: emitters off, alpha to 0 */
    Int32 priority;                             /**< higher wins when the budget is exceeded */
    bool neverEvict;                            /**< the budget never stops it (area markers the application relies on); it still counts */
    CORE::CString category;                     /**< budget category, such as "status", "area", "impact" */
    Float32 lodDistance;                        /**< beyond this camera distance only ICON and TINT layers play; <= 0: no LOD */
    Float32 cullDistance;                       /**< beyond this camera distance nothing plays; <= 0: never */
    TLayerVector layers;

    CEffectDefinition( void );
    CEffectDefinition( const CEffectDefinition& src );
    virtual ~CEffectDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CEffectDefinition& operator=( const CEffectDefinition& src );

    /** NULL when there is no layer of that name */
    const SEffectLayer* FindLayer( const CORE::CString& name ) const;

    /** A non-empty id, unique layer names, kind members that the kind needs (a template, a mesh), curves within capacity */
    bool Validate( CORE::CString& problem ) const;

    /**
     *  The time the layers of a non-looping effect play, plus its fade out; the duration for looping ones. Particles
     *  emitted near the end live on after it: their lifetimes are in the particle templates, which the renderer holds.
     */
    Float32 GetLength( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* LayerKindToString( TEffectLayerKind kind );
    static bool StringToLayerKind( const CORE::CString& str, TEffectLayerKind& kind );
    static const char* AttachToString( TEffectAttach attach );
    static bool StringToAttach( const CORE::CString& str, TEffectAttach& attach );
    static const char* OrientToString( TEffectOrient orient );
    static bool StringToOrient( const CORE::CString& str, TEffectOrient& orient );
};

/** A shared, immutable effect definition */
typedef CORE::CTSharedPtr< const CEffectDefinition, MT::CMutex > TEffectDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

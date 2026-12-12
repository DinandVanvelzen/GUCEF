/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_ETYPES_H
#define GUCEF_ANIMATION_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_ETYPES_H
#include "gucefMATH_ETypes.h"
#define GUCEF_MATH_ETYPES_H
#endif /* GUCEF_MATH_ETYPES_H ? */

#ifdef __cplusplus

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::UInt8 UInt8;
typedef MATH::Int8 Int8;
typedef MATH::UInt16 UInt16;
typedef MATH::Int16 Int16;
typedef MATH::UInt32 UInt32;
typedef MATH::Int32 Int32;
typedef MATH::UInt64 UInt64;
typedef MATH::Int64 Int64;
typedef MATH::Float32 Float32;
typedef MATH::Float64 Float64;

/*-------------------------------------------------------------------------*/

/** How a player treats time that passes the end of a clip */
enum EAnimationLoopMode
{
    ANIMATIONLOOPMODE_ONCE = 0      ,     /**< plays to the end and finishes */
    ANIMATIONLOOPMODE_LOOP          ,     /**< wraps around */
    ANIMATIONLOOPMODE_PINGPONG      ,     /**< alternates forward and backward */
    ANIMATIONLOOPMODE_CLAMPFOREVER  ,     /**< stays at the end without finishing */

    ANIMATIONLOOPMODE_COUNT               /**< the number of modes, not a mode */
};
typedef enum EAnimationLoopMode TAnimationLoopMode;

/** What happens with the root motion of a clip */
enum ERootMotionMode
{
    ROOTMOTIONMODE_IN_PLACE = 0     ,     /**< discarded */
    ROOTMOTIONMODE_EXTRACT          ,     /**< reported as a delta for the character controller */
    ROOTMOTIONMODE_APPLY_TO_ROOT    ,     /**< added back into the root bone */

    ROOTMOTIONMODE_COUNT                  /**< the number of modes, not a mode */
};
typedef enum ERootMotionMode TRootMotionMode;

/** How rotations are interpolated when poses are blended */
enum ERotationBlendMode
{
    ROTATIONBLENDMODE_NLERP = 0     ,     /**< normalised linear interpolation along the shorter arc: cheap, not constant speed */
    ROTATIONBLENDMODE_SLERP         ,     /**< spherical interpolation along the shorter arc: constant angular speed */

    ROTATIONBLENDMODE_COUNT               /**< the number of modes, not a mode */
};
typedef enum ERotationBlendMode TRotationBlendMode;

/*-------------------------------------------------------------------------*/

/** What a track of a clip animates on its target */
enum EAnimationTrackChannel
{
    ANIMATIONTRACKCHANNEL_ROTATION = 0  ,     /**< the local rotation of a bone or role */
    ANIMATIONTRACKCHANNEL_TRANSLATION   ,     /**< the local translation of a bone or role */
    ANIMATIONTRACKCHANNEL_SCALE         ,     /**< the local scale of a bone or role */
    ANIMATIONTRACKCHANNEL_SCALAR        ,     /**< a scalar curve (morph weight, IK weight, game value) */

    ANIMATIONTRACKCHANNEL_COUNT               /**< the number of channels, not a channel */
};
typedef enum EAnimationTrackChannel TAnimationTrackChannel;

/** How the keys of a track are stored and interpolated */
enum EAnimationTrackEncoding
{
    ANIMATIONTRACKENCODING_CONSTANT = 0 ,     /**< one value */
    ANIMATIONTRACKENCODING_UNIFORM      ,     /**< values at a fixed frame rate, starting at time 0 */
    ANIMATIONTRACKENCODING_KEYED_LINEAR ,     /**< keys with times, linear or shortest-arc between them */
    ANIMATIONTRACKENCODING_KEYED_STEP   ,     /**< keys with times, every value is held until the next key */
    ANIMATIONTRACKENCODING_KEYED_CUBIC  ,     /**< keys with times and tangents, cubic Hermite between them (glTF cubic spline) */

    ANIMATIONTRACKENCODING_COUNT              /**< the number of encodings, not an encoding */
};
typedef enum EAnimationTrackEncoding TAnimationTrackEncoding;

/** What the tracks of a clip target */
enum EAnimationClipSpace
{
    ANIMATIONCLIPSPACE_SKELETON = 0     ,     /**< bones by name */
    ANIMATIONCLIPSPACE_ROLE             ,     /**< roles of a rig profile */

    ANIMATIONCLIPSPACE_COUNT                  /**< the number of spaces, not a space */
};
typedef enum EAnimationClipSpace TAnimationClipSpace;

/** Whether the values of a clip are deltas and against what; the clip stores absolute values either way */
enum EAnimationAdditiveKind
{
    ANIMATIONADDITIVEKIND_NONE = 0          ,     /**< an ordinary clip */
    ANIMATIONADDITIVEKIND_REFERENCE_FRAME   ,     /**< deltas against one time of the clip itself */
    ANIMATIONADDITIVEKIND_REFERENCE_CLIP    ,     /**< deltas against another clip */

    ANIMATIONADDITIVEKIND_COUNT                   /**< the number of kinds, not a kind */
};
typedef enum EAnimationAdditiveKind TAnimationAdditiveKind;

/** What a role of a rig profile stands for */
enum ERoleKind
{
    ROLEKIND_BONE = 0                       ,     /**< one bone */
    ROLEKIND_CHAIN                          ,     /**< a sequence of bones whose number differs between rigs */
    ROLEKIND_DERIVED                        ,     /**< computed from other roles, for twist and helper bones */

    ROLEKIND_COUNT                                /**< the number of values, not a value */
};
typedef enum ERoleKind TRoleKind;

/** The side of the body a role or a bone belongs to; +X is the left of a character */
enum ERoleSide
{
    ROLESIDE_CENTER = 0                     ,     /**< on the middle plane, or no side */
    ROLESIDE_LEFT                           ,     /**< the left side */
    ROLESIDE_RIGHT                          ,     /**< the right side */

    ROLESIDE_COUNT                                /**< the number of values, not a value */
};
typedef enum ERoleSide TRoleSide;

/** What retargeting does with the translation of a role */
enum ERoleTranslationPolicy
{
    ROLETRANSLATION_NONE = 0                ,     /**< the target keeps its reference translation */
    ROLETRANSLATION_SCALED                  ,     /**< the source translation scaled by the height ratio */
    ROLETRANSLATION_ABSOLUTE                ,     /**< the source translation as it is */

    ROLETRANSLATION_COUNT                         /**< the number of values, not a value */
};
typedef enum ERoleTranslationPolicy TRoleTranslationPolicy;

/** How the translation of a bone of an animation is applied to a skeleton with another reference pose */
enum ETranslationRetargetMode
{
    TRANSLATIONRETARGET_ANIMATION = 0       ,     /**< the translation of the animation as it is */
    TRANSLATIONRETARGET_SKELETON            ,     /**< the translation of the reference pose of the target skeleton */
    TRANSLATIONRETARGET_ANIMATIONSCALED     ,     /**< the animation translation scaled by the ratio of the reference translation lengths */
    TRANSLATIONRETARGET_ANIMATIONRELATIVE   ,     /**< the animation translation plus the difference of the reference translations */
    TRANSLATIONRETARGET_ORIENTANDSCALE      ,     /**< the animation translation turned by the difference of the reference directions and scaled by their length ratio */

    TRANSLATIONRETARGET_COUNT                     /**< the number of values, not a value */
};
typedef enum ETranslationRetargetMode TTranslationRetargetMode;

/** The local transform of target bones that no role is mapped to */
enum EUnmappedBoneMode
{
    UNMAPPEDBONEMODE_REFERENCE = 0          ,     /**< the reference local, bind local with the reference correction */
    UNMAPPEDBONEMODE_BIND                   ,     /**< the bind local */

    UNMAPPEDBONEMODE_COUNT                        /**< the number of values, not a value */
};
typedef enum EUnmappedBoneMode TUnmappedBoneMode;

/** What decided the side of a bone name */
enum EBoneSideSource
{
    BONESIDESOURCE_NONE = 0                 ,     /**< the name states no side */
    BONESIDESOURCE_WORD                     ,     /**< the word left, right or center */
    BONESIDESOURCE_PREFIX                   ,     /**< a single letter at the start */
    BONESIDESOURCE_SUFFIX                   ,     /**< a single letter at the end */
    BONESIDESOURCE_INHERITED                ,     /**< taken over from an ancestor bone */
    BONESIDESOURCE_CONFLICT                 ,     /**< the name states both sides, neither is taken */

    BONESIDESOURCE_COUNT                          /**< the number of values, not a value */
};
typedef enum EBoneSideSource TBoneSideSource;

/** Why the auto mapper gave a role to a bone, or why it lowered its confidence */
enum EMappingConfidenceReason
{
    MAPPINGREASON_ALIAS = 0                 ,     /**< the name is an alias of the role, or the role id itself */
    MAPPINGREASON_SYNONYM                   ,     /**< the words of the name mean the role */
    MAPPINGREASON_TOPOLOGY                  ,     /**< the place in the hierarchy */
    MAPPINGREASON_SYMMETRY                  ,     /**< the counterpart of a bone on the other side */
    MAPPINGREASON_GEOMETRY                  ,     /**< the position or direction of the bone */
    MAPPINGREASON_IMPORTER_HINT             ,     /**< the role hint of the skeleton */
    MAPPINGREASON_SIDE_CONFLICT             ,     /**< two pieces of evidence disagree about the side */
    MAPPINGREASON_AMBIGUOUS                 ,     /**< another bone or role fits as well */

    MAPPINGREASON_COUNT                           /**< the number of values, not a value */
};
typedef enum EMappingConfidenceReason TMappingConfidenceReason;

/** The kinds of definitions that codecs read and write */
enum EAnimationDefinitionKind
{
    ANIMATIONDEFINITIONKIND_SKELETON = 0    ,     /**< CSkeletonDefinition */
    ANIMATIONDEFINITIONKIND_CLIP            ,     /**< CAnimationClip */
    ANIMATIONDEFINITIONKIND_RIGPROFILE      ,     /**< CRigProfile */
    ANIMATIONDEFINITIONKIND_RIGMAPPING      ,     /**< CRigMapping */
    ANIMATIONDEFINITIONKIND_GRAPH           ,     /**< CAnimationGraphDefinition */

    ANIMATIONDEFINITIONKIND_COUNT                 /**< the number of kinds, not a kind */
};
typedef enum EAnimationDefinitionKind TAnimationDefinitionKind;

/** How a layer of a layer stack combines with the pose below it */
enum EAnimationLayerMode
{
    ANIMATIONLAYERMODE_OVERRIDE = 0         ,     /**< blends towards the layer pose by the layer weight */
    ANIMATIONLAYERMODE_ADDITIVE             ,     /**< adds the layer pose, a delta pose, scaled by the layer weight */

    ANIMATIONLAYERMODE_COUNT                      /**< the number of modes, not a mode */
};
typedef enum EAnimationLayerMode TAnimationLayerMode;

/** How a 2D blend space turns a position into sample weights */
enum EBlendSpace2DMode
{
    BLENDSPACE2DMODE_TRIANGULATED = 0       ,     /**< barycentric in the triangle of a Delaunay triangulation of the samples */
    BLENDSPACE2DMODE_DIRECTIONAL            ,     /**< gradient band interpolation in polar space, for samples on rings */

    BLENDSPACE2DMODE_COUNT                        /**< the number of modes, not a mode */
};
typedef enum EBlendSpace2DMode TBlendSpace2DMode;

/** The type of a parameter of an animation graph */
enum EAnimationParameterType
{
    ANIMATIONPARAMETERTYPE_FLOAT = 0        ,     /**< one Float32 */
    ANIMATIONPARAMETERTYPE_INT              ,     /**< one Int32 */
    ANIMATIONPARAMETERTYPE_BOOL             ,     /**< true or false */
    ANIMATIONPARAMETERTYPE_TRIGGER          ,     /**< set by the game, cleared when consumed or at the end of an update */
    ANIMATIONPARAMETERTYPE_VECTOR2          ,     /**< two Float32, components x and y */
    ANIMATIONPARAMETERTYPE_VECTOR3          ,     /**< three Float32, components x, y and z */

    ANIMATIONPARAMETERTYPE_COUNT                  /**< the number of types, not a type */
};
typedef enum EAnimationParameterType TAnimationParameterType;

/** The comparison of a condition on a parameter */
enum EAnimationComparison
{
    ANIMATIONCOMPARISON_LESS = 0            ,     /**< < */
    ANIMATIONCOMPARISON_LESS_EQUAL          ,     /**< <= */
    ANIMATIONCOMPARISON_GREATER             ,     /**< > */
    ANIMATIONCOMPARISON_GREATER_EQUAL       ,     /**< >= */
    ANIMATIONCOMPARISON_EQUAL               ,     /**< == */
    ANIMATIONCOMPARISON_NOT_EQUAL           ,     /**< != */
    ANIMATIONCOMPARISON_TRIGGER_SET         ,     /**< a trigger is set */

    ANIMATIONCOMPARISON_COUNT                     /**< the number of comparisons, not a comparison */
};
typedef enum EAnimationComparison TAnimationComparison;

/** Which transitions of a state machine may interrupt a running transition */
enum EAnimationTransitionInterruption
{
    ANIMATIONTRANSITIONINTERRUPTION_NONE = 0        ,     /**< none: the transition runs to its end */
    ANIMATIONTRANSITIONINTERRUPTION_SOURCE          ,     /**< the transitions of its source state */
    ANIMATIONTRANSITIONINTERRUPTION_DESTINATION     ,     /**< the transitions of its destination state */
    ANIMATIONTRANSITIONINTERRUPTION_BOTH            ,     /**< those of the source state, then those of the destination */

    ANIMATIONTRANSITIONINTERRUPTION_COUNT                 /**< the number of modes, not a mode */
};
typedef enum EAnimationTransitionInterruption TAnimationTransitionInterruption;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* __cplusplus ? */

#endif /* GUCEF_ANIMATION_ETYPES_H ? */

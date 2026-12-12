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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#define GUCEF_ANIMATION_ENUMSTRINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name used in data files, "unknown" for a value outside the enumeration */
GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationLoopMode mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TRootMotionMode mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TRotationBlendMode mode );

/** Case insensitive. False leaves 'mode' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationLoopMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TRootMotionMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TRotationBlendMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationTrackChannel channel );

/** Case insensitive. False leaves 'channel' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationTrackChannel& channel );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationTrackEncoding encoding );

/** Case insensitive. False leaves 'encoding' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationTrackEncoding& encoding );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationClipSpace space );

/** Case insensitive. False leaves 'space' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationClipSpace& space );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationAdditiveKind kind );

/** Case insensitive. False leaves 'kind' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationAdditiveKind& kind );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationDefinitionKind kind );

/** Case insensitive. False leaves 'kind' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationDefinitionKind& kind );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TRoleKind kind );

/** Case insensitive. False leaves 'kind' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TRoleKind& kind );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TRoleSide side );

/** Case insensitive. False leaves 'side' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TRoleSide& side );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TRoleTranslationPolicy policy );

/** Case insensitive. False leaves 'policy' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TRoleTranslationPolicy& policy );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TTranslationRetargetMode mode );

/** Case insensitive. False leaves 'mode' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TTranslationRetargetMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TUnmappedBoneMode mode );

/** Case insensitive. False leaves 'mode' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TUnmappedBoneMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TBoneSideSource source );

/** Case insensitive. False leaves 'source' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TBoneSideSource& source );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TMappingConfidenceReason reason );

/** Case insensitive. False leaves 'reason' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TMappingConfidenceReason& reason );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationLayerMode mode );

/** Case insensitive. False leaves 'mode' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationLayerMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TBlendSpace2DMode mode );

/** Case insensitive. False leaves 'mode' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TBlendSpace2DMode& mode );

GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationParameterType type );

/** Case insensitive. False leaves 'type' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationParameterType& type );

/** The operator text: "<", "<=", ">", ">=", "==", "!=", and "set" for ANIMATIONCOMPARISON_TRIGGER_SET */
GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationComparison comparison );

/** False leaves 'comparison' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationComparison& comparison );

/** "none", "source", "destination", "both" */
GUCEF_ANIMATION_PUBLIC_CPP const char*
ToString( TAnimationTransitionInterruption interruption );

/** Case insensitive. False leaves 'interruption' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
FromString( const CORE::CString& text, TAnimationTransitionInterruption& interruption );

/** The name of an easing curve as the data files write it: "Linear", "EaseInQuad", "EaseOutQuad", "EaseInOutQuad", ... */
GUCEF_ANIMATION_PUBLIC_CPP CORE::CString
EasingToString( MATH::TEasingFunction function );

/** Case insensitive, "Linear" or "Ease" + In, Out or InOut + the family. False leaves 'function' unchanged */
GUCEF_ANIMATION_PUBLIC_CPP bool
EasingFromString( const CORE::CString& text, MATH::TEasingFunction& function );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

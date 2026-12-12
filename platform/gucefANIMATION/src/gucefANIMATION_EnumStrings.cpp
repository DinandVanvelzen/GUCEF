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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefANIMATION_EnumStrings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const g_loopModeNames[ ANIMATIONLOOPMODE_COUNT ] = { "once", "loop", "ping-pong", "clamp-forever" };
static const char* const g_rootMotionModeNames[ ROOTMOTIONMODE_COUNT ] = { "in-place", "extract", "apply-to-root" };
static const char* const g_rotationBlendModeNames[ ROTATIONBLENDMODE_COUNT ] = { "nlerp", "slerp" };
static const char* const g_trackChannelNames[ ANIMATIONTRACKCHANNEL_COUNT ] = { "rotation", "translation", "scale", "scalar" };
static const char* const g_trackEncodingNames[ ANIMATIONTRACKENCODING_COUNT ] = { "constant", "uniform", "keyed-linear", "keyed-step", "keyed-cubic" };
static const char* const g_clipSpaceNames[ ANIMATIONCLIPSPACE_COUNT ] = { "skeleton", "role" };
static const char* const g_additiveKindNames[ ANIMATIONADDITIVEKIND_COUNT ] = { "none", "reference-frame", "reference-clip" };
static const char* const g_definitionKindNames[ ANIMATIONDEFINITIONKIND_COUNT ] = { "skeleton", "clip", "rig-profile", "rig-mapping", "graph" };
static const char* const g_roleKindNames[ ROLEKIND_COUNT ] = { "bone", "chain", "derived" };
static const char* const g_roleSideNames[ ROLESIDE_COUNT ] = { "center", "left", "right" };
static const char* const g_roleTranslationNames[ ROLETRANSLATION_COUNT ] = { "none", "scaled", "absolute" };
static const char* const g_translationRetargetNames[ TRANSLATIONRETARGET_COUNT ] = { "animation", "skeleton", "animationScaled", "animationRelative", "orientAndScale" };
static const char* const g_unmappedBoneModeNames[ UNMAPPEDBONEMODE_COUNT ] = { "reference", "bind" };
static const char* const g_boneSideSourceNames[ BONESIDESOURCE_COUNT ] = { "none", "word", "prefix", "suffix", "inherited", "conflict" };
static const char* const g_mappingReasonNames[ MAPPINGREASON_COUNT ] = { "alias", "synonym", "topology", "symmetry", "geometry", "importer-hint", "side-conflict", "ambiguous" };
static const char* const g_layerModeNames[ ANIMATIONLAYERMODE_COUNT ] = { "override", "additive" };
static const char* const g_blendSpace2DModeNames[ BLENDSPACE2DMODE_COUNT ] = { "triangulated", "directional" };
static const char* const g_parameterTypeNames[ ANIMATIONPARAMETERTYPE_COUNT ] = { "float", "int", "bool", "trigger", "vector2", "vector3" };
static const char* const g_comparisonNames[ ANIMATIONCOMPARISON_COUNT ] = { "<", "<=", ">", ">=", "==", "!=", "set" };
static const char* const g_interruptionNames[ ANIMATIONTRANSITIONINTERRUPTION_COUNT ] = { "none", "source", "destination", "both" };
static const char* const g_easingFamilyNames[] = { "Quad", "Cubic", "Quart", "Quint", "Sine", "Expo", "Circ", "Back", "Elastic", "Bounce" };
static const char* const g_easingFormNames[] = { "In", "Out", "InOut" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Int32
FindName( const CORE::CString& text, const char* const* names, Int32 count )
{GUCEF_TRACE;

    for ( Int32 i=0; i<count; ++i )
    {
        if ( text.Equals( names[ i ], false ) )
            return i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationLoopMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < ANIMATIONLOOPMODE_COUNT ? g_loopModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TRootMotionMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < ROOTMOTIONMODE_COUNT ? g_rootMotionModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TRotationBlendMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < ROTATIONBLENDMODE_COUNT ? g_rotationBlendModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationLoopMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_loopModeNames, ANIMATIONLOOPMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TAnimationLoopMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TRootMotionMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_rootMotionModeNames, ROOTMOTIONMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TRootMotionMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TRotationBlendMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_rotationBlendModeNames, ROTATIONBLENDMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TRotationBlendMode >( index );
    return true;
}

const char*
ToString( TAnimationTrackChannel channel )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( channel );
    return index >= 0 && index < ANIMATIONTRACKCHANNEL_COUNT ? g_trackChannelNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationTrackChannel& channel )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_trackChannelNames, ANIMATIONTRACKCHANNEL_COUNT );
    if ( index < 0 )
        return false;
    channel = static_cast< TAnimationTrackChannel >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationTrackEncoding encoding )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( encoding );
    return index >= 0 && index < ANIMATIONTRACKENCODING_COUNT ? g_trackEncodingNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationTrackEncoding& encoding )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_trackEncodingNames, ANIMATIONTRACKENCODING_COUNT );
    if ( index < 0 )
        return false;
    encoding = static_cast< TAnimationTrackEncoding >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationClipSpace space )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( space );
    return index >= 0 && index < ANIMATIONCLIPSPACE_COUNT ? g_clipSpaceNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationClipSpace& space )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_clipSpaceNames, ANIMATIONCLIPSPACE_COUNT );
    if ( index < 0 )
        return false;
    space = static_cast< TAnimationClipSpace >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationAdditiveKind kind )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( kind );
    return index >= 0 && index < ANIMATIONADDITIVEKIND_COUNT ? g_additiveKindNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationAdditiveKind& kind )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_additiveKindNames, ANIMATIONADDITIVEKIND_COUNT );
    if ( index < 0 )
        return false;
    kind = static_cast< TAnimationAdditiveKind >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationDefinitionKind kind )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( kind );
    return index >= 0 && index < ANIMATIONDEFINITIONKIND_COUNT ? g_definitionKindNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationDefinitionKind& kind )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_definitionKindNames, ANIMATIONDEFINITIONKIND_COUNT );
    if ( index < 0 )
        return false;
    kind = static_cast< TAnimationDefinitionKind >( index );
    return true;
}

const char*
ToString( TRoleKind kind )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( kind );
    return index >= 0 && index < ROLEKIND_COUNT ? g_roleKindNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TRoleKind& kind )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_roleKindNames, ROLEKIND_COUNT );
    if ( index < 0 )
        return false;
    kind = static_cast< TRoleKind >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TRoleSide side )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( side );
    return index >= 0 && index < ROLESIDE_COUNT ? g_roleSideNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TRoleSide& side )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_roleSideNames, ROLESIDE_COUNT );
    if ( index < 0 )
        return false;
    side = static_cast< TRoleSide >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TRoleTranslationPolicy policy )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( policy );
    return index >= 0 && index < ROLETRANSLATION_COUNT ? g_roleTranslationNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TRoleTranslationPolicy& policy )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_roleTranslationNames, ROLETRANSLATION_COUNT );
    if ( index < 0 )
        return false;
    policy = static_cast< TRoleTranslationPolicy >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TTranslationRetargetMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < TRANSLATIONRETARGET_COUNT ? g_translationRetargetNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TTranslationRetargetMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_translationRetargetNames, TRANSLATIONRETARGET_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TTranslationRetargetMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TUnmappedBoneMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < UNMAPPEDBONEMODE_COUNT ? g_unmappedBoneModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TUnmappedBoneMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_unmappedBoneModeNames, UNMAPPEDBONEMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TUnmappedBoneMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TBoneSideSource source )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( source );
    return index >= 0 && index < BONESIDESOURCE_COUNT ? g_boneSideSourceNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TBoneSideSource& source )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_boneSideSourceNames, BONESIDESOURCE_COUNT );
    if ( index < 0 )
        return false;
    source = static_cast< TBoneSideSource >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TMappingConfidenceReason reason )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( reason );
    return index >= 0 && index < MAPPINGREASON_COUNT ? g_mappingReasonNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TMappingConfidenceReason& reason )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_mappingReasonNames, MAPPINGREASON_COUNT );
    if ( index < 0 )
        return false;
    reason = static_cast< TMappingConfidenceReason >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationLayerMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < ANIMATIONLAYERMODE_COUNT ? g_layerModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationLayerMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_layerModeNames, ANIMATIONLAYERMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TAnimationLayerMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationTransitionInterruption interruption )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( interruption );
    return index >= 0 && index < ANIMATIONTRANSITIONINTERRUPTION_COUNT ? g_interruptionNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationTransitionInterruption& interruption )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_interruptionNames, ANIMATIONTRANSITIONINTERRUPTION_COUNT );
    if ( index < 0 )
        return false;
    interruption = static_cast< TAnimationTransitionInterruption >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TBlendSpace2DMode mode )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( mode );
    return index >= 0 && index < BLENDSPACE2DMODE_COUNT ? g_blendSpace2DModeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TBlendSpace2DMode& mode )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_blendSpace2DModeNames, BLENDSPACE2DMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = static_cast< TBlendSpace2DMode >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationParameterType type )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( type );
    return index >= 0 && index < ANIMATIONPARAMETERTYPE_COUNT ? g_parameterTypeNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationParameterType& type )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_parameterTypeNames, ANIMATIONPARAMETERTYPE_COUNT );
    if ( index < 0 )
        return false;
    type = static_cast< TAnimationParameterType >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
ToString( TAnimationComparison comparison )
{GUCEF_TRACE;

    const Int32 index = static_cast< Int32 >( comparison );
    return index >= 0 && index < ANIMATIONCOMPARISON_COUNT ? g_comparisonNames[ index ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
FromString( const CORE::CString& text, TAnimationComparison& comparison )
{GUCEF_TRACE;

    const Int32 index = FindName( text, g_comparisonNames, ANIMATIONCOMPARISON_COUNT );
    if ( index < 0 )
        return false;
    comparison = static_cast< TAnimationComparison >( index );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
EasingToString( MATH::TEasingFunction function )
{GUCEF_TRACE;

    if ( MATH::EASING_SMOOTHSTEP == function )
        return CORE::CString( "SmoothStep" );
    const Int32 index = static_cast< Int32 >( function ) - 1;
    if ( index < 0 || index >= 30 )
        return CORE::CString( "Linear" );
    CORE::CString name( "Ease" );
    name += g_easingFormNames[ index % 3 ];
    name += g_easingFamilyNames[ index / 3 ];
    return name;
}

/*-------------------------------------------------------------------------*/

bool
EasingFromString( const CORE::CString& text, MATH::TEasingFunction& function )
{GUCEF_TRACE;

    if ( text.Equals( "Linear", false ) )
    {
        function = MATH::EASING_LINEAR;
        return true;
    }
    if ( text.Equals( "SmoothStep", false ) )
    {
        function = MATH::EASING_SMOOTHSTEP;
        return true;
    }
    for ( Int32 index=0; index<30; ++index )
    {
        if ( text.Equals( EasingToString( static_cast< MATH::TEasingFunction >( index + 1 ) ), false ) )
        {
            function = static_cast< MATH::TEasingFunction >( index + 1 );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

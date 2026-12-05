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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CBreathingGenerator.h"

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

const char* const CBreathingGenerator::TypeName = "breathing";

/** The roles that breathe when no bones are given */
static const char* const DefaultRoles[] = { "Spine", "Chest", "UpperChest" };
static const UInt32 DefaultRoleCount = sizeof( DefaultRoles ) / sizeof( DefaultRoles[ 0 ] );

/** The largest turn of a bone when the depth is fitted to the bones, in degrees */
static const Float32 MaxFittedBoneTurn = 8.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBreathingGenerator::CBreathingGenerator( void )
    : CIProceduralClipGenerator()
    , m_skeleton( GUCEF_NULL )
    , m_settings()
    , m_rate( 14.0f )
    , m_fitDepth( true )
    , m_rise( 0.03f )
    , m_boundDepth( 2.0f )
    , m_boundModifierConfig()
    , m_bindMapping( GUCEF_NULL )
    , m_boneNames()
    , m_modifier()
    , m_parameters()
    , m_model()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBreathingGenerator::~CBreathingGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBreathingGenerator::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    if ( !CProceduralSetup::ReadText( config, "rateParam" ).IsNULLOrEmpty() || !CProceduralSetup::ReadText( config, "depthParam" ).IsNULLOrEmpty() )
        return false;
    Float32 rate = 14.0f, rise = 0.03f;
    if ( !CProceduralSetup::ReadNumber( config, "rate", 14.0f, rate ) || !( rate > 0.0f ) ||
         !CProceduralSetup::ReadNumber( config, "rise", 0.03f, rise ) || !( rise > 0.0f ) || rise > 1.0f )
        return false;

    // the modifier checks the other settings; the bones are only known at Bind() when they are not given
    CORE::CDataNode check;
    check.Copy( config );
    check.DelAttribute( "rise" );
    check.DelChild( "rise" );
    CORE::CString::StringVector bones;
    CProceduralSetup::ReadTextList( config, "bones", bones );
    if ( bones.empty() )
        check.SetAttribute( "bones", "unresolved" );
    CBreathingModifier modifier;
    if ( !modifier.LoadConfig( check ) )
        return false;
    m_settings.Copy( config );
    m_settings.DelAttribute( "rise" );
    m_settings.DelChild( "rise" );
    m_rate = rate;
    m_rise = rise;
    m_fitDepth = !CProceduralSetup::HasSetting( config, "depth" );
    m_skeleton = GUCEF_NULL;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBreathingGenerator::Bind( const CSkeletonDefinition& skeleton ,
                           const CRigProfile* /*profile*/      ,
                           const CRigMapping* mapping          ,
                           CORE::CString& problem              )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    ForgetBoundSettings();
    CORE::CDataNode config;
    config.Copy( m_settings );
    CProceduralSetup::ReadTextList( m_settings, "bones", m_boneNames );
    if ( m_boneNames.empty() )
    {
        for ( UInt32 r=0; r<DefaultRoleCount; ++r )
        {
            CProceduralSetup::TUInt32Vector found;
            if ( !CProceduralSetup::ResolveBones( DefaultRoles[ r ], skeleton, mapping, found ) )
                continue;
            for ( size_t b=0; b<found.size(); ++b )
                m_boneNames.push_back( skeleton.GetBone( found[ b ] ).name );
        }
        if ( m_boneNames.empty() )
        {
            problem = "bones: none given, and the rig mapping has none of the roles Spine, Chest and UpperChest";
            return false;
        }
        config.DelChild( "bones" );
        config.DelAttribute( "bones" );
        CORE::CDataNode* list = config.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        for ( size_t b=0; b<m_boneNames.size(); ++b )
            list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( m_boneNames[ b ] ) );
    }
    if ( !m_modifier.LoadConfig( config ) )
    {
        problem = "the settings of the breathing are not valid";
        return false;
    }
    if ( !m_modifier.Bind( skeleton, mapping, problem ) )
        return false;
    m_model.Reserve( skeleton.GetBoneCount() );
    m_skeleton = &skeleton;
    Float32 depth = 2.0f;
    if ( !CProceduralSetup::ReadNumber( config, "depth", 2.0f, depth ) )
        return false;
    m_boundDepth = depth;
    if ( m_fitDepth && !m_boneNames.empty() )
    {
        // the end of the last bone: the place of its first child, or the bone itself when another bone turns it
        const Int32 first = skeleton.FindBone( m_boneNames.front() );
        const Int32 last = skeleton.FindBone( m_boneNames.back() );
        Int32 end = -1;
        for ( UInt32 c=(UInt32) ( last + 1 ); last >= 0 && c<skeleton.GetBoneCount() && end < 0; ++c )
            if ( skeleton.GetBone( c ).parent == last )
                end = (Int32) c;
        if ( end < 0 && m_boneNames.size() > 1 )
            end = last;
        CModelSpacePose bind;
        if ( first < 0 || end < 0 || !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
            return true;
        const Float32 span = ( bind.GetTranslation( (UInt32) end ) - bind.GetTranslation( (UInt32) first ) ).GetLength();
        CProceduralSetup::TFloat32Vector weights;
        CProceduralSetup::ReadNumberList( config, "weights", weights );
        Float32 largestWeight = weights.empty() ? 1.0f : 0.0f;
        for ( size_t w=0; w<weights.size(); ++w )
            largestWeight = fabsf( weights[ w ] ) > largestWeight ? fabsf( weights[ w ] ) : largestWeight;
        if ( !( span > 0.0f ) || !( largestWeight > 0.0f ) || !( depth > 0.0f ) )
            return true;
        m_boundModifierConfig.Copy( config );
        m_bindMapping = mapping;
        FitTravel( skeleton, (UInt32) end, m_rise * span, MaxFittedBoneTurn / ( depth * largestWeight ) );
        m_bindMapping = GUCEF_NULL;
        if ( m_skeleton != &skeleton )
        {
            problem = "the breathing cannot be fitted to the bones";
            return false;
        }
        KeepBoundSetting( "depth", m_boundDepth );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBreathingGenerator::ScaleMotion( Float32 factor )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_skeleton )
        return;
    const CSkeletonDefinition* skeleton = m_skeleton;
    m_boundDepth *= factor;
    m_boundModifierConfig.DelChild( "depth" );
    m_boundModifierConfig.SetAttribute( "depth", CORE::CVariant( m_boundDepth ) );
    CORE::CString problem;
    if ( !m_modifier.LoadConfig( m_boundModifierConfig ) || !m_modifier.Bind( *skeleton, m_bindMapping, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BreathingGenerator: The depth " << m_boundDepth << " cannot be set: " << problem );
        m_skeleton = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CBreathingGenerator::GetBoundDepth( void ) const
{GUCEF_TRACE;

    return m_boundDepth;
}

/*-------------------------------------------------------------------------*/

bool
CBreathingGenerator::SupportsEvaluateAt( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CBreathingGenerator::EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || out.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    m_skeleton->GetBindPose( out );
    // the time within the cycle: the pose repeats every cycle, and a small time keeps the precision of the modifier
    const Float64 duration = GetDuration();
    Float64 within = fmod( t, duration );
    if ( within < 0.0 )
        within += duration;
    m_modifier.Reset();
    m_modifier.Update( static_cast< Float32 >( within ), m_parameters );
    m_modifier.Apply( out, m_model, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float64
CBreathingGenerator::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 60.0 / static_cast< Float64 >( m_rate );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CBreathingGenerator::GetBoneNames( void ) const
{GUCEF_TRACE;

    return m_boneNames;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBreathingGenerator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CBreathingGenerator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

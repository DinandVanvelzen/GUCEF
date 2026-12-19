/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#include "gucefANIMATION_CRigLogicRotation.h"
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */

#include "gucefANIMATION_CRigLogicPoseModifier.h"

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

const char* const CRigLogicPoseModifier::TypeName = "rigLogic";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  The rotation of three Euler angles in degrees (x, y, z) in the sequence and with the per axis signs of the DNA, in the axes of the
 *  scene: the rotation in the axes of the DNA is converted through the space of the definition when it has one
 */
TQuaternion
RotationFromDegrees( const Float32* xyz, const CRigLogicDefinition::SContent& content, UInt32 sequence ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    static const Float32 plain[ 3 ] = { 1.0f, 1.0f, 1.0f };
    const Float32 radians[ 3 ] = { xyz[ 0 ] * 0.017453292519943295f, xyz[ 1 ] * 0.017453292519943295f, xyz[ 2 ] * 0.017453292519943295f };
    Float32 q[ 4 ];
    CRigLogicRotation::FromEuler( radians, sequence, content.rotationSigns.empty() ? plain : &content.rotationSigns[ 0 ], q );
    if ( content.quaternionSpace.size() == 9 )
        CRigLogicRotation::ConvertSpace( q, &content.quaternionSpace[ 0 ], content.quaternionSpaceDeterminant, q );
    TQuaternion rotation;
    rotation.x = q[ 0 ];
    rotation.y = q[ 1 ];
    rotation.z = q[ 2 ];
    rotation.w = q[ 3 ];
    return rotation.Normalized();
}

/*-------------------------------------------------------------------------*/

TQuaternion
FromComponents( const Float32* xyzw ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TQuaternion rotation;
    rotation.x = xyzw[ 0 ];
    rotation.y = xyzw[ 1 ];
    rotation.z = xyzw[ 2 ];
    rotation.w = xyzw[ 3 ];
    return rotation.Normalized();
}

/*-------------------------------------------------------------------------*/

Float32
Mix( Float32 from, Float32 to, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return from + ( to - from ) * t;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicPoseModifier::CRigLogicPoseModifier( void )
    : CIPoseModifier()
    , m_definition()
    , m_instance()
    , m_sink( GUCEF_NULL )
    , m_skeleton( GUCEF_NULL )
    , m_bindings()
    , m_scaledShapes()
    , m_scaledMaps()
    , m_bones()
    , m_lod( 0 )
    , m_isNeutralBase( false )
    , m_isDefinitionSet( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicPoseModifier::~CRigLogicPoseModifier()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicPoseModifier::SetDefinition( const CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;
    if ( !definition.IsValid( problem ) )
        return false;
    m_skeleton = GUCEF_NULL;
    m_definition = definition;
    m_isDefinitionSet = m_instance.Bind( m_definition );
    return m_isDefinitionSet;
}

/*-------------------------------------------------------------------------*/

const CRigLogicDefinition&
CRigLogicPoseModifier::GetDefinition( void ) const
{GUCEF_TRACE;
    return m_definition;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicPoseModifier::SetWeightSink( CIRigLogicWeightSink* sink )
{GUCEF_TRACE;
    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

CRigLogicInstance&
CRigLogicPoseModifier::GetInstance( void )
{GUCEF_TRACE;
    return m_instance;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicPoseModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;
    Float32 lod = 0.0f;
    if ( !CProceduralSetup::ReadNumber( config, "lod", 0.0f, lod ) || lod < 0.0f )
        return false;
    const CORE::CString base = CProceduralSetup::ReadText( config, "base" );
    if ( !base.IsNULLOrEmpty() && base != "pose" && base != "neutral" )
        return false;
    m_lod = static_cast< UInt32 >( lod );
    m_isNeutralBase = base == "neutral";
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicPoseModifier::FindControl( const CORE::CString& parameterName, bool& isGui ) const
{GUCEF_TRACE;
    // the name as given, then with each underscore in turn as a dot
    const UInt32 size = parameterName.ByteSize() > 0 ? parameterName.ByteSize() - 1 : 0;
    const char* text = parameterName.C_String();
    for ( UInt32 i=0; i<=size; ++i )
    {
        if ( i < size && '_' != text[ i ] )
            continue;
        CORE::CString candidate = parameterName;
        if ( i < size )
        {
            CORE::CString changed( text, i );
            changed += '.';
            changed += CORE::CString( text + i + 1, size - i - 1 );
            candidate = changed;
        }
        UInt32 control = m_instance.FindGuiControl( candidate );
        if ( CRigLogicInstance::InvalidIndex != control )
        {
            isGui = true;
            return control;
        }
        control = m_instance.FindRawControl( candidate );
        if ( CRigLogicInstance::InvalidIndex != control )
        {
            isGui = false;
            return control;
        }
    }
    return CRigLogicInstance::InvalidIndex;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicPoseModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;
    if ( !m_isDefinitionSet )
    {
        problem = "no rig logic definition";
        return false;
    }
    m_bindings.clear();
    for ( UInt32 p=0; p<parameters.GetParameterCount(); ++p )
    {
        if ( ANIMATIONPARAMETERTYPE_FLOAT != parameters.GetType( p ) )
            continue;
        SBinding binding;
        binding.parameter = p;
        binding.isGui = false;
        binding.control = FindControl( parameters.GetParameterInfo( p ).name, binding.isGui );
        if ( CRigLogicInstance::InvalidIndex != binding.control )
            m_bindings.push_back( binding );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicPoseModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* /*mapping*/, CORE::CString& problem )
{GUCEF_TRACE;
    m_skeleton = GUCEF_NULL;
    if ( !m_isDefinitionSet )
    {
        problem = "no rig logic definition";
        return false;
    }

    const CRigLogicDefinition::SContent& content = m_definition.GetContent();
    m_bones.assign( content.jointNames.size(), -1 );
    UInt32 found = 0;
    for ( size_t j=0; j<content.jointNames.size(); ++j )
    {
        m_bones[ j ] = skeleton.FindBone( content.jointNames[ j ] );
        if ( m_bones[ j ] >= 0 )
            ++found;
    }
    if ( 0 == found && !content.jointNames.empty() )
    {
        problem = "none of the joints of the rig is a bone of the skeleton";
        return false;
    }
    m_instance.Reset();
    m_scaledShapes.assign( m_instance.GetBlendShapeCount(), 0.0f );
    m_scaledMaps.assign( m_instance.GetAnimatedMapCount(), 0.0f );
    m_skeleton = &skeleton;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicPoseModifier::Reset( void )
{GUCEF_TRACE;
    m_instance.Reset();
}

/*-------------------------------------------------------------------------*/

void
CRigLogicPoseModifier::Update( Float32 /*dt*/, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t b=0; b<m_bindings.size(); ++b )
    {
        const SBinding& binding = m_bindings[ b ];
        const Float32 value = parameters.GetFloat( binding.parameter );
        if ( binding.isGui )
            m_instance.SetGuiControl( binding.control, value );
        else
            m_instance.SetRawControl( binding.control, value );
    }
    m_instance.Evaluate( m_lod );
}

/*-------------------------------------------------------------------------*/

void
CRigLogicPoseModifier::Apply( CPose& local, CModelSpacePose& /*model*/, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    const Float32 w = weight > 0.0f ? ( weight < 1.0f ? weight : 1.0f ) : 0.0f;

    if ( w > 0.0f )
    {
        const CRigLogicDefinition::SContent& content = m_definition.GetContent();
        const UInt32 sequence = m_definition.GetRotationSequence();
        const Float32* deltas = m_instance.GetJointDeltas();
        const Float32* rotationDeltas = m_instance.GetJointRotationDeltas();

        for ( size_t j=0; j<m_bones.size(); ++j )
        {
            if ( m_bones[ j ] < 0 )
                continue;
            const UInt32 bone = static_cast< UInt32 >( m_bones[ j ] );
            const Float32* d = deltas + j * CRigLogicDefinition::OutputsPerJoint;
            const TVector translation = local.GetTranslation( bone );
            const TVector scale = local.GetScale( bone );
            // a quaternion joint carries its rotation delta as a quaternion, the other joints as 3 Euler angles
            const TQuaternion delta = m_definition.IsJointRotationQuaternion( (UInt32) j ) ? FromComponents( rotationDeltas + j * 4 ) : RotationFromDegrees( d + 3, content, sequence );

            if ( !m_isNeutralBase )
            {
                local.SetTranslation( bone, TVector( translation.x + w * d[ 0 ], translation.y + w * d[ 1 ], translation.z + w * d[ 2 ] ) );
                local.SetRotation( bone, ( CProceduralSetup::Scale( delta, w ) * local.GetRotation( bone ) ).Normalized() );
                local.SetScale( bone, TVector( scale.x + w * d[ 6 ], scale.y + w * d[ 7 ], scale.z + w * d[ 8 ] ) );
            }
            else
            {
                const Float32* nt = &content.neutralTranslations[ j * 3 ];
                TQuaternion target;
                if ( content.neutralRotationsAreQuaternions )
                {
                    const Float32* nq = &content.neutralRotations[ j * 4 ];
                    target = ( delta * FromComponents( nq ) ).Normalized();
                }
                else if ( m_definition.IsJointRotationQuaternion( (UInt32) j ) )
                {
                    // the Euler slots of a quaternion joint stay 0: its rotation is the quaternion delta on top of the neutral rotation
                    target = ( delta * RotationFromDegrees( &content.neutralRotations[ j * 3 ], content, sequence ) ).Normalized();
                }
                else
                {
                    const Float32* ne = &content.neutralRotations[ j * 3 ];
                    const Float32 sum[ 3 ] = { ne[ 0 ] + d[ 3 ], ne[ 1 ] + d[ 4 ], ne[ 2 ] + d[ 5 ] };
                    target = RotationFromDegrees( sum, content, sequence );
                }
                local.SetTranslation( bone, TVector( Mix( translation.x, nt[ 0 ] + d[ 0 ], w ), Mix( translation.y, nt[ 1 ] + d[ 1 ], w ), Mix( translation.z, nt[ 2 ] + d[ 2 ], w ) ) );
                local.SetRotation( bone, CProceduralSetup::Nlerp( local.GetRotation( bone ), target, w ) );
                local.SetScale( bone, TVector( Mix( scale.x, 1.0f + d[ 6 ], w ), Mix( scale.y, 1.0f + d[ 7 ], w ), Mix( scale.z, 1.0f + d[ 8 ], w ) ) );
            }
            local.SetFlags( bone, local.GetFlags( bone ) | CPose::POSEFLAG_WRITTEN );
        }
    }

    if ( GUCEF_NULL != m_sink )
    {
        // the evaluated weights times the weight of the modifier, in buffers sized by Bind()
        const UInt32 shapes = m_instance.GetBlendShapeCount();
        const UInt32 maps = m_instance.GetAnimatedMapCount();
        const Float32* shapeWeights = m_instance.GetBlendShapeWeights();
        const Float32* mapWeights = m_instance.GetAnimatedMapWeights();
        for ( UInt32 s=0; s<shapes; ++s )
            m_scaledShapes[ s ] = shapeWeights[ s ] * w;
        for ( UInt32 a=0; a<maps; ++a )
            m_scaledMaps[ a ] = mapWeights[ a ] * w;
        m_sink->OnRigLogicWeights( m_definition, shapes > 0 ? &m_scaledShapes[ 0 ] : GUCEF_NULL, shapes, maps > 0 ? &m_scaledMaps[ 0 ] : GUCEF_NULL, maps );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicPoseModifier::IsStateful( void ) const
{GUCEF_TRACE;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigLogicPoseModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;
    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigLogicPoseModifier";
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

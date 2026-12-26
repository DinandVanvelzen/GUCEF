/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsWorldSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
const char* CTPhysicsWorldSettings< T >::SectionName = "PhysicsWorldSettings";

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsWorldSettings< T >::CTPhysicsWorldSettings( void )
    : CORE::CIConfigurable()
    , m_gravity()
    , m_subStepCount( 4 )
    , m_relaxIterations( 1 )
    , m_contactHertz()
    , m_contactDampingRatio()
    , m_jointHertz()
    , m_jointDampingRatio()
    , m_maxContactPushVelocity()
    , m_linearSlop()
    , m_speculativeDistance()
    , m_restitutionThreshold()
    , m_hitEventThreshold()
    , m_sleepLinearThreshold()
    , m_sleepAngularThreshold()
    , m_timeToSleep()
    , m_maxLinearSpeed()
    , m_enableSleep( true )
    , m_enableContinuous( true )
    , m_enableWarmStarting( true )
    , m_bodyCapacity( 1024 )
    , m_colliderCapacity( 1024 )
    , m_contactCapacity( 4096 )
    , m_jointCapacity( 256 )
    , m_fixedCapacity( false )
    , m_layerMatrix()
    , m_determinism( true )
    , m_dimension( PHYSICSDIMENSION_3D )
    , m_minimumParallelBatchContacts( 64 )
    , m_minimumParallelBatchBodies( 128 )
    , m_executor( GUCEF_NULL )
{GUCEF_TRACE;

    ResetToDefaults();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsWorldSettings< T >::CTPhysicsWorldSettings( const CTPhysicsWorldSettings& src )
    : CORE::CIConfigurable( src )
    , m_gravity( src.m_gravity )
    , m_subStepCount( src.m_subStepCount )
    , m_relaxIterations( src.m_relaxIterations )
    , m_contactHertz( src.m_contactHertz )
    , m_contactDampingRatio( src.m_contactDampingRatio )
    , m_jointHertz( src.m_jointHertz )
    , m_jointDampingRatio( src.m_jointDampingRatio )
    , m_maxContactPushVelocity( src.m_maxContactPushVelocity )
    , m_linearSlop( src.m_linearSlop )
    , m_speculativeDistance( src.m_speculativeDistance )
    , m_restitutionThreshold( src.m_restitutionThreshold )
    , m_hitEventThreshold( src.m_hitEventThreshold )
    , m_sleepLinearThreshold( src.m_sleepLinearThreshold )
    , m_sleepAngularThreshold( src.m_sleepAngularThreshold )
    , m_timeToSleep( src.m_timeToSleep )
    , m_maxLinearSpeed( src.m_maxLinearSpeed )
    , m_enableSleep( src.m_enableSleep )
    , m_enableContinuous( src.m_enableContinuous )
    , m_enableWarmStarting( src.m_enableWarmStarting )
    , m_bodyCapacity( src.m_bodyCapacity )
    , m_colliderCapacity( src.m_colliderCapacity )
    , m_contactCapacity( src.m_contactCapacity )
    , m_jointCapacity( src.m_jointCapacity )
    , m_fixedCapacity( src.m_fixedCapacity )
    , m_layerMatrix( src.m_layerMatrix )
    , m_determinism( src.m_determinism )
    , m_dimension( src.m_dimension )
    , m_minimumParallelBatchContacts( src.m_minimumParallelBatchContacts )
    , m_minimumParallelBatchBodies( src.m_minimumParallelBatchBodies )
    , m_executor( src.m_executor )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsWorldSettings< T >::~CTPhysicsWorldSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsWorldSettings< T >&
CTPhysicsWorldSettings< T >::operator=( const CTPhysicsWorldSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_gravity = src.m_gravity;
        m_subStepCount = src.m_subStepCount;
        m_relaxIterations = src.m_relaxIterations;
        m_contactHertz = src.m_contactHertz;
        m_contactDampingRatio = src.m_contactDampingRatio;
        m_jointHertz = src.m_jointHertz;
        m_jointDampingRatio = src.m_jointDampingRatio;
        m_maxContactPushVelocity = src.m_maxContactPushVelocity;
        m_linearSlop = src.m_linearSlop;
        m_speculativeDistance = src.m_speculativeDistance;
        m_restitutionThreshold = src.m_restitutionThreshold;
        m_hitEventThreshold = src.m_hitEventThreshold;
        m_sleepLinearThreshold = src.m_sleepLinearThreshold;
        m_sleepAngularThreshold = src.m_sleepAngularThreshold;
        m_timeToSleep = src.m_timeToSleep;
        m_maxLinearSpeed = src.m_maxLinearSpeed;
        m_enableSleep = src.m_enableSleep;
        m_enableContinuous = src.m_enableContinuous;
        m_enableWarmStarting = src.m_enableWarmStarting;
        m_bodyCapacity = src.m_bodyCapacity;
        m_colliderCapacity = src.m_colliderCapacity;
        m_contactCapacity = src.m_contactCapacity;
        m_jointCapacity = src.m_jointCapacity;
        m_fixedCapacity = src.m_fixedCapacity;
        m_layerMatrix = src.m_layerMatrix;
        m_determinism = src.m_determinism;
        m_dimension = src.m_dimension;
        m_minimumParallelBatchContacts = src.m_minimumParallelBatchContacts;
        m_minimumParallelBatchBodies = src.m_minimumParallelBatchBodies;
        m_executor = src.m_executor;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::operator==( const CTPhysicsWorldSettings& other ) const
{GUCEF_TRACE;

    return m_gravity == other.m_gravity &&
           m_subStepCount == other.m_subStepCount &&
           m_relaxIterations == other.m_relaxIterations &&
           m_contactHertz == other.m_contactHertz &&
           m_contactDampingRatio == other.m_contactDampingRatio &&
           m_jointHertz == other.m_jointHertz &&
           m_jointDampingRatio == other.m_jointDampingRatio &&
           m_maxContactPushVelocity == other.m_maxContactPushVelocity &&
           m_linearSlop == other.m_linearSlop &&
           m_speculativeDistance == other.m_speculativeDistance &&
           m_restitutionThreshold == other.m_restitutionThreshold &&
           m_hitEventThreshold == other.m_hitEventThreshold &&
           m_sleepLinearThreshold == other.m_sleepLinearThreshold &&
           m_sleepAngularThreshold == other.m_sleepAngularThreshold &&
           m_timeToSleep == other.m_timeToSleep &&
           m_maxLinearSpeed == other.m_maxLinearSpeed &&
           m_enableSleep == other.m_enableSleep &&
           m_enableContinuous == other.m_enableContinuous &&
           m_enableWarmStarting == other.m_enableWarmStarting &&
           m_bodyCapacity == other.m_bodyCapacity &&
           m_colliderCapacity == other.m_colliderCapacity &&
           m_contactCapacity == other.m_contactCapacity &&
           m_jointCapacity == other.m_jointCapacity &&
           m_fixedCapacity == other.m_fixedCapacity &&
           m_layerMatrix == other.m_layerMatrix &&
           m_determinism == other.m_determinism &&
           m_dimension == other.m_dimension &&
           m_minimumParallelBatchContacts == other.m_minimumParallelBatchContacts &&
           m_minimumParallelBatchBodies == other.m_minimumParallelBatchBodies;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::operator!=( const CTPhysicsWorldSettings& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsWorldSettings< T >::ResetToDefaults( void )
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    m_gravity = TVector3( zero, TKindTraits::DefaultGravityY(), zero );
    m_subStepCount = 4;
    m_relaxIterations = 1;
    m_contactHertz = TKindTraits::DefaultContactHertz();
    m_contactDampingRatio = TKindTraits::DefaultContactDampingRatio();
    m_jointHertz = TKindTraits::DefaultJointHertz();
    m_jointDampingRatio = TKindTraits::DefaultJointDampingRatio();
    m_maxContactPushVelocity = TKindTraits::DefaultMaxContactPushVelocity();
    m_linearSlop = TKindTraits::DefaultLinearSlop();
    m_speculativeDistance = TKindTraits::DefaultSpeculativeDistance();
    m_restitutionThreshold = TKindTraits::DefaultRestitutionThreshold();
    m_hitEventThreshold = TKindTraits::DefaultHitEventThreshold();
    m_sleepLinearThreshold = TKindTraits::DefaultSleepLinearThreshold();
    m_sleepAngularThreshold = TKindTraits::DefaultSleepAngularThreshold();
    m_timeToSleep = TKindTraits::DefaultTimeToSleep();
    m_maxLinearSpeed = TKindTraits::DefaultMaxLinearSpeed();
    m_enableSleep = true;
    m_enableContinuous = true;
    m_enableWarmStarting = true;
    m_bodyCapacity = 1024;
    m_colliderCapacity = 1024;
    m_contactCapacity = 4096;
    m_jointCapacity = 256;
    m_fixedCapacity = false;
    m_layerMatrix.SetAll( true );
    m_determinism = true;
    m_dimension = PHYSICSDIMENSION_3D;
    m_minimumParallelBatchContacts = 64;
    m_minimumParallelBatchBodies = 128;
    m_executor = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsWorldSettings< T >::Clamp( void )
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    if ( m_subStepCount < 1 )
        m_subStepCount = 1;
    if ( m_contactHertz < zero )
        m_contactHertz = zero;
    if ( m_contactDampingRatio < zero )
        m_contactDampingRatio = zero;
    if ( m_jointHertz < zero )
        m_jointHertz = zero;
    if ( m_jointDampingRatio < zero )
        m_jointDampingRatio = zero;
    if ( m_maxContactPushVelocity < zero )
        m_maxContactPushVelocity = zero;
    if ( m_linearSlop < zero )
        m_linearSlop = zero;
    if ( m_speculativeDistance < zero )
        m_speculativeDistance = zero;
    if ( m_restitutionThreshold < zero )
        m_restitutionThreshold = zero;
    if ( m_hitEventThreshold < zero )
        m_hitEventThreshold = zero;
    if ( m_sleepLinearThreshold < zero )
        m_sleepLinearThreshold = zero;
    if ( m_sleepAngularThreshold < zero )
        m_sleepAngularThreshold = zero;
    if ( m_timeToSleep < zero )
        m_timeToSleep = zero;
    if ( m_maxLinearSpeed < zero )
        m_maxLinearSpeed = zero;
    if ( m_minimumParallelBatchContacts < 1 )
        m_minimumParallelBatchContacts = 1;
    if ( m_minimumParallelBatchBodies < 1 )
        m_minimumParallelBatchBodies = 1;
    if ( PHYSICSDETERMINISM_BITEXACT == TKindTraits::DeterminismClass )
        m_determinism = true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTPhysicsWorldSettings< T >::GetEffectiveContactHertz( const T& timeStep ) const
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    if ( !( timeStep > zero ) || m_contactHertz <= zero )
        return zero;

    const UInt32 effectiveSubSteps = m_subStepCount > 0 ? m_subStepCount : 1;
    const T quarterSubStepRate = TMathTraits::FromInt32( static_cast< Int32 >( effectiveSubSteps ) ) / ( timeStep * TMathTraits::FromInt32( 4 ) );
    return m_contactHertz < quarterSubStepRate ? m_contactHertz : quarterSubStepRate;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::IsDeterministicEffective( void ) const
{GUCEF_TRACE;

    return PHYSICSDETERMINISM_BITEXACT == TKindTraits::DeterminismClass || m_determinism;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::WriteScalar( CORE::CDataNode& node, const char* name, const T& value )
{
    const CORE::CVariant variant = MATH::ComponentToVariant( value );
    return node.SetAttribute( CORE::CString( name ), variant, false );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr )
        return false;
    return MATH::ComponentFromVariant( attr->second, outValue );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr || !attr->second.IsInitialized() )
        return false;
    const UInt64 parsed = attr->second.AsUInt64( GUCEF_UINT64MAX );
    if ( parsed > GUCEF_UINT32MAX )
        return false;
    outValue = static_cast< UInt32 >( parsed );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::ReadBool( const CORE::CDataNode& node, const char* name, bool& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr || !attr->second.IsInitialized() )
        return false;
    outValue = attr->second.AsBool( outValue );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsWorldSettings< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsWorldSettings<" ) + TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = config.FindOrAddChild( SectionName, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == section )
        return false;
    return Serialize( *section );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode* section = config.FindChild( SectionName );
    if ( GUCEF_NULL == section )
        return false;
    return Deserialize( *section );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetName( SectionName );
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );

    CORE::CDataNode* gravityNode = node.FindOrAddChild( "gravity", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == gravityNode )
        return false;
    static const char* const axisNames[ 3 ] = { "x", "y", "z" };
    const T gravityComponents[ 3 ] = { m_gravity.x, m_gravity.y, m_gravity.z };
    if ( !MATH::SerializeComponents( *gravityNode, axisNames, gravityComponents ) )
        return false;

    if ( !node.SetAttribute( "subStepCount", m_subStepCount ) ||
         !node.SetAttribute( "relaxIterations", m_relaxIterations ) ||
         !WriteScalar( node, "contactHertz", m_contactHertz ) ||
         !WriteScalar( node, "contactDampingRatio", m_contactDampingRatio ) ||
         !WriteScalar( node, "jointHertz", m_jointHertz ) ||
         !WriteScalar( node, "jointDampingRatio", m_jointDampingRatio ) ||
         !WriteScalar( node, "maxContactPushVelocity", m_maxContactPushVelocity ) ||
         !WriteScalar( node, "linearSlop", m_linearSlop ) ||
         !WriteScalar( node, "speculativeDistance", m_speculativeDistance ) ||
         !WriteScalar( node, "restitutionThreshold", m_restitutionThreshold ) ||
         !WriteScalar( node, "hitEventThreshold", m_hitEventThreshold ) ||
         !WriteScalar( node, "sleepLinearThreshold", m_sleepLinearThreshold ) ||
         !WriteScalar( node, "sleepAngularThreshold", m_sleepAngularThreshold ) ||
         !WriteScalar( node, "timeToSleep", m_timeToSleep ) ||
         !WriteScalar( node, "maxLinearSpeed", m_maxLinearSpeed ) ||
         !node.SetAttribute( "enableSleep", m_enableSleep ) ||
         !node.SetAttribute( "enableContinuous", m_enableContinuous ) ||
         !node.SetAttribute( "enableWarmStarting", m_enableWarmStarting ) ||
         !node.SetAttribute( "bodyCapacity", m_bodyCapacity ) ||
         !node.SetAttribute( "colliderCapacity", m_colliderCapacity ) ||
         !node.SetAttribute( "contactCapacity", m_contactCapacity ) ||
         !node.SetAttribute( "jointCapacity", m_jointCapacity ) ||
         !node.SetAttribute( "fixedCapacity", m_fixedCapacity ) ||
         !node.SetAttribute( "determinism", m_determinism ) ||
         !node.SetAttribute( "dimension", static_cast< UInt32 >( m_dimension ) ) ||
         !node.SetAttribute( "minimumParallelBatchContacts", m_minimumParallelBatchContacts ) ||
         !node.SetAttribute( "minimumParallelBatchBodies", m_minimumParallelBatchBodies ) )
    {
        return false;
    }

    CORE::CDataNode* layerMatrixNode = node.FindOrAddChild( "layerMatrix", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == layerMatrixNode )
        return false;
    if ( !m_layerMatrix.Serialize( *layerMatrixNode ) )
        return false;
    layerMatrixNode->SetName( "layerMatrix" );

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsWorldSettings< T >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CTPhysicsWorldSettings parsed( *this );

    const CORE::CDataNode* gravityNode = node.FindChild( "gravity" );
    if ( GUCEF_NULL != gravityNode )
    {
        static const char* const axisNames[ 3 ] = { "x", "y", "z" };
        T gravityComponents[ 3 ] = { parsed.m_gravity.x, parsed.m_gravity.y, parsed.m_gravity.z };
        if ( !MATH::DeserializeComponents( *gravityNode, axisNames, gravityComponents ) )
            return false;
        parsed.m_gravity = TVector3( gravityComponents[ 0 ], gravityComponents[ 1 ], gravityComponents[ 2 ] );
    }

    if ( node.IsAttribute( "subStepCount" ) && !ReadUInt32( node, "subStepCount", parsed.m_subStepCount ) )
        return false;
    if ( node.IsAttribute( "relaxIterations" ) && !ReadUInt32( node, "relaxIterations", parsed.m_relaxIterations ) )
        return false;
    if ( node.IsAttribute( "contactHertz" ) && !ReadScalar( node, "contactHertz", parsed.m_contactHertz ) )
        return false;
    if ( node.IsAttribute( "contactDampingRatio" ) && !ReadScalar( node, "contactDampingRatio", parsed.m_contactDampingRatio ) )
        return false;
    if ( node.IsAttribute( "jointHertz" ) && !ReadScalar( node, "jointHertz", parsed.m_jointHertz ) )
        return false;
    if ( node.IsAttribute( "jointDampingRatio" ) && !ReadScalar( node, "jointDampingRatio", parsed.m_jointDampingRatio ) )
        return false;
    if ( node.IsAttribute( "maxContactPushVelocity" ) && !ReadScalar( node, "maxContactPushVelocity", parsed.m_maxContactPushVelocity ) )
        return false;
    if ( node.IsAttribute( "linearSlop" ) && !ReadScalar( node, "linearSlop", parsed.m_linearSlop ) )
        return false;
    if ( node.IsAttribute( "speculativeDistance" ) && !ReadScalar( node, "speculativeDistance", parsed.m_speculativeDistance ) )
        return false;
    if ( node.IsAttribute( "restitutionThreshold" ) && !ReadScalar( node, "restitutionThreshold", parsed.m_restitutionThreshold ) )
        return false;
    if ( node.IsAttribute( "hitEventThreshold" ) && !ReadScalar( node, "hitEventThreshold", parsed.m_hitEventThreshold ) )
        return false;
    if ( node.IsAttribute( "sleepLinearThreshold" ) && !ReadScalar( node, "sleepLinearThreshold", parsed.m_sleepLinearThreshold ) )
        return false;
    if ( node.IsAttribute( "sleepAngularThreshold" ) && !ReadScalar( node, "sleepAngularThreshold", parsed.m_sleepAngularThreshold ) )
        return false;
    if ( node.IsAttribute( "timeToSleep" ) && !ReadScalar( node, "timeToSleep", parsed.m_timeToSleep ) )
        return false;
    if ( node.IsAttribute( "maxLinearSpeed" ) && !ReadScalar( node, "maxLinearSpeed", parsed.m_maxLinearSpeed ) )
        return false;
    if ( node.IsAttribute( "enableSleep" ) && !ReadBool( node, "enableSleep", parsed.m_enableSleep ) )
        return false;
    if ( node.IsAttribute( "enableContinuous" ) && !ReadBool( node, "enableContinuous", parsed.m_enableContinuous ) )
        return false;
    if ( node.IsAttribute( "enableWarmStarting" ) && !ReadBool( node, "enableWarmStarting", parsed.m_enableWarmStarting ) )
        return false;
    if ( node.IsAttribute( "bodyCapacity" ) && !ReadUInt32( node, "bodyCapacity", parsed.m_bodyCapacity ) )
        return false;
    if ( node.IsAttribute( "colliderCapacity" ) && !ReadUInt32( node, "colliderCapacity", parsed.m_colliderCapacity ) )
        return false;
    if ( node.IsAttribute( "contactCapacity" ) && !ReadUInt32( node, "contactCapacity", parsed.m_contactCapacity ) )
        return false;
    if ( node.IsAttribute( "jointCapacity" ) && !ReadUInt32( node, "jointCapacity", parsed.m_jointCapacity ) )
        return false;
    if ( node.IsAttribute( "fixedCapacity" ) && !ReadBool( node, "fixedCapacity", parsed.m_fixedCapacity ) )
        return false;
    if ( node.IsAttribute( "determinism" ) && !ReadBool( node, "determinism", parsed.m_determinism ) )
        return false;
    if ( node.IsAttribute( "dimension" ) )
    {
        UInt32 dimValue = 0;
        if ( !ReadUInt32( node, "dimension", dimValue ) || dimValue > static_cast< UInt32 >( PHYSICSDIMENSION_2D ) )
            return false;
        parsed.m_dimension = static_cast< TPhysicsDimension >( dimValue );
    }
    if ( node.IsAttribute( "minimumParallelBatchContacts" ) && !ReadUInt32( node, "minimumParallelBatchContacts", parsed.m_minimumParallelBatchContacts ) )
        return false;
    if ( node.IsAttribute( "minimumParallelBatchBodies" ) && !ReadUInt32( node, "minimumParallelBatchBodies", parsed.m_minimumParallelBatchBodies ) )
        return false;

    const CORE::CDataNode* layerMatrixNode = node.FindChild( "layerMatrix" );
    if ( GUCEF_NULL != layerMatrixNode )
    {
        if ( !parsed.m_layerMatrix.Deserialize( *layerMatrixNode ) )
            return false;
    }

    parsed.Clamp();
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsWorldSettings< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsWorldSettings< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsWorldSettings< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

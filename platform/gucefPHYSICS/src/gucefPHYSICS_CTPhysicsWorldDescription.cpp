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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsWorldDescription.h"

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

template < typename T, typename TPosition >
const char* CTPhysicsWorldDescription< T, TPosition >::ClassTypeName = "GUCEF::PHYSICS::CTPhysicsWorldDescription";

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorldDescription< T, TPosition >::CTPhysicsWorldDescription( void )
    : CORE::CIDataNodeSerializable()
    , m_settings()
    , m_bodies()
    , m_joints()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorldDescription< T, TPosition >::CTPhysicsWorldDescription( const CTPhysicsWorldDescription& src )
    : CORE::CIDataNodeSerializable( src )
    , m_settings( src.m_settings )
    , m_bodies( src.m_bodies )
    , m_joints( src.m_joints )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorldDescription< T, TPosition >::~CTPhysicsWorldDescription()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorldDescription< T, TPosition >&
CTPhysicsWorldDescription< T, TPosition >::operator=( const CTPhysicsWorldDescription& src )
{
    if ( this != &src )
    {
        m_settings = src.m_settings;
        m_bodies = src.m_bodies;
        m_joints = src.m_joints;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorldDescription< T, TPosition >::Clear( void )
{
    m_settings.ResetToDefaults();
    m_bodies.clear();
    m_joints.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorldDescription< T, TPosition >::Capture( const TWorld& world )
{GUCEF_TRACE;

    Clear();
    m_settings = world.GetSettings();

    const size_t recCount = world.m_bodyRecords.size();
    GUCEF::vector< UInt64 > bodyIndexToUserId( recCount, 0ULL );
    GUCEF::vector< bool > bodyIndexAlive( recCount, false );

    for ( size_t i = 0; i < recCount; ++i )
    {
        const typename TWorld::SBodyRecord& rec = world.m_bodyRecords[ i ];
        if ( !rec.alive || GUCEF_NULL == rec.body )
            continue;

        const SPhysicsObjectId id = SPhysicsObjectId::Make( static_cast< UInt32 >( i ), rec.generation );
        const TBody& body = *rec.body;

        TBodyDesc desc;
        desc.m_bodyType = body.GetBodyType();
        desc.m_initialTransform = world.GetBodyTransform( id );
        desc.m_useNodeTransform = false;
        desc.m_linearVelocity = world.GetBodyLinearVelocity( id );
        desc.m_angularVelocity = world.GetBodyAngularVelocity( id );
        desc.m_linearDamping = world.GetBodyLinearDamping( id );
        desc.m_angularDamping = world.GetBodyAngularDamping( id );
        desc.m_gravityScale = world.GetBodyGravityScale( id );
        desc.m_dofMask = world.GetBodyDofMask( id );
        desc.m_motionQuality = rec.motionQuality;
        desc.m_flags = world.GetBodyFlags( id );
        desc.m_authority = rec.authority;
        desc.m_overrideMassProperties = rec.explicitMassOverride;
        desc.m_massProperties = world.GetBodyMassProperties( id );
        desc.m_userId = body.GetUserId();

        if ( world.IsBodySleeping( id ) )
            desc.m_flags |= PHYSICSBODY_START_ASLEEP;
        else
            desc.m_flags &= ~static_cast< UInt32 >( PHYSICSBODY_START_ASLEEP );

        const UInt32 colCount = body.GetColliderCount();
        desc.m_colliders.reserve( colCount );
        for ( UInt32 ci = 0U; ci < colCount; ++ci )
        {
            const typename TBody::TCollider* col = body.GetCollider( ci );
            if ( GUCEF_NULL == col || !col->m_active )
                continue;
            CTPhysicsColliderDesc< T > cdesc;
            cdesc.m_shape = col->m_shape;
            cdesc.m_localTransform = col->m_localTransform;
            cdesc.m_material = col->m_material;
            cdesc.m_filter = col->m_filter;
            cdesc.m_flags = col->m_flags;
            cdesc.m_userId = col->m_userId;
            desc.m_colliders.push_back( cdesc );
        }

        m_bodies.push_back( desc );
        bodyIndexToUserId[ i ] = desc.m_userId;
        bodyIndexAlive[ i ] = true;
    }

    const GUCEF::vector< typename TWorld::TJointSolver::SJointRecord >& jRecs = world.m_jointSolver.GetRecords();
    for ( size_t ji = 0; ji < jRecs.size(); ++ji )
    {
        const typename TWorld::TJointSolver::SJointRecord& jr = jRecs[ ji ];
        if ( !jr.alive || jr.broken )
            continue;

        TJointEntry entry;
        entry.jointType = jr.type;
        entry.userId = jr.userId;
        entry.hasBodyA = jr.bodyIdA.IsValid() && jr.bodyIdA.index < static_cast< UInt32 >( recCount ) && bodyIndexAlive[ jr.bodyIdA.index ];
        entry.bodyUserIdA = entry.hasBodyA ? bodyIndexToUserId[ jr.bodyIdA.index ] : 0ULL;
        entry.hasBodyB = jr.bodyIdB.IsValid() && jr.bodyIdB.index < static_cast< UInt32 >( recCount ) && bodyIndexAlive[ jr.bodyIdB.index ];
        entry.bodyUserIdB = entry.hasBodyB ? bodyIndexToUserId[ jr.bodyIdB.index ] : 0ULL;
        entry.collideConnected = jr.collideConnected;
        entry.enabled = jr.enabled;
        entry.localAnchorA = jr.localAnchorA;
        entry.localAnchorB = jr.localAnchorB;
        entry.localBasisA = jr.localBasisA;
        entry.localBasisB = jr.localBasisB;
        entry.breakForce = jr.breakForce;
        entry.breakTorque = jr.breakTorque;
        entry.hertz = jr.hertz;
        entry.dampingRatio = jr.dampingRatio;
        entry.linearHertz = jr.linearHertz;
        entry.linearDampingRatio = jr.linearDampingRatio;
        entry.angularHertz = jr.angularHertz;
        entry.angularDampingRatio = jr.angularDampingRatio;
        entry.minLength = jr.minLength;
        entry.maxLength = jr.maxLength;
        entry.swingLimitY = jr.swingLimitY;
        entry.swingLimitZ = jr.swingLimitZ;
        entry.twistMin = jr.twistMin;
        entry.twistMax = jr.twistMax;
        entry.angularFriction = jr.angularFriction;
        entry.enableSwingLimit = jr.enableSwingLimit;
        entry.enableTwistLimit = jr.enableTwistLimit;
        entry.linearOffset = jr.linearOffset;
        entry.angularOffset = jr.angularOffset;
        entry.motorMaxForce = jr.motorMaxForce;
        entry.motorMaxTorque = jr.motorMaxTorque;
        entry.correctionFactor = jr.correctionFactor;
        entry.steeringAngle = jr.steeringAngle;
        entry.enableSteering = jr.enableSteering;
        entry.targetPosition = jr.targetPosition;
        for ( UInt32 a = 0U; a < 3U; ++a )
        {
            entry.linearModes[ a ] = jr.linearModes[ a ];
            entry.angularModes[ a ] = jr.angularModes[ a ];
            entry.linearLimits[ a ] = jr.linearLimits[ a ];
            entry.angularLimits[ a ] = jr.angularLimits[ a ];
            entry.linearMotors[ a ] = jr.linearMotors[ a ];
            entry.angularMotors[ a ] = jr.angularMotors[ a ];
            entry.linearSprings[ a ] = jr.linearSprings[ a ];
            entry.angularSprings[ a ] = jr.angularSprings[ a ];
        }

        m_joints.push_back( entry );
    }

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorldDescription< T, TPosition >::AddJointFromEntry( TWorld& world,
                                                              const TJointEntry& entry,
                                                              const SPhysicsObjectId& idA,
                                                              const SPhysicsObjectId& idB )
{
    CTFixedJointDesc< T > fixedD;
    CTHingeJointDesc< T > hingeD;
    CTSliderJointDesc< T > sliderD;
    CTBallJointDesc< T > ballD;
    CTDistanceJointDesc< T > distD;
    CTConeTwistJointDesc< T > coneD;
    CTSixDofJointDesc< T > sixD;
    CTMotorJointDesc< T > motD;
    CTWheelJointDesc< T > wheelD;
    CTTargetJointDesc< T > tgtD;

    CTJointDescBase< T >* base = GUCEF_NULL;
    switch ( entry.jointType )
    {
        case PHYSICSJOINT_FIXED:
            fixedD.m_linearHertz = entry.linearHertz;
            fixedD.m_linearDampingRatio = entry.linearDampingRatio;
            fixedD.m_angularHertz = entry.angularHertz;
            fixedD.m_angularDampingRatio = entry.angularDampingRatio;
            base = &fixedD;
            break;
        case PHYSICSJOINT_HINGE:
            hingeD.m_limit = entry.angularLimits[ 0 ];
            hingeD.m_motor = entry.angularMotors[ 0 ];
            hingeD.m_spring = entry.angularSprings[ 0 ];
            base = &hingeD;
            break;
        case PHYSICSJOINT_SLIDER:
            sliderD.m_limit = entry.linearLimits[ 0 ];
            sliderD.m_motor = entry.linearMotors[ 0 ];
            sliderD.m_spring = entry.linearSprings[ 0 ];
            base = &sliderD;
            break;
        case PHYSICSJOINT_BALL:
            base = &ballD;
            break;
        case PHYSICSJOINT_DISTANCE:
            distD.m_minLength = entry.minLength;
            distD.m_maxLength = entry.maxLength;
            distD.m_spring = entry.linearSprings[ 0 ];
            distD.m_motor = entry.linearMotors[ 0 ];
            base = &distD;
            break;
        case PHYSICSJOINT_CONE_TWIST:
            coneD.m_swingLimitY = entry.swingLimitY;
            coneD.m_swingLimitZ = entry.swingLimitZ;
            coneD.m_twistMin = entry.twistMin;
            coneD.m_twistMax = entry.twistMax;
            coneD.m_angularFriction = entry.angularFriction;
            coneD.m_enableSwingLimit = entry.enableSwingLimit;
            coneD.m_enableTwistLimit = entry.enableTwistLimit;
            base = &coneD;
            break;
        case PHYSICSJOINT_SIX_DOF:
            for ( UInt32 a = 0U; a < 3U; ++a )
            {
                sixD.m_linearModes[ a ] = entry.linearModes[ a ];
                sixD.m_angularModes[ a ] = entry.angularModes[ a ];
                sixD.m_linearLimits[ a ] = entry.linearLimits[ a ];
                sixD.m_angularLimits[ a ] = entry.angularLimits[ a ];
                sixD.m_linearMotors[ a ] = entry.linearMotors[ a ];
                sixD.m_angularMotors[ a ] = entry.angularMotors[ a ];
                sixD.m_linearSprings[ a ] = entry.linearSprings[ a ];
                sixD.m_angularSprings[ a ] = entry.angularSprings[ a ];
            }
            base = &sixD;
            break;
        case PHYSICSJOINT_MOTOR:
            motD.m_linearOffset = entry.linearOffset;
            motD.m_angularOffset = entry.angularOffset;
            motD.m_maxForce = entry.motorMaxForce;
            motD.m_maxTorque = entry.motorMaxTorque;
            motD.m_correctionFactor = entry.correctionFactor;
            base = &motD;
            break;
        case PHYSICSJOINT_WHEEL:
            wheelD.m_suspensionLimit = entry.linearLimits[ 1 ];
            wheelD.m_suspensionSpring = entry.linearSprings[ 1 ];
            wheelD.m_spinMotor = entry.angularMotors[ 2 ];
            wheelD.m_steeringAngle = entry.steeringAngle;
            wheelD.m_enableSteering = entry.enableSteering;
            base = &wheelD;
            break;
        case PHYSICSJOINT_TARGET:
            tgtD.m_targetPosition = entry.targetPosition;
            tgtD.m_maxForce = entry.motorMaxForce;
            tgtD.m_spring = entry.linearSprings[ 0 ];
            base = &tgtD;
            break;
        default:
            return PHYSICSRESULT_INVALID_ARGUMENT;
    }

    base->m_bodyIdA = idA;
    base->m_bodyIdB = idB;
    base->m_userId = entry.userId;
    base->m_collideConnected = entry.collideConnected;
    base->m_enabled = entry.enabled;
    base->m_localAnchorA = entry.localAnchorA;
    base->m_localAnchorB = entry.localAnchorB;
    base->m_localBasisA = entry.localBasisA;
    base->m_localBasisB = entry.localBasisB;
    base->m_breakForce = entry.breakForce;
    base->m_breakTorque = entry.breakTorque;
    base->m_hertz = entry.hertz;
    base->m_dampingRatio = entry.dampingRatio;

    return world.AddJoint( *base, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorldDescription< T, TPosition >::Instantiate( TWorld& world, TBodyBinder& binder ) const
{GUCEF_TRACE;

    if ( !world.ApplySettings( m_settings ) )
        return PHYSICSRESULT_INVALID_STATE;

    GUCEF::vector< UInt64 > boundUserIds;
    GUCEF::vector< SPhysicsObjectId > boundIds;
    boundUserIds.reserve( m_bodies.size() );
    boundIds.reserve( m_bodies.size() );

    for ( size_t i = 0; i < m_bodies.size(); ++i )
    {
        const TBodyDesc& desc = m_bodies[ i ];
        TBody* body = binder.BindBody( desc.m_userId, desc );
        if ( GUCEF_NULL == body )
            return PHYSICSRESULT_NOT_FOUND;

        const TPhysicsResult addRes = world.AddBody( *body, desc );
        if ( PHYSICSRESULT_SUCCESS != addRes )
            return addRes;

        boundUserIds.push_back( desc.m_userId );
        boundIds.push_back( body->GetId() );
    }

    for ( size_t ji = 0; ji < m_joints.size(); ++ji )
    {
        const TJointEntry& entry = m_joints[ ji ];
        SPhysicsObjectId idA = SPhysicsObjectId::Invalid();
        SPhysicsObjectId idB = SPhysicsObjectId::Invalid();

        if ( entry.hasBodyA )
        {
            bool foundA = false;
            for ( size_t k = 0; k < boundUserIds.size(); ++k )
            {
                if ( boundUserIds[ k ] == entry.bodyUserIdA )
                {
                    idA = boundIds[ k ];
                    foundA = true;
                    break;
                }
            }
            if ( !foundA )
                return PHYSICSRESULT_NOT_FOUND;
        }
        if ( entry.hasBodyB )
        {
            bool foundB = false;
            for ( size_t k = 0; k < boundUserIds.size(); ++k )
            {
                if ( boundUserIds[ k ] == entry.bodyUserIdB )
                {
                    idB = boundIds[ k ];
                    foundB = true;
                    break;
                }
            }
            if ( !foundB )
                return PHYSICSRESULT_NOT_FOUND;
        }

        const TPhysicsResult jRes = AddJointFromEntry( world, entry, idA, idB );
        if ( PHYSICSRESULT_SUCCESS != jRes )
            return jRes;
    }

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteScalar( CORE::CDataNode& node, const char* name, const T& value )
{
    const CORE::CVariant variant = MATH::ComponentToVariant( value );
    return node.SetAttribute( CORE::CString( name ), variant, false );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr )
        return false;
    return MATH::ComponentFromVariant( attr->second, outValue );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteVec3( CORE::CDataNode& node, const char* prefix, const MATH::CTVector3D< T >& v )
{
    const CORE::CString p( prefix );
    return WriteScalar( node, ( p + "X" ).C_String(), v.x ) &&
           WriteScalar( node, ( p + "Y" ).C_String(), v.y ) &&
           WriteScalar( node, ( p + "Z" ).C_String(), v.z );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadVec3( const CORE::CDataNode& node, const char* prefix, MATH::CTVector3D< T >& outV )
{
    const CORE::CString p( prefix );
    return ReadScalar( node, ( p + "X" ).C_String(), outV.x ) &&
           ReadScalar( node, ( p + "Y" ).C_String(), outV.y ) &&
           ReadScalar( node, ( p + "Z" ).C_String(), outV.z );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteQuat( CORE::CDataNode& node, const char* prefix, const MATH::CTQuaternion< T >& q )
{
    const CORE::CString p( prefix );
    return WriteScalar( node, ( p + "X" ).C_String(), q.x ) &&
           WriteScalar( node, ( p + "Y" ).C_String(), q.y ) &&
           WriteScalar( node, ( p + "Z" ).C_String(), q.z ) &&
           WriteScalar( node, ( p + "W" ).C_String(), q.w );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadQuat( const CORE::CDataNode& node, const char* prefix, MATH::CTQuaternion< T >& outQ )
{
    const CORE::CString p( prefix );
    return ReadScalar( node, ( p + "X" ).C_String(), outQ.x ) &&
           ReadScalar( node, ( p + "Y" ).C_String(), outQ.y ) &&
           ReadScalar( node, ( p + "Z" ).C_String(), outQ.z ) &&
           ReadScalar( node, ( p + "W" ).C_String(), outQ.w );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteLimit( CORE::CDataNode& node, const char* prefix, const CTJointLimit< T >& lim )
{
    const CORE::CString p( prefix );
    return node.SetAttribute( p + "En", lim.m_enabled ? 1U : 0U ) &&
           WriteScalar( node, ( p + "Lo" ).C_String(), lim.m_lower ) &&
           WriteScalar( node, ( p + "Hi" ).C_String(), lim.m_upper ) &&
           WriteScalar( node, ( p + "St" ).C_String(), lim.m_stiffness ) &&
           WriteScalar( node, ( p + "Da" ).C_String(), lim.m_damping ) &&
           WriteScalar( node, ( p + "Re" ).C_String(), lim.m_restitution );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadLimit( const CORE::CDataNode& node, const char* prefix, CTJointLimit< T >& outLim )
{
    const CORE::CString p( prefix );
    const CORE::CDataNode::TKeyValuePair* en = node.GetAttribute( p + "En" );
    if ( GUCEF_NULL == en )
        return false;
    outLim.m_enabled = ( en->second.AsUInt32( 0U ) != 0U );
    return ReadScalar( node, ( p + "Lo" ).C_String(), outLim.m_lower ) &&
           ReadScalar( node, ( p + "Hi" ).C_String(), outLim.m_upper ) &&
           ReadScalar( node, ( p + "St" ).C_String(), outLim.m_stiffness ) &&
           ReadScalar( node, ( p + "Da" ).C_String(), outLim.m_damping ) &&
           ReadScalar( node, ( p + "Re" ).C_String(), outLim.m_restitution );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteMotor( CORE::CDataNode& node, const char* prefix, const CTJointMotor< T >& mot )
{
    const CORE::CString p( prefix );
    return node.SetAttribute( p + "Mode", static_cast< UInt32 >( mot.m_mode ) ) &&
           WriteScalar( node, ( p + "Vel" ).C_String(), mot.m_targetVelocity ) &&
           WriteScalar( node, ( p + "Pos" ).C_String(), mot.m_targetPosition ) &&
           WriteScalar( node, ( p + "MaxF" ).C_String(), mot.m_maxForce ) &&
           WriteScalar( node, ( p + "MaxT" ).C_String(), mot.m_maxTorque ) &&
           WriteScalar( node, ( p + "St" ).C_String(), mot.m_stiffness ) &&
           WriteScalar( node, ( p + "Da" ).C_String(), mot.m_damping );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadMotor( const CORE::CDataNode& node, const char* prefix, CTJointMotor< T >& outMot )
{
    const CORE::CString p( prefix );
    const CORE::CDataNode::TKeyValuePair* md = node.GetAttribute( p + "Mode" );
    if ( GUCEF_NULL == md )
        return false;
    outMot.m_mode = static_cast< TPhysicsJointMotorMode >( md->second.AsUInt32( 0U ) );
    return ReadScalar( node, ( p + "Vel" ).C_String(), outMot.m_targetVelocity ) &&
           ReadScalar( node, ( p + "Pos" ).C_String(), outMot.m_targetPosition ) &&
           ReadScalar( node, ( p + "MaxF" ).C_String(), outMot.m_maxForce ) &&
           ReadScalar( node, ( p + "MaxT" ).C_String(), outMot.m_maxTorque ) &&
           ReadScalar( node, ( p + "St" ).C_String(), outMot.m_stiffness ) &&
           ReadScalar( node, ( p + "Da" ).C_String(), outMot.m_damping );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::WriteSpring( CORE::CDataNode& node, const char* prefix, const CTJointSpring< T >& spr )
{
    const CORE::CString p( prefix );
    return node.SetAttribute( p + "En", spr.m_enabled ? 1U : 0U ) &&
           WriteScalar( node, ( p + "Hz" ).C_String(), spr.m_hertz ) &&
           WriteScalar( node, ( p + "Damp" ).C_String(), spr.m_dampingRatio );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::ReadSpring( const CORE::CDataNode& node, const char* prefix, CTJointSpring< T >& outSpr )
{
    const CORE::CString p( prefix );
    const CORE::CDataNode::TKeyValuePair* en = node.GetAttribute( p + "En" );
    if ( GUCEF_NULL == en )
        return false;
    outSpr.m_enabled = ( en->second.AsUInt32( 0U ) != 0U );
    return ReadScalar( node, ( p + "Hz" ).C_String(), outSpr.m_hertz ) &&
           ReadScalar( node, ( p + "Damp" ).C_String(), outSpr.m_dampingRatio );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::SerializeJointEntry( CORE::CDataNode& node, const TJointEntry& entry )
{
    bool ok = node.SetAttribute( "type", static_cast< UInt32 >( entry.jointType ) ) &&
              node.SetAttribute( "userId", entry.userId ) &&
              node.SetAttribute( "hasBodyA", entry.hasBodyA ? 1U : 0U ) &&
              node.SetAttribute( "bodyUserIdA", entry.bodyUserIdA ) &&
              node.SetAttribute( "hasBodyB", entry.hasBodyB ? 1U : 0U ) &&
              node.SetAttribute( "bodyUserIdB", entry.bodyUserIdB ) &&
              node.SetAttribute( "collideConnected", entry.collideConnected ? 1U : 0U ) &&
              node.SetAttribute( "enabled", entry.enabled ? 1U : 0U ) &&
              WriteVec3( node, "ancA", entry.localAnchorA ) &&
              WriteVec3( node, "ancB", entry.localAnchorB ) &&
              WriteQuat( node, "basA", entry.localBasisA ) &&
              WriteQuat( node, "basB", entry.localBasisB ) &&
              WriteScalar( node, "breakForce", entry.breakForce ) &&
              WriteScalar( node, "breakTorque", entry.breakTorque ) &&
              WriteScalar( node, "hertz", entry.hertz ) &&
              WriteScalar( node, "dampingRatio", entry.dampingRatio ) &&
              WriteScalar( node, "linearHertz", entry.linearHertz ) &&
              WriteScalar( node, "linearDampingRatio", entry.linearDampingRatio ) &&
              WriteScalar( node, "angularHertz", entry.angularHertz ) &&
              WriteScalar( node, "angularDampingRatio", entry.angularDampingRatio ) &&
              WriteScalar( node, "minLength", entry.minLength ) &&
              WriteScalar( node, "maxLength", entry.maxLength ) &&
              WriteScalar( node, "swingLimitY", entry.swingLimitY ) &&
              WriteScalar( node, "swingLimitZ", entry.swingLimitZ ) &&
              WriteScalar( node, "twistMin", entry.twistMin ) &&
              WriteScalar( node, "twistMax", entry.twistMax ) &&
              WriteScalar( node, "angularFriction", entry.angularFriction ) &&
              node.SetAttribute( "enableSwingLimit", entry.enableSwingLimit ? 1U : 0U ) &&
              node.SetAttribute( "enableTwistLimit", entry.enableTwistLimit ? 1U : 0U ) &&
              WriteVec3( node, "linOff", entry.linearOffset ) &&
              WriteQuat( node, "angOff", entry.angularOffset ) &&
              WriteScalar( node, "motorMaxForce", entry.motorMaxForce ) &&
              WriteScalar( node, "motorMaxTorque", entry.motorMaxTorque ) &&
              WriteScalar( node, "correctionFactor", entry.correctionFactor ) &&
              WriteScalar( node, "steeringAngle", entry.steeringAngle ) &&
              node.SetAttribute( "enableSteering", entry.enableSteering ? 1U : 0U ) &&
              WriteVec3( node, "tgtPos", entry.targetPosition );
    if ( !ok )
        return false;

    for ( UInt32 a = 0U; a < 3U; ++a )
    {
        const CORE::CString idx = CORE::ToString( a );
        ok = ok &&
             node.SetAttribute( CORE::CString( "lm" ) + idx, static_cast< UInt32 >( entry.linearModes[ a ] ) ) &&
             node.SetAttribute( CORE::CString( "am" ) + idx, static_cast< UInt32 >( entry.angularModes[ a ] ) ) &&
             WriteLimit( node, ( CORE::CString( "ll" ) + idx ).C_String(), entry.linearLimits[ a ] ) &&
             WriteLimit( node, ( CORE::CString( "al" ) + idx ).C_String(), entry.angularLimits[ a ] ) &&
             WriteMotor( node, ( CORE::CString( "lmo" ) + idx ).C_String(), entry.linearMotors[ a ] ) &&
             WriteMotor( node, ( CORE::CString( "amo" ) + idx ).C_String(), entry.angularMotors[ a ] ) &&
             WriteSpring( node, ( CORE::CString( "ls" ) + idx ).C_String(), entry.linearSprings[ a ] ) &&
             WriteSpring( node, ( CORE::CString( "as" ) + idx ).C_String(), entry.angularSprings[ a ] );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::DeserializeJointEntry( const CORE::CDataNode& node, TJointEntry& outEntry )
{
    TJointEntry parsed;
    const CORE::CDataNode::TKeyValuePair* attrType = node.GetAttribute( "type" );
    if ( GUCEF_NULL == attrType )
        return false;
    parsed.jointType = static_cast< TPhysicsJointType >( attrType->second.AsUInt32( 0U ) );
    if ( parsed.jointType == PHYSICSJOINT_UNKNOWN || parsed.jointType >= PHYSICSJOINT_COUNT )
        return false;

    parsed.userId = node.GetAttributeValueOrChildValueByName( "userId" ).AsUInt64( 0ULL );
    parsed.hasBodyA = ( node.GetAttributeValueOrChildValueByName( "hasBodyA" ).AsUInt32( 0U ) != 0U );
    parsed.bodyUserIdA = node.GetAttributeValueOrChildValueByName( "bodyUserIdA" ).AsUInt64( 0ULL );
    parsed.hasBodyB = ( node.GetAttributeValueOrChildValueByName( "hasBodyB" ).AsUInt32( 0U ) != 0U );
    parsed.bodyUserIdB = node.GetAttributeValueOrChildValueByName( "bodyUserIdB" ).AsUInt64( 0ULL );
    parsed.collideConnected = ( node.GetAttributeValueOrChildValueByName( "collideConnected" ).AsUInt32( 0U ) != 0U );
    parsed.enabled = ( node.GetAttributeValueOrChildValueByName( "enabled" ).AsUInt32( 1U ) != 0U );
    parsed.enableSwingLimit = ( node.GetAttributeValueOrChildValueByName( "enableSwingLimit" ).AsUInt32( 0U ) != 0U );
    parsed.enableTwistLimit = ( node.GetAttributeValueOrChildValueByName( "enableTwistLimit" ).AsUInt32( 0U ) != 0U );
    parsed.enableSteering = ( node.GetAttributeValueOrChildValueByName( "enableSteering" ).AsUInt32( 0U ) != 0U );

    bool ok = ReadVec3( node, "ancA", parsed.localAnchorA ) &&
              ReadVec3( node, "ancB", parsed.localAnchorB ) &&
              ReadQuat( node, "basA", parsed.localBasisA ) &&
              ReadQuat( node, "basB", parsed.localBasisB ) &&
              ReadScalar( node, "breakForce", parsed.breakForce ) &&
              ReadScalar( node, "breakTorque", parsed.breakTorque ) &&
              ReadScalar( node, "hertz", parsed.hertz ) &&
              ReadScalar( node, "dampingRatio", parsed.dampingRatio ) &&
              ReadScalar( node, "linearHertz", parsed.linearHertz ) &&
              ReadScalar( node, "linearDampingRatio", parsed.linearDampingRatio ) &&
              ReadScalar( node, "angularHertz", parsed.angularHertz ) &&
              ReadScalar( node, "angularDampingRatio", parsed.angularDampingRatio ) &&
              ReadScalar( node, "minLength", parsed.minLength ) &&
              ReadScalar( node, "maxLength", parsed.maxLength ) &&
              ReadScalar( node, "swingLimitY", parsed.swingLimitY ) &&
              ReadScalar( node, "swingLimitZ", parsed.swingLimitZ ) &&
              ReadScalar( node, "twistMin", parsed.twistMin ) &&
              ReadScalar( node, "twistMax", parsed.twistMax ) &&
              ReadScalar( node, "angularFriction", parsed.angularFriction ) &&
              ReadVec3( node, "linOff", parsed.linearOffset ) &&
              ReadQuat( node, "angOff", parsed.angularOffset ) &&
              ReadScalar( node, "motorMaxForce", parsed.motorMaxForce ) &&
              ReadScalar( node, "motorMaxTorque", parsed.motorMaxTorque ) &&
              ReadScalar( node, "correctionFactor", parsed.correctionFactor ) &&
              ReadScalar( node, "steeringAngle", parsed.steeringAngle ) &&
              ReadVec3( node, "tgtPos", parsed.targetPosition );
    if ( !ok )
        return false;

    for ( UInt32 a = 0U; a < 3U; ++a )
    {
        const CORE::CString idx = CORE::ToString( a );
        parsed.linearModes[ a ] = static_cast< TPhysicsJointAxisMode >( node.GetAttributeValueOrChildValueByName( CORE::CString( "lm" ) + idx ).AsUInt32( 0U ) );
        parsed.angularModes[ a ] = static_cast< TPhysicsJointAxisMode >( node.GetAttributeValueOrChildValueByName( CORE::CString( "am" ) + idx ).AsUInt32( 0U ) );
        ok = ok &&
             ReadLimit( node, ( CORE::CString( "ll" ) + idx ).C_String(), parsed.linearLimits[ a ] ) &&
             ReadLimit( node, ( CORE::CString( "al" ) + idx ).C_String(), parsed.angularLimits[ a ] ) &&
             ReadMotor( node, ( CORE::CString( "lmo" ) + idx ).C_String(), parsed.linearMotors[ a ] ) &&
             ReadMotor( node, ( CORE::CString( "amo" ) + idx ).C_String(), parsed.angularMotors[ a ] ) &&
             ReadSpring( node, ( CORE::CString( "ls" ) + idx ).C_String(), parsed.linearSprings[ a ] ) &&
             ReadSpring( node, ( CORE::CString( "as" ) + idx ).C_String(), parsed.angularSprings[ a ] );
    }
    if ( !ok )
        return false;

    outEntry = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::Serialize( CORE::CDataNode& domRootNode ) const
{
    CORE::CDataNodeSerializableSettings settings;
    return Serialize( domRootNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::Deserialize( const CORE::CDataNode& domRootNode )
{
    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( domRootNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::Serialize( CORE::CDataNode& domRootNode,
                                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.Clear();
    domRootNode.SetName( "PhysicsWorldDescription" );
    domRootNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    domRootNode.SetAttribute( "kind", CTPhysicsKindTraits< T >::GetKindName() );

    CORE::CDataNode* settingsNode = domRootNode.AddChild( TSettings::SectionName );
    if ( GUCEF_NULL == settingsNode || !m_settings.Serialize( *settingsNode ) )
        return false;

    CORE::CDataNode* bodiesNode = domRootNode.AddChild( "bodies", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == bodiesNode )
        return false;
    for ( size_t i = 0; i < m_bodies.size(); ++i )
    {
        CORE::CDataNode* bn = bodiesNode->AddChild( "body", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == bn || !m_bodies[ i ].Serialize( *bn, settings ) )
            return false;
    }

    CORE::CDataNode* jointsNode = domRootNode.AddChild( "joints", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == jointsNode )
        return false;
    for ( size_t ji = 0; ji < m_joints.size(); ++ji )
    {
        CORE::CDataNode* jn = jointsNode->AddChild( "joint", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == jn || !SerializeJointEntry( *jn, m_joints[ ji ] ) )
            return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorldDescription< T, TPosition >::Deserialize( const CORE::CDataNode& domRootNode,
                                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CTPhysicsWorldDescription parsed;
    const CORE::CDataNode* settingsNode = domRootNode.FindChild( TSettings::SectionName );
    if ( GUCEF_NULL == settingsNode )
        settingsNode = domRootNode.FindChild( "settings" );
    if ( GUCEF_NULL == settingsNode || !parsed.m_settings.Deserialize( *settingsNode ) )
        return false;

    const CORE::CDataNode* bodiesNode = domRootNode.FindChild( "bodies" );
    if ( GUCEF_NULL != bodiesNode )
    {
        const CORE::CDataNode* child = bodiesNode->GetFirstChild();
        while ( GUCEF_NULL != child )
        {
            if ( child->GetName() == "body" )
            {
                TBodyDesc desc;
                if ( !desc.Deserialize( *child, settings ) )
                    return false;
                parsed.m_bodies.push_back( desc );
            }
            child = child->GetNext();
        }
    }

    const CORE::CDataNode* jointsNode = domRootNode.FindChild( "joints" );
    if ( GUCEF_NULL != jointsNode )
    {
        const CORE::CDataNode* child = jointsNode->GetFirstChild();
        while ( GUCEF_NULL != child )
        {
            if ( child->GetName() == "joint" )
            {
                TJointEntry entry;
                if ( !DeserializeJointEntry( *child, entry ) )
                    return false;
                parsed.m_joints.push_back( entry );
            }
            child = child->GetNext();
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const CORE::CString&
CTPhysicsWorldDescription< T, TPosition >::GetClassTypeName( void ) const
{
    static const CORE::CString typeName( ClassTypeName );
    return typeName;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CORE::CICloneable*
CTPhysicsWorldDescription< T, TPosition >::Clone( void ) const
{
    // GUCEF_ALLOC_JUSTIFIED: polymorphic Clone() required by CORE::CICloneable interface
    return GUCEF_NEW CTPhysicsWorldDescription( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

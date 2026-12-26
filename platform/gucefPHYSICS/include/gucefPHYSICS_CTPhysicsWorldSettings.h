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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#define GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H
#include "gucefPHYSICS_CPhysicsLayerMatrix.h"
#define GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H
#endif /* GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {
class CDataNode;
}
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPhysicsParallelExecutor;

/**
 *  Configuration settings for a physics world of numeric kind T (design §6.1).
 *  Implements CORE::CIConfigurable with DataNode section "PhysicsWorldSettings".
 *  Floating-point kinds serialize as exact shortest round-trip numbers; fixed-point
 *  kinds serialize as exact decimal strings so no precision is lost through DataNode or JSON.
 *  The executor pointer is runtime-only and is not serialized.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWorldSettings : public CORE::CIConfigurable
{
    public:

    typedef T TValue;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    static const char* SectionName;

    CTPhysicsWorldSettings( void );
    CTPhysicsWorldSettings( const CTPhysicsWorldSettings& src );
    virtual ~CTPhysicsWorldSettings() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsWorldSettings& operator=( const CTPhysicsWorldSettings& src );

    /** Compares all serialized settings fields (runtime executor pointer excluded) */
    bool operator==( const CTPhysicsWorldSettings& other ) const;
    bool operator!=( const CTPhysicsWorldSettings& other ) const;

    /** Resets all fields to design §6.1 defaults for kind T */
    void ResetToDefaults( void );

    /** Clamps numeric ranges to valid solver bounds (subStepCount >= 1, non-negative tolerances, etc.) */
    void Clamp( void );

    /** Returns contactHertz clamped to at most 1/4 of the sub-step rate (subStepCount / timeStep) */
    T GetEffectiveContactHertz( const T& timeStep ) const;

    /** True for fixed-point worlds unconditionally, or when determinism flag is enabled for float worlds */
    bool IsDeterministicEffective( void ) const;

    /*---- CIConfigurable ----*/

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- Direct DataNode serialization ----*/

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );

    /*---- Accessors ----*/

    const TVector3& GetGravity( void ) const { return m_gravity; }
    void SetGravity( const TVector3& gravity ) { m_gravity = gravity; }

    UInt32 GetSubStepCount( void ) const { return m_subStepCount; }
    void SetSubStepCount( UInt32 count ) { m_subStepCount = count; }

    UInt32 GetRelaxIterations( void ) const { return m_relaxIterations; }
    void SetRelaxIterations( UInt32 count ) { m_relaxIterations = count; }

    const T& GetContactHertz( void ) const { return m_contactHertz; }
    void SetContactHertz( const T& value ) { m_contactHertz = value; }

    const T& GetContactDampingRatio( void ) const { return m_contactDampingRatio; }
    void SetContactDampingRatio( const T& value ) { m_contactDampingRatio = value; }

    const T& GetJointHertz( void ) const { return m_jointHertz; }
    void SetJointHertz( const T& value ) { m_jointHertz = value; }

    const T& GetJointDampingRatio( void ) const { return m_jointDampingRatio; }
    void SetJointDampingRatio( const T& value ) { m_jointDampingRatio = value; }

    const T& GetMaxContactPushVelocity( void ) const { return m_maxContactPushVelocity; }
    void SetMaxContactPushVelocity( const T& value ) { m_maxContactPushVelocity = value; }

    const T& GetLinearSlop( void ) const { return m_linearSlop; }
    void SetLinearSlop( const T& value ) { m_linearSlop = value; }

    const T& GetSpeculativeDistance( void ) const { return m_speculativeDistance; }
    void SetSpeculativeDistance( const T& value ) { m_speculativeDistance = value; }

    const T& GetRestitutionThreshold( void ) const { return m_restitutionThreshold; }
    void SetRestitutionThreshold( const T& value ) { m_restitutionThreshold = value; }

    const T& GetHitEventThreshold( void ) const { return m_hitEventThreshold; }
    void SetHitEventThreshold( const T& value ) { m_hitEventThreshold = value; }

    const T& GetSleepLinearThreshold( void ) const { return m_sleepLinearThreshold; }
    void SetSleepLinearThreshold( const T& value ) { m_sleepLinearThreshold = value; }

    const T& GetSleepAngularThreshold( void ) const { return m_sleepAngularThreshold; }
    void SetSleepAngularThreshold( const T& value ) { m_sleepAngularThreshold = value; }

    const T& GetTimeToSleep( void ) const { return m_timeToSleep; }
    void SetTimeToSleep( const T& value ) { m_timeToSleep = value; }

    const T& GetMaxLinearSpeed( void ) const { return m_maxLinearSpeed; }
    void SetMaxLinearSpeed( const T& value ) { m_maxLinearSpeed = value; }

    bool GetEnableSleep( void ) const { return m_enableSleep; }
    void SetEnableSleep( bool enabled ) { m_enableSleep = enabled; }

    bool GetEnableContinuous( void ) const { return m_enableContinuous; }
    void SetEnableContinuous( bool enabled ) { m_enableContinuous = enabled; }

    bool GetEnableWarmStarting( void ) const { return m_enableWarmStarting; }
    void SetEnableWarmStarting( bool enabled ) { m_enableWarmStarting = enabled; }

    UInt32 GetBodyCapacity( void ) const { return m_bodyCapacity; }
    void SetBodyCapacity( UInt32 capacity ) { m_bodyCapacity = capacity; }

    UInt32 GetColliderCapacity( void ) const { return m_colliderCapacity; }
    void SetColliderCapacity( UInt32 capacity ) { m_colliderCapacity = capacity; }

    UInt32 GetContactCapacity( void ) const { return m_contactCapacity; }
    void SetContactCapacity( UInt32 capacity ) { m_contactCapacity = capacity; }

    UInt32 GetJointCapacity( void ) const { return m_jointCapacity; }
    void SetJointCapacity( UInt32 capacity ) { m_jointCapacity = capacity; }

    bool GetFixedCapacity( void ) const { return m_fixedCapacity; }
    void SetFixedCapacity( bool fixed ) { m_fixedCapacity = fixed; }

    const CPhysicsLayerMatrix& GetLayerMatrix( void ) const { return m_layerMatrix; }
    CPhysicsLayerMatrix& GetLayerMatrix( void ) { return m_layerMatrix; }
    void SetLayerMatrix( const CPhysicsLayerMatrix& matrix ) { m_layerMatrix = matrix; }

    bool GetDeterminism( void ) const { return m_determinism; }
    void SetDeterminism( bool enabled ) { m_determinism = enabled; }

    TPhysicsDimension GetDimension( void ) const { return m_dimension; }
    void SetDimension( TPhysicsDimension dimension ) { m_dimension = dimension; }

    UInt32 GetMinimumParallelBatchContacts( void ) const { return m_minimumParallelBatchContacts; }
    void SetMinimumParallelBatchContacts( UInt32 count ) { m_minimumParallelBatchContacts = count; }

    UInt32 GetMinimumParallelBatchBodies( void ) const { return m_minimumParallelBatchBodies; }
    void SetMinimumParallelBatchBodies( UInt32 count ) { m_minimumParallelBatchBodies = count; }

    CIPhysicsParallelExecutor* GetExecutor( void ) const { return m_executor; }
    void SetExecutor( CIPhysicsParallelExecutor* executor ) { m_executor = executor; }

    private:

    static bool WriteScalar( CORE::CDataNode& node, const char* name, const T& value );
    static bool ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue );
    static bool ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue );
    static bool ReadBool( const CORE::CDataNode& node, const char* name, bool& outValue );

    private:

    TVector3 m_gravity;
    UInt32 m_subStepCount;
    UInt32 m_relaxIterations;
    T m_contactHertz;
    T m_contactDampingRatio;
    T m_jointHertz;
    T m_jointDampingRatio;
    T m_maxContactPushVelocity;
    T m_linearSlop;
    T m_speculativeDistance;
    T m_restitutionThreshold;
    T m_hitEventThreshold;
    T m_sleepLinearThreshold;
    T m_sleepAngularThreshold;
    T m_timeToSleep;
    T m_maxLinearSpeed;
    bool m_enableSleep;
    bool m_enableContinuous;
    bool m_enableWarmStarting;
    UInt32 m_bodyCapacity;
    UInt32 m_colliderCapacity;
    UInt32 m_contactCapacity;
    UInt32 m_jointCapacity;
    bool m_fixedCapacity;
    CPhysicsLayerMatrix m_layerMatrix;
    bool m_determinism;
    TPhysicsDimension m_dimension;
    UInt32 m_minimumParallelBatchContacts;
    UInt32 m_minimumParallelBatchBodies;
    CIPhysicsParallelExecutor* m_executor;  /**< runtime-only; not serialized */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsWorldSettings< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsWorldSettings< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsWorldSettings< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H ? */

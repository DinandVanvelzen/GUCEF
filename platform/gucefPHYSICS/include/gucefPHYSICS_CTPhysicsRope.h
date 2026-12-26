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

#ifndef GUCEF_PHYSICS_CTPHYSICSROPE_H
#define GUCEF_PHYSICS_CTPHYSICSROPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#include "gucefPHYSICS_CTDeformableSolver.h"
#define GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#endif /* GUCEF_PHYSICS_CTDEFORMABLESOLVER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSROPEDESC_H
#include "gucefPHYSICS_SPhysicsRopeDesc.h"
#define GUCEF_PHYSICS_SPHYSICSROPEDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSROPEDESC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;
template < typename T, typename TPosition > class CTPhysicsForceFieldManager;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cosserat rod rope/cable solver combining particle positions with per-segment
 *  orientation quaternions for stretch-shear and Darboux bend-twist constraints,
 *  two-way rigid attachments, breaking, and wrap collisions (design §23.3).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsRope
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuaternion;
    typedef SPhysicsRopeDesc< T > TDesc;
    typedef SPhysicsDeformableColliderProxy< T > TColliderProxy;
    typedef CTDeformableSolver< T, TPosition > TSolver;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsForceFieldManager< T, TPosition > TForceFieldManager;

    CTPhysicsRope( void );
    ~CTPhysicsRope();

    void Clear( void );

    void SetDesc( const TDesc& desc ) { m_desc = desc; }
    const TDesc& GetDesc( void ) const { return m_desc; }

    void InitializeChain( const TVector3& startPos,
                          const TVector3& endPos,
                          UInt32 segmentCount,
                          const T& totalMass );

    void PinParticle( UInt32 particleIdx, bool pinned );
    void PinSegmentOrientation( UInt32 segmentIdx, bool pinned );
    void AttachParticleToBody( UInt32 particleIdx, const SPhysicsObjectId& bodyId, const TVector3& localAnchor );
    void ClearAttachments( void );

    void AddColliderProxy( const TColliderProxy& proxy );
    void ClearColliderProxies( void );

    void Step( const T& dt,
               TWorld* world = GUCEF_NULL,
               const TForceFieldManager* forceFields = GUCEF_NULL );

    UInt32 GetParticleCount( void ) const { return static_cast< UInt32 >( m_positions.size() ); }
    UInt32 GetSegmentCount( void ) const { return static_cast< UInt32 >( m_orientations.size() ); }
    UInt32 GetBrokenSegmentCount( void ) const { return m_brokenSegmentCount; }
    bool IsSegmentBroken( UInt32 segmentIdx ) const;

    TVector3 GetParticlePosition( UInt32 particleIdx ) const;
    void SetParticlePosition( UInt32 particleIdx, const TVector3& pos );
    TVector3 GetParticleVelocity( UInt32 particleIdx ) const;
    void SetParticleVelocity( UInt32 particleIdx, const TVector3& vel );

    TQuaternion GetSegmentOrientation( UInt32 segmentIdx ) const;
    void SetSegmentOrientation( UInt32 segmentIdx, const TQuaternion& q );
    TVector3 GetSegmentAngularVelocity( UInt32 segmentIdx ) const;
    void SetSegmentAngularVelocity( UInt32 segmentIdx, const TVector3& w );

    T ComputeTwistEnergy( void ) const;
    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: particle-to-rigid-body anchor attachment record
    struct SAttachment
    {
        UInt32 particleIdx;
        SPhysicsObjectId bodyId;
        TVector3 localAnchor;
        bool active;
    };

    TDesc m_desc;
    TSolver m_solver;

    GUCEF::vector< TVector3 > m_positions;
    GUCEF::vector< TVector3 > m_prevPositions;
    GUCEF::vector< TVector3 > m_velocities;
    GUCEF::vector< T > m_invMasses;
    GUCEF::vector< T > m_restInvMasses;

    GUCEF::vector< TQuaternion > m_orientations;
    GUCEF::vector< TQuaternion > m_prevOrientations;
    GUCEF::vector< TVector3 > m_angularVelocities;
    GUCEF::vector< T > m_invInertias;
    GUCEF::vector< T > m_restInvInertias;
    GUCEF::vector< T > m_restLengths;
    GUCEF::vector< UInt8 > m_broken;
    GUCEF::vector< T > m_lastTensions;
    GUCEF::vector< TVector3 > m_restDarboux;

    GUCEF::vector< SAttachment > m_attachments;
    GUCEF::vector< TColliderProxy > m_colliders;
    UInt32 m_brokenSegmentCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsRope< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSROPE_H ? */

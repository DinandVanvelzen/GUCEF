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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENE_H
#define GUCEF_PHYSICS_CTPHYSICSSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H
#include "gucefPHYSICS_CPhysicsBackendCapabilities.h"
#define GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H
#endif /* GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#include "gucefPHYSICS_CTPhysicsShapeDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#include "gucefPHYSICS_CTPhysicsBodyDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODYDESC_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTDESCBASE_H
#include "gucefPHYSICS_CTJointDescBase.h"
#define GUCEF_PHYSICS_CTJOINTDESCBASE_H
#endif /* GUCEF_PHYSICS_CTJOINTDESCBASE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#include "gucefPHYSICS_CTPhysicsStepEvents.h"
#define GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H
#include "gucefPHYSICS_CPhysicsStepStatistics.h"
#define GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#include "gucefPHYSICS_PhysicsQueryTypes.h"
#define GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#endif /* GUCEF_PHYSICS_PHYSICSQUERYTYPES_H ? */

#ifndef GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H
#include "gucefPHYSICS_CTCharacterController.h"
#define GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H
#endif /* GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H
#include "gucefPHYSICS_CTPhysicsDebugDraw.h"
#define GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H
#endif /* GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPhysicsBackend;

/** Generational handle identifying a shape registered inside a CTPhysicsScene */
typedef SPhysicsObjectId TPhysicsShapeHandle;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Abstract portable handle-based physics scene (design §4.11, §15.1, §15.2).
 *  Implemented natively over CTPhysicsWorld by CTBuiltinPhysicsScene and by
 *  third-party plugins (physicsbackendJOLT, physicsbackendBOX2D).
 *  Capability-gated operations return PHYSICSRESULT_UNSUPPORTED by default.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsScene : public CORE::CNotifier
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef GEOMETRY::CTGeoSpace< TPosition > TSpace;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTMassProperties< T > TMassProps;
    typedef CTPhysicsShape< T > TShape;
    typedef typename TShape::TPhysicsShapePtr TShapePtr;
    typedef CTPhysicsShapeDesc< T > TShapeDesc;
    typedef CTPhysicsBodyDesc< T, TPosition > TBodyDesc;
    typedef CTPhysicsColliderDesc< T > TColliderDesc;
    typedef CTJointDescBase< T > TJointDescBase;
    typedef CTCharacterControllerSettings< T > TCharSettings;
    typedef SCharacterMoveResult< T, TPosition > TCharMoveResult;
    typedef CTPhysicsStepEvents< T, TPosition > TStepEvents;
    typedef GEOMETRY::CTRay3D< TPosition > TRay;
    typedef SPhysicsRayHit< T, TPosition > TRayHit;
    typedef SPhysicsShapeCastHit< T, TPosition > TShapeCastHit;
    typedef SPhysicsCollideShapeHit< T, TPosition > TCollideShapeHit;
    typedef CTPhysicsDebugDraw< T, TPosition > TDebugDraw;

    CTPhysicsScene( void );
    virtual ~CTPhysicsScene() GUCEF_VIRTUAL_OVERRIDE;

    /*---- Identity ----*/

    virtual CPhysicsBackend* GetBackend( void ) const = 0;
    virtual void GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const = 0;
    virtual TSpace& GetSimulationSpace( void ) = 0;
    virtual const TSpace& GetSimulationSpace( void ) const = 0;

    /*---- Shapes ----*/

    virtual TPhysicsResult CreateShape( const TShapeDesc& desc, TPhysicsShapeHandle& outHandle ) = 0;
    virtual TPhysicsResult RegisterShape( const TShapePtr& shape, TPhysicsShapeHandle& outHandle ) = 0;
    virtual TPhysicsResult ReleaseShape( const TPhysicsShapeHandle& handle ) = 0;

    /*---- Bodies ----*/

    virtual TPhysicsResult CreateBody( const TBodyDesc& desc, TSpace* node, SPhysicsObjectId& outBodyId ) = 0;
    virtual TPhysicsResult DestroyBody( const SPhysicsObjectId& bodyId ) = 0;
    virtual TPhysicsResult SetTransform( const SPhysicsObjectId& bodyId, const TTransform& simSpaceTransform ) = 0;
    virtual TPhysicsResult GetTransform( const SPhysicsObjectId& bodyId, TTransform& outTransform ) const = 0;
    virtual UInt32 GetTransforms( const SPhysicsObjectId* ids, UInt32 count, TTransform* outTransforms ) const = 0;
    virtual TPhysicsResult SetLinearVelocity( const SPhysicsObjectId& bodyId, const TVector3& velocity ) = 0;
    virtual TPhysicsResult SetAngularVelocity( const SPhysicsObjectId& bodyId, const TVector3& angularVelocity ) = 0;
    virtual TPhysicsResult GetVelocities( const SPhysicsObjectId& bodyId, TVector3& outLinear, TVector3& outAngular ) const = 0;
    virtual TPhysicsResult AddForce( const SPhysicsObjectId& bodyId, const TVector3& force ) = 0;
    virtual TPhysicsResult AddTorque( const SPhysicsObjectId& bodyId, const TVector3& torque ) = 0;
    virtual TPhysicsResult AddImpulse( const SPhysicsObjectId& bodyId, const TVector3& impulse ) = 0;
    virtual TPhysicsResult AddImpulseAtPoint( const SPhysicsObjectId& bodyId, const TVector3& impulse, const TPosPoint3& simSpacePoint ) = 0;
    virtual TPhysicsResult SetKinematicTarget( const SPhysicsObjectId& bodyId, const TTransform& targetTransform, const T& timeStep ) = 0;
    virtual TPhysicsResult SetMassProperties( const SPhysicsObjectId& bodyId, const TMassProps& massProperties ) = 0;
    virtual TPhysicsResult SetDofMask( const SPhysicsObjectId& bodyId, UInt32 dofMask ) = 0;
    virtual TPhysicsResult SetEnabled( const SPhysicsObjectId& bodyId, bool enabled ) = 0;
    virtual TPhysicsResult WakeUp( const SPhysicsObjectId& bodyId ) = 0;
    virtual bool IsSleeping( const SPhysicsObjectId& bodyId ) const = 0;
    virtual UInt32 GetBodyCount( void ) const = 0;

    /*---- Colliders ----*/

    virtual TPhysicsResult AddCollider( const SPhysicsObjectId& bodyId,
                                        const TPhysicsShapeHandle& shapeHandle,
                                        const TColliderDesc& desc,
                                        SPhysicsObjectId* outColliderId = GUCEF_NULL ) = 0;
    virtual TPhysicsResult RemoveCollider( const SPhysicsObjectId& bodyId,
                                           const SPhysicsObjectId& colliderId ) = 0;

    /*---- Joints ----*/

    virtual TPhysicsResult CreateJoint( const TJointDescBase& desc, SPhysicsObjectId& outJointId ) = 0;
    virtual TPhysicsResult DestroyJoint( const SPhysicsObjectId& jointId ) = 0;
    virtual UInt32 GetJointCount( void ) const = 0;

    /*---- Characters ----*/

    virtual TPhysicsResult CreateCharacter( const TCharSettings& settings,
                                            const TPosVector3& initialPos,
                                            SPhysicsObjectId& outCharId );
    virtual TPhysicsResult MoveCharacter( const SPhysicsObjectId& charId,
                                          const TVector3& desiredVelocity,
                                          const T& dt,
                                          TCharMoveResult& outResult );
    virtual TPhysicsResult DestroyCharacter( const SPhysicsObjectId& charId );

    /*---- Stepping & results ----*/

    virtual TPhysicsResult Step( const T& timeStep ) = 0;
    virtual const TStepEvents& GetStepEvents( void ) const = 0;
    virtual const CPhysicsStepStatistics& GetStepStatistics( void ) const = 0;
    virtual UInt64 GetStepCount( void ) const = 0;

    /*---- Queries ----*/

    virtual bool RayCast( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit& outHit ) const = 0;
    virtual UInt32 RayCastAll( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, GUCEF::vector< TRayHit >& outHits ) const = 0;
    virtual void RayCastBatch( const TRay* rays, UInt32 count, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit* outHits, bool* outHasHit ) const = 0;
    virtual bool ShapeCast( const TPhysicsShapeHandle& shapeHandle, const TTransform& start, const TVector3& translation, const SPhysicsQueryFilter& filter, TShapeCastHit& outHit ) const = 0;
    virtual UInt32 Overlap( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const SPhysicsQueryFilter& filter, GUCEF::vector< SPhysicsOverlapHit >& outHits ) const = 0;
    virtual UInt32 CollideShape( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const T& separationTolerance, const SPhysicsQueryFilter& filter, GUCEF::vector< TCollideShapeHit >& outHits ) const = 0;

    /*---- State & debug draw (capability-gated) ----*/

    virtual TPhysicsResult ComputeStateHash( UInt64& outHash ) const;
    virtual TPhysicsResult WriteState( CORE::CDynamicBuffer& out ) const;
    virtual TPhysicsResult ReadState( const CORE::CDynamicBuffer& in );
    virtual TPhysicsResult GetDebugDraw( TDebugDraw& out, UInt32 flags = PHYSICSDEBUGDRAW_ALL ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSCENE_H ? */

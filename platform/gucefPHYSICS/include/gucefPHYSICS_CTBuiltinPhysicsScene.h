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

#ifndef GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H
#define GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENE_H
#include "gucefPHYSICS_CTPhysicsScene.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H
#include "gucefPHYSICS_CTPhysicsSceneSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H
#include "gucefPHYSICS_CTPhysicsSceneNodeSync.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Built-in CTPhysicsScene implementation backed directly by CTPhysicsWorld
 *  (design §4.11, §15.1, §15.2). Exposes GetWorld() for callers that want to
 *  drop down to the zero-virtual direct API after selecting the built-in backend.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTBuiltinPhysicsScene : public CTPhysicsScene< T, TPosition >
{
    public:

    typedef CTPhysicsScene< T, TPosition > TBase;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTPhysicsSceneSettings< T, TPosition > TSceneSettings;
    typedef CTCharacterController< T, TPosition > TCharacter;
    typedef typename TBase::TSpace TSpace;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TPosVector3 TPosVector3;
    typedef typename TBase::TPosPoint3 TPosPoint3;
    typedef typename TBase::TTransform TTransform;
    typedef typename TBase::TMassProps TMassProps;
    typedef typename TBase::TShape TShape;
    typedef typename TBase::TShapePtr TShapePtr;
    typedef typename TBase::TShapeDesc TShapeDesc;
    typedef typename TBase::TBodyDesc TBodyDesc;
    typedef typename TBase::TColliderDesc TColliderDesc;
    typedef typename TBase::TJointDescBase TJointDescBase;
    typedef typename TBase::TCharSettings TCharSettings;
    typedef typename TBase::TCharMoveResult TCharMoveResult;
    typedef typename TBase::TStepEvents TStepEvents;
    typedef typename TBase::TRay TRay;
    typedef typename TBase::TRayHit TRayHit;
    typedef typename TBase::TShapeCastHit TShapeCastHit;
    typedef typename TBase::TCollideShapeHit TCollideShapeHit;
    typedef typename TBase::TDebugDraw TDebugDraw;

    CTBuiltinPhysicsScene( CPhysicsBackend* backend, const TSceneSettings& settings );
    virtual ~CTBuiltinPhysicsScene() GUCEF_VIRTUAL_OVERRIDE;

    /** Direct access to the underlying built-in world */
    TWorld& GetWorld( void ) { return m_world; }
    const TWorld& GetWorld( void ) const { return m_world; }

    /*---- Identity ----*/

    virtual CPhysicsBackend* GetBackend( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TSpace& GetSimulationSpace( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const TSpace& GetSimulationSpace( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- Shapes ----*/

    virtual TPhysicsResult CreateShape( const TShapeDesc& desc, TPhysicsShapeHandle& outHandle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult RegisterShape( const TShapePtr& shape, TPhysicsShapeHandle& outHandle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult ReleaseShape( const TPhysicsShapeHandle& handle ) GUCEF_VIRTUAL_OVERRIDE;

    /*---- Bodies ----*/

    virtual TPhysicsResult CreateBody( const TBodyDesc& desc, TSpace* node, SPhysicsObjectId& outBodyId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult DestroyBody( const SPhysicsObjectId& bodyId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetTransform( const SPhysicsObjectId& bodyId, const TTransform& simSpaceTransform ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult GetTransform( const SPhysicsObjectId& bodyId, TTransform& outTransform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetTransforms( const SPhysicsObjectId* ids, UInt32 count, TTransform* outTransforms ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetLinearVelocity( const SPhysicsObjectId& bodyId, const TVector3& velocity ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetAngularVelocity( const SPhysicsObjectId& bodyId, const TVector3& angularVelocity ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult GetVelocities( const SPhysicsObjectId& bodyId, TVector3& outLinear, TVector3& outAngular ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult AddForce( const SPhysicsObjectId& bodyId, const TVector3& force ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult AddTorque( const SPhysicsObjectId& bodyId, const TVector3& torque ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult AddImpulse( const SPhysicsObjectId& bodyId, const TVector3& impulse ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult AddImpulseAtPoint( const SPhysicsObjectId& bodyId, const TVector3& impulse, const TPosPoint3& simSpacePoint ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetKinematicTarget( const SPhysicsObjectId& bodyId, const TTransform& targetTransform, const T& timeStep ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetMassProperties( const SPhysicsObjectId& bodyId, const TMassProps& massProperties ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetDofMask( const SPhysicsObjectId& bodyId, UInt32 dofMask ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult SetEnabled( const SPhysicsObjectId& bodyId, bool enabled ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult WakeUp( const SPhysicsObjectId& bodyId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsSleeping( const SPhysicsObjectId& bodyId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetBodyCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- Colliders ----*/

    virtual TPhysicsResult AddCollider( const SPhysicsObjectId& bodyId,
                                        const TPhysicsShapeHandle& shapeHandle,
                                        const TColliderDesc& desc,
                                        SPhysicsObjectId* outColliderId = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult RemoveCollider( const SPhysicsObjectId& bodyId,
                                           const SPhysicsObjectId& colliderId ) GUCEF_VIRTUAL_OVERRIDE;

    /*---- Joints ----*/

    virtual TPhysicsResult CreateJoint( const TJointDescBase& desc, SPhysicsObjectId& outJointId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult DestroyJoint( const SPhysicsObjectId& jointId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetJointCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- Characters ----*/

    virtual TPhysicsResult CreateCharacter( const TCharSettings& settings,
                                            const TPosVector3& initialPos,
                                            SPhysicsObjectId& outCharId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult MoveCharacter( const SPhysicsObjectId& charId,
                                          const TVector3& desiredVelocity,
                                          const T& dt,
                                          TCharMoveResult& outResult ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult DestroyCharacter( const SPhysicsObjectId& charId ) GUCEF_VIRTUAL_OVERRIDE;

    /*---- Stepping & results ----*/

    virtual TPhysicsResult Step( const T& timeStep ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const TStepEvents& GetStepEvents( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CPhysicsStepStatistics& GetStepStatistics( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetStepCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- Queries ----*/

    virtual bool RayCast( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit& outHit ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 RayCastAll( const TRay& ray, const T& maxDistance, const SPhysicsQueryFilter& filter, GUCEF::vector< TRayHit >& outHits ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void RayCastBatch( const TRay* rays, UInt32 count, const T& maxDistance, const SPhysicsQueryFilter& filter, TRayHit* outHits, bool* outHasHit ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ShapeCast( const TPhysicsShapeHandle& shapeHandle, const TTransform& start, const TVector3& translation, const SPhysicsQueryFilter& filter, TShapeCastHit& outHit ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 Overlap( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const SPhysicsQueryFilter& filter, GUCEF::vector< SPhysicsOverlapHit >& outHits ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 CollideShape( const TPhysicsShapeHandle& shapeHandle, const TTransform& pose, const T& separationTolerance, const SPhysicsQueryFilter& filter, GUCEF::vector< TCollideShapeHit >& outHits ) const GUCEF_VIRTUAL_OVERRIDE;

    /*---- State & debug draw ----*/

    virtual TPhysicsResult ComputeStateHash( UInt64& outHash ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult WriteState( CORE::CDynamicBuffer& out ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult ReadState( const CORE::CDynamicBuffer& in ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult GetDebugDraw( TDebugDraw& out, UInt32 flags = PHYSICSDEBUGDRAW_ALL ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    // GUCEF_STRUCT_JUSTIFIED: internal generational slot holding a registered shape pointer
    struct SShapeSlot
    {
        TShapePtr shape;
        UInt32 generation;
        bool alive;

        SShapeSlot( void ) : shape(), generation( 1U ), alive( false ) {}
    };

    // GUCEF_STRUCT_JUSTIFIED: internal generational slot holding a scene-owned character controller
    struct SCharSlot
    {
        TCharacter* controller;
        UInt32 generation;
        bool alive;

        SCharSlot( void ) : controller( GUCEF_NULL ), generation( 1U ), alive( false ) {}
    };

    TShapePtr ResolveShape( const TPhysicsShapeHandle& handle ) const;

    CTBuiltinPhysicsScene( const CTBuiltinPhysicsScene& src );
    CTBuiltinPhysicsScene& operator=( const CTBuiltinPhysicsScene& src );

    CPhysicsBackend* m_backend;
    TWorld m_world;
    GUCEF::vector< SShapeSlot > m_shapes;
    GUCEF::vector< UInt32 > m_freeShapeIndices;
    GUCEF::vector< TBody* > m_ownedBodiesByWorldIndex;
    CTPhysicsSceneNodeSync< T, TPosition > m_nodeSync;
    GUCEF::vector< SCharSlot > m_characters;
    GUCEF::vector< UInt32 > m_freeCharIndices;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBuiltinPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H ? */

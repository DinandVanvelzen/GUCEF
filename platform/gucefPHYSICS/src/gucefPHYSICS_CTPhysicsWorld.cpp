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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#include "gucefPHYSICS_CTPhysicsSceneQueries.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H
#include "gucefPHYSICS_CTPhysicsDebugDraw.h"
#define GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H
#endif /* GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#include "gucefPHYSICS_CTPhysicsSphereShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#include "gucefPHYSICS_CTPhysicsCapsuleShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#include "gucefPHYSICS_CTPhysicsBoxShape.h"
#define GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#include "gucefPHYSICS_CTPhysicsCylinderShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#include "gucefPHYSICS_CTPhysicsConeShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#include "gucefPHYSICS_CTPhysicsConvexHullShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#include "gucefPHYSICS_CTPhysicsMeshShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#include "gucefPHYSICS_CTPhysicsHeightFieldShape.h"
#define GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#include "gucefPHYSICS_CTPhysicsPlaneShape.h"
#define GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsMutableCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#include "gucefPHYSICS_CTPhysicsDecoratedShape.h"
#define GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#include "gucefPHYSICS_CPhysicsGlobal.h"
#define GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#endif /* GUCEF_PHYSICS_CPHYSICSGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSEVENTS_H
#include "gucefPHYSICS_CPhysicsEvents.h"
#define GUCEF_PHYSICS_CPHYSICSEVENTS_H
#endif /* GUCEF_PHYSICS_CPHYSICSEVENTS_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsWorld.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS (member statics to avoid file-local free funcs)   //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CIntegrateVelChunkBody::CIntegrateVelChunkBody( CTPhysicsWorld& world,
                                                                              const T& subStepDt,
                                                                              UInt32 blockSize )
    : m_world( world )
    , m_subStepDt( subStepDt )
    , m_blockSize( blockSize )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CIntegrateVelChunkBody::~CIntegrateVelChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::CIntegrateVelChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) participantIndex;
    const UInt32 count = m_world.m_solverSets[ SolverSetAwake ].GetCount();
    const UInt32 begin = chunkIndex * m_blockSize;
    if ( begin >= count )
        return;
    const UInt32 end = ( begin + m_blockSize < count ) ? ( begin + m_blockSize ) : count;
    m_world.IntegrateVelocitiesRange( begin, end, m_subStepDt );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CIntegratePosChunkBody::CIntegratePosChunkBody( CTPhysicsWorld& world,
                                                                              const T& subStepDt,
                                                                              UInt32 blockSize )
    : m_world( world )
    , m_subStepDt( subStepDt )
    , m_blockSize( blockSize )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CIntegratePosChunkBody::~CIntegratePosChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::CIntegratePosChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) participantIndex;
    const UInt32 count = m_world.m_solverSets[ SolverSetAwake ].GetCount();
    const UInt32 begin = chunkIndex * m_blockSize;
    if ( begin >= count )
        return;
    const UInt32 end = ( begin + m_blockSize < count ) ? ( begin + m_blockSize ) : count;
    m_world.IntegratePositionsRange( begin, end, m_subStepDt );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CFinaliseChunkBody::CFinaliseChunkBody( CTPhysicsWorld& world,
                                                                        UInt32 blockSize )
    : m_world( world )
    , m_blockSize( blockSize )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CFinaliseChunkBody::~CFinaliseChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::CFinaliseChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) participantIndex;
    const UInt32 count = m_world.m_solverSets[ SolverSetAwake ].GetCount();
    const UInt32 begin = chunkIndex * m_blockSize;
    if ( begin >= count )
        return;
    const UInt32 end = ( begin + m_blockSize < count ) ? ( begin + m_blockSize ) : count;
    m_world.FinaliseAwakeRange( begin, end );
}

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CCcdChunkBody::CCcdChunkBody( const CTPhysicsWorld& world,
                                                              const T& timeStep,
                                                              UInt32 blockSize )
    : m_world( world )
    , m_timeStep( timeStep )
    , m_blockSize( blockSize )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CCcdChunkBody::~CCcdChunkBody()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::CCcdChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) participantIndex;
    const UInt32 count = static_cast< UInt32 >( m_world.m_ccdCandidateSlotsScratch.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    if ( begin >= count )
        return;
    const UInt32 end = ( begin + m_blockSize < count ) ? ( begin + m_blockSize ) : count;
    for ( UInt32 i = begin; i < end; ++i )
        m_world.EvaluateCcdCandidate( i, m_timeStep );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      KIND ID SPECIALIZATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template <>
SPhysicsStateHeader::EKindId
CTPhysicsWorld< Float32, Float32 >::GetKindId( void )
{
    return SPhysicsStateHeader::KINDID_FLOAT32_FLOAT32;
}

template <>
SPhysicsStateHeader::EKindId
CTPhysicsWorld< Float32, Float64 >::GetKindId( void )
{
    return SPhysicsStateHeader::KINDID_FLOAT32_FLOAT64;
}

template <>
SPhysicsStateHeader::EKindId
CTPhysicsWorld< Float64, Float64 >::GetKindId( void )
{
    return SPhysicsStateHeader::KINDID_FLOAT64_FLOAT64;
}

template <>
SPhysicsStateHeader::EKindId
CTPhysicsWorld< MATH::TFixed32_32, MATH::TFixed32_32 >::GetKindId( void )
{
    return SPhysicsStateHeader::KINDID_FIXED32_32;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTRUCTION & SETTINGS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::CTPhysicsWorld( const TSettings& settings, TSpace* simulationSpace )
    : CORE::CNotifier()
    , m_settings( settings )
    , m_ownedSimulationSpace( GUCEF_NULL )
    , m_simulationSpace( simulationSpace )
    , m_executor( GUCEF_NULL )
    , m_bodyRecords()
    , m_freeBodyIndices()
    , m_liveBodyCount( 0 )
    , m_overflowColliders()
    , m_freeColliderIndices()
    , m_liveColliderCount( 0 )
    , m_invalidatedBodyIndices()
    , m_movedBodies()
    , m_stepContext()
    , m_broadphase()
    , m_contactCache()
    , m_narrowphase()
    , m_newBroadphasePairs()
    , m_contactTransitions()
    , m_sensorTransitions()
    , m_islandManager()
    , m_constraintGraph()
    , m_jointGraph()
    , m_contactSolver()
    , m_jointSolver()
    , m_stepEvents()
    , m_pendingBodySleepEvents()
    , m_pendingJointBreakEvents()
    , m_brokenJointPairsScratch()
    , m_isDynamicByBodyIndexScratch()
    , m_contactModifier( GUCEF_NULL )
    , m_wokenBodyScratch()
    , m_liveDynamicEdgesScratch()
    , m_preStepPositionsScratch()
    , m_preStepRotationsScratch()
    , m_ccdCandidateSlotsScratch()
    , m_ccdOutcomesScratch()
    , m_statistics()
    , m_stepCount( 0 )
    , m_stepInProgress( false )
    , m_syncingOut( false )
{GUCEF_TRACE;

    CPhysicsGlobal* global = CPhysicsGlobal::Instance();
    m_settings.Clamp();

    if ( GUCEF_NULL == m_simulationSpace )
    {
        // GUCEF_ALLOC_JUSTIFIED: world owns its internal root simulation space when caller passes NULL
        m_ownedSimulationSpace = GUCEF_NEW TSpace();
        m_simulationSpace = m_ownedSimulationSpace;
    }

    m_executor = m_settings.GetExecutor();
    if ( GUCEF_NULL == m_executor )
        m_executor = &global->GetDefaultExecutor();

    const UInt32 bodyCap = m_settings.GetBodyCapacity();
    const UInt32 colCap = m_settings.GetColliderCapacity();
    m_bodyRecords.reserve( bodyCap );
    m_freeBodyIndices.reserve( bodyCap );
    m_overflowColliders.reserve( colCap );
    m_freeColliderIndices.reserve( colCap );
    m_invalidatedBodyIndices.reserve( bodyCap );
    m_movedBodies.reserve( bodyCap );

    m_solverSets[ SolverSetStatic ].Reserve( bodyCap );
    m_solverSets[ SolverSetAwake ].Reserve( bodyCap );
    m_solverSets[ SolverSetSleeping ].Reserve( bodyCap );

    m_stepContext.EnsureParticipants( m_executor->GetMaxParticipantCount(), 4096 );
    m_narrowphase.EnsureParticipants( m_executor->GetMaxParticipantCount() );
    m_broadphase.Reserve( colCap );
    m_broadphase.Configure(
        static_cast< TPosition >( m_settings.GetSpeculativeDistance() ),
        static_cast< TPosition >( TMathTraits::FromInt32( 2 ) ) );
    m_contactCache.Reserve( m_settings.GetContactCapacity() );
    m_newBroadphasePairs.reserve( m_settings.GetContactCapacity() );
    m_contactTransitions.reserve( m_settings.GetContactCapacity() );
    m_sensorTransitions.reserve( m_settings.GetContactCapacity() );
    m_islandManager.EnsureBodyCapacity( bodyCap );
    m_constraintGraph.ResetBuckets( bodyCap );
    m_jointGraph.ResetBuckets( bodyCap );
    m_contactSolver.Reserve( m_settings.GetContactCapacity(), bodyCap );
    m_jointSolver.Reserve( m_settings.GetJointCapacity() );
    m_stepEvents.Reserve( m_settings.GetContactCapacity() );
    m_wokenBodyScratch.reserve( bodyCap );
    m_liveDynamicEdgesScratch.reserve( m_settings.GetContactCapacity() );
    m_brokenJointPairsScratch.reserve( m_settings.GetJointCapacity() );
    m_isDynamicByBodyIndexScratch.reserve( bodyCap );
    m_preStepPositionsScratch.reserve( bodyCap );
    m_preStepRotationsScratch.reserve( bodyCap );
    m_ccdCandidateSlotsScratch.reserve( bodyCap );
    m_ccdOutcomesScratch.reserve( bodyCap );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld< T, TPosition >::~CTPhysicsWorld()
{GUCEF_TRACE;

    /* Detach all live bodies cleanly so their destructors do not call back into a destroyed world */
    for ( size_t i = 0; i < m_bodyRecords.size(); ++i )
    {
        if ( m_bodyRecords[ i ].alive && GUCEF_NULL != m_bodyRecords[ i ].body )
        {
            m_bodyRecords[ i ].body->DetachFromWorld();
            m_bodyRecords[ i ].body = GUCEF_NULL;
            m_bodyRecords[ i ].alive = false;
        }
    }
    m_liveBodyCount = 0;
    m_liveColliderCount = 0;

    if ( GUCEF_NULL != m_ownedSimulationSpace )
    {
        // GUCEF_ALLOC_JUSTIFIED: destructor freeing owned internal simulation space root
        GUCEF_DELETE m_ownedSimulationSpace;
        m_ownedSimulationSpace = GUCEF_NULL;
        m_simulationSpace = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::ApplySettings( const TSettings& settings )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return false;

    m_settings = settings;
    m_settings.Clamp();
    m_executor = m_settings.GetExecutor();
    if ( GUCEF_NULL == m_executor )
        m_executor = &CPhysicsGlobal::Instance()->GetDefaultExecutor();

    m_stepContext.EnsureParticipants( m_executor->GetMaxParticipantCount(), 4096 );
    m_narrowphase.EnsureParticipants( m_executor->GetMaxParticipantCount() );
    m_broadphase.Configure(
        static_cast< TPosition >( m_settings.GetSpeculativeDistance() ),
        static_cast< TPosition >( TMathTraits::FromInt32( 2 ) ) );
    m_islandManager.EnsureBodyCapacity( m_settings.GetBodyCapacity() );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL RECORD & MATH HELPERS                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTPhysicsWorld< T, TPosition >::SBodyRecord*
CTPhysicsWorld< T, TPosition >::ResolveBodyRecord( const SPhysicsObjectId& id ) const
{
    if ( !id.IsValid() || id.index >= static_cast< UInt32 >( m_bodyRecords.size() ) )
        return GUCEF_NULL;
    const SBodyRecord& rec = m_bodyRecords[ id.index ];
    if ( !rec.alive || rec.generation != id.generation )
        return GUCEF_NULL;
    return &rec;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::SBodyRecord*
CTPhysicsWorld< T, TPosition >::ResolveBodyRecordMutable( const SPhysicsObjectId& id )
{
    if ( !id.IsValid() || id.index >= static_cast< UInt32 >( m_bodyRecords.size() ) )
        return GUCEF_NULL;
    SBodyRecord& rec = m_bodyRecords[ id.index ];
    if ( !rec.alive || rec.generation != id.generation )
        return GUCEF_NULL;
    return &rec;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::ValidateColliderForBody( const TColliderDesc& desc, TPhysicsBodyType bodyType ) const
{
    if ( desc.m_shape.IsNULL() )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    if ( PHYSICSBODYTYPE_DYNAMIC == bodyType && !desc.m_shape->SupportsDynamicBody() )
        return PHYSICSRESULT_UNSUPPORTED_SHAPE_FOR_BODY_TYPE;

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::RecomputeBodyMassFromColliders( SBodyRecord& rec )
{GUCEF_TRACE;

    if ( rec.explicitMassOverride )
    {
        ApplyMassPropertiesToSlot( rec );
        return;
    }

    TBody* body = rec.body;
    if ( GUCEF_NULL == body )
        return;

    const UInt32 colCount = body->GetColliderCount();
    if ( 0 == colCount )
    {
        TMassProps fallback;
        fallback.SetUnitSphereFallback();
        rec.massProperties = fallback;
        ApplyMassPropertiesToSlot( rec );
        return;
    }

    GUCEF::vector< TMassProps > props;
    GUCEF::vector< MATH::CTTransform3D< T > > transforms;
    props.reserve( colCount );
    transforms.reserve( colCount );

    for ( UInt32 i = 0; i < colCount; ++i )
    {
        const TCollider* col = body->GetCollider( i );
        if ( GUCEF_NULL == col || col->m_shape.IsNULL() )
            continue;
        if ( col->IsSensor() )
            continue;

        TMassProps scaled = col->m_shape->GetUnitMassProperties().ScaledByDensity( col->m_material.m_density );
        props.push_back( scaled );
        transforms.push_back( col->m_localTransform );
    }

    if ( props.empty() )
    {
        TMassProps fallback;
        fallback.SetUnitSphereFallback();
        rec.massProperties = fallback;
    }
    else
    {
        bool degenerate = false;
        rec.massProperties = CMassPropertiesFunctions::CombineCompound< T >(
            &props[ 0 ],
            &transforms[ 0 ],
            static_cast< UInt32 >( props.size() ),
            &degenerate );
    }

    ApplyMassPropertiesToSlot( rec );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::ApplyMassPropertiesToSlot( SBodyRecord& rec )
{GUCEF_TRACE;

    TSolverSet& set = m_solverSets[ rec.solverSetIndex ];
    const UInt32 slot = rec.solverSlotIndex;
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    const TPosVector3 oldOriginPos = set.ComputeNodeOriginPosition( slot );
    const TQuat rot = set.m_rotations[ slot ];

    if ( PHYSICSBODYTYPE_DYNAMIC != set.m_bodyTypes[ slot ] )
    {
        set.m_localCentreOfMass[ slot ] = TVector3();
        set.m_invMass[ slot ] = zero;
        set.m_localInvInertiaDiag[ slot ] = TVector3();
        set.m_principalRotations[ slot ] = TQuat();
        set.m_positions[ slot ] = oldOriginPos;
        set.m_worldInvInertia[ slot ] = TMatrix3::Zero();
        return;
    }

    const TMassProps& mp = rec.massProperties;
    set.m_localCentreOfMass[ slot ] = mp.m_centreOfMass;
    set.m_positions[ slot ] = set.ComputeComPosition( oldOriginPos, rot, mp.m_centreOfMass );
    set.m_invMass[ slot ] = ( mp.m_mass > zero ) ? ( one / mp.m_mass ) : zero;

    const TVector3& pi = mp.m_principalInertia;
    set.m_localInvInertiaDiag[ slot ] = TVector3(
        ( pi.x > zero ) ? ( one / pi.x ) : zero,
        ( pi.y > zero ) ? ( one / pi.y ) : zero,
        ( pi.z > zero ) ? ( one / pi.z ) : zero );
    set.m_principalRotations[ slot ] = mp.m_principalRotation.Normalized();
    set.RefreshWorldInvInertia( slot );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::UpdateBodyWorldBounds( UInt32 setIndex, UInt32 slotIndex )
{
    TSolverSet& set = m_solverSets[ setIndex ];
    const SPhysicsObjectId id = set.m_bodyIds[ slotIndex ];
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return;

    const TPosVector3 originPos = set.ComputeNodeOriginPosition( slotIndex );
    const TQuat rot = set.m_rotations[ slotIndex ];
    const UInt32 colCount = rec->body->GetColliderCount();

    if ( 0 == colCount )
    {
        set.m_worldBoundsMin[ slotIndex ] = originPos;
        set.m_worldBoundsMax[ slotIndex ] = originPos;
        return;
    }

    bool initialized = false;
    TPosVector3 bMin;
    TPosVector3 bMax;

    for ( UInt32 i = 0; i < colCount; ++i )
    {
        const TCollider* col = rec->body->GetCollider( i );
        if ( GUCEF_NULL == col || col->m_shape.IsNULL() )
            continue;
        const GEOMETRY::CTAxisAlignedBox3D< T >& localBounds = col->m_shape->GetLocalBounds();
        if ( localBounds.IsEmpty() )
            continue;

        for ( UInt32 c = 0; c < 8; ++c )
        {
            const MATH::CTPoint3D< T > colPt = col->m_localTransform.TransformPoint( localBounds.GetCorner( c ) );
            const TVector3 worldRel = rot.Rotate( TVector3( colPt.x, colPt.y, colPt.z ) );
            const TPosVector3 wp = originPos + TPosVector3(
                static_cast< TPosition >( worldRel.x ),
                static_cast< TPosition >( worldRel.y ),
                static_cast< TPosition >( worldRel.z ) );
            if ( !initialized )
            {
                bMin = wp;
                bMax = wp;
                initialized = true;
            }
            else
            {
                if ( wp.x < bMin.x ) bMin.x = wp.x;
                if ( wp.y < bMin.y ) bMin.y = wp.y;
                if ( wp.z < bMin.z ) bMin.z = wp.z;
                if ( wp.x > bMax.x ) bMax.x = wp.x;
                if ( wp.y > bMax.y ) bMax.y = wp.y;
                if ( wp.z > bMax.z ) bMax.z = wp.z;
            }
        }
    }

    if ( initialized )
    {
        set.m_worldBoundsMin[ slotIndex ] = bMin;
        set.m_worldBoundsMax[ slotIndex ] = bMax;
    }
    else
    {
        set.m_worldBoundsMin[ slotIndex ] = originPos;
        set.m_worldBoundsMax[ slotIndex ] = originPos;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::MoveBodyToSolverSet( SBodyRecord& rec, UInt32 targetSetIndex )
{GUCEF_TRACE;

    if ( rec.solverSetIndex == targetSetIndex )
        return;

    const UInt32 srcSetIndex = rec.solverSetIndex;
    const UInt32 srcSlot = rec.solverSlotIndex;

    TSolverSet& srcSet = m_solverSets[ srcSetIndex ];
    TSolverSet& dstSet = m_solverSets[ targetSetIndex ];

    const UInt32 dstSlot = dstSet.CopySlotFrom( srcSet, srcSlot );
    const SPhysicsObjectId swappedId = srcSet.SwapRemoveSlot( srcSlot );
    if ( swappedId.IsValid() )
    {
        SBodyRecord* swappedRec = ResolveBodyRecordMutable( swappedId );
        if ( GUCEF_NULL != swappedRec )
            swappedRec->solverSlotIndex = srcSlot;
    }

    rec.solverSetIndex = targetSetIndex;
    rec.solverSlotIndex = dstSlot;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::EmitBodySleepEvent( const SPhysicsObjectId& bodyId,
                                                    UInt32 bodyFlags,
                                                    UInt64 userId,
                                                    bool asleep )
{
    if ( 0 != ( bodyFlags & PHYSICSBODY_SLEEP_EVENTS ) )
    {
        SPhysicsBodySleepRecord rec;
        rec.bodyId = bodyId;
        rec.userId = userId;
        rec.asleep = asleep;
        if ( m_stepInProgress )
            m_stepEvents.m_bodySleepEvents.push_back( rec );
        else
            m_pendingBodySleepEvents.push_back( rec );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::WakeBodyInternal( SBodyRecord& rec )
{
    if ( SolverSetSleeping == rec.solverSetIndex )
    {
        const SPhysicsObjectId bodyId = rec.body ? rec.body->GetId() : SPhysicsObjectId::Invalid();
        const UInt64 userId = rec.body ? rec.body->GetUserId() : 0ULL;
        MoveBodyToSolverSet( rec, SolverSetAwake );
        TSolverSet& awake = m_solverSets[ rec.solverSetIndex ];
        awake.m_sleepTimes[ rec.solverSlotIndex ] = TMathTraits::Zero();
        EmitBodySleepEvent( bodyId, awake.m_flags[ rec.solverSlotIndex ], userId, false );
        if ( bodyId.IsValid() )
        {
            const UInt32 islId = m_islandManager.GetBodyIslandId( bodyId.index );
            if ( islId != CIslandManager::InvalidIslandId )
                m_islandManager.SetIslandAsleep( islId, false );
        }
    }
    else if ( SolverSetAwake == rec.solverSetIndex && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ rec.solverSetIndex ].m_bodyTypes[ rec.solverSlotIndex ] )
    {
        m_solverSets[ rec.solverSetIndex ].m_sleepTimes[ rec.solverSlotIndex ] = TMathTraits::Zero();
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::WakeIslandAndBodies( UInt32 bodyIndex )
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyRecords.size() ) )
        return;
    SBodyRecord& rootRec = m_bodyRecords[ bodyIndex ];
    if ( !rootRec.alive )
        return;
    if ( PHYSICSBODYTYPE_DYNAMIC != m_solverSets[ rootRec.solverSetIndex ].m_bodyTypes[ rootRec.solverSlotIndex ] )
        return;

    m_wokenBodyScratch.clear();
    m_islandManager.WakeIslandOfBody( bodyIndex, m_wokenBodyScratch );
    for ( size_t i = 0; i < m_wokenBodyScratch.size(); ++i )
    {
        const UInt32 bIdx = m_wokenBodyScratch[ i ];
        if ( bIdx < static_cast< UInt32 >( m_bodyRecords.size() ) && m_bodyRecords[ bIdx ].alive )
            WakeBodyInternal( m_bodyRecords[ bIdx ] );
    }
    WakeBodyInternal( rootRec );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::QueueInvalidationInternal( UInt32 bodyIndex )
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyRecords.size() ) )
        return;
    SBodyRecord& rec = m_bodyRecords[ bodyIndex ];
    if ( !rec.alive || rec.queuedInvalidation )
        return;
    rec.queuedInvalidation = true;
    m_invalidatedBodyIndices.push_back( bodyIndex );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TTransform
CTPhysicsWorld< T, TPosition >::NodeTransformToSimTransform( const typename TSpace::TTransform& nodeXf )
{
    return TTransform(
        nodeXf.position,
        TQuat::FromXYZW(
            static_cast< T >( nodeXf.rotation.x ),
            static_cast< T >( nodeXf.rotation.y ),
            static_cast< T >( nodeXf.rotation.z ),
            static_cast< T >( nodeXf.rotation.w ) ).Normalized(),
        TVector3( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TSpace::TTransform
CTPhysicsWorld< T, TPosition >::SimTransformToNodeTransform( const TTransform& simXf )
{
    return typename TSpace::TTransform(
        simXf.position,
        MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( simXf.rotation.x ),
            static_cast< TPosition >( simXf.rotation.y ),
            static_cast< TPosition >( simXf.rotation.z ),
            static_cast< TPosition >( simXf.rotation.w ) ).Normalized(),
        TPosVector3(
            MATH::CTNumericTraits< TPosition >::One(),
            MATH::CTNumericTraits< TPosition >::One(),
            MATH::CTNumericTraits< TPosition >::One() ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TQuat
CTPhysicsWorld< T, TPosition >::ExtractRotationFromMatrix( const MATH::CTMatrix4D< TPosition >& mat )
{
    typename TSpace::TTransform trs;
    TSpace::TransformFromMatrix( mat, trs );
    return TQuat::FromXYZW(
        static_cast< T >( trs.rotation.x ),
        static_cast< T >( trs.rotation.y ),
        static_cast< T >( trs.rotation.z ),
        static_cast< T >( trs.rotation.w ) ).Normalized();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TPosVector3
CTPhysicsWorld< T, TPosition >::ExtractTranslationFromMatrix( const MATH::CTMatrix4D< TPosition >& mat )
{
    return mat.GetTranslation();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TVector3
CTPhysicsWorld< T, TPosition >::ComputeAngularVelocityFromDelta( const TQuat& qPrev, const TQuat& qCurr, const T& dt )
{
    const T zero = TMathTraits::Zero();
    if ( !( dt > zero ) )
        return TVector3();

    TQuat qDelta = qCurr * qPrev.Inverse();
    if ( qDelta.w < zero )
        qDelta = TQuat::FromXYZW( -qDelta.x, -qDelta.y, -qDelta.z, -qDelta.w );

    const TVector3 v( qDelta.x, qDelta.y, qDelta.z );
    const T vLen = v.GetLength();
    if ( !( vLen > zero ) )
        return TVector3();

    const T two = TMathTraits::FromInt32( 2 );
    const T angle = two * TMathTraits::Atan2( vLen, qDelta.w );
    return ( v / vLen ) * ( angle / dt );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsWorld< T, TPosition >::Solve3x3Det( const TMatrix3& m )
{
    return m( 0, 0 ) * ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) ) -
           m( 0, 1 ) * ( m( 1, 0 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 0 ) ) +
           m( 0, 2 ) * ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::Invert3x3( const TMatrix3& m, TMatrix3& outInv )
{
    const T zero = TMathTraits::Zero();
    const T det = Solve3x3Det( m );
    if ( det == zero )
        return false;

    const T invDet = TMathTraits::One() / det;
    outInv( 0, 0 ) = ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) ) * invDet;
    outInv( 0, 1 ) = ( m( 0, 2 ) * m( 2, 1 ) - m( 0, 1 ) * m( 2, 2 ) ) * invDet;
    outInv( 0, 2 ) = ( m( 0, 1 ) * m( 1, 2 ) - m( 0, 2 ) * m( 1, 1 ) ) * invDet;
    outInv( 1, 0 ) = ( m( 1, 2 ) * m( 2, 0 ) - m( 1, 0 ) * m( 2, 2 ) ) * invDet;
    outInv( 1, 1 ) = ( m( 0, 0 ) * m( 2, 2 ) - m( 0, 2 ) * m( 2, 0 ) ) * invDet;
    outInv( 1, 2 ) = ( m( 0, 2 ) * m( 1, 0 ) - m( 0, 0 ) * m( 1, 2 ) ) * invDet;
    outInv( 2, 0 ) = ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) ) * invDet;
    outInv( 2, 1 ) = ( m( 0, 1 ) * m( 2, 0 ) - m( 0, 0 ) * m( 2, 1 ) ) * invDet;
    outInv( 2, 2 ) = ( m( 0, 0 ) * m( 1, 1 ) - m( 0, 1 ) * m( 1, 0 ) ) * invDet;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      BODY & COLLIDER MANAGEMENT                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddBody( TBody& body, const TBodyDesc& desc )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    if ( body.IsInWorld() )
        return PHYSICSRESULT_ALREADY_EXISTS;

    for ( size_t i = 0; i < desc.m_colliders.size(); ++i )
    {
        const TPhysicsResult valRes = ValidateColliderForBody( desc.m_colliders[ i ], desc.m_bodyType );
        if ( PHYSICSRESULT_SUCCESS != valRes )
            return valRes;
    }

    if ( m_settings.GetFixedCapacity() && m_liveBodyCount >= m_settings.GetBodyCapacity() )
        return PHYSICSRESULT_CAPACITY_REACHED;

    /* Allocate record slot using deterministic LIFO free stack */
    UInt32 bodyIndex = 0;
    if ( !m_freeBodyIndices.empty() )
    {
        bodyIndex = m_freeBodyIndices.back();
        m_freeBodyIndices.pop_back();
    }
    else
    {
        if ( m_settings.GetFixedCapacity() && static_cast< UInt32 >( m_bodyRecords.size() ) >= m_settings.GetBodyCapacity() )
            return PHYSICSRESULT_CAPACITY_REACHED;
        bodyIndex = static_cast< UInt32 >( m_bodyRecords.size() );
        m_bodyRecords.push_back( SBodyRecord() );
    }

    SBodyRecord& rec = m_bodyRecords[ bodyIndex ];
    const SPhysicsObjectId bodyId = SPhysicsObjectId::Make( bodyIndex, rec.generation );

    UInt32 targetSet = SolverSetAwake;
    if ( PHYSICSBODYTYPE_STATIC == desc.m_bodyType )
        targetSet = SolverSetStatic;
    else if ( PHYSICSBODYTYPE_DYNAMIC == desc.m_bodyType && 0 != ( desc.m_flags & PHYSICSBODY_START_ASLEEP ) )
        targetSet = SolverSetSleeping;

    const UInt32 slot = m_solverSets[ targetSet ].AddSlot( bodyId, desc.m_bodyType );
    TSolverSet& set = m_solverSets[ targetSet ];

    rec.body = &body;
    rec.solverSetIndex = targetSet;
    rec.solverSlotIndex = slot;
    rec.alive = true;
    rec.queuedInvalidation = false;
    rec.explicitMassOverride = desc.m_overrideMassProperties;
    rec.motionQuality = desc.m_motionQuality;
    rec.authority = desc.m_authority;
    rec.massProperties = desc.m_massProperties;

    /* Compute initial simulation-space transform */
    TTransform initXf = desc.m_initialTransform;
    if ( desc.m_useNodeTransform )
    {
        const MATH::CTMatrix4D< TPosition > relMat = body.GetTransformToPrecise( *m_simulationSpace );
        typename TSpace::TTransform nodeRel;
        TSpace::TransformFromMatrix( relMat, nodeRel );
        initXf = NodeTransformToSimTransform( nodeRel );
    }
    initXf.rotation = initXf.rotation.Normalized();

    set.m_positions[ slot ] = initXf.position;
    set.m_rotations[ slot ] = initXf.rotation;
    set.m_linearVelocities[ slot ] = desc.m_linearVelocity;
    set.m_angularVelocities[ slot ] = desc.m_angularVelocity;
    set.m_linearDamping[ slot ] = desc.m_linearDamping;
    set.m_angularDamping[ slot ] = desc.m_angularDamping;
    set.m_gravityScale[ slot ] = desc.m_gravityScale;

    UInt32 dofMask = desc.m_dofMask;
    if ( PHYSICSDIMENSION_2D == m_settings.GetDimension() && PHYSICSBODYTYPE_DYNAMIC == desc.m_bodyType )
        dofMask &= PHYSICSDOF_PLANAR_2D;
    set.m_dofMasks[ slot ] = dofMask;
    set.m_flags[ slot ] = desc.m_flags;
    set.m_sleepTimes[ slot ] = TMathTraits::Zero();
    set.m_movedThisStep[ slot ] = 0;

    body.AttachToWorld( this, bodyId, desc.m_bodyType, desc.m_userId );
    ++m_liveBodyCount;
    if ( PHYSICSBODYTYPE_DYNAMIC == desc.m_bodyType )
        m_islandManager.AddDynamicBody( bodyIndex, ( SolverSetSleeping == targetSet ) );

    /* Attach initial colliders */
    for ( size_t i = 0; i < desc.m_colliders.size(); ++i )
        AddColliderToBody( body, desc.m_colliders[ i ], GUCEF_NULL );

    RecomputeBodyMassFromColliders( rec );

    /* Sync CGeoSpace node hierarchy behind guard (design §3.5) */
    const bool prevSync = m_syncingOut;
    m_syncingOut = true;
    if ( PHYSICSBODYTYPE_DYNAMIC == desc.m_bodyType )
    {
        if ( !desc.m_useNodeTransform )
            body.SetLocalTransform( SimTransformToNodeTransform( initXf ) );
        body.SetParent( m_simulationSpace, desc.m_useNodeTransform );
        if ( !desc.m_useNodeTransform )
            body.SetLocalTransform( SimTransformToNodeTransform( initXf ) );
    }
    else if ( !desc.m_useNodeTransform )
    {
        if ( GUCEF_NULL == body.GetParent() )
            body.SetLocalTransform( SimTransformToNodeTransform( initXf ) );
        else
            body.SetWorldTransform( SimTransformToNodeTransform( initXf ) );
    }
    if ( PHYSICSBODYTYPE_KINEMATIC == desc.m_bodyType )
    {
        const MATH::CTMatrix4D< TPosition > relMat = body.GetTransformToPrecise( *m_simulationSpace );
        TSpace::TransformFromMatrix( relMat, body.m_lastKinematicNodeTransform );
        body.m_hasLastKinematicNodeTransform = true;
    }
    m_syncingOut = prevSync;

    UpdateBodyWorldBounds( rec.solverSetIndex, rec.solverSlotIndex );
    if ( GUCEF_NULL != body.m_inlineCollider.m_shape.GetPointerAlways() && body.m_hasInlineCollider )
        RegisterColliderBroadphaseProxy( rec, body.m_inlineCollider );
    for ( size_t i = 0; i < body.m_overflowColliderIndices.size(); ++i )
    {
        const UInt32 poolIdx = body.m_overflowColliderIndices[ i ];
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
            RegisterColliderBroadphaseProxy( rec, m_overflowColliders[ poolIdx ].collider );
    }
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::RemoveBody( TBody& body )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    if ( body.GetWorld() != this )
        return PHYSICSRESULT_NOT_FOUND;

    SBodyRecord* rec = ResolveBodyRecordMutable( body.GetId() );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;

    /* Return overflow colliders to free list */
    for ( size_t i = 0; i < body.m_overflowColliderIndices.size(); ++i )
    {
        const UInt32 poolIdx = body.m_overflowColliderIndices[ i ];
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
        {
            DestroyColliderBroadphaseProxy( m_overflowColliders[ poolIdx ].collider );
            m_overflowColliders[ poolIdx ].alive = false;
            ++m_overflowColliders[ poolIdx ].generation;
            if ( 0 == m_overflowColliders[ poolIdx ].generation )
                m_overflowColliders[ poolIdx ].generation = 1;
            m_overflowColliders[ poolIdx ].collider.Reset();
            m_freeColliderIndices.push_back( poolIdx );
            if ( m_liveColliderCount > 0 )
                --m_liveColliderCount;
        }
    }
    if ( body.m_hasInlineCollider )
    {
        DestroyColliderBroadphaseProxy( body.m_inlineCollider );
        if ( m_liveColliderCount > 0 )
            --m_liveColliderCount;
    }

    const UInt32 bodyIndex = body.GetId().index;
    /* Clean excluded-pair references pointing at this body */
    for ( size_t i = 0; i < rec->excludedBodyIndices.size(); ++i )
    {
        const UInt32 otherIdx = rec->excludedBodyIndices[ i ];
        if ( otherIdx < static_cast< UInt32 >( m_bodyRecords.size() ) )
        {
            GUCEF::vector< UInt32 >& list = m_bodyRecords[ otherIdx ].excludedBodyIndices;
            for ( size_t k = 0; k < list.size(); ++k )
            {
                if ( list[ k ] == bodyIndex )
                {
                    list.erase( list.begin() + static_cast< ptrdiff_t >( k ) );
                    break;
                }
            }
        }
    }
    rec->excludedBodyIndices.clear();
    m_brokenJointPairsScratch.clear();
    m_jointSolver.RemoveJointsForBody( body.GetId(), m_pendingJointBreakEvents, m_brokenJointPairsScratch );
    for ( size_t jp = 0; jp < m_brokenJointPairsScratch.size(); ++jp )
    {
        const typename TJointSolver::SJointBodyPair& pair = m_brokenJointPairsScratch[ jp ];
        const SPhysicsObjectId otherId = ( pair.bodyIdA == body.GetId() ) ? pair.bodyIdB : pair.bodyIdA;
        if ( otherId.IsValid() )
        {
            m_islandManager.MarkSplitCandidateForBody( otherId.index );
            WakeIslandAndBodies( otherId.index );
        }
    }
    m_islandManager.RemoveBody( bodyIndex );
    const UInt32 setIndex = rec->solverSetIndex;
    const UInt32 slotIndex = rec->solverSlotIndex;

    TSolverSet& set = m_solverSets[ setIndex ];
    const SPhysicsObjectId swappedId = set.SwapRemoveSlot( slotIndex );
    if ( swappedId.IsValid() )
    {
        SBodyRecord* swappedRec = ResolveBodyRecordMutable( swappedId );
        if ( GUCEF_NULL != swappedRec )
            swappedRec->solverSlotIndex = slotIndex;
    }

    rec->body = GUCEF_NULL;
    rec->alive = false;
    rec->queuedInvalidation = false;
    ++rec->generation;
    if ( 0 == rec->generation )
        rec->generation = 1;

    m_freeBodyIndices.push_back( bodyIndex );
    if ( m_liveBodyCount > 0 )
        --m_liveBodyCount;

    body.DetachFromWorld();
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TBody*
CTPhysicsWorld< T, TPosition >::FindBody( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? rec->body : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::NotifyBodyNodeInvalidated( const SPhysicsObjectId& id )
{
    if ( m_syncingOut )
        return;
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return;
    QueueInvalidationInternal( id.index );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld< T, TPosition >::GetBodySolverSetIndex( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? rec->solverSetIndex : TBody::InvalidSolverSet;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddColliderToBody( TBody& body,
                                                   const TColliderDesc& desc,
                                                   SPhysicsObjectId* outColliderId )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( body.GetId() );
    if ( GUCEF_NULL == rec || body.GetWorld() != this )
        return PHYSICSRESULT_NOT_FOUND;

    const TPhysicsResult valRes = ValidateColliderForBody( desc, body.GetBodyType() );
    if ( PHYSICSRESULT_SUCCESS != valRes )
        return valRes;

    if ( !body.m_hasInlineCollider )
    {
        /* Index 0 reserved with high bit clear for inline collider */
        const SPhysicsObjectId cid = SPhysicsObjectId::Make( body.GetId().index, body.GetId().generation );
        body.m_inlineCollider.InitFromDesc( cid, body.GetId(), desc );
        body.m_hasInlineCollider = true;
        ++m_liveColliderCount;
        if ( GUCEF_NULL != outColliderId )
            *outColliderId = cid;
    }
    else
    {
        UInt32 poolIdx = 0;
        if ( !m_freeColliderIndices.empty() )
        {
            poolIdx = m_freeColliderIndices.back();
            m_freeColliderIndices.pop_back();
        }
        else
        {
            if ( m_settings.GetFixedCapacity() && m_liveColliderCount >= m_settings.GetColliderCapacity() )
                return PHYSICSRESULT_CAPACITY_REACHED;
            poolIdx = static_cast< UInt32 >( m_overflowColliders.size() );
            m_overflowColliders.push_back( SOverflowColliderSlot() );
        }

        SOverflowColliderSlot& slot = m_overflowColliders[ poolIdx ];
        slot.alive = true;
        const SPhysicsObjectId cid = SPhysicsObjectId::Make( 0x80000000U | poolIdx, slot.generation );
        slot.collider.InitFromDesc( cid, body.GetId(), desc );
        body.m_overflowColliderIndices.push_back( poolIdx );
        ++m_liveColliderCount;
        if ( GUCEF_NULL != outColliderId )
            *outColliderId = cid;
    }

    RecomputeBodyMassFromColliders( *rec );
    UpdateBodyWorldBounds( rec->solverSetIndex, rec->solverSlotIndex );
    if ( !body.m_overflowColliderIndices.empty() && GUCEF_NULL != outColliderId && 0 != ( outColliderId->index & 0x80000000U ) )
    {
        const UInt32 poolIdx = outColliderId->index & 0x7FFFFFFFU;
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) )
            RegisterColliderBroadphaseProxy( *rec, m_overflowColliders[ poolIdx ].collider );
    }
    else if ( body.m_hasInlineCollider && body.m_inlineCollider.m_broadphaseProxyKey == TBroadphase::NullProxyKey )
    {
        RegisterColliderBroadphaseProxy( *rec, body.m_inlineCollider );
    }
    else if ( !body.m_overflowColliderIndices.empty() )
    {
        const UInt32 poolIdx = body.m_overflowColliderIndices.back();
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) &&
             m_overflowColliders[ poolIdx ].collider.m_broadphaseProxyKey == TBroadphase::NullProxyKey )
        {
            RegisterColliderBroadphaseProxy( *rec, m_overflowColliders[ poolIdx ].collider );
        }
    }
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::RemoveColliderFromBody( TBody& body, const SPhysicsObjectId& colliderId )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( body.GetId() );
    if ( GUCEF_NULL == rec || body.GetWorld() != this )
        return PHYSICSRESULT_NOT_FOUND;

    bool removed = false;
    if ( 0 == ( colliderId.index & 0x80000000U ) )
    {
        if ( body.m_hasInlineCollider && body.m_inlineCollider.m_colliderId == colliderId )
        {
            DestroyColliderBroadphaseProxy( body.m_inlineCollider );
            body.m_hasInlineCollider = false;
            body.m_inlineCollider.Reset();
            if ( m_liveColliderCount > 0 )
                --m_liveColliderCount;
            removed = true;
        }
    }
    else
    {
        const UInt32 poolIdx = colliderId.index & 0x7FFFFFFFU;
        for ( size_t i = 0; i < body.m_overflowColliderIndices.size(); ++i )
        {
            if ( body.m_overflowColliderIndices[ i ] == poolIdx &&
                 poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) &&
                 m_overflowColliders[ poolIdx ].alive &&
                 m_overflowColliders[ poolIdx ].generation == colliderId.generation )
            {
                DestroyColliderBroadphaseProxy( m_overflowColliders[ poolIdx ].collider );
                m_overflowColliders[ poolIdx ].alive = false;
                ++m_overflowColliders[ poolIdx ].generation;
                if ( 0 == m_overflowColliders[ poolIdx ].generation )
                    m_overflowColliders[ poolIdx ].generation = 1;
                m_overflowColliders[ poolIdx ].collider.Reset();
                m_freeColliderIndices.push_back( poolIdx );
                body.m_overflowColliderIndices.erase( body.m_overflowColliderIndices.begin() + static_cast< ptrdiff_t >( i ) );
                if ( m_liveColliderCount > 0 )
                    --m_liveColliderCount;
                removed = true;
                break;
            }
        }
    }

    if ( !removed )
        return PHYSICSRESULT_NOT_FOUND;

    RecomputeBodyMassFromColliders( *rec );
    UpdateBodyWorldBounds( rec->solverSetIndex, rec->solverSlotIndex );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTPhysicsWorld< T, TPosition >::TCollider*
CTPhysicsWorld< T, TPosition >::GetOverflowCollider( UInt32 poolIndex ) const
{
    if ( poolIndex >= static_cast< UInt32 >( m_overflowColliders.size() ) || !m_overflowColliders[ poolIndex ].alive )
        return GUCEF_NULL;
    return &m_overflowColliders[ poolIndex ].collider;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      BODY STATE ACCESSORS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyTransform( const SPhysicsObjectId& id, const TTransform& simSpaceTransform )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;

    const TQuat rot = simSpaceTransform.rotation.Normalized();
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    set.m_rotations[ slot ] = rot;
    set.m_positions[ slot ] = set.ComputeComPosition( simSpaceTransform.position, rot, set.m_localCentreOfMass[ slot ] );
    set.RefreshWorldInvInertia( slot );
    UpdateBodyWorldBounds( rec->solverSetIndex, slot );
    SyncBodyBroadphaseProxies( *rec, TPosVector3() );

    const bool prevSync = m_syncingOut;
    m_syncingOut = true;
    if ( GUCEF_NULL != rec->body )
    {
        if ( PHYSICSBODYTYPE_DYNAMIC == set.m_bodyTypes[ slot ] )
            rec->body->SetLocalTransform( SimTransformToNodeTransform( simSpaceTransform ) );
        else
            rec->body->SetLocalTransform( SimTransformToNodeTransform( simSpaceTransform ) );
    }
    m_syncingOut = prevSync;

    if ( PHYSICSBODYTYPE_DYNAMIC == set.m_bodyTypes[ slot ] )
        WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TTransform
CTPhysicsWorld< T, TPosition >::GetBodyTransform( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return TTransform::Identity();
    const TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    return TTransform(
        set.ComputeNodeOriginPosition( slot ),
        set.m_rotations[ slot ],
        TVector3( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyLinearVelocity( const SPhysicsObjectId& id, const TVector3& velocity )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    if ( PHYSICSBODYTYPE_STATIC == m_solverSets[ rec->solverSetIndex ].m_bodyTypes[ rec->solverSlotIndex ] )
        return PHYSICSRESULT_INVALID_STATE;
    m_solverSets[ rec->solverSetIndex ].m_linearVelocities[ rec->solverSlotIndex ] = velocity;
    WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TVector3
CTPhysicsWorld< T, TPosition >::GetBodyLinearVelocity( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return TVector3();
    return m_solverSets[ rec->solverSetIndex ].m_linearVelocities[ rec->solverSlotIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyAngularVelocity( const SPhysicsObjectId& id, const TVector3& angularVelocity )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    if ( PHYSICSBODYTYPE_STATIC == m_solverSets[ rec->solverSetIndex ].m_bodyTypes[ rec->solverSlotIndex ] )
        return PHYSICSRESULT_INVALID_STATE;
    m_solverSets[ rec->solverSetIndex ].m_angularVelocities[ rec->solverSlotIndex ] = angularVelocity;
    WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TVector3
CTPhysicsWorld< T, TPosition >::GetBodyAngularVelocity( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return TVector3();
    return m_solverSets[ rec->solverSetIndex ].m_angularVelocities[ rec->solverSlotIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddBodyForce( const SPhysicsObjectId& id, const TVector3& force )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    if ( PHYSICSBODYTYPE_DYNAMIC != set.m_bodyTypes[ rec->solverSlotIndex ] )
        return PHYSICSRESULT_INVALID_STATE;
    set.m_forces[ rec->solverSlotIndex ] += force;
    WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddBodyTorque( const SPhysicsObjectId& id, const TVector3& torque )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    if ( PHYSICSBODYTYPE_DYNAMIC != set.m_bodyTypes[ rec->solverSlotIndex ] )
        return PHYSICSRESULT_INVALID_STATE;
    set.m_torques[ rec->solverSlotIndex ] += torque;
    WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddBodyImpulse( const SPhysicsObjectId& id, const TVector3& impulse )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    WakeIslandAndBodies( id.index );
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    if ( PHYSICSBODYTYPE_DYNAMIC != set.m_bodyTypes[ slot ] )
        return PHYSICSRESULT_INVALID_STATE;

    const T invM = set.m_invMass[ slot ];
    const UInt32 dof = set.m_dofMasks[ slot ];
    TVector3 dv = impulse * invM;
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_X ) ) dv.x = TMathTraits::Zero();
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Y ) ) dv.y = TMathTraits::Zero();
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Z ) ) dv.z = TMathTraits::Zero();
    set.m_linearVelocities[ slot ] += dv;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddBodyImpulseAtPoint( const SPhysicsObjectId& id,
                                                       const TVector3& impulse,
                                                       const TPosPoint3& simSpacePoint )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    WakeIslandAndBodies( id.index );
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    if ( PHYSICSBODYTYPE_DYNAMIC != set.m_bodyTypes[ slot ] )
        return PHYSICSRESULT_INVALID_STATE;

    const T invM = set.m_invMass[ slot ];
    const UInt32 dof = set.m_dofMasks[ slot ];
    TVector3 dv = impulse * invM;
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_X ) ) dv.x = TMathTraits::Zero();
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Y ) ) dv.y = TMathTraits::Zero();
    if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Z ) ) dv.z = TMathTraits::Zero();
    set.m_linearVelocities[ slot ] += dv;

    const TPosVector3 rPos = TPosVector3( simSpacePoint.x, simSpacePoint.y, simSpacePoint.z ) - set.m_positions[ slot ];
    const TVector3 r( static_cast< T >( rPos.x ), static_cast< T >( rPos.y ), static_cast< T >( rPos.z ) );
    const TVector3 angImpulse = r.Cross( impulse );
    set.m_angularVelocities[ slot ] += set.m_worldInvInertia[ slot ] * angImpulse;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyKinematicTarget( const SPhysicsObjectId& id,
                                                        const TTransform& targetTransform,
                                                        const T& timeStep )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return PHYSICSRESULT_NOT_FOUND;
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    if ( PHYSICSBODYTYPE_KINEMATIC != set.m_bodyTypes[ slot ] )
        return PHYSICSRESULT_INVALID_STATE;

    const T zero = TMathTraits::Zero();
    if ( !( timeStep > zero ) )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    TTransform target = targetTransform;
    target.rotation = target.rotation.Normalized();

    const TPosVector3 deltaPos = target.position - set.m_positions[ slot ];
    const TVector3 linVel(
        static_cast< T >( deltaPos.x / static_cast< TPosition >( timeStep ) ),
        static_cast< T >( deltaPos.y / static_cast< TPosition >( timeStep ) ),
        static_cast< T >( deltaPos.z / static_cast< TPosition >( timeStep ) ) );
    const TVector3 angVel = ComputeAngularVelocityFromDelta( set.m_rotations[ slot ], target.rotation, timeStep );

    rec->body->m_kinematicTarget = target;
    rec->body->m_kinematicTargetLinearVelocity = linVel;
    rec->body->m_kinematicTargetAngularVelocity = angVel;
    rec->body->m_hasKinematicTarget = true;

    set.m_linearVelocities[ slot ] = linVel;
    set.m_angularVelocities[ slot ] = angVel;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyMassProperties( const SPhysicsObjectId& id, const TMassProps& massProperties )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    rec->explicitMassOverride = true;
    rec->massProperties = massProperties;
    ApplyMassPropertiesToSlot( *rec );
    if ( PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ rec->solverSetIndex ].m_bodyTypes[ rec->solverSlotIndex ] )
        WakeBodyInternal( *rec );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TMassProps
CTPhysicsWorld< T, TPosition >::GetBodyMassProperties( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return TMassProps();
    return rec->massProperties;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyDofMask( const SPhysicsObjectId& id, UInt32 dofMask )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    if ( PHYSICSDIMENSION_2D == m_settings.GetDimension() && PHYSICSBODYTYPE_DYNAMIC == set.m_bodyTypes[ slot ] )
        dofMask &= PHYSICSDOF_PLANAR_2D;
    set.m_dofMasks[ slot ] = dofMask;
    set.RefreshWorldInvInertia( slot );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld< T, TPosition >::GetBodyDofMask( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? m_solverSets[ rec->solverSetIndex ].m_dofMasks[ rec->solverSlotIndex ] : PHYSICSDOF_ALL;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyGravityScale( const SPhysicsObjectId& id, const T& gravityScale )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    m_solverSets[ rec->solverSetIndex ].m_gravityScale[ rec->solverSlotIndex ] = gravityScale;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsWorld< T, TPosition >::GetBodyGravityScale( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? m_solverSets[ rec->solverSetIndex ].m_gravityScale[ rec->solverSlotIndex ] : TMathTraits::One();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyLinearDamping( const SPhysicsObjectId& id, const T& damping )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    m_solverSets[ rec->solverSetIndex ].m_linearDamping[ rec->solverSlotIndex ] = damping;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsWorld< T, TPosition >::GetBodyLinearDamping( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? m_solverSets[ rec->solverSetIndex ].m_linearDamping[ rec->solverSlotIndex ] : TMathTraits::Zero();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyAngularDamping( const SPhysicsObjectId& id, const T& damping )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    m_solverSets[ rec->solverSetIndex ].m_angularDamping[ rec->solverSlotIndex ] = damping;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsWorld< T, TPosition >::GetBodyAngularDamping( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? m_solverSets[ rec->solverSetIndex ].m_angularDamping[ rec->solverSlotIndex ] : TMathTraits::Zero();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyFlags( const SPhysicsObjectId& id, UInt32 flags )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    m_solverSets[ rec->solverSetIndex ].m_flags[ rec->solverSlotIndex ] = flags;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld< T, TPosition >::GetBodyFlags( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? m_solverSets[ rec->solverSetIndex ].m_flags[ rec->solverSlotIndex ] : PHYSICSBODY_NONE;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyMotionQuality( const SPhysicsObjectId& id, TPhysicsMotionQuality motionQuality )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    rec->motionQuality = motionQuality;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsMotionQuality
CTPhysicsWorld< T, TPosition >::GetBodyMotionQuality( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? rec->motionQuality : PHYSICSMOTION_DISCRETE;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyEnabled( const SPhysicsObjectId& id, bool enabled )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    UInt32& flags = m_solverSets[ rec->solverSetIndex ].m_flags[ rec->solverSlotIndex ];
    if ( enabled )
        flags &= ~PHYSICSBODY_DISABLED;
    else
        flags |= PHYSICSBODY_DISABLED;
    UpdateBodyBroadphaseFilters( *rec );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::IsBodyEnabled( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return false;
    return 0 == ( m_solverSets[ rec->solverSetIndex ].m_flags[ rec->solverSlotIndex ] & PHYSICSBODY_DISABLED );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::WakeBody( const SPhysicsObjectId& id )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    WakeIslandAndBodies( id.index );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::PutBodyToSleep( const SPhysicsObjectId& id )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    if ( PHYSICSBODYTYPE_DYNAMIC != m_solverSets[ rec->solverSetIndex ].m_bodyTypes[ rec->solverSlotIndex ] )
        return PHYSICSRESULT_INVALID_STATE;
    const bool wasSleeping = ( SolverSetSleeping == rec->solverSetIndex );
    MoveBodyToSolverSet( *rec, SolverSetSleeping );
    TSolverSet& dst = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    dst.m_linearVelocities[ slot ] = TVector3();
    dst.m_angularVelocities[ slot ] = TVector3();
    dst.m_forces[ slot ] = TVector3();
    dst.m_torques[ slot ] = TVector3();
    if ( !wasSleeping )
    {
        const UInt64 userId = rec->body ? rec->body->GetUserId() : 0ULL;
        EmitBodySleepEvent( id, dst.m_flags[ slot ], userId, true );
    }
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::IsBodySleeping( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) && ( SolverSetSleeping == rec->solverSetIndex );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COLLISION PIPELINE (Wave P2b)                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::CExclusionFilter::IsBodyPairExcluded( UInt32 bodyIndexA, UInt32 bodyIndexB ) const
{
    if ( bodyIndexA >= static_cast< UInt32 >( m_world.m_bodyRecords.size() )
      || bodyIndexB >= static_cast< UInt32 >( m_world.m_bodyRecords.size() ) )
        return false;
    const GUCEF::vector< UInt32 >& list = m_world.m_bodyRecords[ bodyIndexA ].excludedBodyIndices;
    /* Sorted vector binary search */
    size_t lo = 0;
    size_t hi = list.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2U;
        if ( list[ mid ] == bodyIndexB )
            return true;
        if ( list[ mid ] < bodyIndexB )
            lo = mid + 1U;
        else
            hi = mid;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::CColliderAccessor::GetColliderShapeAndTransform( const SPhysicsObjectId& bodyId,
                                                                                 const SPhysicsObjectId& colliderId,
                                                                                 const CTPhysicsShape< T >*& outShape,
                                                                                 TWorldTransform& outWorldTransform ) const
{
    outShape = GUCEF_NULL;
    const SBodyRecord* rec = m_world.ResolveBodyRecord( bodyId );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return false;

    const TCollider* col = GUCEF_NULL;
    if ( 0 == ( colliderId.index & 0x80000000U ) )
    {
        if ( rec->body->m_hasInlineCollider && rec->body->m_inlineCollider.m_colliderId == colliderId )
            col = &rec->body->m_inlineCollider;
    }
    else
    {
        const UInt32 poolIdx = colliderId.index & 0x7FFFFFFFU;
        if ( poolIdx < static_cast< UInt32 >( m_world.m_overflowColliders.size() )
          && m_world.m_overflowColliders[ poolIdx ].alive
          && m_world.m_overflowColliders[ poolIdx ].collider.m_colliderId == colliderId )
        {
            col = &m_world.m_overflowColliders[ poolIdx ].collider;
        }
    }

    if ( GUCEF_NULL == col || col->m_shape.IsNULL() )
        return false;

    const TSolverSet& set = m_world.m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    const TPosVector3 bodyOrigin = set.ComputeNodeOriginPosition( slot );
    const TQuat& bodyRot = set.m_rotations[ slot ];

    const TPosVector3 localPosPos(
        static_cast< TPosition >( col->m_localTransform.position.x ),
        static_cast< TPosition >( col->m_localTransform.position.y ),
        static_cast< TPosition >( col->m_localTransform.position.z ) );
    const MATH::CTQuaternion< TPosition > bodyRotPos = MATH::CTQuaternion< TPosition >::FromXYZW(
        static_cast< TPosition >( bodyRot.x ),
        static_cast< TPosition >( bodyRot.y ),
        static_cast< TPosition >( bodyRot.z ),
        static_cast< TPosition >( bodyRot.w ) );
    const TPosVector3 worldPos = bodyOrigin + bodyRotPos.Rotate( localPosPos );
    const TQuat worldRot = ( bodyRot * col->m_localTransform.rotation ).Normalized();

    outShape = col->m_shape.GetPointerAlways();
    outWorldTransform = TWorldTransform( worldPos, worldRot, col->m_localTransform.scale );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsWorld< T, TPosition >::CColliderAccessor::GetColliderApproachBound( const SPhysicsObjectId& bodyId, const T& timeStep ) const
{
    const T zero = TMathTraits::Zero();
    if ( !( timeStep > zero ) || !m_world.m_settings.GetEnableContinuous() )
        return zero;
    const SBodyRecord* rec = m_world.ResolveBodyRecord( bodyId );
    if ( GUCEF_NULL == rec )
        return zero;
    const TSolverSet& set = m_world.m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    const TPhysicsBodyType bt = set.m_bodyTypes[ slot ];
    if ( PHYSICSBODYTYPE_STATIC == bt )
        return zero;
    /* Linear-cast and bullet bodies use exact Stage 8 TOI instead of giant speculative distances */
    if ( PHYSICSMOTION_LINEAR_CAST == rec->motionQuality || 0 != ( set.m_flags[ slot ] & PHYSICSBODY_BULLET ) )
        return zero;
    const TVector3 v = set.m_linearVelocities[ slot ];
    if ( PHYSICSBODYTYPE_KINEMATIC == bt )
        return v.GetLength() * timeStep;
    const TVector3 gStep = m_world.m_settings.GetGravity() * ( set.m_gravityScale[ slot ] * timeStep );
    const T linBound = ( v + gStep ).GetLength() * timeStep;
    const T half = TMathTraits::FromInt32( 1 ) / TMathTraits::FromInt32( 2 );
    const TPosVector3 extPos = ( set.m_worldBoundsMax[ slot ] - set.m_worldBoundsMin[ slot ] ) * static_cast< TPosition >( half );
    const T ex = static_cast< T >( extPos.x );
    const T ey = static_cast< T >( extPos.y );
    const T ez = static_cast< T >( extPos.z );
    T minExt = ( ex < ey ) ? ex : ey;
    if ( ez < minExt ) minExt = ez;
    const T linearSlop = m_world.m_settings.GetLinearSlop();
    if ( minExt < linearSlop ) minExt = linearSlop;
    const T maxRad = TVector3( ex, ey, ez ).GetLength();
    const T angBound = set.m_angularVelocities[ slot ].GetLength() * maxRad * timeStep;
    const T totalBound = linBound + angBound;
    /* Only expand speculative distance when step motion exceeds half the body's smallest extent (design §6.10) */
    return ( totalBound > half * minExt ) ? totalBound : zero;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::CContactSolverBodyAccessor::GetContactMetadata( const SPhysicsObjectId& bodyId,
                                                                                const SPhysicsObjectId& colliderId,
                                                                                TPhysicsBodyType& outBodyType,
                                                                                UInt32& outAwakeSlot,
                                                                                UInt64& outUserId,
                                                                                UInt32& outColliderFlags,
                                                                                CTPhysicsMaterial< T >& outMaterial,
                                                                                TWorldTransform& outColliderWorldTransform ) const
{
    const SBodyRecord* rec = m_world.ResolveBodyRecord( bodyId );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return false;

    const TCollider* col = GUCEF_NULL;
    if ( 0 == ( colliderId.index & 0x80000000U ) )
    {
        if ( rec->body->m_hasInlineCollider && rec->body->m_inlineCollider.m_colliderId == colliderId )
            col = &rec->body->m_inlineCollider;
    }
    else
    {
        const UInt32 poolIdx = colliderId.index & 0x7FFFFFFFU;
        if ( poolIdx < static_cast< UInt32 >( m_world.m_overflowColliders.size() )
          && m_world.m_overflowColliders[ poolIdx ].alive
          && m_world.m_overflowColliders[ poolIdx ].collider.m_colliderId == colliderId )
        {
            col = &m_world.m_overflowColliders[ poolIdx ].collider;
        }
    }

    if ( GUCEF_NULL == col )
        return false;

    const TSolverSet& set = m_world.m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    outBodyType = set.m_bodyTypes[ slot ];
    outAwakeSlot = ( SolverSetAwake == rec->solverSetIndex ) ? slot : TContactSolver::InvalidSlot;
    outUserId = rec->body->GetUserId();
    outColliderFlags = col->m_flags | col->m_filter.flags;
    outMaterial = col->m_material;

    const TPosVector3 bodyOrigin = set.ComputeNodeOriginPosition( slot );
    const TQuat& bodyRot = set.m_rotations[ slot ];
    const TPosVector3 localPosPos(
        static_cast< TPosition >( col->m_localTransform.position.x ),
        static_cast< TPosition >( col->m_localTransform.position.y ),
        static_cast< TPosition >( col->m_localTransform.position.z ) );
    const MATH::CTQuaternion< TPosition > bodyRotPos = MATH::CTQuaternion< TPosition >::FromXYZW(
        static_cast< TPosition >( bodyRot.x ),
        static_cast< TPosition >( bodyRot.y ),
        static_cast< TPosition >( bodyRot.z ),
        static_cast< TPosition >( bodyRot.w ) );
    const TPosVector3 worldPos = bodyOrigin + bodyRotPos.Rotate( localPosPos );
    const TQuat worldRot = ( bodyRot * col->m_localTransform.rotation ).Normalized();
    outColliderWorldTransform = TWorldTransform( worldPos, worldRot, col->m_localTransform.scale );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::ResolveColliderEventMetadata( const SPhysicsObjectId& bodyId,
                                                              const SPhysicsObjectId& colliderId,
                                                              UInt64& outUserId,
                                                              UInt32& outFlags ) const
{
    outUserId = 0ULL;
    outFlags = PHYSICSCOLLIDER_NONE;
    const SBodyRecord* rec = ResolveBodyRecord( bodyId );
    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
        return;
    outUserId = rec->body->GetUserId();

    if ( 0 == ( colliderId.index & 0x80000000U ) )
    {
        if ( rec->body->m_hasInlineCollider && rec->body->m_inlineCollider.m_colliderId == colliderId )
            outFlags = rec->body->m_inlineCollider.m_flags | rec->body->m_inlineCollider.m_filter.flags;
    }
    else
    {
        const UInt32 poolIdx = colliderId.index & 0x7FFFFFFFU;
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() )
          && m_overflowColliders[ poolIdx ].alive
          && m_overflowColliders[ poolIdx ].collider.m_colliderId == colliderId )
        {
            outFlags = m_overflowColliders[ poolIdx ].collider.m_flags | m_overflowColliders[ poolIdx ].collider.m_filter.flags;
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::CJointSolverBodyAccessor::GetJointBodyData( const SPhysicsObjectId& bodyId,
                                                                            TPhysicsBodyType& outBodyType,
                                                                            UInt32& outAwakeSlot,
                                                                            TPosVector3& outComPos,
                                                                            TPosVector3& outOriginPos,
                                                                            TQuat& outRotation,
                                                                            T& outInvMass,
                                                                            TMatrix3& outWorldInvInertia,
                                                                            UInt32& outDofMask ) const
{
    const SBodyRecord* rec = m_world.ResolveBodyRecord( bodyId );
    if ( GUCEF_NULL == rec )
        return false;
    const TSolverSet& set = m_world.m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    outBodyType = set.m_bodyTypes[ slot ];
    outAwakeSlot = ( SolverSetAwake == rec->solverSetIndex ) ? slot : TJointSolver::InvalidSlot;
    outComPos = set.m_positions[ slot ];
    outOriginPos = set.ComputeNodeOriginPosition( slot );
    outRotation = set.m_rotations[ slot ];
    outInvMass = set.m_invMass[ slot ];
    outWorldInvInertia = set.m_worldInvInertia[ slot ];
    outDofMask = set.m_dofMasks[ slot ];
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::AddJoint( const TJointDescBase& desc, SPhysicsObjectId* outJointId )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    if ( !desc.m_bodyIdB.IsValid() || GUCEF_NULL == ResolveBodyRecord( desc.m_bodyIdB ) )
        return PHYSICSRESULT_NOT_FOUND;
    if ( desc.m_bodyIdA.IsValid() && GUCEF_NULL == ResolveBodyRecord( desc.m_bodyIdA ) )
        return PHYSICSRESULT_NOT_FOUND;
    if ( desc.m_bodyIdA.IsValid() && desc.m_bodyIdA.index == desc.m_bodyIdB.index )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    const SPhysicsObjectId jid = m_jointSolver.AddJoint( desc );
    if ( !jid.IsValid() )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    if ( desc.m_bodyIdA.IsValid() )
    {
        if ( !desc.m_collideConnected )
            SetBodyPairCollisionExcluded( desc.m_bodyIdA, desc.m_bodyIdB, true );

        const SBodyRecord* recA = ResolveBodyRecord( desc.m_bodyIdA );
        const SBodyRecord* recB = ResolveBodyRecord( desc.m_bodyIdB );
        const bool dynA = ( GUCEF_NULL != recA && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recA->solverSetIndex ].m_bodyTypes[ recA->solverSlotIndex ] );
        const bool dynB = ( GUCEF_NULL != recB && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recB->solverSetIndex ].m_bodyTypes[ recB->solverSlotIndex ] );
        if ( dynA && dynB )
        {
            m_wokenBodyScratch.clear();
            m_islandManager.LinkBodies( desc.m_bodyIdA.index, desc.m_bodyIdB.index, m_wokenBodyScratch );
            for ( size_t w = 0; w < m_wokenBodyScratch.size(); ++w )
            {
                const UInt32 bIdx = m_wokenBodyScratch[ w ];
                if ( bIdx < static_cast< UInt32 >( m_bodyRecords.size() ) && m_bodyRecords[ bIdx ].alive )
                    WakeBodyInternal( m_bodyRecords[ bIdx ] );
            }
        }
        WakeIslandAndBodies( desc.m_bodyIdB.index );
        if ( dynA )
            WakeIslandAndBodies( desc.m_bodyIdA.index );
    }
    else
    {
        WakeIslandAndBodies( desc.m_bodyIdB.index );
    }

    if ( GUCEF_NULL != outJointId )
        *outJointId = jid;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsWorld< T, TPosition >::TJoint
CTPhysicsWorld< T, TPosition >::CreateJoint( const TJointDescBase& desc )
{
    SPhysicsObjectId jid = SPhysicsObjectId::Invalid();
    if ( PHYSICSRESULT_SUCCESS == AddJoint( desc, &jid ) )
        return TJoint( this, jid );
    return TJoint();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::RemoveJoint( const SPhysicsObjectId& jointId )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename TJointSolver::SJointBodyPair pair;
    if ( !m_jointSolver.RemoveJoint( jointId, &pair ) )
        return PHYSICSRESULT_NOT_FOUND;

    if ( pair.bodyIdA.IsValid() && pair.bodyIdB.IsValid() )
    {
        if ( !pair.collideConnected && !m_jointSolver.HasNonCollidingJointBetween( pair.bodyIdA.index, pair.bodyIdB.index ) )
            SetBodyPairCollisionExcluded( pair.bodyIdA, pair.bodyIdB, false );
        m_islandManager.MarkSplitCandidateForBody( pair.bodyIdA.index );
        m_islandManager.MarkSplitCandidateForBody( pair.bodyIdB.index );
        WakeIslandAndBodies( pair.bodyIdA.index );
        WakeIslandAndBodies( pair.bodyIdB.index );
    }
    else if ( pair.bodyIdB.IsValid() )
    {
        WakeIslandAndBodies( pair.bodyIdB.index );
    }
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyPairCollisionExcluded( const SPhysicsObjectId& idA,
                                                              const SPhysicsObjectId& idB,
                                                              bool excluded )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* recA = ResolveBodyRecordMutable( idA );
    SBodyRecord* recB = ResolveBodyRecordMutable( idB );
    if ( GUCEF_NULL == recA || GUCEF_NULL == recB )
        return PHYSICSRESULT_NOT_FOUND;
    if ( idA.index == idB.index )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    UInt32 pair[ 2 ] = { idA.index, idB.index };
    for ( UInt32 side = 0; side < 2U; ++side )
    {
        const UInt32 selfIdx = pair[ side ];
        const UInt32 otherIdx = pair[ 1U - side ];
        GUCEF::vector< UInt32 >& list = m_bodyRecords[ selfIdx ].excludedBodyIndices;
        size_t pos = 0;
        while ( pos < list.size() && list[ pos ] < otherIdx )
            ++pos;
        const bool present = ( pos < list.size() && list[ pos ] == otherIdx );
        if ( excluded && !present )
            list.insert( list.begin() + static_cast< ptrdiff_t >( pos ), otherIdx );
        else if ( !excluded && present )
            list.erase( list.begin() + static_cast< ptrdiff_t >( pos ) );
    }

    UpdateBodyBroadphaseFilters( *recA );
    UpdateBodyBroadphaseFilters( *recB );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::IsBodyPairCollisionExcluded( const SPhysicsObjectId& idA,
                                                             const SPhysicsObjectId& idB ) const
{
    if ( GUCEF_NULL == ResolveBodyRecord( idA ) || GUCEF_NULL == ResolveBodyRecord( idB ) )
        return false;
    CExclusionFilter filter( *this );
    return filter.IsBodyPairExcluded( idA.index, idB.index );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
GEOMETRY::CTAxisAlignedBox3D< TPosition >
CTPhysicsWorld< T, TPosition >::ComputeColliderWorldBounds( const SBodyRecord& rec, const TCollider& col ) const
{
    typedef MATH::CTNumericTraits< TPosition > TPosTraits;
    typedef MATH::CTPoint3D< TPosition > TPosPt;
    typedef GEOMETRY::CTAxisAlignedBox3D< TPosition > TPosBox;

    const TSolverSet& set = m_solverSets[ rec.solverSetIndex ];
    const UInt32 slot = rec.solverSlotIndex;
    const TPosVector3 bodyOrigin = set.ComputeNodeOriginPosition( slot );
    const TQuat& bodyRot = set.m_rotations[ slot ];

    if ( col.m_shape.IsNULL() )
        return TPosBox( TPosPt( bodyOrigin.x, bodyOrigin.y, bodyOrigin.z ), TPosPt( bodyOrigin.x, bodyOrigin.y, bodyOrigin.z ) );

    const typename CTPhysicsShape< T >::TAabb3& localBounds = col.m_shape->GetLocalBounds();
    if ( PHYSICSSHAPE_PLANE == col.m_shape->GetShapeType() )
    {
        /* Finite broadphase proxy bounds for infinite planes (safe for both Float and Q32.32) */
        const TPosition big = static_cast< TPosition >( TKindTraits::FromFloat64( 10000.0 ) );
        const TPosVector3 center = bodyOrigin + TPosVector3(
            static_cast< TPosition >( col.m_localTransform.position.x ),
            static_cast< TPosition >( col.m_localTransform.position.y ),
            static_cast< TPosition >( col.m_localTransform.position.z ) );
        const TPosVector3 ext( big, big, big );
        return TPosBox( TPosPt( center.x - ext.x, center.y - ext.y, center.z - ext.z ),
                        TPosPt( center.x + ext.x, center.y + ext.y, center.z + ext.z ) );
    }

    if ( localBounds.IsEmpty() )
        return TPosBox( TPosPt( bodyOrigin.x, bodyOrigin.y, bodyOrigin.z ), TPosPt( bodyOrigin.x, bodyOrigin.y, bodyOrigin.z ) );

    const T half = TMathTraits::Half();
    const MATH::CTPoint3D< T > lc(
        ( localBounds.min.x + localBounds.max.x ) * half,
        ( localBounds.min.y + localBounds.max.y ) * half,
        ( localBounds.min.z + localBounds.max.z ) * half );
    const TVector3 le(
        ( localBounds.max.x - localBounds.min.x ) * half * TMathTraits::Abs( col.m_localTransform.scale.x ),
        ( localBounds.max.y - localBounds.min.y ) * half * TMathTraits::Abs( col.m_localTransform.scale.y ),
        ( localBounds.max.z - localBounds.min.z ) * half * TMathTraits::Abs( col.m_localTransform.scale.z ) );

    const TQuat worldRot = ( bodyRot * col.m_localTransform.rotation ).Normalized();
    const TVector3 localCenterInBody = col.m_localTransform.position + col.m_localTransform.rotation.Rotate(
        TVector3( lc.x * col.m_localTransform.scale.x, lc.y * col.m_localTransform.scale.y, lc.z * col.m_localTransform.scale.z ) );
    const TVector3 rotatedCenter = bodyRot.Rotate( localCenterInBody );
    const TPosVector3 wc = bodyOrigin + TPosVector3(
        static_cast< TPosition >( rotatedCenter.x ),
        static_cast< TPosition >( rotatedCenter.y ),
        static_cast< TPosition >( rotatedCenter.z ) );

    const TMatrix3 rotMat = TMatrix3::FromQuaternion( worldRot );
    const TVector3 weT(
        TMathTraits::Abs( rotMat( 0, 0 ) ) * le.x + TMathTraits::Abs( rotMat( 0, 1 ) ) * le.y + TMathTraits::Abs( rotMat( 0, 2 ) ) * le.z,
        TMathTraits::Abs( rotMat( 1, 0 ) ) * le.x + TMathTraits::Abs( rotMat( 1, 1 ) ) * le.y + TMathTraits::Abs( rotMat( 1, 2 ) ) * le.z,
        TMathTraits::Abs( rotMat( 2, 0 ) ) * le.x + TMathTraits::Abs( rotMat( 2, 1 ) ) * le.y + TMathTraits::Abs( rotMat( 2, 2 ) ) * le.z );
    const TPosVector3 we(
        static_cast< TPosition >( weT.x ),
        static_cast< TPosition >( weT.y ),
        static_cast< TPosition >( weT.z ) );

    (void) TPosTraits::Zero();
    return TPosBox( TPosPt( wc.x - we.x, wc.y - we.y, wc.z - we.z ),
                    TPosPt( wc.x + we.x, wc.y + we.y, wc.z + we.z ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::RegisterColliderBroadphaseProxy( SBodyRecord& rec, TCollider& col )
{
    if ( GUCEF_NULL == rec.body || col.m_shape.IsNULL() )
        return;

    const GEOMETRY::CTAxisAlignedBox3D< TPosition > bounds = ComputeColliderWorldBounds( rec, col );
    const TSolverSet& set = m_solverSets[ rec.solverSetIndex ];
    const UInt32 slot = rec.solverSlotIndex;
    const bool bodyDisabled = ( 0 != ( set.m_flags[ slot ] & PHYSICSBODY_DISABLED ) );

    if ( col.m_broadphaseProxyKey != TBroadphase::NullProxyKey )
    {
        m_broadphase.MoveProxy( col.m_broadphaseProxyKey, bounds, TPosVector3() );
        m_broadphase.UpdateProxyFilter( col.m_broadphaseProxyKey, col.m_filter, col.m_flags, bodyDisabled );
        return;
    }

    col.m_broadphaseProxyKey = m_broadphase.CreateProxy(
        set.m_bodyTypes[ slot ],
        col.m_shape->GetShapeType(),
        rec.body->GetId().index,
        rec.body->GetId(),
        col.m_colliderId,
        bounds,
        col.m_filter,
        col.m_flags,
        bodyDisabled );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::DestroyColliderBroadphaseProxy( TCollider& col )
{
    if ( col.m_broadphaseProxyKey == TBroadphase::NullProxyKey )
        return;
    m_contactCache.RemovePairsForProxy( col.m_broadphaseProxyKey );
    m_broadphase.DestroyProxy( col.m_broadphaseProxyKey );
    col.m_broadphaseProxyKey = TBroadphase::NullProxyKey;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::SyncBodyBroadphaseProxies( SBodyRecord& rec, const TPosVector3& displacement )
{
    if ( GUCEF_NULL == rec.body )
        return;
    if ( rec.body->m_hasInlineCollider && rec.body->m_inlineCollider.m_broadphaseProxyKey != TBroadphase::NullProxyKey )
    {
        const GEOMETRY::CTAxisAlignedBox3D< TPosition > bounds = ComputeColliderWorldBounds( rec, rec.body->m_inlineCollider );
        m_broadphase.MoveProxy( rec.body->m_inlineCollider.m_broadphaseProxyKey, bounds, displacement );
    }
    for ( size_t i = 0; i < rec.body->m_overflowColliderIndices.size(); ++i )
    {
        const UInt32 poolIdx = rec.body->m_overflowColliderIndices[ i ];
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
        {
            TCollider& col = m_overflowColliders[ poolIdx ].collider;
            if ( col.m_broadphaseProxyKey != TBroadphase::NullProxyKey )
            {
                const GEOMETRY::CTAxisAlignedBox3D< TPosition > bounds = ComputeColliderWorldBounds( rec, col );
                m_broadphase.MoveProxy( col.m_broadphaseProxyKey, bounds, displacement );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::UpdateBodyBroadphaseFilters( SBodyRecord& rec )
{
    if ( GUCEF_NULL == rec.body )
        return;
    const TSolverSet& set = m_solverSets[ rec.solverSetIndex ];
    const bool bodyDisabled = ( 0 != ( set.m_flags[ rec.solverSlotIndex ] & PHYSICSBODY_DISABLED ) );
    if ( rec.body->m_hasInlineCollider && rec.body->m_inlineCollider.m_broadphaseProxyKey != TBroadphase::NullProxyKey )
        m_broadphase.UpdateProxyFilter( rec.body->m_inlineCollider.m_broadphaseProxyKey, rec.body->m_inlineCollider.m_filter, rec.body->m_inlineCollider.m_flags, bodyDisabled );
    for ( size_t i = 0; i < rec.body->m_overflowColliderIndices.size(); ++i )
    {
        const UInt32 poolIdx = rec.body->m_overflowColliderIndices[ i ];
        if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
        {
            TCollider& col = m_overflowColliders[ poolIdx ].collider;
            if ( col.m_broadphaseProxyKey != TBroadphase::NullProxyKey )
                m_broadphase.UpdateProxyFilter( col.m_broadphaseProxyKey, col.m_filter, col.m_flags, bodyDisabled );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::RebuildBroadphaseFromBodies( void )
{
    m_broadphase.Clear();
    m_broadphase.Configure(
        static_cast< TPosition >( m_settings.GetSpeculativeDistance() ),
        static_cast< TPosition >( TMathTraits::FromInt32( 2 ) ) );

    for ( size_t i = 0; i < m_bodyRecords.size(); ++i )
    {
        SBodyRecord& rec = m_bodyRecords[ i ];
        if ( !rec.alive || GUCEF_NULL == rec.body )
            continue;
        if ( rec.body->m_hasInlineCollider )
        {
            rec.body->m_inlineCollider.m_broadphaseProxyKey = TBroadphase::NullProxyKey;
            RegisterColliderBroadphaseProxy( rec, rec.body->m_inlineCollider );
        }
        for ( size_t k = 0; k < rec.body->m_overflowColliderIndices.size(); ++k )
        {
            const UInt32 poolIdx = rec.body->m_overflowColliderIndices[ k ];
            if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
            {
                m_overflowColliders[ poolIdx ].collider.m_broadphaseProxyKey = TBroadphase::NullProxyKey;
                RegisterColliderBroadphaseProxy( rec, m_overflowColliders[ poolIdx ].collider );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::StageCollisionDetection( bool useParallel, const T& timeStep )
{GUCEF_TRACE;

    m_contactTransitions.clear();
    m_sensorTransitions.clear();

    /* For fast awake dynamic bodies with continuous collision enabled, enlarge fat bounds
       by the predicted step displacement so speculative contacts discover approaching surfaces
       in the same step (design §6.10). */
    const T zero = TMathTraits::Zero();
    if ( m_settings.GetEnableContinuous() && timeStep > zero )
    {
        TSolverSet& awake = m_solverSets[ SolverSetAwake ];
        const UInt32 awakeCount = awake.GetCount();
        const T specDist = m_settings.GetSpeculativeDistance();
        const TVector3 gravity = m_settings.GetGravity();
        for ( UInt32 slot = 0; slot < awakeCount; ++slot )
        {
            if ( PHYSICSBODYTYPE_DYNAMIC != awake.m_bodyTypes[ slot ] )
                continue;
            if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_DISABLED ) )
                continue;
            SBodyRecord* rec = ResolveBodyRecordMutable( awake.m_bodyIds[ slot ] );
            if ( GUCEF_NULL == rec )
                continue;
            if ( PHYSICSMOTION_LINEAR_CAST == rec->motionQuality || 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_BULLET ) )
                continue;
            const TVector3 predDisp = ( awake.m_linearVelocities[ slot ] + gravity * ( awake.m_gravityScale[ slot ] * timeStep ) ) * timeStep;
            if ( predDisp.GetLength() > specDist )
            {
                SyncBodyBroadphaseProxies( *rec, TPosVector3(
                    static_cast< TPosition >( predDisp.x ),
                    static_cast< TPosition >( predDisp.y ),
                    static_cast< TPosition >( predDisp.z ) ) );
            }
        }
    }

    CExclusionFilter exclusionFilter( *this );
    const CPhysicsLayerMatrix& layerMatrix = m_settings.GetLayerMatrix();

    /* Stage 2: broadphase query over moved proxies (parallel-safe, canonical sorted output) */
    m_broadphase.FindNewPairs(
        layerMatrix,
        &exclusionFilter,
        useParallel ? m_executor : GUCEF_NULL,
        m_settings.GetMinimumParallelBatchBodies(),
        m_newBroadphasePairs );

    /* Stage 3a: insert newly discovered candidate pairs in canonical sorted order */
    const bool fixedCap = m_settings.GetFixedCapacity();
    const UInt32 maxContacts = m_settings.GetContactCapacity();
    for ( size_t i = 0; i < m_newBroadphasePairs.size(); ++i )
    {
        const SBroadphasePair& pair = m_newBroadphasePairs[ i ];
        const typename TBroadphase::SProxyRecord* pA = m_broadphase.GetProxy( pair.proxyKeyA );
        const typename TBroadphase::SProxyRecord* pB = m_broadphase.GetProxy( pair.proxyKeyB );
        if ( GUCEF_NULL == pA || GUCEF_NULL == pB )
            continue;
        bool inserted = false;
        const UInt32 idx = m_contactCache.AddPair(
            pair.proxyKeyA, pair.proxyKeyB,
            pA->bodyId, pB->bodyId,
            pA->colliderId, pB->colliderId,
            TBroadphase::IsSensorProxy( *pA ),
            TBroadphase::IsSensorProxy( *pB ),
            fixedCap, maxContacts, &inserted );
        if ( idx == TContactCache::InvalidIndex )
            ++m_statistics.m_capacityDroppedCount;
    }

    /* Stage 3b: prune contacts whose fat AABBs separated or whose filter no longer passes */
    UInt32 ci = 0;
    while ( ci < m_contactCache.GetContactCount() )
    {
        const typename TContactCache::SContactRecord& c = m_contactCache.GetContacts()[ ci ];
        const bool keep = m_broadphase.IsProxyAlive( c.proxyKeyA )
                       && m_broadphase.IsProxyAlive( c.proxyKeyB )
                       && m_broadphase.TestOverlap( c.proxyKeyA, c.proxyKeyB )
                       && m_broadphase.PassesPairFilter( c.proxyKeyA, c.proxyKeyB, layerMatrix, &exclusionFilter );
        if ( !keep )
        {
            if ( c.isTouching )
            {
                UInt64 userIdA = 0ULL, userIdB = 0ULL;
                UInt32 flagsA = 0U, flagsB = 0U;
                ResolveColliderEventMetadata( c.bodyIdA, c.colliderIdA, userIdA, flagsA );
                ResolveColliderEventMetadata( c.bodyIdB, c.colliderIdB, userIdB, flagsB );

                if ( c.isSensorPair )
                {
                    SSensorOverlapTransition st;
                    st.pairKey = c.pairKey;
                    st.sensorBodyId = c.isSensorA ? c.bodyIdA : c.bodyIdB;
                    st.sensorColliderId = c.isSensorA ? c.colliderIdA : c.colliderIdB;
                    st.otherBodyId = c.isSensorA ? c.bodyIdB : c.bodyIdA;
                    st.otherColliderId = c.isSensorA ? c.colliderIdB : c.colliderIdA;
                    st.beginOverlap = false;
                    m_sensorTransitions.push_back( st );

                    if ( 0 != ( ( flagsA | flagsB ) & PHYSICSCOLLIDER_SENSOR_EVENTS ) )
                    {
                        SPhysicsSensorEventRecord ev;
                        ev.pairKey = c.pairKey;
                        ev.sensorBodyId = st.sensorBodyId;
                        ev.sensorColliderId = st.sensorColliderId;
                        ev.sensorUserId = c.isSensorA ? userIdA : userIdB;
                        ev.otherBodyId = st.otherBodyId;
                        ev.otherColliderId = st.otherColliderId;
                        ev.otherUserId = c.isSensorA ? userIdB : userIdA;
                        ev.beginOverlap = false;
                        m_stepEvents.m_sensorEvents.push_back( ev );
                    }
                }
                else
                {
                    SContactTransition ct;
                    ct.pairKey = c.pairKey;
                    ct.bodyIdA = c.bodyIdA;
                    ct.bodyIdB = c.bodyIdB;
                    ct.colliderIdA = c.colliderIdA;
                    ct.colliderIdB = c.colliderIdB;
                    ct.beginTouching = false;
                    m_contactTransitions.push_back( ct );

                    const SBodyRecord* recA = ResolveBodyRecord( c.bodyIdA );
                    const SBodyRecord* recB = ResolveBodyRecord( c.bodyIdB );
                    if ( GUCEF_NULL != recA && GUCEF_NULL != recB
                      && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recA->solverSetIndex ].m_bodyTypes[ recA->solverSlotIndex ]
                      && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recB->solverSetIndex ].m_bodyTypes[ recB->solverSlotIndex ] )
                    {
                        m_islandManager.MarkSplitCandidateForBody( c.bodyIdA.index );
                    }

                    if ( 0 != ( ( flagsA | flagsB ) & PHYSICSCOLLIDER_CONTACT_EVENTS ) )
                    {
                        SPhysicsContactEndRecord ev;
                        ev.pairKey = c.pairKey;
                        ev.bodyIdA = c.bodyIdA;
                        ev.bodyIdB = c.bodyIdB;
                        ev.colliderIdA = c.colliderIdA;
                        ev.colliderIdB = c.colliderIdB;
                        ev.userIdA = userIdA;
                        ev.userIdB = userIdB;
                        const bool filterPass = m_broadphase.PassesPairFilter( c.proxyKeyA, c.proxyKeyB, layerMatrix, &exclusionFilter );
                        ev.reason = filterPass ? PHYSICSCONTACTEND_SEPARATED : PHYSICSCONTACTEND_FILTERED;
                        m_stepEvents.m_contactEnds.push_back( ev );
                    }
                }
            }
            m_contactCache.RemoveContactAt( ci );
        }
        else
        {
            ++ci;
        }
    }

    /* Stage 4: narrowphase update over all live contacts */
    CColliderAccessor accessor( *this );
    const bool useParallelContacts = ( GUCEF_NULL != m_executor )
                                  && ( m_executor->GetMaxParticipantCount() > 1U )
                                  && ( m_contactCache.GetContactCount() >= m_settings.GetMinimumParallelBatchContacts() );
    m_narrowphase.UpdateContacts(
        m_contactCache,
        accessor,
        m_settings.GetLinearSlop(),
        m_settings.GetSpeculativeDistance(),
        timeStep,
        useParallelContacts ? m_executor : GUCEF_NULL,
        m_settings.GetMinimumParallelBatchContacts() );

    /* Stage 5: emit deterministic contact & sensor transition lists in pairKey order,
       update persistent islands, and wake sleeping bodies on touching contact begins */
    GUCEF::vector< UInt32 > sortedIndices;
    m_contactCache.BuildSortedIndices( sortedIndices );
    for ( size_t i = 0; i < sortedIndices.size(); ++i )
    {
        const typename TContactCache::SContactRecord& c = m_contactCache.GetContacts()[ sortedIndices[ i ] ];
        if ( !c.beginTouching && !c.endTouching )
            continue;

        UInt64 userIdA = 0ULL, userIdB = 0ULL;
        UInt32 flagsA = 0U, flagsB = 0U;
        ResolveColliderEventMetadata( c.bodyIdA, c.colliderIdA, userIdA, flagsA );
        ResolveColliderEventMetadata( c.bodyIdB, c.colliderIdB, userIdB, flagsB );

        if ( c.isSensorPair )
        {
            SSensorOverlapTransition st;
            st.pairKey = c.pairKey;
            st.sensorBodyId = c.isSensorA ? c.bodyIdA : c.bodyIdB;
            st.sensorColliderId = c.isSensorA ? c.colliderIdA : c.colliderIdB;
            st.otherBodyId = c.isSensorA ? c.bodyIdB : c.bodyIdA;
            st.otherColliderId = c.isSensorA ? c.colliderIdB : c.colliderIdA;
            st.beginOverlap = c.beginTouching;
            m_sensorTransitions.push_back( st );

            if ( 0 != ( ( flagsA | flagsB ) & PHYSICSCOLLIDER_SENSOR_EVENTS ) )
            {
                SPhysicsSensorEventRecord ev;
                ev.pairKey = c.pairKey;
                ev.sensorBodyId = st.sensorBodyId;
                ev.sensorColliderId = st.sensorColliderId;
                ev.sensorUserId = c.isSensorA ? userIdA : userIdB;
                ev.otherBodyId = st.otherBodyId;
                ev.otherColliderId = st.otherColliderId;
                ev.otherUserId = c.isSensorA ? userIdB : userIdA;
                ev.beginOverlap = c.beginTouching;
                m_stepEvents.m_sensorEvents.push_back( ev );
            }
        }
        else
        {
            SContactTransition ct;
            ct.pairKey = c.pairKey;
            ct.bodyIdA = c.bodyIdA;
            ct.bodyIdB = c.bodyIdB;
            ct.colliderIdA = c.colliderIdA;
            ct.colliderIdB = c.colliderIdB;
            ct.beginTouching = c.beginTouching;
            m_contactTransitions.push_back( ct );

            const SBodyRecord* recA = ResolveBodyRecord( c.bodyIdA );
            const SBodyRecord* recB = ResolveBodyRecord( c.bodyIdB );
            const bool dynA = ( GUCEF_NULL != recA && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recA->solverSetIndex ].m_bodyTypes[ recA->solverSlotIndex ] );
            const bool dynB = ( GUCEF_NULL != recB && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ recB->solverSetIndex ].m_bodyTypes[ recB->solverSlotIndex ] );

            if ( c.beginTouching )
            {
                if ( dynA && dynB )
                {
                    m_wokenBodyScratch.clear();
                    m_islandManager.LinkBodies( c.bodyIdA.index, c.bodyIdB.index, m_wokenBodyScratch );
                    for ( size_t w = 0; w < m_wokenBodyScratch.size(); ++w )
                    {
                        const UInt32 bIdx = m_wokenBodyScratch[ w ];
                        if ( bIdx < static_cast< UInt32 >( m_bodyRecords.size() ) && m_bodyRecords[ bIdx ].alive )
                            WakeBodyInternal( m_bodyRecords[ bIdx ] );
                    }
                }
                else if ( dynA && SolverSetSleeping == recA->solverSetIndex && GUCEF_NULL != recB && SolverSetAwake == recB->solverSetIndex )
                {
                    WakeIslandAndBodies( c.bodyIdA.index );
                }
                else if ( dynB && SolverSetSleeping == recB->solverSetIndex && GUCEF_NULL != recA && SolverSetAwake == recA->solverSetIndex )
                {
                    WakeIslandAndBodies( c.bodyIdB.index );
                }

                if ( 0 != ( ( flagsA | flagsB ) & PHYSICSCOLLIDER_CONTACT_EVENTS ) )
                {
                    SPhysicsContactBeginRecord< T, TPosition > ev;
                    ev.pairKey = c.pairKey;
                    ev.bodyIdA = c.bodyIdA;
                    ev.bodyIdB = c.bodyIdB;
                    ev.colliderIdA = c.colliderIdA;
                    ev.colliderIdB = c.colliderIdB;
                    ev.userIdA = userIdA;
                    ev.userIdB = userIdB;
                    ev.normal = c.manifold.m_normal;
                    const UInt32 pCount = ( c.manifold.GetPointCount() <= 4U ) ? c.manifold.GetPointCount() : 4U;
                    ev.pointCount = pCount;
                    TTransform colWorldA, colWorldB;
                    TPhysicsBodyType dummyType = PHYSICSBODYTYPE_STATIC;
                    UInt32 dummySlot = 0, dummyFlags = 0;
                    UInt64 dummyUser = 0;
                    CTPhysicsMaterial< T > dummyMat;
                    CContactSolverBodyAccessor solverAccessor( *this );
                    const bool haveA = solverAccessor.GetContactMetadata( c.bodyIdA, c.colliderIdA, dummyType, dummySlot, dummyUser, dummyFlags, dummyMat, colWorldA );
                    const bool haveB = solverAccessor.GetContactMetadata( c.bodyIdB, c.colliderIdB, dummyType, dummySlot, dummyUser, dummyFlags, dummyMat, colWorldB );
                    const TPosition halfPos = MATH::CTNumericTraits< TPosition >::One() / MATH::CTNumericTraits< TPosition >::FromInt32( 2 );
                    for ( UInt32 p = 0; p < pCount; ++p )
                    {
                        ev.separations[ p ] = c.manifold.m_points[ p ].separation;
                        if ( haveA && haveB )
                        {
                            const MATH::CTQuaternion< TPosition > qAPos = MATH::CTQuaternion< TPosition >::FromXYZW(
                                static_cast< TPosition >( colWorldA.rotation.x ),
                                static_cast< TPosition >( colWorldA.rotation.y ),
                                static_cast< TPosition >( colWorldA.rotation.z ),
                                static_cast< TPosition >( colWorldA.rotation.w ) );
                            const MATH::CTQuaternion< TPosition > qBPos = MATH::CTQuaternion< TPosition >::FromXYZW(
                                static_cast< TPosition >( colWorldB.rotation.x ),
                                static_cast< TPosition >( colWorldB.rotation.y ),
                                static_cast< TPosition >( colWorldB.rotation.z ),
                                static_cast< TPosition >( colWorldB.rotation.w ) );
                            const TPosVector3 wA = colWorldA.position + qAPos.Rotate( TPosVector3(
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorA.x ),
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorA.y ),
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorA.z ) ) );
                            const TPosVector3 wB = colWorldB.position + qBPos.Rotate( TPosVector3(
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorB.x ),
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorB.y ),
                                static_cast< TPosition >( c.manifold.m_points[ p ].localAnchorB.z ) ) );
                            ev.points[ p ] = TPosPoint3( ( wA.x + wB.x ) * halfPos, ( wA.y + wB.y ) * halfPos, ( wA.z + wB.z ) * halfPos );
                        }
                    }
                    m_stepEvents.m_contactBegins.push_back( ev );
                }
            }
            else if ( c.endTouching )
            {
                if ( dynA && dynB )
                    m_islandManager.MarkSplitCandidateForBody( c.bodyIdA.index );

                if ( 0 != ( ( flagsA | flagsB ) & PHYSICSCOLLIDER_CONTACT_EVENTS ) )
                {
                    SPhysicsContactEndRecord ev;
                    ev.pairKey = c.pairKey;
                    ev.bodyIdA = c.bodyIdA;
                    ev.bodyIdB = c.bodyIdB;
                    ev.colliderIdA = c.colliderIdA;
                    ev.colliderIdB = c.colliderIdB;
                    ev.userIdA = userIdA;
                    ev.userIdB = userIdB;
                    ev.reason = PHYSICSCONTACTEND_SEPARATED;
                    m_stepEvents.m_contactEnds.push_back( ev );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::EvaluateCcdCandidate( UInt32 candidateIndex, const T& timeStep ) const
{
    typedef GEOMETRY::CTMotion3D< T > TMotion;
    typedef GEOMETRY::CTAxisAlignedBox3D< TPosition > TAabbPos;

    const TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const UInt32 slotA = m_ccdCandidateSlotsScratch[ candidateIndex ];
    const SPhysicsObjectId bodyIdA = awake.m_bodyIds[ slotA ];
    const SBodyRecord* recA = ResolveBodyRecord( bodyIdA );
    SToiCandidateOutcome& out = m_ccdOutcomesScratch[ candidateIndex ];
    out = SToiCandidateOutcome();
    if ( GUCEF_NULL == recA || GUCEF_NULL == recA->body )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T linearSlop = m_settings.GetLinearSlop();
    const bool isBulletA = ( 0 != ( awake.m_flags[ slotA ] & PHYSICSBODY_BULLET ) );

    const TPosVector3 startComA = m_preStepPositionsScratch[ slotA ];
    const TQuat startRotA = m_preStepRotationsScratch[ slotA ];
    const TPosVector3 endComA = awake.m_positions[ slotA ];
    const TQuat endRotA = awake.m_rotations[ slotA ];
    const TVector3& localComA = awake.m_localCentreOfMass[ slotA ];
    const TPosVector3 startOrigA = startComA - TPosVector3(
        static_cast< TPosition >( startRotA.Rotate( localComA ).x ),
        static_cast< TPosition >( startRotA.Rotate( localComA ).y ),
        static_cast< TPosition >( startRotA.Rotate( localComA ).z ) );
    const TPosVector3 endOrigA = endComA - TPosVector3(
        static_cast< TPosition >( endRotA.Rotate( localComA ).x ),
        static_cast< TPosition >( endRotA.Rotate( localComA ).y ),
        static_cast< TPosition >( endRotA.Rotate( localComA ).z ) );
    const TPosVector3 bodyDispA = endOrigA - startOrigA;

    /* Compute swept AABB enclosing body A from start to end expanded by linearSlop.
       worldBoundsMin/Max still reflect the pre-step pose until Stage 9 finalises them. */
    const TPosVector3 bMinStart = awake.m_worldBoundsMin[ slotA ];
    const TPosVector3 bMaxStart = awake.m_worldBoundsMax[ slotA ];
    const TPosVector3 bMinEnd = bMinStart + bodyDispA;
    const TPosVector3 bMaxEnd = bMaxStart + bodyDispA;
    const TPosition slopPos = static_cast< TPosition >( linearSlop );
    const TPosVector3 marginVec( slopPos, slopPos, slopPos );
    const TAabbPos sweptBounds(
        MATH::CTPoint3D< TPosition >(
            ( bMinStart.x < bMinEnd.x ? bMinStart.x : bMinEnd.x ) - marginVec.x,
            ( bMinStart.y < bMinEnd.y ? bMinStart.y : bMinEnd.y ) - marginVec.y,
            ( bMinStart.z < bMinEnd.z ? bMinStart.z : bMinEnd.z ) - marginVec.z ),
        MATH::CTPoint3D< TPosition >(
            ( bMaxStart.x > bMaxEnd.x ? bMaxStart.x : bMaxEnd.x ) + marginVec.x,
            ( bMaxStart.y > bMaxEnd.y ? bMaxStart.y : bMaxEnd.y ) + marginVec.y,
            ( bMaxStart.z > bMaxEnd.z ? bMaxStart.z : bMaxEnd.z ) + marginVec.z ) );

    UInt32 treeMask = ( 1U << TBroadphase::TreeStatic );
    if ( isBulletA )
        treeMask |= ( 1U << TBroadphase::TreeKinematic ) | ( 1U << TBroadphase::TreeDynamic );

    GUCEF::vector< UInt32 > queryProxies;
    m_broadphase.QueryAabb( sweptBounds, treeMask, queryProxies );
    if ( queryProxies.empty() )
        return;

    const CPhysicsLayerMatrix& layerMatrix = m_settings.GetLayerMatrix();
    CExclusionFilter exclusionFilter( *this );
    const UInt32 colCountA = recA->body->GetColliderCount();

    UInt32 bestProxyKeyB = GUCEF_UINT32MAX;
    UInt32 bestColIdxA = GUCEF_UINT32MAX;

    for ( size_t pi = 0; pi < queryProxies.size(); ++pi )
    {
        const UInt32 proxyKeyB = queryProxies[ pi ];
        const typename TBroadphase::SProxyRecord* pB = m_broadphase.GetProxy( proxyKeyB );
        if ( GUCEF_NULL == pB || pB->bodyIndex == bodyIdA.index )
            continue;
        if ( TBroadphase::IsDisabledProxy( *pB ) || TBroadphase::IsSensorProxy( *pB ) )
            continue;

        const SBodyRecord* recB = ResolveBodyRecord( pB->bodyId );
        if ( GUCEF_NULL == recB || GUCEF_NULL == recB->body )
            continue;
        const TSolverSet& setB = m_solverSets[ recB->solverSetIndex ];
        const UInt32 slotB = recB->solverSlotIndex;
        /* Bullets vs bullets are not handled (design §6.10) */
        if ( PHYSICSBODYTYPE_DYNAMIC == pB->bodyType && 0 != ( setB.m_flags[ slotB ] & PHYSICSBODY_BULLET ) )
            continue;

        const TCollider* colB = GUCEF_NULL;
        if ( 0 == ( pB->colliderId.index & 0x80000000U ) )
        {
            if ( recB->body->m_hasInlineCollider && recB->body->m_inlineCollider.m_colliderId == pB->colliderId )
                colB = &recB->body->m_inlineCollider;
        }
        else
        {
            const UInt32 poolIdx = pB->colliderId.index & 0x7FFFFFFFU;
            if ( poolIdx < static_cast< UInt32 >( m_overflowColliders.size() ) && m_overflowColliders[ poolIdx ].alive )
                colB = &m_overflowColliders[ poolIdx ].collider;
        }
        if ( GUCEF_NULL == colB || colB->m_shape.IsNULL() )
            continue;

        const TPosVector3 endOrigB = setB.ComputeNodeOriginPosition( slotB );
        const TQuat endRotB = setB.m_rotations[ slotB ];
        TPosVector3 startOrigB = endOrigB;
        TQuat startRotB = endRotB;
        if ( SolverSetAwake == recB->solverSetIndex && slotB < static_cast< UInt32 >( m_preStepPositionsScratch.size() ) )
        {
            startRotB = m_preStepRotationsScratch[ slotB ];
            const TVector3 startComOffB = startRotB.Rotate( setB.m_localCentreOfMass[ slotB ] );
            startOrigB = m_preStepPositionsScratch[ slotB ] - TPosVector3(
                static_cast< TPosition >( startComOffB.x ),
                static_cast< TPosition >( startComOffB.y ),
                static_cast< TPosition >( startComOffB.z ) );
        }

        const TPosVector3 localPosB(
            static_cast< TPosition >( colB->m_localTransform.position.x ),
            static_cast< TPosition >( colB->m_localTransform.position.y ),
            static_cast< TPosition >( colB->m_localTransform.position.z ) );
        const MATH::CTQuaternion< TPosition > qB0Pos = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( startRotB.x ), static_cast< TPosition >( startRotB.y ),
            static_cast< TPosition >( startRotB.z ), static_cast< TPosition >( startRotB.w ) );
        const MATH::CTQuaternion< TPosition > qB1Pos = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( endRotB.x ), static_cast< TPosition >( endRotB.y ),
            static_cast< TPosition >( endRotB.z ), static_cast< TPosition >( endRotB.w ) );
        const TPosVector3 colBStartW = startOrigB + qB0Pos.Rotate( localPosB );
        const TPosVector3 colBEndW = endOrigB + qB1Pos.Rotate( localPosB );
        const TQuat colBStartRot = ( startRotB * colB->m_localTransform.rotation ).Normalized();
        const TQuat colBEndRot = ( endRotB * colB->m_localTransform.rotation ).Normalized();
        const T scaleB = ( colB->m_localTransform.scale.x > zero ) ? colB->m_localTransform.scale.x : one;

        for ( UInt32 ca = 0; ca < colCountA; ++ca )
        {
            const TCollider* colA = recA->body->GetCollider( ca );
            if ( GUCEF_NULL == colA || colA->m_shape.IsNULL() || colA->IsSensor() )
                continue;
            if ( colA->m_broadphaseProxyKey == TBroadphase::NullProxyKey )
                continue;
            if ( !m_broadphase.PassesPairFilter( colA->m_broadphaseProxyKey, proxyKeyB, layerMatrix, &exclusionFilter ) )
                continue;

            const TPosVector3 localPosA(
                static_cast< TPosition >( colA->m_localTransform.position.x ),
                static_cast< TPosition >( colA->m_localTransform.position.y ),
                static_cast< TPosition >( colA->m_localTransform.position.z ) );
            const MATH::CTQuaternion< TPosition > qA0Pos = MATH::CTQuaternion< TPosition >::FromXYZW(
                static_cast< TPosition >( startRotA.x ), static_cast< TPosition >( startRotA.y ),
                static_cast< TPosition >( startRotA.z ), static_cast< TPosition >( startRotA.w ) );
            const MATH::CTQuaternion< TPosition > qA1Pos = MATH::CTQuaternion< TPosition >::FromXYZW(
                static_cast< TPosition >( endRotA.x ), static_cast< TPosition >( endRotA.y ),
                static_cast< TPosition >( endRotA.z ), static_cast< TPosition >( endRotA.w ) );
            const TPosVector3 colAStartW = startOrigA + qA0Pos.Rotate( localPosA );
            const TPosVector3 colAEndW = endOrigA + qA1Pos.Rotate( localPosA );
            const TQuat colAStartRot = ( startRotA * colA->m_localTransform.rotation ).Normalized();
            const TQuat colAEndRot = ( endRotA * colA->m_localTransform.rotation ).Normalized();
            const T scaleA = ( colA->m_localTransform.scale.x > zero ) ? colA->m_localTransform.scale.x : one;

            /* Express both motions in collider A's start-position frame for large-world precision */
            const TPosVector3 dA1 = colAEndW - colAStartW;
            const TPosVector3 dB0 = colBStartW - colAStartW;
            const TPosVector3 dB1 = colBEndW - colAStartW;

            const TMotion motA = TMotion::FromPlacements(
                MATH::CTPoint3D< T >(), colAStartRot,
                MATH::CTPoint3D< T >( static_cast< T >( dA1.x ), static_cast< T >( dA1.y ), static_cast< T >( dA1.z ) ), colAEndRot );
            const TMotion motB = TMotion::FromPlacements(
                MATH::CTPoint3D< T >( static_cast< T >( dB0.x ), static_cast< T >( dB0.y ), static_cast< T >( dB0.z ) ), colBStartRot,
                MATH::CTPoint3D< T >( static_cast< T >( dB1.x ), static_cast< T >( dB1.y ), static_cast< T >( dB1.z ) ), colBEndRot );

            GEOMETRY::TTimeOfImpactState toiState = GEOMETRY::TOISTATE_SEPARATED;
            T toi = one;
            TVector3 outNormA;
            MATH::CTPoint3D< T > ptOnBLocal;
            if ( !CTCollisionDispatchTable< T >::ComputeTimeOfImpact(
                    *colA->m_shape, motA, scaleA,
                    *colB->m_shape, motB, scaleB,
                    linearSlop, toiState, toi, outNormA, ptOnBLocal ) )
                continue;

            /* Ignore TOISTATE_OVERLAPPING when body A is moving away from obstacle B */
            if ( GEOMETRY::TOISTATE_OVERLAPPING == toiState )
            {
                const TVector3 dispA( static_cast< T >( bodyDispA.x ), static_cast< T >( bodyDispA.y ), static_cast< T >( bodyDispA.z ) );
                if ( dispA.Dot( outNormA ) >= zero )
                    continue;
            }

            const bool better = ( !out.hit )
                             || ( toi < out.toi )
                             || ( toi == out.toi && ( proxyKeyB < bestProxyKeyB || ( proxyKeyB == bestProxyKeyB && ca < bestColIdxA ) ) );
            if ( better )
            {
                out.hit = true;
                out.toi = toi;
                out.hitNormal = outNormA;
                out.hitPoint = TPosPoint3(
                    colAStartW.x + static_cast< TPosition >( ptOnBLocal.x ),
                    colAStartW.y + static_cast< TPosition >( ptOnBLocal.y ),
                    colAStartW.z + static_cast< TPosition >( ptOnBLocal.z ) );
                out.selfColliderId = colA->m_colliderId;
                out.hitBodyId = pB->bodyId;
                out.hitColliderId = pB->colliderId;
                out.hitBodyIndex = pB->bodyIndex;
                out.hitUserId = recB->body->GetUserId();
                out.selfColliderFlags = colA->m_flags | colA->m_filter.flags;
                out.hitColliderFlags = colB->m_flags | colB->m_filter.flags;
                out.combinedRestitution = CTPhysicsMaterial< T >::CombineRestitution( colA->m_material, colB->m_material );
                bestProxyKeyB = proxyKeyB;
                bestColIdxA = ca;
            }
        }
    }
    (void) timeStep;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::StageContinuousCollision( const T& timeStep, bool useParallel )
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T half = one / TMathTraits::FromInt32( 2 );
    const T linearSlop = m_settings.GetLinearSlop();
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const UInt32 awakeCount = awake.GetCount();
    if ( 0 == awakeCount || !( timeStep > zero ) )
        return;

    m_ccdCandidateSlotsScratch.clear();
    for ( UInt32 slot = 0; slot < awakeCount; ++slot )
    {
        if ( PHYSICSBODYTYPE_DYNAMIC != awake.m_bodyTypes[ slot ] )
            continue;
        if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_DISABLED ) )
            continue;
        const SBodyRecord* rec = ResolveBodyRecord( awake.m_bodyIds[ slot ] );
        if ( GUCEF_NULL == rec )
            continue;
        if ( PHYSICSMOTION_LINEAR_CAST != rec->motionQuality && 0 == ( awake.m_flags[ slot ] & PHYSICSBODY_BULLET ) )
            continue;

        const TPosVector3 dispPos = awake.m_positions[ slot ] - m_preStepPositionsScratch[ slot ];
        const T linDisp = TVector3(
            static_cast< T >( dispPos.x ),
            static_cast< T >( dispPos.y ),
            static_cast< T >( dispPos.z ) ).GetLength();

        const TPosVector3 extPos = ( awake.m_worldBoundsMax[ slot ] - awake.m_worldBoundsMin[ slot ] ) * static_cast< TPosition >( half );
        const T ex = ( extPos.x > static_cast< TPosition >( zero ) ) ? static_cast< T >( extPos.x ) : linearSlop;
        const T ey = ( extPos.y > static_cast< TPosition >( zero ) ) ? static_cast< T >( extPos.y ) : linearSlop;
        const T ez = ( extPos.z > static_cast< TPosition >( zero ) ) ? static_cast< T >( extPos.z ) : linearSlop;
        T minExt = ( ex < ey ) ? ex : ey;
        if ( ez < minExt ) minExt = ez;
        if ( minExt < linearSlop ) minExt = linearSlop;
        T maxExt = ( ex > ey ) ? ex : ey;
        if ( ez > maxExt ) maxExt = ez;

        const T angDisp = awake.m_angularVelocities[ slot ].GetLength() * timeStep * maxExt;
        if ( linDisp + angDisp > half * minExt )
            m_ccdCandidateSlotsScratch.push_back( slot );
    }

    const UInt32 candCount = static_cast< UInt32 >( m_ccdCandidateSlotsScratch.size() );
    if ( 0 == candCount )
        return;

    /* Canonical sort by ascending bodyIndex for deterministic evaluation and application */
    for ( UInt32 i = 1U; i < candCount; ++i )
    {
        const UInt32 keySlot = m_ccdCandidateSlotsScratch[ i ];
        const UInt32 keyBodyIdx = awake.m_bodyIds[ keySlot ].index;
        UInt32 k = i;
        while ( k > 0U && keyBodyIdx < awake.m_bodyIds[ m_ccdCandidateSlotsScratch[ k - 1U ] ].index )
        {
            m_ccdCandidateSlotsScratch[ k ] = m_ccdCandidateSlotsScratch[ k - 1U ];
            --k;
        }
        m_ccdCandidateSlotsScratch[ k ] = keySlot;
    }

    m_ccdOutcomesScratch.assign( candCount, SToiCandidateOutcome() );
    if ( useParallel && candCount >= 8U )
    {
        const UInt32 blockSize = 8U;
        const UInt32 chunkCount = ( candCount + blockSize - 1U ) / blockSize;
        CCcdChunkBody ccdBody( *this, timeStep, blockSize );
        m_executor->Run( ccdBody, chunkCount );
    }
    else
    {
        for ( UInt32 i = 0; i < candCount; ++i )
            EvaluateCcdCandidate( i, timeStep );
    }

    /* Apply hits serially in ascending bodyIndex order (time stealing) */
    const T restThresh = m_settings.GetRestitutionThreshold();
    const T hitThresh = m_settings.GetHitEventThreshold();
    for ( UInt32 i = 0; i < candCount; ++i )
    {
        const SToiCandidateOutcome& oc = m_ccdOutcomesScratch[ i ];
        if ( !oc.hit )
            continue;
        const UInt32 slotA = m_ccdCandidateSlotsScratch[ i ];
        const SPhysicsObjectId bodyIdA = awake.m_bodyIds[ slotA ];
        const SBodyRecord* recA = ResolveBodyRecord( bodyIdA );
        if ( GUCEF_NULL == recA )
            continue;

        const TPosVector3 startPosA = m_preStepPositionsScratch[ slotA ];
        const TQuat startRotA = m_preStepRotationsScratch[ slotA ];
        const TPosVector3 endPosA = awake.m_positions[ slotA ];
        const TQuat endRotA = awake.m_rotations[ slotA ];
        const TPosVector3 dispPosA = endPosA - startPosA;
        const TPosition tPos = static_cast< TPosition >( oc.toi );

        awake.m_positions[ slotA ] = startPosA + dispPosA * tPos;
        const GEOMETRY::CTMotion3D< T > bodyMotA = GEOMETRY::CTMotion3D< T >::FromPlacements(
            MATH::CTPoint3D< T >(), startRotA,
            MATH::CTPoint3D< T >( static_cast< T >( dispPosA.x ), static_cast< T >( dispPosA.y ), static_cast< T >( dispPosA.z ) ), endRotA );
        awake.m_rotations[ slotA ] = bodyMotA.GetRotation( oc.toi ).Normalized();
        awake.RefreshWorldInvInertia( slotA );
        awake.m_movedThisStep[ slotA ] = 1;

        /* Normal velocity response along outward normal pointing B -> A */
        TVector3 vA = awake.m_linearVelocities[ slotA ];
        TVector3 vB;
        T invMA = awake.m_invMass[ slotA ];
        T invMB = zero;
        const SBodyRecord* recB = ResolveBodyRecord( oc.hitBodyId );
        bool hitDynamic = false;
        if ( GUCEF_NULL != recB )
        {
            const TSolverSet& setB = m_solverSets[ recB->solverSetIndex ];
            hitDynamic = ( PHYSICSBODYTYPE_DYNAMIC == setB.m_bodyTypes[ recB->solverSlotIndex ] );
            vB = setB.m_linearVelocities[ recB->solverSlotIndex ];
            if ( hitDynamic )
                invMB = setB.m_invMass[ recB->solverSlotIndex ];
        }

        const TVector3 n = oc.hitNormal;
        const T vRelN = ( vA - vB ).Dot( n );
        if ( vRelN < zero )
        {
            const T approachSpeed = -vRelN;
            const T e = ( approachSpeed > restThresh ) ? oc.combinedRestitution : zero;
            if ( hitDynamic && GUCEF_NULL != recB )
            {
                if ( SolverSetSleeping == recB->solverSetIndex )
                    WakeIslandAndBodies( oc.hitBodyIndex );
                const SBodyRecord* liveRecB = ResolveBodyRecord( oc.hitBodyId );
                if ( GUCEF_NULL != liveRecB )
                {
                    TSolverSet& liveSetB = m_solverSets[ liveRecB->solverSetIndex ];
                    const UInt32 liveSlotB = liveRecB->solverSlotIndex;
                    const T denom = invMA + invMB;
                    if ( denom > zero )
                    {
                        const T j = -( one + e ) * vRelN / denom;
                        vA += n * ( j * invMA );
                        liveSetB.m_linearVelocities[ liveSlotB ] -= n * ( j * invMB );
                        liveSetB.m_movedThisStep[ liveSlotB ] = 1;
                    }
                }
            }
            else
            {
                vA -= n * ( ( one + e ) * vRelN );
            }
            awake.m_linearVelocities[ slotA ] = vA;

            if ( 0 != ( ( oc.selfColliderFlags | oc.hitColliderFlags ) & PHYSICSCOLLIDER_HIT_EVENTS )
              && approachSpeed >= hitThresh )
            {
                SPhysicsHitRecord< T, TPosition > hr;
                hr.bodyIdA = bodyIdA;
                hr.bodyIdB = oc.hitBodyId;
                hr.colliderIdA = oc.selfColliderId;
                hr.colliderIdB = oc.hitColliderId;
                hr.userIdA = recA->body ? recA->body->GetUserId() : 0ULL;
                hr.userIdB = oc.hitUserId;
                hr.point = oc.hitPoint;
                hr.normal = n;
                hr.approachSpeed = approachSpeed;
                m_stepEvents.m_hits.push_back( hr );
            }
        }
        ++m_statistics.m_continuousImpactCount;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::StageSyncIn( const T& timeStep )
{GUCEF_TRACE;

    /* Process queued teleports triggered by external node mutations */
    for ( size_t i = 0; i < m_invalidatedBodyIndices.size(); ++i )
    {
        const UInt32 bodyIdx = m_invalidatedBodyIndices[ i ];
        if ( bodyIdx >= static_cast< UInt32 >( m_bodyRecords.size() ) )
            continue;
        SBodyRecord& rec = m_bodyRecords[ bodyIdx ];
        rec.queuedInvalidation = false;
        if ( !rec.alive || GUCEF_NULL == rec.body )
            continue;

        TSolverSet& set = m_solverSets[ rec.solverSetIndex ];
        const UInt32 slot = rec.solverSlotIndex;
        const TPhysicsBodyType bodyType = set.m_bodyTypes[ slot ];

        if ( PHYSICSBODYTYPE_KINEMATIC == bodyType )
            continue; /* handled in kinematic pass below */

        const MATH::CTMatrix4D< TPosition > relMat = rec.body->GetTransformToPrecise( *m_simulationSpace );
        typename TSpace::TTransform nodeRel;
        TSpace::TransformFromMatrix( relMat, nodeRel );
        const TTransform simXf = NodeTransformToSimTransform( nodeRel );

        set.m_rotations[ slot ] = simXf.rotation;
        set.m_positions[ slot ] = set.ComputeComPosition( simXf.position, simXf.rotation, set.m_localCentreOfMass[ slot ] );
        set.RefreshWorldInvInertia( slot );
        UpdateBodyWorldBounds( rec.solverSetIndex, slot );

        if ( PHYSICSBODYTYPE_DYNAMIC == bodyType )
            WakeIslandAndBodies( bodyIdx );
    }
    m_invalidatedBodyIndices.clear();

    /* Sync kinematic bodies in the awake set */
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const UInt32 awakeCount = awake.GetCount();
    for ( UInt32 slot = 0; slot < awakeCount; ++slot )
    {
        if ( PHYSICSBODYTYPE_KINEMATIC != awake.m_bodyTypes[ slot ] )
            continue;
        const SPhysicsObjectId id = awake.m_bodyIds[ slot ];
        SBodyRecord* rec = ResolveBodyRecordMutable( id );
        if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
            continue;
        TBody* body = rec->body;

        if ( body->m_hasKinematicTarget )
        {
            const TPosVector3 disp = body->m_kinematicTarget.position - awake.m_positions[ slot ];
            awake.m_linearVelocities[ slot ] = body->m_kinematicTargetLinearVelocity;
            awake.m_angularVelocities[ slot ] = body->m_kinematicTargetAngularVelocity;
            awake.m_rotations[ slot ] = body->m_kinematicTarget.rotation;
            awake.m_positions[ slot ] = body->m_kinematicTarget.position;
            awake.m_movedThisStep[ slot ] = 1;
            body->m_hasKinematicTarget = false;
            const bool prevSync = m_syncingOut;
            m_syncingOut = true;
            body->SetLocalTransform( SimTransformToNodeTransform( body->m_kinematicTarget ) );
            m_syncingOut = prevSync;
            const MATH::CTMatrix4D< TPosition > relMat = body->GetTransformToPrecise( *m_simulationSpace );
            TSpace::TransformFromMatrix( relMat, body->m_lastKinematicNodeTransform );
            body->m_hasLastKinematicNodeTransform = true;
            UpdateBodyWorldBounds( SolverSetAwake, slot );
            SyncBodyBroadphaseProxies( *rec, disp );
        }
        else
        {
            const MATH::CTMatrix4D< TPosition > relMat = body->GetTransformToPrecise( *m_simulationSpace );
            typename TSpace::TTransform nodeRel;
            TSpace::TransformFromMatrix( relMat, nodeRel );
            const TTransform currXf = NodeTransformToSimTransform( nodeRel );
            TPosVector3 disp;
            if ( body->m_hasLastKinematicNodeTransform && timeStep > TMathTraits::Zero() )
            {
                const TTransform prevXf = NodeTransformToSimTransform( body->m_lastKinematicNodeTransform );
                const TPosVector3 dp = currXf.position - prevXf.position;
                disp = dp;
                awake.m_linearVelocities[ slot ] = TVector3(
                    static_cast< T >( dp.x / static_cast< TPosition >( timeStep ) ),
                    static_cast< T >( dp.y / static_cast< TPosition >( timeStep ) ),
                    static_cast< T >( dp.z / static_cast< TPosition >( timeStep ) ) );
                awake.m_angularVelocities[ slot ] = ComputeAngularVelocityFromDelta( prevXf.rotation, currXf.rotation, timeStep );
            }
            awake.m_positions[ slot ] = currXf.position;
            awake.m_rotations[ slot ] = currXf.rotation;
            body->m_lastKinematicNodeTransform = nodeRel;
            body->m_hasLastKinematicNodeTransform = true;
            UpdateBodyWorldBounds( SolverSetAwake, slot );
            SyncBodyBroadphaseProxies( *rec, disp );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::IntegrateVelocitiesRange( UInt32 beginSlot, UInt32 endSlot, const T& subStepDt )
{
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const TVector3& gravity = m_settings.GetGravity();
    const T maxSpeed = m_settings.GetMaxLinearSpeed();
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    for ( UInt32 slot = beginSlot; slot < endSlot; ++slot )
    {
        if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_DISABLED ) )
            continue;

        const TPhysicsBodyType bodyType = awake.m_bodyTypes[ slot ];
        if ( PHYSICSBODYTYPE_DYNAMIC != bodyType )
            continue;

        const UInt32 dof = awake.m_dofMasks[ slot ];
        const T invM = awake.m_invMass[ slot ];

        /* 1. Velocity integration (gravity + external forces/torques) */
        TVector3 linVel = awake.m_linearVelocities[ slot ];
        TVector3 angVel = awake.m_angularVelocities[ slot ];

        if ( invM > zero )
        {
            const TVector3 accel = gravity * awake.m_gravityScale[ slot ] + awake.m_forces[ slot ] * invM;
            linVel += accel * subStepDt;
        }

        const TMatrix3& worldInvI = awake.m_worldInvInertia[ slot ];
        angVel += ( worldInvI * awake.m_torques[ slot ] ) * subStepDt;

        /* Optional implicit gyroscopic term (single Newton step in principal frame, pure + - * /) */
        if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_GYROSCOPIC ) )
        {
            const TVector3& invDiag = awake.m_localInvInertiaDiag[ slot ];
            if ( invDiag.x > zero && invDiag.y > zero && invDiag.z > zero )
            {
                const TVector3 Idiag( one / invDiag.x, one / invDiag.y, one / invDiag.z );
                const TQuat qWorld = ( awake.m_rotations[ slot ] * awake.m_principalRotations[ slot ] ).Normalized();
                const TQuat qInv = qWorld.Inverse();
                const TVector3 w = qInv.Rotate( angVel );
                const TVector3 Iw( Idiag.x * w.x, Idiag.y * w.y, Idiag.z * w.z );
                const TVector3 f = w.Cross( Iw ) * subStepDt;

                TMatrix3 jac = TMatrix3::Zero();
                jac( 0, 0 ) = Idiag.x;
                jac( 1, 1 ) = Idiag.y;
                jac( 2, 2 ) = Idiag.z;
                /* skew(w) * diag(I) - skew(Iw) */
                jac( 0, 1 ) = ( -w.z * Idiag.y + Iw.z ) * subStepDt;
                jac( 0, 2 ) = (  w.y * Idiag.z - Iw.y ) * subStepDt;
                jac( 1, 0 ) = (  w.z * Idiag.x - Iw.z ) * subStepDt;
                jac( 1, 2 ) = ( -w.x * Idiag.z + Iw.x ) * subStepDt;
                jac( 2, 0 ) = ( -w.y * Idiag.x + Iw.y ) * subStepDt;
                jac( 2, 1 ) = (  w.x * Idiag.y - Iw.x ) * subStepDt;

                TMatrix3 jacInv = TMatrix3::Zero();
                if ( Invert3x3( jac, jacInv ) )
                {
                    const TVector3 wNew = w - jacInv * f;
                    angVel = qWorld.Rotate( wNew );
                }
            }
        }

        /* 2. Damping: v <- v / (1 + h * c) */
        const T linDamp = awake.m_linearDamping[ slot ];
        if ( linDamp > zero )
            linVel = linVel / ( one + subStepDt * linDamp );
        const T angDamp = awake.m_angularDamping[ slot ];
        if ( angDamp > zero )
            angVel = angVel / ( one + subStepDt * angDamp );

        /* 3. Apply degree-of-freedom locks */
        if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_X ) ) linVel.x = zero;
        if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Y ) ) linVel.y = zero;
        if ( 0 == ( dof & PHYSICSDOF_TRANSLATION_Z ) ) linVel.z = zero;
        if ( 0 == ( dof & PHYSICSDOF_ROTATION_X ) )    angVel.x = zero;
        if ( 0 == ( dof & PHYSICSDOF_ROTATION_Y ) )    angVel.y = zero;
        if ( 0 == ( dof & PHYSICSDOF_ROTATION_Z ) )    angVel.z = zero;

        /* 4. Linear speed clamp */
        if ( maxSpeed > zero )
            linVel = linVel.ClampLength( maxSpeed );

        awake.m_linearVelocities[ slot ] = linVel;
        awake.m_angularVelocities[ slot ] = angVel;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::IntegratePositionsRange( UInt32 beginSlot, UInt32 endSlot, const T& subStepDt )
{
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T half = one / TMathTraits::FromInt32( 2 );
    const TPosition hPos = static_cast< TPosition >( subStepDt );

    for ( UInt32 slot = beginSlot; slot < endSlot; ++slot )
    {
        if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_DISABLED ) )
            continue;

        if ( PHYSICSBODYTYPE_DYNAMIC != awake.m_bodyTypes[ slot ] )
            continue;

        const TVector3 linVel = awake.m_linearVelocities[ slot ];
        const TVector3 angVel = awake.m_angularVelocities[ slot ];
        const TVector3 deltaPos = linVel * subStepDt;
        const TVector3 deltaAngle = angVel * subStepDt;

        awake.m_positions[ slot ] = awake.m_positions[ slot ] + TPosVector3(
            static_cast< TPosition >( linVel.x ) * hPos,
            static_cast< TPosition >( linVel.y ) * hPos,
            static_cast< TPosition >( linVel.z ) * hPos );

        const TQuat q = awake.m_rotations[ slot ];
        const TQuat omegaQ = TQuat::FromXYZW( angVel.x, angVel.y, angVel.z, zero );
        const TQuat dq = omegaQ * q;
        const T halfH = half * subStepDt;
        awake.m_rotations[ slot ] = TQuat::FromXYZW(
            q.x + halfH * dq.x,
            q.y + halfH * dq.y,
            q.z + halfH * dq.z,
            q.w + halfH * dq.w ).Normalized();

        awake.RefreshWorldInvInertia( slot );
        awake.m_movedThisStep[ slot ] = 1;
        m_contactSolver.AccumulateBodyDelta( slot, deltaPos, deltaAngle );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::FinaliseAwakeRange( UInt32 beginSlot, UInt32 endSlot )
{
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    for ( UInt32 slot = beginSlot; slot < endSlot; ++slot )
    {
        awake.RefreshWorldInvInertia( slot );
        UpdateBodyWorldBounds( SolverSetAwake, slot );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::UpdateSleepingAndIslands( const T& timeStep )
{GUCEF_TRACE;

    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const UInt32 awakeCount = awake.GetCount();
    const T zero = TMathTraits::Zero();
    const T linThresh = m_settings.GetSleepLinearThreshold();
    const T angThresh = m_settings.GetSleepAngularThreshold();
    const T linThreshSq = linThresh * linThresh;
    const T angThreshSq = angThresh * angThresh;
    const T timeToSleep = m_settings.GetTimeToSleep();

    /* 1. Update sleep timers per awake dynamic body */
    for ( UInt32 slot = 0; slot < awakeCount; ++slot )
    {
        if ( PHYSICSBODYTYPE_DYNAMIC != awake.m_bodyTypes[ slot ] )
            continue;
        const bool canSleep = ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_ENABLE_SLEEP ) );
        const T linSq = awake.m_linearVelocities[ slot ].GetSquaredLength();
        const T angSq = awake.m_angularVelocities[ slot ].GetSquaredLength();
        if ( canSleep && linSq <= linThreshSq && angSq <= angThreshSq )
            awake.m_sleepTimes[ slot ] += timeStep;
        else
            awake.m_sleepTimes[ slot ] = zero;
    }

    /* 2. Build canonical sorted dynamic-dynamic touching + joint edge list and try at most 1 island split */
    m_liveDynamicEdgesScratch.clear();
    m_isDynamicByBodyIndexScratch.assign( m_bodyRecords.size(), false );
    for ( size_t bi = 0; bi < m_bodyRecords.size(); ++bi )
    {
        const SBodyRecord& r = m_bodyRecords[ bi ];
        if ( r.alive && PHYSICSBODYTYPE_DYNAMIC == m_solverSets[ r.solverSetIndex ].m_bodyTypes[ r.solverSlotIndex ] )
            m_isDynamicByBodyIndexScratch[ bi ] = true;
    }
    m_jointSolver.CollectLiveDynamicEdges( m_isDynamicByBodyIndexScratch, m_liveDynamicEdgesScratch );
    const GUCEF::vector< typename TContactCache::SContactRecord >& contacts = m_contactCache.GetContacts();
    for ( size_t i = 0; i < contacts.size(); ++i )
    {
        const typename TContactCache::SContactRecord& c = contacts[ i ];
        if ( c.isSensorPair || !c.isTouching )
            continue;
        const SBodyRecord* recA = ResolveBodyRecord( c.bodyIdA );
        const SBodyRecord* recB = ResolveBodyRecord( c.bodyIdB );
        if ( GUCEF_NULL == recA || GUCEF_NULL == recB )
            continue;
        if ( PHYSICSBODYTYPE_DYNAMIC != m_solverSets[ recA->solverSetIndex ].m_bodyTypes[ recA->solverSlotIndex ]
          || PHYSICSBODYTYPE_DYNAMIC != m_solverSets[ recB->solverSetIndex ].m_bodyTypes[ recB->solverSlotIndex ] )
            continue;
        const UInt32 lo = ( c.bodyIdA.index < c.bodyIdB.index ) ? c.bodyIdA.index : c.bodyIdB.index;
        const UInt32 hi = ( c.bodyIdA.index < c.bodyIdB.index ) ? c.bodyIdB.index : c.bodyIdA.index;
        m_liveDynamicEdgesScratch.push_back( ( static_cast< UInt64 >( lo ) << 32 ) | static_cast< UInt64 >( hi ) );
    }
    for ( size_t i = 1; i < m_liveDynamicEdgesScratch.size(); ++i )
    {
        const UInt64 key = m_liveDynamicEdgesScratch[ i ];
        size_t k = i;
        while ( k > 0 && key < m_liveDynamicEdgesScratch[ k - 1 ] )
        {
            m_liveDynamicEdgesScratch[ k ] = m_liveDynamicEdgesScratch[ k - 1 ];
            --k;
        }
        m_liveDynamicEdgesScratch[ k ] = key;
    }
    m_islandManager.TrySplitOneCandidate( m_liveDynamicEdgesScratch );

    /* 3. Sleep eligible islands in ascending islandId order */
    if ( !m_settings.GetEnableSleep() )
        return;

    const GUCEF::vector< CIslandManager::SIslandRecord >& islands = m_islandManager.GetIslands();
    for ( size_t i = 0; i < islands.size(); ++i )
    {
        const CIslandManager::SIslandRecord& isl = islands[ i ];
        if ( !isl.alive || isl.asleep || isl.bodyIndices.empty() )
            continue;

        bool canSleepIsland = true;
        for ( size_t m = 0; m < isl.bodyIndices.size(); ++m )
        {
            const UInt32 bIdx = isl.bodyIndices[ m ];
            if ( bIdx >= static_cast< UInt32 >( m_bodyRecords.size() ) || !m_bodyRecords[ bIdx ].alive )
            {
                canSleepIsland = false;
                break;
            }
            const SBodyRecord& rec = m_bodyRecords[ bIdx ];
            if ( SolverSetAwake != rec.solverSetIndex )
            {
                canSleepIsland = false;
                break;
            }
            const UInt32 slot = rec.solverSlotIndex;
            if ( 0 == ( m_solverSets[ SolverSetAwake ].m_flags[ slot ] & PHYSICSBODY_ENABLE_SLEEP )
              || m_solverSets[ SolverSetAwake ].m_sleepTimes[ slot ] < timeToSleep )
            {
                canSleepIsland = false;
                break;
            }
        }

        if ( !canSleepIsland )
            continue;

        const TVector3 zeroVec;
        for ( size_t m = 0; m < isl.bodyIndices.size(); ++m )
        {
            SBodyRecord& rec = m_bodyRecords[ isl.bodyIndices[ m ] ];
            const SPhysicsObjectId bodyId = rec.body ? rec.body->GetId() : SPhysicsObjectId::Invalid();
            const UInt64 userId = rec.body ? rec.body->GetUserId() : 0ULL;
            MoveBodyToSolverSet( rec, SolverSetSleeping );
            TSolverSet& dst = m_solverSets[ SolverSetSleeping ];
            const UInt32 dstSlot = rec.solverSlotIndex;
            dst.m_linearVelocities[ dstSlot ] = zeroVec;
            dst.m_angularVelocities[ dstSlot ] = zeroVec;
            dst.m_forces[ dstSlot ] = zeroVec;
            dst.m_torques[ dstSlot ] = zeroVec;
            EmitBodySleepEvent( bodyId, dst.m_flags[ dstSlot ], userId, true );
        }
        m_islandManager.SetIslandAsleep( isl.islandId, true );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::StageSyncOut( void )
{GUCEF_TRACE;

    m_movedBodies.clear();
    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    const UInt32 awakeCount = awake.GetCount();

    const bool prevSync = m_syncingOut;
    m_syncingOut = true;

    for ( UInt32 slot = 0; slot < awakeCount; ++slot )
    {
        if ( 0 == awake.m_movedThisStep[ slot ] )
            continue;
        awake.m_movedThisStep[ slot ] = 0;

        const SPhysicsObjectId id = awake.m_bodyIds[ slot ];
        m_movedBodies.push_back( id );

        const SBodyRecord* rec = ResolveBodyRecord( id );
        if ( GUCEF_NULL != rec && GUCEF_NULL != rec->body )
        {
            const TTransform simXf(
                awake.ComputeNodeOriginPosition( slot ),
                awake.m_rotations[ slot ],
                TVector3( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() ) );
            if ( PHYSICSBODYTYPE_DYNAMIC == awake.m_bodyTypes[ slot ] )
                rec->body->SetLocalTransform( SimTransformToNodeTransform( simXf ) );

            if ( 0 != ( awake.m_flags[ slot ] & PHYSICSBODY_MOVE_EVENTS ) )
            {
                SPhysicsBodyMoveRecord< T, TPosition > mv;
                mv.bodyId = id;
                mv.userId = rec->body->GetUserId();
                mv.transform = simXf;
                m_stepEvents.m_bodyMoveEvents.push_back( mv );
            }
        }
    }

    m_syncingOut = prevSync;

    /* Canonical deterministic ordering of moved body list by index */
    for ( size_t i = 1; i < m_movedBodies.size(); ++i )
    {
        const SPhysicsObjectId key = m_movedBodies[ i ];
        size_t k = i;
        while ( k > 0 && key.index < m_movedBodies[ k - 1 ].index )
        {
            m_movedBodies[ k ] = m_movedBodies[ k - 1 ];
            --k;
        }
        m_movedBodies[ k ] = key;
    }

    /* Canonical deterministic ordering of body move events by bodyId index */
    for ( size_t i = 1; i < m_stepEvents.m_bodyMoveEvents.size(); ++i )
    {
        const SPhysicsBodyMoveRecord< T, TPosition > key = m_stepEvents.m_bodyMoveEvents[ i ];
        size_t k = i;
        while ( k > 0 && key.bodyId.index < m_stepEvents.m_bodyMoveEvents[ k - 1 ].bodyId.index )
        {
            m_stepEvents.m_bodyMoveEvents[ k ] = m_stepEvents.m_bodyMoveEvents[ k - 1 ];
            --k;
        }
        m_stepEvents.m_bodyMoveEvents[ k ] = key;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::Step( const T& timeStep )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    if ( timeStep < TMathTraits::Zero() )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    const UInt64 startTickUs = MT::PrecisionTickCount();
    m_stepInProgress = true;

    const UInt32 subSteps = ( m_settings.GetSubStepCount() > 0 ) ? m_settings.GetSubStepCount() : 1U;
    const T subStepDt = timeStep / TMathTraits::FromInt32( static_cast< Int32 >( subSteps ) );

    m_stepContext.m_dt = timeStep;
    m_stepContext.m_subStepDt = subStepDt;
    m_stepContext.m_subStepCount = subSteps;
    m_stepContext.ResetArenas();

    /* Stage 1: sync-in (preserve sleep/wake transitions triggered between steps) */
    m_stepEvents.Clear();
    if ( !m_pendingBodySleepEvents.empty() )
    {
        for ( size_t i = 0; i < m_pendingBodySleepEvents.size(); ++i )
            m_stepEvents.m_bodySleepEvents.push_back( m_pendingBodySleepEvents[ i ] );
        m_pendingBodySleepEvents.clear();
    }
    if ( !m_pendingJointBreakEvents.empty() )
    {
        for ( size_t i = 0; i < m_pendingJointBreakEvents.size(); ++i )
            m_stepEvents.m_jointBreakEvents.push_back( m_pendingJointBreakEvents[ i ] );
        m_pendingJointBreakEvents.clear();
    }
    m_statistics.m_capacityDroppedCount = 0;
    m_statistics.m_continuousImpactCount = 0;
    StageSyncIn( timeStep );

    TSolverSet& awake = m_solverSets[ SolverSetAwake ];
    UInt32 awakeCount = awake.GetCount();
    bool useParallel = ( GUCEF_NULL != m_executor ) &&
                       ( m_executor->GetMaxParticipantCount() > 1U ) &&
                       ( awakeCount >= m_settings.GetMinimumParallelBatchBodies() );
    const UInt32 blockSize = 64U;

    /* Stages 2-5: broadphase, filtering, contact cache update, narrowphase, transitions, island links & wakes */
    StageCollisionDetection( useParallel, timeStep );

    /* Refresh awake count after Stage 5 may have woken sleeping islands */
    awakeCount = awake.GetCount();
    useParallel = ( GUCEF_NULL != m_executor ) &&
                  ( m_executor->GetMaxParticipantCount() > 1U ) &&
                  ( awakeCount >= m_settings.GetMinimumParallelBatchBodies() );
    const UInt32 chunkCount = ( awakeCount + blockSize - 1U ) / blockSize;

    /* Stages 6-8: prepare contacts, sub-stepped soft-step contact solver + integration, restitution, impulse store */
    TPhysicsResult stepResult = PHYSICSRESULT_SUCCESS;
    if ( timeStep > TMathTraits::Zero() )
    {
        CContactSolverBodyAccessor solverAccessor( *this );
        m_contactSolver.Prepare(
            m_contactCache,
            awake,
            solverAccessor,
            m_contactModifier,
            m_settings,
            static_cast< UInt32 >( m_bodyRecords.size() ),
            timeStep,
            subStepDt,
            m_constraintGraph );

        CJointSolverBodyAccessor jointAccessor( *this );

        CIPhysicsParallelExecutor* solverExec = ( GUCEF_NULL != m_executor && m_executor->GetMaxParticipantCount() > 1U ) ? m_executor : GUCEF_NULL;
        const UInt32 minBatchContacts = m_settings.GetMinimumParallelBatchContacts();
        const UInt32 relaxIterations = m_settings.GetRelaxIterations();
        const bool warmStart = m_settings.GetEnableWarmStarting();
        const T linearSlop = m_settings.GetLinearSlop();
        const T maxPushVel = m_settings.GetMaxContactPushVelocity();

        if ( awakeCount > 0 )
        {
            if ( m_settings.GetEnableContinuous() )
            {
                m_preStepPositionsScratch = awake.m_positions;
                m_preStepRotationsScratch = awake.m_rotations;
            }
            m_contactSolver.ResetSubStepDeltas( awakeCount );

            for ( UInt32 s = 0; s < subSteps; ++s )
            {
                if ( useParallel )
                {
                    CIntegrateVelChunkBody velBody( *this, subStepDt, blockSize );
                    const TPhysicsResult runRes = m_executor->Run( velBody, chunkCount );
                    if ( PHYSICSRESULT_SUCCESS != runRes )
                    {
                        stepResult = runRes;
                        break;
                    }
                }
                else
                {
                    IntegrateVelocitiesRange( 0, awakeCount, subStepDt );
                }

                if ( m_jointSolver.GetLiveJointCount() > 0U )
                    m_jointSolver.Prepare( awake, jointAccessor, m_settings, static_cast< UInt32 >( m_bodyRecords.size() ), timeStep, subStepDt, m_jointGraph );

                if ( warmStart )
                {
                    m_contactSolver.WarmStart( awake, m_constraintGraph, solverExec, minBatchContacts );
                    if ( m_jointSolver.GetLiveJointCount() > 0U )
                        m_jointSolver.WarmStart( awake, m_jointGraph, solverExec, minBatchContacts );
                }

                m_contactSolver.SolveVelocities( awake, m_constraintGraph, subStepDt, linearSlop, maxPushVel, true, solverExec, minBatchContacts );
                if ( m_jointSolver.GetLiveJointCount() > 0U )
                {
                    for ( UInt32 jIter = 0U; jIter < 4U; ++jIter )
                        m_jointSolver.SolveVelocities( awake, m_jointGraph, subStepDt, true, solverExec, minBatchContacts );
                }

                if ( useParallel )
                {
                    CIntegratePosChunkBody posBody( *this, subStepDt, blockSize );
                    const TPhysicsResult runRes = m_executor->Run( posBody, chunkCount );
                    if ( PHYSICSRESULT_SUCCESS != runRes )
                    {
                        stepResult = runRes;
                        break;
                    }
                }
                else
                {
                    IntegratePositionsRange( 0, awakeCount, subStepDt );
                }

                for ( UInt32 r = 0; r < relaxIterations; ++r )
                {
                    m_contactSolver.SolveVelocities( awake, m_constraintGraph, subStepDt, linearSlop, maxPushVel, false, solverExec, minBatchContacts );
                }
                /* Store updated joint warm-start impulses across sub-steps */
                if ( m_jointSolver.GetLiveJointCount() > 0U && s + 1U < subSteps )
                {
                    m_brokenJointPairsScratch.clear();
                    m_jointSolver.FinalizeAndCheckBreaks( TMathTraits::Zero(), m_stepEvents, m_brokenJointPairsScratch );
                }
            }

            m_contactSolver.ApplyRestitution( awake, m_constraintGraph, m_settings.GetRestitutionThreshold(), solverExec, minBatchContacts );
            m_contactSolver.StoreImpulsesAndReports( m_contactCache, subStepDt, m_settings.GetHitEventThreshold(), m_stepEvents );

            m_brokenJointPairsScratch.clear();
            m_jointSolver.FinalizeAndCheckBreaks( subStepDt, m_stepEvents, m_brokenJointPairsScratch );
            for ( size_t jp = 0; jp < m_brokenJointPairsScratch.size(); ++jp )
            {
                const typename TJointSolver::SJointBodyPair& pair = m_brokenJointPairsScratch[ jp ];
                if ( pair.bodyIdA.IsValid() && pair.bodyIdB.IsValid() )
                {
                    if ( !pair.collideConnected && !m_jointSolver.HasNonCollidingJointBetween( pair.bodyIdA.index, pair.bodyIdB.index ) )
                    {
                        SBodyRecord* recA = ResolveBodyRecordMutable( pair.bodyIdA );
                        SBodyRecord* recB = ResolveBodyRecordMutable( pair.bodyIdB );
                        if ( GUCEF_NULL != recA && GUCEF_NULL != recB )
                        {
                            UInt32 sides[ 2 ] = { pair.bodyIdA.index, pair.bodyIdB.index };
                            for ( UInt32 side = 0; side < 2U; ++side )
                            {
                                GUCEF::vector< UInt32 >& list = m_bodyRecords[ sides[ side ] ].excludedBodyIndices;
                                const UInt32 otherIdx = sides[ 1U - side ];
                                for ( size_t k = 0; k < list.size(); ++k )
                                {
                                    if ( list[ k ] == otherIdx )
                                    {
                                        list.erase( list.begin() + static_cast< ptrdiff_t >( k ) );
                                        break;
                                    }
                                }
                            }
                            UpdateBodyBroadphaseFilters( *recA );
                            UpdateBodyBroadphaseFilters( *recB );
                        }
                    }
                    m_islandManager.MarkSplitCandidateForBody( pair.bodyIdA.index );
                    m_islandManager.MarkSplitCandidateForBody( pair.bodyIdB.index );
                }
            }

            /* Clear accumulated forces/torques once per step */
            const TVector3 zeroVec;
            for ( UInt32 slot = 0; slot < awakeCount; ++slot )
            {
                awake.m_forces[ slot ] = zeroVec;
                awake.m_torques[ slot ] = zeroVec;
            }
        }
        else
        {
            m_contactSolver.StoreImpulsesAndReports( m_contactCache, subStepDt, m_settings.GetHitEventThreshold(), m_stepEvents );
        }
    }

    /* Stage 8: continuous collision detection (time of impact + time stealing) */
    if ( m_settings.GetEnableContinuous() && awakeCount > 0 && timeStep > TMathTraits::Zero() )
        StageContinuousCollision( timeStep, useParallel );

    /* Stage 9: finalise bounds, broadphase sync, sleeping & at most 1 island split */
    if ( awakeCount > 0 )
    {
        if ( useParallel )
        {
            CFinaliseChunkBody finBody( *this, blockSize );
            const TPhysicsResult finRes = m_executor->Run( finBody, chunkCount );
            if ( PHYSICSRESULT_SUCCESS == stepResult && PHYSICSRESULT_SUCCESS != finRes )
                stepResult = finRes;
        }
        else
        {
            FinaliseAwakeRange( 0, awakeCount );
        }

        /* Owner-thread broadphase proxy update for moved awake bodies */
        for ( UInt32 slot = 0; slot < awakeCount; ++slot )
        {
            if ( 0 == awake.m_movedThisStep[ slot ] )
                continue;
            SBodyRecord* rec = ResolveBodyRecordMutable( awake.m_bodyIds[ slot ] );
            if ( GUCEF_NULL != rec )
            {
                const TVector3& v = awake.m_linearVelocities[ slot ];
                const TPosVector3 disp(
                    static_cast< TPosition >( v.x * timeStep ),
                    static_cast< TPosition >( v.y * timeStep ),
                    static_cast< TPosition >( v.z * timeStep ) );
                SyncBodyBroadphaseProxies( *rec, disp );
            }
        }
    }

    /* Stage 10: sync-out final moved transforms before sleeping moves bodies to SolverSetSleeping */
    StageSyncOut();
    if ( timeStep > TMathTraits::Zero() )
        UpdateSleepingAndIslands( timeStep );
    ++m_stepCount;

    m_statistics.m_stepCount = m_stepCount;
    m_statistics.m_bodyCount = m_liveBodyCount;
    m_statistics.m_awakeBodyCount = m_solverSets[ SolverSetAwake ].GetCount();
    m_statistics.m_sleepingBodyCount = m_solverSets[ SolverSetSleeping ].GetCount();
    m_statistics.m_staticBodyCount = m_solverSets[ SolverSetStatic ].GetCount();
    m_statistics.m_kinematicBodyCount = 0;
    for ( UInt32 i = 0; i < m_solverSets[ SolverSetAwake ].GetCount(); ++i )
    {
        if ( PHYSICSBODYTYPE_KINEMATIC == m_solverSets[ SolverSetAwake ].m_bodyTypes[ i ] )
            ++m_statistics.m_kinematicBodyCount;
    }
    m_statistics.m_colliderCount = m_liveColliderCount;
    m_statistics.m_broadphasePairCount = static_cast< UInt32 >( m_newBroadphasePairs.size() );
    m_statistics.m_contactCount = m_contactCache.GetContactCount();
    m_statistics.m_touchingContactCount = m_contactCache.GetTouchingCount();
    m_statistics.m_sensorOverlapCount = m_contactCache.GetSensorOverlapCount();
    m_statistics.m_subStepCount = subSteps;
    m_statistics.m_movedBodyCount = static_cast< UInt32 >( m_movedBodies.size() );
    m_statistics.m_islandCount = m_islandManager.GetLiveIslandCount();
    m_statistics.m_jointCount = m_jointSolver.GetLiveJointCount();
    m_statistics.m_activeColorCount = m_constraintGraph.GetActiveColorCount();
    m_statistics.m_overflowConstraintCount = m_constraintGraph.GetOverflowCount();
    const UInt64 endTickUs = MT::PrecisionTickCount();
    m_statistics.m_stepDurationUs = ( endTickUs >= startTickUs ) ? ( endTickUs - startTickUs ) : 0;

    m_stepInProgress = false;
    if ( m_stepEvents.HasContactEvents() )
        NotifyObservers( CPhysicsEvents::ContactEventsEvent, &m_stepEvents );
    if ( m_stepEvents.HasSensorEvents() )
        NotifyObservers( CPhysicsEvents::SensorEventsEvent, &m_stepEvents );
    if ( m_stepEvents.HasBodyEvents() )
        NotifyObservers( CPhysicsEvents::BodyEventsEvent, &m_stepEvents );
    if ( m_stepEvents.HasJointBreakEvents() )
        NotifyObservers( CPhysicsEvents::JointBreakEventsEvent, &m_stepEvents );
    NotifyObservers( CPhysicsEvents::StepCompletedEvent );
    return stepResult;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      STATE HASH & BINARY SNAPSHOT                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::HashSolverSet( CPhysicsStateHasher& hasher, const TSolverSet& set ) const
{
    /* Hash in canonical body-id index order so swap-removal ordering never causes spurious mismatch */
    const UInt32 count = set.GetCount();
    hasher.UpdateUInt32( count );

    GUCEF::vector< UInt32 > order;
    order.reserve( count );
    for ( UInt32 i = 0; i < count; ++i )
        order.push_back( i );
    for ( UInt32 i = 1; i < count; ++i )
    {
        const UInt32 keySlot = order[ i ];
        const UInt32 keyBodyIdx = set.m_bodyIds[ keySlot ].index;
        UInt32 k = i;
        while ( k > 0 && keyBodyIdx < set.m_bodyIds[ order[ k - 1 ] ].index )
        {
            order[ k ] = order[ k - 1 ];
            --k;
        }
        order[ k ] = keySlot;
    }

    for ( UInt32 i = 0; i < count; ++i )
    {
        const UInt32 s = order[ i ];
        hasher.UpdateUInt32( set.m_bodyIds[ s ].index );
        hasher.UpdateUInt32( set.m_bodyIds[ s ].generation );
        hasher.UpdateUInt32( static_cast< UInt32 >( set.m_bodyTypes[ s ] ) );
        hasher.UpdateScalar( set.m_positions[ s ].x );
        hasher.UpdateScalar( set.m_positions[ s ].y );
        hasher.UpdateScalar( set.m_positions[ s ].z );
        hasher.UpdateScalar( set.m_rotations[ s ].x );
        hasher.UpdateScalar( set.m_rotations[ s ].y );
        hasher.UpdateScalar( set.m_rotations[ s ].z );
        hasher.UpdateScalar( set.m_rotations[ s ].w );
        hasher.UpdateScalar( set.m_linearVelocities[ s ].x );
        hasher.UpdateScalar( set.m_linearVelocities[ s ].y );
        hasher.UpdateScalar( set.m_linearVelocities[ s ].z );
        hasher.UpdateScalar( set.m_angularVelocities[ s ].x );
        hasher.UpdateScalar( set.m_angularVelocities[ s ].y );
        hasher.UpdateScalar( set.m_angularVelocities[ s ].z );
        hasher.UpdateScalar( set.m_forces[ s ].x );
        hasher.UpdateScalar( set.m_forces[ s ].y );
        hasher.UpdateScalar( set.m_forces[ s ].z );
        hasher.UpdateScalar( set.m_torques[ s ].x );
        hasher.UpdateScalar( set.m_torques[ s ].y );
        hasher.UpdateScalar( set.m_torques[ s ].z );
        hasher.UpdateScalar( set.m_sleepTimes[ s ] );
        hasher.UpdateUInt32( set.m_dofMasks[ s ] );
        hasher.UpdateUInt32( set.m_flags[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::HashMotionQualities( CPhysicsStateHasher& hasher ) const
{
    hasher.UpdateUInt32( m_liveBodyCount );
    for ( size_t i = 0; i < m_bodyRecords.size(); ++i )
    {
        if ( !m_bodyRecords[ i ].alive )
            continue;
        hasher.UpdateUInt32( static_cast< UInt32 >( i ) );
        hasher.UpdateUInt32( static_cast< UInt32 >( m_bodyRecords[ i ].motionQuality ) );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::WriteMotionQualities( CORE::CDynamicBuffer& out, UInt32& offset ) const
{
    out.CopyFrom( offset, sizeof( UInt32 ), &m_liveBodyCount );
    offset += sizeof( UInt32 );
    for ( size_t i = 0; i < m_bodyRecords.size(); ++i )
    {
        if ( !m_bodyRecords[ i ].alive )
            continue;
        const UInt32 bodyIdx = static_cast< UInt32 >( i );
        const UInt32 mq = static_cast< UInt32 >( m_bodyRecords[ i ].motionQuality );
        out.CopyFrom( offset, sizeof( UInt32 ), &bodyIdx ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &mq );      offset += sizeof( UInt32 );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::ReadMotionQualities( const CORE::CDynamicBuffer& in,
                                                     UInt32& offset,
                                                     UInt32 endOffset,
                                                     GUCEF::vector< UInt32 >& outPairs ) const
{
    outPairs.clear();
    if ( offset + sizeof( UInt32 ) > endOffset )
        return false;
    UInt32 count = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &count );
    offset += sizeof( UInt32 );
    if ( count != m_liveBodyCount )
        return false;
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( count ) * 2ULL * sizeof( UInt32 ) > static_cast< UInt64 >( endOffset ) )
        return false;
    outPairs.reserve( count * 2U );
    for ( UInt32 i = 0; i < count; ++i )
    {
        UInt32 bodyIdx = 0, mq = 0;
        in.CopyTo( offset, sizeof( UInt32 ), &bodyIdx ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &mq );      offset += sizeof( UInt32 );
        if ( bodyIdx >= static_cast< UInt32 >( m_bodyRecords.size() ) || !m_bodyRecords[ bodyIdx ].alive )
            return false;
        if ( mq > static_cast< UInt32 >( PHYSICSMOTION_LINEAR_CAST ) )
            return false;
        outPairs.push_back( bodyIdx );
        outPairs.push_back( mq );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt64
CTPhysicsWorld< T, TPosition >::ComputeStateHash( void ) const
{GUCEF_TRACE;

    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( static_cast< UInt32 >( GetKindId() ) );
    hasher.UpdateUInt64( m_stepCount );
    hasher.UpdateUInt32( m_liveBodyCount );
    for ( UInt32 i = 0; i < 3; ++i )
        HashSolverSet( hasher, m_solverSets[ i ] );
    m_contactCache.HashState( hasher );
    m_islandManager.HashState( hasher );
    m_jointSolver.HashState( hasher );
    HashMotionQualities( hasher );
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::WriteSolverSet( CORE::CDynamicBuffer& out, UInt32& offset, const TSolverSet& set ) const
{
    const UInt32 count = set.GetCount();
    out.CopyFrom( offset, sizeof( UInt32 ), &count );
    offset += sizeof( UInt32 );

    for ( UInt32 s = 0; s < count; ++s )
    {
        const UInt32 idx = set.m_bodyIds[ s ].index;
        const UInt32 gen = set.m_bodyIds[ s ].generation;
        const UInt32 bt = static_cast< UInt32 >( set.m_bodyTypes[ s ] );
        out.CopyFrom( offset, sizeof( UInt32 ), &idx ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &gen ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &bt );  offset += sizeof( UInt32 );

        out.CopyFrom( offset, sizeof( TPosition ), &set.m_positions[ s ].x ); offset += sizeof( TPosition );
        out.CopyFrom( offset, sizeof( TPosition ), &set.m_positions[ s ].y ); offset += sizeof( TPosition );
        out.CopyFrom( offset, sizeof( TPosition ), &set.m_positions[ s ].z ); offset += sizeof( TPosition );

        out.CopyFrom( offset, sizeof( T ), &set.m_rotations[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_rotations[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_rotations[ s ].z ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_rotations[ s ].w ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_linearVelocities[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_linearVelocities[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_linearVelocities[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_angularVelocities[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_angularVelocities[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_angularVelocities[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_forces[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_forces[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_forces[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_torques[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_torques[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_torques[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_invMass[ s ] ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].z ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_principalRotations[ s ].x ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_principalRotations[ s ].y ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_principalRotations[ s ].z ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_principalRotations[ s ].w ); offset += sizeof( T );

        out.CopyFrom( offset, sizeof( T ), &set.m_linearDamping[ s ] ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_angularDamping[ s ] ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_gravityScale[ s ] ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( T ), &set.m_sleepTimes[ s ] ); offset += sizeof( T );
        out.CopyFrom( offset, sizeof( UInt32 ), &set.m_dofMasks[ s ] ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &set.m_flags[ s ] ); offset += sizeof( UInt32 );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsWorld< T, TPosition >::ReadSolverSet( const CORE::CDynamicBuffer& in,
                                               UInt32& offset,
                                               UInt32 endOffset,
                                               TSolverSet& set )
{
    if ( offset + sizeof( UInt32 ) > endOffset )
        return false;
    UInt32 count = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &count );
    offset += sizeof( UInt32 );

    const UInt32 perSlotBytes = static_cast< UInt32 >(
        5U * sizeof( UInt32 ) +
        3U * sizeof( TPosition ) +
        31U * sizeof( T ) );
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( count ) * static_cast< UInt64 >( perSlotBytes ) > static_cast< UInt64 >( endOffset ) )
        return false;

    set.Clear();
    set.Reserve( count );

    for ( UInt32 i = 0; i < count; ++i )
    {
        UInt32 idx = 0, gen = 0, bt = 0;
        in.CopyTo( offset, sizeof( UInt32 ), &idx ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &gen ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &bt );  offset += sizeof( UInt32 );
        if ( bt > static_cast< UInt32 >( PHYSICSBODYTYPE_DYNAMIC ) )
            return false;

        const UInt32 s = set.AddSlot( SPhysicsObjectId::Make( idx, gen ), static_cast< TPhysicsBodyType >( bt ) );

        in.CopyTo( offset, sizeof( TPosition ), &set.m_positions[ s ].x ); offset += sizeof( TPosition );
        in.CopyTo( offset, sizeof( TPosition ), &set.m_positions[ s ].y ); offset += sizeof( TPosition );
        in.CopyTo( offset, sizeof( TPosition ), &set.m_positions[ s ].z ); offset += sizeof( TPosition );

        in.CopyTo( offset, sizeof( T ), &set.m_rotations[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_rotations[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_rotations[ s ].z ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_rotations[ s ].w ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_localCentreOfMass[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_linearVelocities[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_linearVelocities[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_linearVelocities[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_angularVelocities[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_angularVelocities[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_angularVelocities[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_forces[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_forces[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_forces[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_torques[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_torques[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_torques[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_invMass[ s ] ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_localInvInertiaDiag[ s ].z ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_principalRotations[ s ].x ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_principalRotations[ s ].y ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_principalRotations[ s ].z ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_principalRotations[ s ].w ); offset += sizeof( T );

        in.CopyTo( offset, sizeof( T ), &set.m_linearDamping[ s ] ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_angularDamping[ s ] ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_gravityScale[ s ] ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( T ), &set.m_sleepTimes[ s ] ); offset += sizeof( T );
        in.CopyTo( offset, sizeof( UInt32 ), &set.m_dofMasks[ s ] ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &set.m_flags[ s ] ); offset += sizeof( UInt32 );

        set.RefreshWorldInvInertia( s );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::WriteState( CORE::CDynamicBuffer& out ) const
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;

    const UInt32 perSlotBytes = static_cast< UInt32 >(
        5U * sizeof( UInt32 ) +
        3U * sizeof( TPosition ) +
        31U * sizeof( T ) );
    const UInt32 totalSlots = m_solverSets[ 0 ].GetCount() + m_solverSets[ 1 ].GetCount() + m_solverSets[ 2 ].GetCount();
    const UInt32 contactCount = m_contactCache.GetContactCount();
    const UInt32 contactPayloadBytes = static_cast< UInt32 >( sizeof( UInt32 ) ) + contactCount * TContactCache::GetSerializedRecordByteSize();
    const UInt32 islandPayloadBytes = m_islandManager.ComputeSerializedByteSize();
    const UInt32 jointPayloadBytes = m_jointSolver.ComputeSerializedByteSize();
    const UInt32 mqPayloadBytes = static_cast< UInt32 >( sizeof( UInt32 ) ) + m_liveBodyCount * 2U * static_cast< UInt32 >( sizeof( UInt32 ) );
    const UInt32 payloadBytes = static_cast< UInt32 >( 3U * sizeof( UInt32 ) ) + totalSlots * perSlotBytes + contactPayloadBytes + islandPayloadBytes + jointPayloadBytes + mqPayloadBytes;
    const UInt32 totalBytes = SPhysicsStateHeader::SerializedByteSize + payloadBytes;

    out.SetDataSize( totalBytes );

    SPhysicsStateHeader header;
    header.kindId = static_cast< UInt32 >( GetKindId() );
    header.stepCount = m_stepCount;
    header.bodyCount = m_liveBodyCount;
    header.solverSetCount = 3U;
    header.contactCount = contactCount;
    header.jointCount = m_jointSolver.GetLiveJointCount();
    header.payloadBytes = static_cast< UInt64 >( payloadBytes );
    header.stateHash = ComputeStateHash();

    UInt32 offset = 0;
    out.CopyFrom( offset, sizeof( UInt32 ), &header.magic );          offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.formatVersion );  offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.kindId );         offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.reserved );       offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt64 ), &header.stepCount );      offset += sizeof( UInt64 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.bodyCount );      offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.solverSetCount ); offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.contactCount );   offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &header.jointCount );     offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt64 ), &header.payloadBytes );   offset += sizeof( UInt64 );
    out.CopyFrom( offset, sizeof( UInt64 ), &header.stateHash );      offset += sizeof( UInt64 );

    for ( UInt32 i = 0; i < 3; ++i )
        WriteSolverSet( out, offset, m_solverSets[ i ] );
    m_contactCache.WriteState( out, offset );
    m_islandManager.WriteState( out, offset );
    m_jointSolver.WriteState( out, offset );
    WriteMotionQualities( out, offset );

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::ReadState( const CORE::CDynamicBuffer& in )
{GUCEF_TRACE;

    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;

    const UInt32 dataSize = in.GetDataSize();
    if ( dataSize < SPhysicsStateHeader::SerializedByteSize )
        return PHYSICSRESULT_SERIALIZATION_ERROR;

    SPhysicsStateHeader header;
    UInt32 offset = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &header.magic );          offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.formatVersion );  offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.kindId );         offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.reserved );       offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt64 ), &header.stepCount );      offset += sizeof( UInt64 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.bodyCount );      offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.solverSetCount ); offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.contactCount );   offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &header.jointCount );     offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt64 ), &header.payloadBytes );   offset += sizeof( UInt64 );
    in.CopyTo( offset, sizeof( UInt64 ), &header.stateHash );      offset += sizeof( UInt64 );

    if ( header.magic != SPhysicsStateHeader::MagicNumber ||
         header.formatVersion != SPhysicsStateHeader::CurrentFormatVersion ||
         header.kindId != static_cast< UInt32 >( GetKindId() ) ||
         header.solverSetCount != 3U ||
         header.bodyCount != m_liveBodyCount ||
         static_cast< UInt64 >( dataSize ) != static_cast< UInt64 >( SPhysicsStateHeader::SerializedByteSize ) + header.payloadBytes )
    {
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    }

    TSolverSet parsedSets[ 3 ];
    for ( UInt32 i = 0; i < 3; ++i )
    {
        if ( !ReadSolverSet( in, offset, dataSize, parsedSets[ i ] ) )
            return PHYSICSRESULT_SERIALIZATION_ERROR;
    }
    TContactCache parsedContacts;
    if ( !parsedContacts.ReadState( in, offset, dataSize ) )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    if ( parsedContacts.GetContactCount() != header.contactCount )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    CIslandManager parsedIslands;
    if ( !parsedIslands.ReadState( in, offset, dataSize ) )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    TJointSolver parsedJoints;
    if ( !parsedJoints.ReadState( in, offset, dataSize ) )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    if ( parsedJoints.GetLiveJointCount() != header.jointCount )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    GUCEF::vector< UInt32 > parsedMotionQualities;
    if ( !ReadMotionQualities( in, offset, dataSize, parsedMotionQualities ) )
        return PHYSICSRESULT_SERIALIZATION_ERROR;
    if ( offset != dataSize )
        return PHYSICSRESULT_SERIALIZATION_ERROR;

    /* Verify every serialized body ID matches a live body record exactly */
    UInt32 totalParsed = 0;
    for ( UInt32 setIdx = 0; setIdx < 3; ++setIdx )
    {
        const TSolverSet& set = parsedSets[ setIdx ];
        for ( UInt32 s = 0; s < set.GetCount(); ++s )
        {
            const SBodyRecord* rec = ResolveBodyRecord( set.m_bodyIds[ s ] );
            if ( GUCEF_NULL == rec )
                return PHYSICSRESULT_SERIALIZATION_ERROR;
            ++totalParsed;
        }
    }
    if ( totalParsed != m_liveBodyCount )
        return PHYSICSRESULT_SERIALIZATION_ERROR;

    /* Verify canonical state hash before mutating live world state */
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( static_cast< UInt32 >( GetKindId() ) );
    hasher.UpdateUInt64( header.stepCount );
    hasher.UpdateUInt32( header.bodyCount );
    for ( UInt32 i = 0; i < 3; ++i )
        HashSolverSet( hasher, parsedSets[ i ] );
    parsedContacts.HashState( hasher );
    parsedIslands.HashState( hasher );
    parsedJoints.HashState( hasher );
    hasher.UpdateUInt32( static_cast< UInt32 >( parsedMotionQualities.size() / 2U ) );
    for ( size_t mi = 0; mi < parsedMotionQualities.size(); ++mi )
        hasher.UpdateUInt32( parsedMotionQualities[ mi ] );
    if ( hasher.GetHash() != header.stateHash )
        return PHYSICSRESULT_SERIALIZATION_ERROR;

    /* Commit restored state */
    for ( UInt32 setIdx = 0; setIdx < 3; ++setIdx )
    {
        m_solverSets[ setIdx ] = parsedSets[ setIdx ];
        TSolverSet& set = m_solverSets[ setIdx ];
        for ( UInt32 s = 0; s < set.GetCount(); ++s )
        {
            SBodyRecord* rec = ResolveBodyRecordMutable( set.m_bodyIds[ s ] );
            if ( GUCEF_NULL != rec )
            {
                rec->solverSetIndex = setIdx;
                rec->solverSlotIndex = s;
                rec->queuedInvalidation = false;
            }
            UpdateBodyWorldBounds( setIdx, s );
        }
    }

    m_invalidatedBodyIndices.clear();
    m_movedBodies.clear();
    m_newBroadphasePairs.clear();
    m_contactTransitions.clear();
    m_sensorTransitions.clear();
    m_pendingBodySleepEvents.clear();
    m_pendingJointBreakEvents.clear();
    m_stepCount = header.stepCount;
    for ( size_t mi = 0; mi + 1U < parsedMotionQualities.size(); mi += 2U )
        m_bodyRecords[ parsedMotionQualities[ mi ] ].motionQuality = static_cast< TPhysicsMotionQuality >( parsedMotionQualities[ mi + 1U ] );

    /* Copy parsed contacts into live contact cache */
    m_contactCache.Clear();
    m_contactCache.Reserve( parsedContacts.GetContactCount() );
    {
        CORE::CDynamicBuffer tmpContacts;
        const UInt32 bytes = static_cast< UInt32 >( sizeof( UInt32 ) ) + parsedContacts.GetContactCount() * TContactCache::GetSerializedRecordByteSize();
        tmpContacts.SetDataSize( bytes );
        UInt32 tmpOff = 0;
        parsedContacts.WriteState( tmpContacts, tmpOff );
        tmpOff = 0;
        m_contactCache.ReadState( tmpContacts, tmpOff, bytes );
    }
    m_islandManager = parsedIslands;
    {
        CORE::CDynamicBuffer tmpJoints;
        const UInt32 jBytes = parsedJoints.ComputeSerializedByteSize();
        tmpJoints.SetDataSize( jBytes );
        UInt32 jOff = 0U;
        parsedJoints.WriteState( tmpJoints, jOff );
        jOff = 0U;
        m_jointSolver.ReadState( tmpJoints, jOff, jBytes );
    }
    /* Restore non-colliding joint body-pair exclusions into m_bodyRecords before broadphase rebuild */
    {
        const GUCEF::vector< typename TJointSolver::SJointRecord >& jRecs = m_jointSolver.GetRecords();
        for ( size_t ji = 0; ji < jRecs.size(); ++ji )
        {
            const typename TJointSolver::SJointRecord& jr = jRecs[ ji ];
            if ( !jr.alive || jr.broken || jr.collideConnected || !jr.bodyIdA.IsValid() || !jr.bodyIdB.IsValid() )
                continue;
            const UInt32 pair[ 2 ] = { jr.bodyIdA.index, jr.bodyIdB.index };
            for ( UInt32 side = 0; side < 2U; ++side )
            {
                if ( pair[ side ] >= static_cast< UInt32 >( m_bodyRecords.size() ) )
                    continue;
                GUCEF::vector< UInt32 >& list = m_bodyRecords[ pair[ side ] ].excludedBodyIndices;
                const UInt32 otherIdx = pair[ 1U - side ];
                size_t pos = 0;
                while ( pos < list.size() && list[ pos ] < otherIdx )
                    ++pos;
                if ( pos >= list.size() || list[ pos ] != otherIdx )
                    list.insert( list.begin() + static_cast< ptrdiff_t >( pos ), otherIdx );
            }
        }
    }
    RebuildBroadphaseFromBodies();

    /* Sync body CGeoSpace nodes to restored transforms behind guard */
    const bool prevSync = m_syncingOut;
    m_syncingOut = true;
    for ( UInt32 setIdx = 0; setIdx < 3; ++setIdx )
    {
        const TSolverSet& set = m_solverSets[ setIdx ];
        for ( UInt32 s = 0; s < set.GetCount(); ++s )
        {
            const SBodyRecord* rec = ResolveBodyRecord( set.m_bodyIds[ s ] );
            if ( GUCEF_NULL != rec && GUCEF_NULL != rec->body )
            {
                const TTransform simXf(
                    set.ComputeNodeOriginPosition( s ),
                    set.m_rotations[ s ],
                    TVector3( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() ) );
                rec->body->SetLocalTransform( SimTransformToNodeTransform( simXf ) );
                if ( PHYSICSBODYTYPE_KINEMATIC == set.m_bodyTypes[ s ] )
                {
                    const MATH::CTMatrix4D< TPosition > relMat = rec->body->GetTransformToPrecise( *m_simulationSpace );
                    TSpace::TransformFromMatrix( relMat, rec->body->m_lastKinematicNodeTransform );
                    rec->body->m_hasLastKinematicNodeTransform = true;
                    rec->body->m_hasKinematicTarget = false;
                }
            }
        }
    }
    m_syncingOut = prevSync;

    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneQueries< T, TPosition >
CTPhysicsWorld< T, TPosition >::GetQueries( void ) const
{
    return CTPhysicsSceneQueries< T, TPosition >( this );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::SetBodyAuthority( const SPhysicsObjectId& id, TPhysicsAuthority authority )
{
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;
    rec->authority = authority;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsAuthority
CTPhysicsWorld< T, TPosition >::GetBodyAuthority( const SPhysicsObjectId& id ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    return ( GUCEF_NULL != rec ) ? rec->authority : PHYSICSAUTHORITY_LOCAL_SIMULATED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::GetBodyReplicationState( const SPhysicsObjectId& id,
                                                         CTPhysicsBodyReplicationState< T, TPosition >& outState ) const
{
    const SBodyRecord* rec = ResolveBodyRecord( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;

    const TSolverSet& set = m_solverSets[ rec->solverSetIndex ];
    const UInt32 slot = rec->solverSlotIndex;
    outState.m_position = set.ComputeNodeOriginPosition( slot );
    outState.m_rotation = set.m_rotations[ slot ];
    outState.m_linearVelocity = set.m_linearVelocities[ slot ];
    outState.m_angularVelocity = set.m_angularVelocities[ slot ];
    outState.m_sleeping = ( SolverSetSleeping == rec->solverSetIndex );
    outState.m_stepCount = m_stepCount;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsWorld< T, TPosition >::ApplyBodyReplicationState( const SPhysicsObjectId& id,
                                                           const CTPhysicsBodyReplicationState< T, TPosition >& state,
                                                           TPhysicsReplicationApplyMode mode,
                                                           const T& correctionAlpha )
{
    if ( m_stepInProgress )
        return PHYSICSRESULT_STEP_IN_PROGRESS;
    SBodyRecord* rec = ResolveBodyRecordMutable( id );
    if ( GUCEF_NULL == rec )
        return PHYSICSRESULT_NOT_FOUND;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const TVector3 oneScale( one, one, one );

    if ( PHYSICSREPLICATIONAPPLY_SNAP == mode )
    {
        const TTransform targetXf( state.m_position, state.m_rotation.Normalized(), oneScale );
        SetBodyTransform( id, targetXf );
        SetBodyLinearVelocity( id, state.m_linearVelocity );
        SetBodyAngularVelocity( id, state.m_angularVelocity );
        if ( state.m_sleeping )
            PutBodyToSleep( id );
        else
            WakeBody( id );
        return PHYSICSRESULT_SUCCESS;
    }

    if ( PHYSICSREPLICATIONAPPLY_FOLLOW == mode )
    {
        rec->authority = PHYSICSAUTHORITY_REMOTE_PROXY;
        const TTransform targetXf( state.m_position, state.m_rotation.Normalized(), oneScale );
        SetBodyTransform( id, targetXf );
        SetBodyLinearVelocity( id, state.m_linearVelocity );
        SetBodyAngularVelocity( id, state.m_angularVelocity );
        return PHYSICSRESULT_SUCCESS;
    }

    if ( PHYSICSREPLICATIONAPPLY_CORRECT == mode )
    {
        T alpha = correctionAlpha;
        if ( alpha < zero )
            alpha = zero;
        if ( alpha > one )
            alpha = one;

        const TPosition alphaPos = static_cast< TPosition >( alpha );
        const TTransform curXf = GetBodyTransform( id );
        const TVector3 curLin = GetBodyLinearVelocity( id );
        const TVector3 curAng = GetBodyAngularVelocity( id );

        const TPosVector3 newPos = curXf.position + ( state.m_position - curXf.position ) * alphaPos;
        const TQuat newRot = TQuat::Slerp( curXf.rotation, state.m_rotation.Normalized(), alpha );
        const TVector3 newLin = curLin + ( state.m_linearVelocity - curLin ) * alpha;
        const TVector3 newAng = curAng + ( state.m_angularVelocity - curAng ) * alpha;

        SetBodyTransform( id, TTransform( newPos, newRot, curXf.scale ) );
        SetBodyLinearVelocity( id, newLin );
        SetBodyAngularVelocity( id, newAng );
        if ( state.m_sleeping )
            PutBodyToSleep( id );
        else
            WakeBody( id );
        return PHYSICSRESULT_SUCCESS;
    }

    return PHYSICSRESULT_INVALID_ARGUMENT;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::AppendShapeDebugDraw( CTPhysicsDebugDraw< T, TPosition >& out,
                                                      const CTPhysicsShape< T >& shape,
                                                      const TTransform& worldXf,
                                                      UInt32 colorRgba ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T scale = ( TMathTraits::Abs( worldXf.scale.x ) > zero ) ? TMathTraits::Abs( worldXf.scale.x ) : one;
    const TPhysicsShapeType type = shape.GetShapeType();

    if ( PHYSICSSHAPE_DECORATED == type )
    {
        const CTPhysicsDecoratedShape< T >& dec = static_cast< const CTPhysicsDecoratedShape< T >& >( shape );
        if ( !dec.GetInnerShape().IsNULL() )
        {
            const MATH::CTTransform3D< T > localXf = dec.GetLocalTransform();
            const TVector3 scaledLocalPos( localXf.position.x * worldXf.scale.x,
                                           localXf.position.y * worldXf.scale.y,
                                           localXf.position.z * worldXf.scale.z );
            const TVector3 rotOff = worldXf.rotation.Rotate( scaledLocalPos );
            const TTransform childXf(
                worldXf.position + TPosVector3( static_cast< TPosition >( rotOff.x ), static_cast< TPosition >( rotOff.y ), static_cast< TPosition >( rotOff.z ) ),
                ( worldXf.rotation * localXf.rotation ).Normalized(),
                TVector3( worldXf.scale.x * dec.GetUniformScale(), worldXf.scale.y * dec.GetUniformScale(), worldXf.scale.z * dec.GetUniformScale() ) );
            AppendShapeDebugDraw( out, *dec.GetInnerShape(), childXf, colorRgba );
        }
        return;
    }

    if ( PHYSICSSHAPE_COMPOUND == type || PHYSICSSHAPE_MUTABLE_COMPOUND == type )
    {
        const GUCEF::vector< typename CTPhysicsCompoundShape< T >::SChild >& children =
            ( PHYSICSSHAPE_COMPOUND == type )
                ? static_cast< const CTPhysicsCompoundShape< T >& >( shape ).GetChildren()
                : static_cast< const CTPhysicsMutableCompoundShape< T >& >( shape ).GetChildren();
        for ( size_t i = 0; i < children.size(); ++i )
        {
            if ( children[ i ].shape.IsNULL() )
                continue;
            const MATH::CTTransform3D< T >& lxf = children[ i ].localTransform;
            const TVector3 scaledOff( lxf.position.x * worldXf.scale.x, lxf.position.y * worldXf.scale.y, lxf.position.z * worldXf.scale.z );
            const TVector3 rotOff = worldXf.rotation.Rotate( scaledOff );
            const TTransform childXf(
                worldXf.position + TPosVector3( static_cast< TPosition >( rotOff.x ), static_cast< TPosition >( rotOff.y ), static_cast< TPosition >( rotOff.z ) ),
                ( worldXf.rotation * lxf.rotation ).Normalized(),
                TVector3( worldXf.scale.x * lxf.scale.x, worldXf.scale.y * lxf.scale.y, worldXf.scale.z * lxf.scale.z ) );
            AppendShapeDebugDraw( out, *children[ i ].shape, childXf, colorRgba );
        }
        return;
    }

    /* Local-to-world point lambda-free helper via inline block */
    if ( PHYSICSSHAPE_BOX == type )
    {
        const CTPhysicsBoxShape< T >& box = static_cast< const CTPhysicsBoxShape< T >& >( shape );
        const TVector3& h = box.GetHalfExtents();
        const TVector3 localCorners[ 8 ] = {
            TVector3( -h.x, -h.y, -h.z ), TVector3(  h.x, -h.y, -h.z ),
            TVector3(  h.x,  h.y, -h.z ), TVector3( -h.x,  h.y, -h.z ),
            TVector3( -h.x, -h.y,  h.z ), TVector3(  h.x, -h.y,  h.z ),
            TVector3(  h.x,  h.y,  h.z ), TVector3( -h.x,  h.y,  h.z )
        };
        TPosPoint3 wc[ 8 ];
        for ( UInt32 c = 0U; c < 8U; ++c )
        {
            const TVector3 r = worldXf.rotation.Rotate( TVector3( localCorners[ c ].x * worldXf.scale.x, localCorners[ c ].y * worldXf.scale.y, localCorners[ c ].z * worldXf.scale.z ) );
            wc[ c ] = TPosPoint3( worldXf.position.x + static_cast< TPosition >( r.x ),
                                  worldXf.position.y + static_cast< TPosition >( r.y ),
                                  worldXf.position.z + static_cast< TPosition >( r.z ) );
        }
        const UInt32 edges[ 12 ][ 2 ] = {
            { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 },
            { 4, 5 }, { 5, 6 }, { 6, 7 }, { 7, 4 },
            { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 }
        };
        for ( UInt32 e = 0U; e < 12U; ++e )
            out.AddLine( wc[ edges[ e ][ 0 ] ], wc[ edges[ e ][ 1 ] ], colorRgba );
        return;
    }

    if ( PHYSICSSHAPE_SPHERE == type || PHYSICSSHAPE_CAPSULE == type || PHYSICSSHAPE_CYLINDER == type || PHYSICSSHAPE_CONE == type )
    {
        T radius = one;
        T halfH = zero;
        if ( PHYSICSSHAPE_SPHERE == type )
        {
            radius = static_cast< const CTPhysicsSphereShape< T >& >( shape ).GetRadius() * scale;
        }
        else if ( PHYSICSSHAPE_CAPSULE == type )
        {
            const CTPhysicsCapsuleShape< T >& cap = static_cast< const CTPhysicsCapsuleShape< T >& >( shape );
            radius = cap.GetRadius() * scale;
            halfH = cap.GetHalfHeight() * scale;
        }
        else if ( PHYSICSSHAPE_CYLINDER == type )
        {
            const CTPhysicsCylinderShape< T >& cyl = static_cast< const CTPhysicsCylinderShape< T >& >( shape );
            radius = cyl.GetRadius() * scale;
            halfH = cyl.GetHalfHeight() * scale;
        }
        else
        {
            const CTPhysicsConeShape< T >& con = static_cast< const CTPhysicsConeShape< T >& >( shape );
            radius = con.GetRadius() * scale;
            halfH = con.GetHeight() * TMathTraits::Half() * scale;
        }

        const UInt32 segs = 12U;
        const T twoPi = TKindTraits::FromFloat64( 6.2831853071795864769 );
        for ( UInt32 i = 0U; i < segs; ++i )
        {
            const T a0 = twoPi * TMathTraits::FromInt32( static_cast< Int32 >( i ) ) / TMathTraits::FromInt32( static_cast< Int32 >( segs ) );
            const T a1 = twoPi * TMathTraits::FromInt32( static_cast< Int32 >( i + 1U ) ) / TMathTraits::FromInt32( static_cast< Int32 >( segs ) );
            const T c0 = TMathTraits::Cos( a0 );
            const T s0 = TMathTraits::Sin( a0 );
            const T c1 = TMathTraits::Cos( a1 );
            const T s1 = TMathTraits::Sin( a1 );

            const TVector3 r0 = worldXf.rotation.Rotate( TVector3( c0 * radius, -halfH, s0 * radius ) );
            const TVector3 r1 = worldXf.rotation.Rotate( TVector3( c1 * radius, -halfH, s1 * radius ) );
            out.AddLine(
                TPosPoint3( worldXf.position.x + static_cast< TPosition >( r0.x ), worldXf.position.y + static_cast< TPosition >( r0.y ), worldXf.position.z + static_cast< TPosition >( r0.z ) ),
                TPosPoint3( worldXf.position.x + static_cast< TPosition >( r1.x ), worldXf.position.y + static_cast< TPosition >( r1.y ), worldXf.position.z + static_cast< TPosition >( r1.z ) ),
                colorRgba );

            if ( PHYSICSSHAPE_CAPSULE == type || PHYSICSSHAPE_CYLINDER == type )
            {
                const TVector3 t0 = worldXf.rotation.Rotate( TVector3( c0 * radius, halfH, s0 * radius ) );
                const TVector3 t1 = worldXf.rotation.Rotate( TVector3( c1 * radius, halfH, s1 * radius ) );
                out.AddLine(
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( t0.x ), worldXf.position.y + static_cast< TPosition >( t0.y ), worldXf.position.z + static_cast< TPosition >( t0.z ) ),
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( t1.x ), worldXf.position.y + static_cast< TPosition >( t1.y ), worldXf.position.z + static_cast< TPosition >( t1.z ) ),
                    colorRgba );
                if ( ( i % 3U ) == 0U )
                {
                    out.AddLine(
                        TPosPoint3( worldXf.position.x + static_cast< TPosition >( r0.x ), worldXf.position.y + static_cast< TPosition >( r0.y ), worldXf.position.z + static_cast< TPosition >( r0.z ) ),
                        TPosPoint3( worldXf.position.x + static_cast< TPosition >( t0.x ), worldXf.position.y + static_cast< TPosition >( t0.y ), worldXf.position.z + static_cast< TPosition >( t0.z ) ),
                        colorRgba );
                }
            }
            else if ( PHYSICSSHAPE_CONE == type && ( i % 3U ) == 0U )
            {
                const TVector3 apex = worldXf.rotation.Rotate( TVector3( zero, halfH, zero ) );
                out.AddLine(
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( r0.x ), worldXf.position.y + static_cast< TPosition >( r0.y ), worldXf.position.z + static_cast< TPosition >( r0.z ) ),
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( apex.x ), worldXf.position.y + static_cast< TPosition >( apex.y ), worldXf.position.z + static_cast< TPosition >( apex.z ) ),
                    colorRgba );
            }
        }
        return;
    }

    if ( PHYSICSSHAPE_MESH == type )
    {
        const CTPhysicsMeshShape< T >& mesh = static_cast< const CTPhysicsMeshShape< T >& >( shape );
        const GUCEF::vector< MATH::CTPoint3D< T > >& verts = mesh.GetVertices();
        const GUCEF::vector< UInt32 >& indices = mesh.GetIndices();
        for ( size_t i = 0; i + 2U < indices.size(); i += 3U )
        {
            const UInt32 ia = indices[ i ];
            const UInt32 ib = indices[ i + 1U ];
            const UInt32 ic = indices[ i + 2U ];
            if ( ia >= verts.size() || ib >= verts.size() || ic >= verts.size() )
                continue;
            const TVector3 ra = worldXf.rotation.Rotate( TVector3( verts[ ia ].x * scale, verts[ ia ].y * scale, verts[ ia ].z * scale ) );
            const TVector3 rb = worldXf.rotation.Rotate( TVector3( verts[ ib ].x * scale, verts[ ib ].y * scale, verts[ ib ].z * scale ) );
            const TVector3 rc = worldXf.rotation.Rotate( TVector3( verts[ ic ].x * scale, verts[ ic ].y * scale, verts[ ic ].z * scale ) );
            const TPosPoint3 pa( worldXf.position.x + static_cast< TPosition >( ra.x ), worldXf.position.y + static_cast< TPosition >( ra.y ), worldXf.position.z + static_cast< TPosition >( ra.z ) );
            const TPosPoint3 pb( worldXf.position.x + static_cast< TPosition >( rb.x ), worldXf.position.y + static_cast< TPosition >( rb.y ), worldXf.position.z + static_cast< TPosition >( rb.z ) );
            const TPosPoint3 pc( worldXf.position.x + static_cast< TPosition >( rc.x ), worldXf.position.y + static_cast< TPosition >( rc.y ), worldXf.position.z + static_cast< TPosition >( rc.z ) );
            out.AddLine( pa, pb, colorRgba );
            out.AddLine( pb, pc, colorRgba );
            out.AddLine( pc, pa, colorRgba );
        }
        return;
    }

    if ( PHYSICSSHAPE_CONVEX_HULL == type )
    {
        const CTPhysicsConvexHullShape< T >& hull = static_cast< const CTPhysicsConvexHullShape< T >& >( shape );
        const GUCEF::vector< MATH::CTPoint3D< T > >& verts = hull.GetVertices();
        const GUCEF::vector< UInt32 >& faceIdx = hull.GetFaceIndices();
        const GUCEF::vector< UInt32 >& faceStarts = hull.GetFaceStarts();
        const GUCEF::vector< UInt32 >& faceSizes = hull.GetFaceSizes();
        for ( size_t fi = 0; fi < faceSizes.size(); ++fi )
        {
            const UInt32 st = faceStarts[ fi ];
            const UInt32 sz = faceSizes[ fi ];
            if ( sz < 2U || st + sz > faceIdx.size() )
                continue;
            for ( UInt32 k = 0U; k < sz; ++k )
            {
                const UInt32 ia = faceIdx[ st + k ];
                const UInt32 ib = faceIdx[ st + ( ( k + 1U ) % sz ) ];
                if ( ia >= verts.size() || ib >= verts.size() )
                    continue;
                const TVector3 ra = worldXf.rotation.Rotate( TVector3( verts[ ia ].x * scale, verts[ ia ].y * scale, verts[ ia ].z * scale ) );
                const TVector3 rb = worldXf.rotation.Rotate( TVector3( verts[ ib ].x * scale, verts[ ib ].y * scale, verts[ ib ].z * scale ) );
                out.AddLine(
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( ra.x ), worldXf.position.y + static_cast< TPosition >( ra.y ), worldXf.position.z + static_cast< TPosition >( ra.z ) ),
                    TPosPoint3( worldXf.position.x + static_cast< TPosition >( rb.x ), worldXf.position.y + static_cast< TPosition >( rb.y ), worldXf.position.z + static_cast< TPosition >( rb.z ) ),
                    colorRgba );
            }
        }
        return;
    }

    if ( PHYSICSSHAPE_PLANE == type )
    {
        const CTPhysicsPlaneShape< T >& plane = static_cast< const CTPhysicsPlaneShape< T >& >( shape );
        const TVector3 n = worldXf.rotation.Rotate( plane.GetNormal() ).Normalized();
        const T d = plane.GetOffset() * scale;
        const TPosPoint3 center(
            worldXf.position.x + static_cast< TPosition >( n.x * d ),
            worldXf.position.y + static_cast< TPosition >( n.y * d ),
            worldXf.position.z + static_cast< TPosition >( n.z * d ) );
        const TVector3 ref = ( TMathTraits::Abs( n.y ) < TKindTraits::FromFloat64( 0.9 ) )
                           ? TVector3( zero, one, zero )
                           : TVector3( one, zero, zero );
        const TVector3 t1 = n.Cross( ref ).Normalized();
        const TVector3 t2 = n.Cross( t1 ).Normalized();
        const T ext = TKindTraits::FromFloat64( 5.0 );
        const TPosPoint3 p0( center.x - static_cast< TPosition >( t1.x * ext ), center.y - static_cast< TPosition >( t1.y * ext ), center.z - static_cast< TPosition >( t1.z * ext ) );
        const TPosPoint3 p1( center.x + static_cast< TPosition >( t1.x * ext ), center.y + static_cast< TPosition >( t1.y * ext ), center.z + static_cast< TPosition >( t1.z * ext ) );
        const TPosPoint3 p2( center.x - static_cast< TPosition >( t2.x * ext ), center.y - static_cast< TPosition >( t2.y * ext ), center.z - static_cast< TPosition >( t2.z * ext ) );
        const TPosPoint3 p3( center.x + static_cast< TPosition >( t2.x * ext ), center.y + static_cast< TPosition >( t2.y * ext ), center.z + static_cast< TPosition >( t2.z * ext ) );
        out.AddLine( p0, p1, colorRgba );
        out.AddLine( p2, p3, colorRgba );
        out.AddLine( center, TPosPoint3( center.x + static_cast< TPosition >( n.x ), center.y + static_cast< TPosition >( n.y ), center.z + static_cast< TPosition >( n.z ) ), colorRgba );
        return;
    }

    if ( PHYSICSSHAPE_HEIGHTFIELD == type )
    {
        const CTPhysicsHeightFieldShape< T >& hf = static_cast< const CTPhysicsHeightFieldShape< T >& >( shape );
        const UInt32 w = hf.GetWidth();
        const UInt32 d = hf.GetDepth();
        const GUCEF::vector< T >& h = hf.GetHeights();
        const MATH::CTPoint3D< T >& o = hf.GetOrigin();
        const T cx = hf.GetCellSizeX();
        const T cz = hf.GetCellSizeZ();
        for ( UInt32 z = 0U; z < d; ++z )
        {
            for ( UInt32 x = 0U; x < w; ++x )
            {
                const size_t idx = static_cast< size_t >( z ) * w + x;
                if ( idx >= h.size() )
                    continue;
                const TVector3 lp( ( o.x + cx * TMathTraits::FromInt32( static_cast< Int32 >( x ) ) ) * scale,
                                   ( o.y + h[ idx ] ) * scale,
                                   ( o.z + cz * TMathTraits::FromInt32( static_cast< Int32 >( z ) ) ) * scale );
                const TVector3 rp = worldXf.rotation.Rotate( lp );
                const TPosPoint3 pa( worldXf.position.x + static_cast< TPosition >( rp.x ), worldXf.position.y + static_cast< TPosition >( rp.y ), worldXf.position.z + static_cast< TPosition >( rp.z ) );
                if ( x + 1U < w && idx + 1U < h.size() )
                {
                    const TVector3 lpx( ( o.x + cx * TMathTraits::FromInt32( static_cast< Int32 >( x + 1U ) ) ) * scale,
                                        ( o.y + h[ idx + 1U ] ) * scale,
                                        ( o.z + cz * TMathTraits::FromInt32( static_cast< Int32 >( z ) ) ) * scale );
                    const TVector3 rpx = worldXf.rotation.Rotate( lpx );
                    out.AddLine( pa, TPosPoint3( worldXf.position.x + static_cast< TPosition >( rpx.x ), worldXf.position.y + static_cast< TPosition >( rpx.y ), worldXf.position.z + static_cast< TPosition >( rpx.z ) ), colorRgba );
                }
                if ( z + 1U < d && idx + w < h.size() )
                {
                    const TVector3 lpz( ( o.x + cx * TMathTraits::FromInt32( static_cast< Int32 >( x ) ) ) * scale,
                                        ( o.y + h[ idx + w ] ) * scale,
                                        ( o.z + cz * TMathTraits::FromInt32( static_cast< Int32 >( z + 1U ) ) ) * scale );
                    const TVector3 rpz = worldXf.rotation.Rotate( lpz );
                    out.AddLine( pa, TPosPoint3( worldXf.position.x + static_cast< TPosition >( rpz.x ), worldXf.position.y + static_cast< TPosition >( rpz.y ), worldXf.position.z + static_cast< TPosition >( rpz.z ) ), colorRgba );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsWorld< T, TPosition >::GetDebugDraw( CTPhysicsDebugDraw< T, TPosition >& out, UInt32 flags ) const
{
    out.Clear();
    if ( 0U == flags )
        return;

    const T one = TMathTraits::One();
    const T normLen = TKindTraits::FromFloat64( 0.25 );
    const T forceScale = TKindTraits::FromFloat64( 0.05 );
    const T velScale = TKindTraits::FromFloat64( 0.1 );

    const UInt32 colorStatic   = 0x808080FFU;
    const UInt32 colorAwake    = 0x00FF00FFU;
    const UInt32 colorSleeping = 0x4040FFFFU;
    const UInt32 colorBounds   = 0xFFFF00FFU;
    const UInt32 colorContact  = 0xFF0000FFU;
    const UInt32 colorForce    = 0xFF8000FFU;
    const UInt32 colorJoint    = 0x00FFFFFFU;
    const UInt32 colorVelocity = 0xFF00FFFFU;

    /* SHAPES & BOUNDS */
    if ( 0U != ( flags & ( PHYSICSDEBUGDRAW_SHAPES | PHYSICSDEBUGDRAW_BOUNDS ) ) )
    {
        for ( UInt32 setIdx = 0U; setIdx < 3U; ++setIdx )
        {
            const TSolverSet& set = m_solverSets[ setIdx ];
            const UInt32 setColor = ( SolverSetStatic == setIdx ) ? colorStatic
                                  : ( SolverSetSleeping == setIdx ) ? colorSleeping
                                  : colorAwake;
            for ( UInt32 slot = 0U; slot < set.GetCount(); ++slot )
            {
                if ( 0U != ( flags & PHYSICSDEBUGDRAW_BOUNDS ) )
                {
                    const GEOMETRY::CTAxisAlignedBox3D< TPosition > aabb(
                        TPosPoint3( set.m_worldBoundsMin[ slot ].x, set.m_worldBoundsMin[ slot ].y, set.m_worldBoundsMin[ slot ].z ),
                        TPosPoint3( set.m_worldBoundsMax[ slot ].x, set.m_worldBoundsMax[ slot ].y, set.m_worldBoundsMax[ slot ].z ) );
                    out.AddAabb( aabb, colorBounds );
                }
                if ( 0U != ( flags & PHYSICSDEBUGDRAW_SHAPES ) )
                {
                    const SBodyRecord* rec = ResolveBodyRecord( set.m_bodyIds[ slot ] );
                    if ( GUCEF_NULL == rec || GUCEF_NULL == rec->body )
                        continue;
                    const TPosVector3 bodyPos = set.ComputeNodeOriginPosition( slot );
                    const TQuat bodyRot = set.m_rotations[ slot ];
                    const UInt32 colCount = rec->body->GetColliderCount();
                    for ( UInt32 ci = 0U; ci < colCount; ++ci )
                    {
                        const TCollider* col = rec->body->GetCollider( ci );
                        if ( GUCEF_NULL == col || !col->m_active || col->m_shape.IsNULL() )
                            continue;
                        const TVector3 off = bodyRot.Rotate( col->m_localTransform.position );
                        const TTransform colXf(
                            bodyPos + TPosVector3( static_cast< TPosition >( off.x ), static_cast< TPosition >( off.y ), static_cast< TPosition >( off.z ) ),
                            ( bodyRot * col->m_localTransform.rotation ).Normalized(),
                            col->m_localTransform.scale );
                        AppendShapeDebugDraw( out, *col->m_shape, colXf, setColor );
                    }
                }
            }
        }
    }

    /* VELOCITIES */
    if ( 0U != ( flags & PHYSICSDEBUGDRAW_VELOCITIES ) )
    {
        const TSolverSet& awake = m_solverSets[ SolverSetAwake ];
        for ( UInt32 slot = 0U; slot < awake.GetCount(); ++slot )
        {
            const TPosVector3 p = awake.ComputeNodeOriginPosition( slot );
            const TVector3 v = awake.m_linearVelocities[ slot ] * velScale;
            const TPosPoint3 p0( p.x, p.y, p.z );
            const TPosPoint3 p1( p.x + static_cast< TPosition >( v.x ), p.y + static_cast< TPosition >( v.y ), p.z + static_cast< TPosition >( v.z ) );
            out.AddLine( p0, p1, colorVelocity );
        }
    }

    /* CONTACTS */
    if ( 0U != ( flags & PHYSICSDEBUGDRAW_CONTACTS ) )
    {
        const CColliderAccessor accessor( *this );
        const GUCEF::vector< typename TContactCache::SContactRecord >& contacts = m_contactCache.GetContacts();
        for ( size_t ci = 0; ci < contacts.size(); ++ci )
        {
            const typename TContactCache::SContactRecord& cRec = contacts[ ci ];
            if ( !cRec.isTouching || cRec.isSensorPair )
                continue;
            const CTPhysicsShape< T >* shapeA = GUCEF_NULL;
            typename CColliderAccessor::TWorldTransform xfA;
            if ( !accessor.GetColliderShapeAndTransform( cRec.bodyIdA, cRec.colliderIdA, shapeA, xfA ) )
                continue;
            const TVector3 n = cRec.manifold.m_normal;
            for ( UInt32 pi = 0U; pi < cRec.manifold.m_pointCount; ++pi )
            {
                const MATH::CTPoint3D< T >& la = cRec.manifold.m_points[ pi ].localAnchorA;
                const TVector3 wa = xfA.rotation.Rotate( TVector3( la.x * xfA.scale.x, la.y * xfA.scale.y, la.z * xfA.scale.z ) );
                const TPosPoint3 wp( xfA.position.x + static_cast< TPosition >( wa.x ),
                                     xfA.position.y + static_cast< TPosition >( wa.y ),
                                     xfA.position.z + static_cast< TPosition >( wa.z ) );
                out.AddPoint( wp, colorContact );
                out.AddLine( wp,
                             TPosPoint3( wp.x + static_cast< TPosition >( n.x * normLen ),
                                         wp.y + static_cast< TPosition >( n.y * normLen ),
                                         wp.z + static_cast< TPosition >( n.z * normLen ) ),
                             colorContact );
            }
        }
    }

    /* CONTACT_FORCES */
    if ( 0U != ( flags & PHYSICSDEBUGDRAW_CONTACT_FORCES ) )
    {
        for ( size_t fi = 0; fi < m_stepEvents.m_forceReports.size(); ++fi )
        {
            const SPhysicsContactForceReport< T, TPosition >& fr = m_stepEvents.m_forceReports[ fi ];
            const TPosPoint3 wp = fr.weightedPoint;
            const TVector3 fScaled = fr.force * forceScale;
            out.AddPoint( wp, colorForce );
            out.AddLine( wp,
                         TPosPoint3( wp.x + static_cast< TPosition >( fScaled.x ),
                                     wp.y + static_cast< TPosition >( fScaled.y ),
                                     wp.z + static_cast< TPosition >( fScaled.z ) ),
                         colorForce );
        }
    }

    /* JOINTS */
    if ( 0U != ( flags & PHYSICSDEBUGDRAW_JOINTS ) )
    {
        const GUCEF::vector< typename TJointSolver::SJointRecord >& jRecs = m_jointSolver.GetRecords();
        for ( size_t ji = 0; ji < jRecs.size(); ++ji )
        {
            const typename TJointSolver::SJointRecord& jr = jRecs[ ji ];
            if ( !jr.alive || jr.broken )
                continue;
            const TTransform xfA = jr.bodyIdA.IsValid() ? GetBodyTransform( jr.bodyIdA ) : TTransform( TPosVector3(), TQuat::Identity(), TVector3( one, one, one ) );
            const TTransform xfB = jr.bodyIdB.IsValid() ? GetBodyTransform( jr.bodyIdB ) : TTransform( TPosVector3(), TQuat::Identity(), TVector3( one, one, one ) );
            const TVector3 offA = xfA.rotation.Rotate( jr.localAnchorA );
            const TVector3 offB = xfB.rotation.Rotate( jr.localAnchorB );
            const TPosPoint3 pA( xfA.position.x + static_cast< TPosition >( offA.x ),
                                 xfA.position.y + static_cast< TPosition >( offA.y ),
                                 xfA.position.z + static_cast< TPosition >( offA.z ) );
            const TPosPoint3 pB( xfB.position.x + static_cast< TPosition >( offB.x ),
                                 xfB.position.y + static_cast< TPosition >( offB.y ),
                                 xfB.position.z + static_cast< TPosition >( offB.z ) );
            out.AddPoint( pA, colorJoint );
            out.AddPoint( pB, colorJoint );
            out.AddLine( pA, pB, colorJoint );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

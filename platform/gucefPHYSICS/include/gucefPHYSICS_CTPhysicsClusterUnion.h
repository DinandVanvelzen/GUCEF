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

#ifndef GUCEF_PHYSICS_CTPHYSICSCLUSTERUNION_H
#define GUCEF_PHYSICS_CTPHYSICSCLUSTERUNION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H
#include "gucefPHYSICS_CTPhysicsGeometryCollection.h"
#define GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H
#endif /* GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H
#include "gucefPHYSICS_CTPhysicsConnectivityGraph.h"
#define GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H
#include "gucefPHYSICS_CPhysicsDebrisBudget.h"
#define GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H
#endif /* GUCEF_PHYSICS_CPHYSICSDEBRISBUDGET_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H
#include "gucefPHYSICS_PhysicsEventRecords.h"
#define GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H
#endif /* GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H ? */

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

template < typename T, typename TPosition > class CTPhysicsBody;
template < typename T, typename TPosition > class CTPhysicsWorld;
template < typename T, typename TPosition > class CTPhysicsForceFieldManager;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: runtime active cluster body and owned leaf chunk indices
template < typename T >
struct SPhysicsActiveCluster
{
    typedef typename CTPhysicsShape< T >::TPhysicsShapePtr TPhysicsShapePtr;

    UInt32 m_clusterId;
    SPhysicsObjectId m_bodyId;
    UInt32 m_bodyPoolIndex;
    UInt32 m_debrisSlotIndex;
    GUCEF::vector< UInt32 > m_chunkIndices;
    TPhysicsShapePtr m_shape;
    bool m_active;

    SPhysicsActiveCluster( void )
        : m_clusterId( 0U )
        , m_bodyId( SPhysicsObjectId::Invalid() )
        , m_bodyPoolIndex( GUCEF_UINT32MAX )
        , m_debrisSlotIndex( GUCEF_UINT32MAX )
        , m_chunkIndices()
        , m_shape()
        , m_active( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runtime active fracture cluster union managing compound rigid bodies,
 *  structural strain propagation, deterministic connected-component splitting,
 *  and pooled debris recycling (design §24.1–24.2, §24.4).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsClusterUnion
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTPhysicsGeometryCollection< T > TCollection;
    typedef CTPhysicsConnectivityGraph< T > TGraph;
    typedef SPhysicsClusterSplitRecord< T > TSplitRecord;
    typedef SPhysicsActiveCluster< T > TActiveCluster;
    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsForceFieldManager< T, TPosition > TForceFieldManager;
    typedef typename CTPhysicsShape< T >::TPhysicsShapePtr TPhysicsShapePtr;

    CTPhysicsClusterUnion( void );
    ~CTPhysicsClusterUnion();

    void Clear( TWorld* world = GUCEF_NULL );

    bool Initialize( TWorld& world,
                     const TCollection& collection,
                     const TTransform& initialTransform,
                     const T& defaultBondThreshold,
                     UInt32 maxActiveClusters = 32U );

    void ApplyChunkStrain( UInt32 chunkIndex, const T& strainAmount );

    void ApplyRadialStrain( const TWorld& world,
                            const TVector3& worldPoint,
                            const T& radius,
                            const T& strainMagnitude );

    void ApplyContactForceReports( const GUCEF::vector< SPhysicsContactForceReport< T, TPosition > >& reports,
                                   const T& impulseToStrainScale );

    void ApplyForceFieldStrain( const TWorld& world,
                                const TForceFieldManager& ffMgr,
                                UInt64 layerMask = 0xFFFFFFFFFFFFFFFFULL );

    UInt32 ProcessFractures( TWorld& world,
                             GUCEF::vector< TSplitRecord >& outSplits,
                             UInt32 maxHops = 3U );

    UInt32 GetActiveClusterCount( void ) const;
    UInt32 GetTotalClusterRecordCount( void ) const { return static_cast< UInt32 >( m_clusters.size() ); }
    const TActiveCluster& GetCluster( UInt32 idx ) const;
    const TGraph& GetConnectivityGraph( void ) const { return m_graph; }
    const CPhysicsDebrisBudget& GetDebrisBudget( void ) const { return m_debrisBudget; }
    CPhysicsDebrisBudget& GetDebrisBudgetMutable( void ) { return m_debrisBudget; }

    UInt64 ComputeStateHash( void ) const;

    private:

    TPhysicsShapePtr BuildCompoundShapeForChunks( const GUCEF::vector< UInt32 >& chunkIndices,
                                                  const TVector3& originOffset,
                                                  CTMassProperties< T >& outMassProps ) const;
    TVector3 ComputeMassWeightedLocalCentroid( const GUCEF::vector< UInt32 >& chunkIndices ) const;
    UInt32 FindFreeBodyPoolIndex( void ) const;
    Int32 FindClusterIndexByBodyId( const SPhysicsObjectId& bodyId ) const;

    TCollection m_collection;
    TGraph m_graph;
    CPhysicsDebrisBudget m_debrisBudget;
    GUCEF::vector< TActiveCluster > m_clusters;
    GUCEF::vector< TBody* > m_bodyPool;
    GUCEF::vector< UInt8 > m_bodyPoolInUse;
    UInt32 m_nextClusterId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsClusterUnion< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCLUSTERUNION_H ? */

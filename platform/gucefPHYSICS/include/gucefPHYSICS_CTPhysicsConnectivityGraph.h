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

#ifndef GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H
#define GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: undirected structural bond between two fracture chunks
template < typename T >
struct SPhysicsClusterBondEdge
{
    UInt32 m_chunkA;
    UInt32 m_chunkB;
    T m_contactArea;
    T m_strainAccumulator;
    T m_breakThreshold;
    UInt32 m_flags;
    bool m_broken;

    SPhysicsClusterBondEdge( void )
        : m_chunkA( 0U )
        , m_chunkB( 0U )
        , m_contactArea( MATH::CTNumericTraits< T >::Zero() )
        , m_strainAccumulator( MATH::CTNumericTraits< T >::Zero() )
        , m_breakThreshold( MATH::CTNumericTraits< T >::One() )
        , m_flags( 0U )
        , m_broken( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: deterministic cluster split event record
template < typename T >
struct SPhysicsClusterSplitRecord
{
    UInt32 m_sourceClusterId;
    UInt32 m_newClusterId;
    GUCEF::vector< UInt32 > m_chunkIndices;
    T m_peakStrain;
    UInt32 m_brokenEdgeCount;

    SPhysicsClusterSplitRecord( void )
        : m_sourceClusterId( 0U )
        , m_newClusterId( 0U )
        , m_chunkIndices()
        , m_peakStrain( MATH::CTNumericTraits< T >::Zero() )
        , m_brokenEdgeCount( 0U )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Connectivity and strain graph tracking structural bonds between fracture
 *  chunks with bounded-hop strain propagation and deterministic connected-
 *  component extraction (design §24.2).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsConnectivityGraph
{
    public:

    typedef T TValue;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef SPhysicsClusterBondEdge< T > TBondEdge;

    CTPhysicsConnectivityGraph( void );
    ~CTPhysicsConnectivityGraph();

    void Clear( void );
    void Initialize( UInt32 chunkCount );

    UInt32 AddBond( UInt32 chunkA,
                    UInt32 chunkB,
                    const T& contactArea,
                    const T& breakThreshold,
                    UInt32 flags = 0U );

    void InjectExternalStrain( UInt32 chunkIndex, const T& strainAmount );

    UInt32 PropagateAndBreak( UInt32 maxHops = 3U,
                              const T& attenuationPerHop = CTPhysicsKindTraits< T >::FromFloat64( 0.5 ) );

    void ExtractConnectedComponentsForSubset( const GUCEF::vector< UInt32 >& subsetChunks,
                                              GUCEF::vector< GUCEF::vector< UInt32 > >& outComponents ) const;

    void ExtractConnectedComponents( GUCEF::vector< GUCEF::vector< UInt32 > >& outComponents ) const;

    UInt32 GetChunkCount( void ) const { return m_chunkCount; }
    UInt32 GetBondCount( void ) const { return static_cast< UInt32 >( m_bonds.size() ); }
    UInt32 GetBrokenBondCount( void ) const;
    const TBondEdge& GetBond( UInt32 idx ) const;
    const T& GetLastPeakStrain( void ) const { return m_lastPeakStrain; }

    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: BFS queue node for bounded-hop strain propagation
    struct SBfsNode
    {
        UInt32 chunkIdx;
        UInt32 hop;
        T strain;
    };

    void RebuildAdjacency( void );

    UInt32 m_chunkCount;
    GUCEF::vector< TBondEdge > m_bonds;
    GUCEF::vector< GUCEF::vector< UInt32 > > m_adjacency;
    GUCEF::vector< T > m_pendingStrain;
    GUCEF::vector< UInt32 > m_visitGen;
    GUCEF::vector< SBfsNode > m_bfsQueue;
    mutable GUCEF::vector< UInt32 > m_compVisitGen;
    mutable UInt32 m_compGenCounter;
    UInt32 m_genCounter;
    bool m_adjacencyDirty;
    T m_lastPeakStrain;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCONNECTIVITYGRAPH_H ? */

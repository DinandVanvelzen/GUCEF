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

#ifndef GUCEF_PHYSICS_CTBROADPHASE_H
#define GUCEF_PHYSICS_CTBROADPHASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#include "gucefGEOMETRY_CTDynamicAabbTree.h"
#define GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#endif /* GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H ? */

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H
#include "gucefPHYSICS_CPhysicsLayerMatrix.h"
#define GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H
#endif /* GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H
#include "gucefPHYSICS_SPhysicsCollisionFilter.h"
#define GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H
#endif /* GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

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

/** Canonical candidate proxy pair produced by broadphase (proxyKeyA < proxyKeyB) */
// GUCEF_STRUCT_JUSTIFIED: trivial two-integer broadphase pair key POD
struct SBroadphasePair
{
    UInt32 proxyKeyA;
    UInt32 proxyKeyB;

    GUCEF_PHYSICS_FORCE_INLINE bool operator==( const SBroadphasePair& other ) const
    {
        return proxyKeyA == other.proxyKeyA && proxyKeyB == other.proxyKeyB;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator<( const SBroadphasePair& other ) const
    {
        if ( proxyKeyA != other.proxyKeyA )
            return proxyKeyA < other.proxyKeyA;
        return proxyKeyB < other.proxyKeyB;
    }
};

/*-------------------------------------------------------------------------*/

/** Optional callback for checking joint-excluded body pairs (collideConnected = false) */
class GUCEF_PHYSICS_PUBLIC_CPP IBroadphaseExclusionFilter
{
    public:

    virtual ~IBroadphaseExclusionFilter() {}
    virtual bool IsBodyPairExcluded( UInt32 bodyIndexA, UInt32 bodyIndexB ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Three-tree dynamic AABB broadphase (static, kinematic, dynamic) with deterministic
 *  parallel pair finding and canonical filtering order (design §6.5).
 *
 *  Static-static pairs are never examined. Pair lists are merged, sorted by canonical
 *  (proxyKeyA, proxyKeyB), and deduplicated so results are bit-identical for 0, 1, 2, N threads.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTBroadphase
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef GEOMETRY::CTDynamicAabbTree< TPosition, UInt32 > TTree;
    typedef GEOMETRY::CTAxisAlignedBox3D< TPosition > TAabb;
    typedef MATH::CTVector3D< TPosition > TVector;

    enum
    {
        TreeStatic    = 0U,
        TreeKinematic = 1U,
        TreeDynamic   = 2U,
        NullProxyKey  = 0xFFFFFFFFU
    };

    // GUCEF_STRUCT_JUSTIFIED: dense proxy metadata POD indexed by proxyKey
    struct SProxyRecord
    {
        UInt32 treeIndex;
        Int32 treeProxyId;
        UInt32 bodyIndex;
        SPhysicsObjectId bodyId;
        SPhysicsObjectId colliderId;
        TPhysicsBodyType bodyType;
        TPhysicsShapeType shapeType;
        SPhysicsCollisionFilter filter;
        UInt32 colliderFlags;
        bool bodyDisabled;
        bool alive;
        bool queuedMove;

        SProxyRecord( void )
            : treeIndex( TreeStatic )
            , treeProxyId( TTree::NullProxy )
            , bodyIndex( GUCEF_UINT32MAX )
            , bodyId( SPhysicsObjectId::Invalid() )
            , colliderId( SPhysicsObjectId::Invalid() )
            , bodyType( PHYSICSBODYTYPE_STATIC )
            , shapeType( PHYSICSSHAPE_UNKNOWN )
            , filter( SPhysicsCollisionFilter::Default() )
            , colliderFlags( PHYSICSCOLLIDER_NONE )
            , bodyDisabled( false )
            , alive( false )
            , queuedMove( false )
        {
        }
    };

    CTBroadphase( void );
    ~CTBroadphase();

    void Configure( const TPosition& margin, const TPosition& displacementMultiplier );
    void Clear( void );
    void Reserve( UInt32 proxyCapacity );

    UInt32 CreateProxy( TPhysicsBodyType bodyType,
                        TPhysicsShapeType shapeType,
                        UInt32 bodyIndex,
                        const SPhysicsObjectId& bodyId,
                        const SPhysicsObjectId& colliderId,
                        const TAabb& tightBounds,
                        const SPhysicsCollisionFilter& filter,
                        UInt32 colliderFlags,
                        bool bodyDisabled );

    void DestroyProxy( UInt32 proxyKey );
    bool MoveProxy( UInt32 proxyKey, const TAabb& tightBounds, const TVector& displacement );
    void QueueProxyQuery( UInt32 proxyKey );

    void UpdateProxyFilter( UInt32 proxyKey,
                            const SPhysicsCollisionFilter& filter,
                            UInt32 colliderFlags,
                            bool bodyDisabled );

    /** Tests whether two live proxies pass all design §6.5 filters (layer, group, disabled, body-type, shape-type, exclusion) */
    bool PassesPairFilter( UInt32 proxyKeyA,
                           UInt32 proxyKeyB,
                           const CPhysicsLayerMatrix& layerMatrix,
                           const IBroadphaseExclusionFilter* exclusionFilter ) const;

    /**
     *  Queries all moved proxies against eligible trees, merges, sorts and deduplicates
     *  into outPairs. Clears the internal moved-proxy buffer afterwards.
     */
    TPhysicsResult FindNewPairs( const CPhysicsLayerMatrix& layerMatrix,
                                 const IBroadphaseExclusionFilter* exclusionFilter,
                                 CIPhysicsParallelExecutor* executor,
                                 UInt32 minParallelBatch,
                                 GUCEF::vector< SBroadphasePair >& outPairs );

    /**
     *  Queries proxies overlapping bounds in the trees selected by treeMask
     *  (bitmask of 1U << TreeStatic, 1U << TreeKinematic, 1U << TreeDynamic).
     *  Results are sorted ascending by proxyKey and deduplicated for determinism.
     */
    void QueryAabb( const TAabb& bounds,
                    UInt32 treeMask,
                    GUCEF::vector< UInt32 >& outProxyKeys ) const;

    bool TestOverlap( UInt32 proxyKeyA, UInt32 proxyKeyB ) const;
    const TAabb& GetFatBounds( UInt32 proxyKey ) const;
    const SProxyRecord* GetProxy( UInt32 proxyKey ) const;
    bool IsProxyAlive( UInt32 proxyKey ) const;

    UInt32 GetProxyCount( void ) const { return m_liveProxyCount; }
    UInt32 GetMovedQueueCount( void ) const { return static_cast< UInt32 >( m_movedProxies.size() ); }
    UInt64 GetStaticStaticExaminedCount( void ) const { return m_staticStaticExaminedCount; }
    void ResetCounters( void ) { m_staticStaticExaminedCount = 0; }

    void ShiftOrigin( const TVector& offset );
    bool Validate( void ) const;

    static bool IsSensorProxy( const SProxyRecord& rec );
    static bool IsDisabledProxy( const SProxyRecord& rec );
    static UInt32 TreeIndexForBodyType( TPhysicsBodyType bodyType );

    private:

    class CAabbQueryVisitor
    {
        public:

        CAabbQueryVisitor( const CTBroadphase& bp,
                           const TTree* activeTree,
                           GUCEF::vector< UInt32 >& outProxyKeys );

        bool Visit( Int32 treeProxyId );

        const CTBroadphase& m_bp;
        const TTree* m_activeTree;
        GUCEF::vector< UInt32 >& m_outProxyKeys;
    };

    class CPairQueryVisitor
    {
        public:

        CPairQueryVisitor( const CTBroadphase& bp,
                           UInt32 sourceProxyKey,
                           const CPhysicsLayerMatrix& layerMatrix,
                           const IBroadphaseExclusionFilter* exclusionFilter,
                           GUCEF::vector< SBroadphasePair >& outPairs );

        bool Visit( Int32 treeProxyId );

        const CTBroadphase& m_bp;
        UInt32 m_sourceProxyKey;
        const TTree* m_activeTree;
        const CPhysicsLayerMatrix& m_layerMatrix;
        const IBroadphaseExclusionFilter* m_exclusionFilter;
        GUCEF::vector< SBroadphasePair >& m_outPairs;
    };

    class CQueryChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CQueryChunkBody( const CTBroadphase& bp,
                         const CPhysicsLayerMatrix& layerMatrix,
                         const IBroadphaseExclusionFilter* exclusionFilter,
                         UInt32 blockSize,
                         GUCEF::vector< GUCEF::vector< SBroadphasePair > >& participantPairs );
        virtual ~CQueryChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        const CTBroadphase& m_bp;
        const CPhysicsLayerMatrix& m_layerMatrix;
        const IBroadphaseExclusionFilter* m_exclusionFilter;
        UInt32 m_blockSize;
        GUCEF::vector< GUCEF::vector< SBroadphasePair > >& m_participantPairs;
    };

    void QuerySingleProxy( UInt32 proxyKey,
                           const CPhysicsLayerMatrix& layerMatrix,
                           const IBroadphaseExclusionFilter* exclusionFilter,
                           GUCEF::vector< SBroadphasePair >& outPairs ) const;

    static void SortPairs( GUCEF::vector< SBroadphasePair >& pairs );
    static void SortAndDedupePairs( GUCEF::vector< SBroadphasePair >& pairs );

    CTBroadphase( const CTBroadphase& src );
    CTBroadphase& operator=( const CTBroadphase& src );

    TTree m_trees[ 3 ];
    GUCEF::vector< SProxyRecord > m_proxies;
    GUCEF::vector< UInt32 > m_freeProxies;
    GUCEF::vector< UInt32 > m_movedProxies;
    GUCEF::vector< GUCEF::vector< SBroadphasePair > > m_participantPairs;
    UInt32 m_liveProxyCount;
    UInt64 m_staticStaticExaminedCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBroadphase< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBroadphase< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBroadphase< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTBroadphase< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTBROADPHASE_H ? */

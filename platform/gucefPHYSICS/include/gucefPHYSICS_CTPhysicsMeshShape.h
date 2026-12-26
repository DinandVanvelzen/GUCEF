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

#ifndef GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#include "gucefPHYSICS_CTPhysicsShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */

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
 *  Immutable cooked static/kinematic triangle mesh shape with flattened BVH
 *  (built via GEOMETRY::CTMeshBvh) and per-triangle active-edge flags to suppress
 *  internal-edge ghost collisions.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsMeshShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;

    // GUCEF_STRUCT_JUSTIFIED: flattened BVH node POD layout mirroring GEOMETRY::CTMeshBvh::SNode for all numeric kinds
    struct SBvhNode
    {
        TAabb3 bounds;
        UInt32 offset;
        UInt32 count;

        SBvhNode( void ) : bounds(), offset( 0 ), count( 0 ) {}
    };

    // GUCEF_STRUCT_JUSTIFIED: plain edge record POD for deterministic sorting during active-edge detection
    struct SEdgeRef
    {
        UInt32 vMin;
        UInt32 vMax;
        UInt32 triangle;
        UInt8 edgeIndex;
    };

    enum
    {
        EDGEFLAG_01 = 1 << 0,
        EDGEFLAG_12 = 1 << 1,
        EDGEFLAG_20 = 1 << 2,
        EDGEFLAG_ALL = EDGEFLAG_01 | EDGEFLAG_12 | EDGEFLAG_20
    };

    CTPhysicsMeshShape( void );
    CTPhysicsMeshShape( const GUCEF::vector< TPoint3 >& vertices,
                        const GUCEF::vector< UInt32 >& indices );
    CTPhysicsMeshShape( const CTPhysicsMeshShape& src );
    virtual ~CTPhysicsMeshShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsMeshShape& operator=( const CTPhysicsMeshShape& src );

    bool SetMeshData( const GUCEF::vector< TPoint3 >& vertices,
                      const GUCEF::vector< UInt32 >& indices );

    const GUCEF::vector< TPoint3 >& GetVertices( void ) const { return m_vertices; }
    const GUCEF::vector< UInt32 >& GetIndices( void ) const { return m_indices; }
    const GUCEF::vector< UInt8 >& GetActiveEdgeFlags( void ) const { return m_activeEdgeFlags; }
    const GUCEF::vector< SBvhNode >& GetBvhNodes( void ) const { return m_bvhNodes; }
    const GUCEF::vector< UInt32 >& GetBvhPrimitives( void ) const { return m_bvhPrimitives; }

    UInt32 GetVertexCount( void ) const { return static_cast< UInt32 >( m_vertices.size() ); }
    UInt32 GetTriangleCount( void ) const { return static_cast< UInt32 >( m_indices.size() / 3 ); }
    UInt32 GetBvhNodeCount( void ) const { return static_cast< UInt32 >( m_bvhNodes.size() ); }

    /** Returns the active-edge bitmask (EDGEFLAG_01 | EDGEFLAG_12 | EDGEFLAG_20) for a triangle */
    UInt8 GetTriangleActiveEdgeFlags( UInt32 triangleIndex ) const;

    /** True when the specified edge (0, 1 or 2) of a triangle is active (boundary, non-manifold, or sharp convex) */
    bool IsEdgeActive( UInt32 triangleIndex, UInt32 edgeIndex ) const;

    /** Builds BVH (via GEOMETRY::CTMeshBvh), computes active-edge flags, local bounds, and sets cooked flags */
    void RecomputeDerived( void );

    virtual bool IsConvex( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SupportsDynamicBody( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void BuildBvhInternal( void );
    void RefitBvhBoundsBottomUp( void );
    void ComputeActiveEdgeFlags( void );

    static bool EdgeRefLess( const SEdgeRef& a, const SEdgeRef& b );
    static void SortEdgeRefs( GUCEF::vector< SEdgeRef >& edges );

    GUCEF::vector< TPoint3 > m_vertices;
    GUCEF::vector< UInt32 > m_indices;
    GUCEF::vector< UInt8 > m_activeEdgeFlags;
    GUCEF::vector< SBvhNode > m_bvhNodes;
    GUCEF::vector< UInt32 > m_bvhPrimitives;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMeshShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMeshShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMeshShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H ? */

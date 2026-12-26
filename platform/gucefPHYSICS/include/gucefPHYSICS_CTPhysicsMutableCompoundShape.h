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

#ifndef GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H ? */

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
 *  Mutable compound shape supporting runtime child addition, removal, transform
 *  modification, incremental BVH refit, and parallel-axis mass recomputation
 *  (design §5.1, §24). Used by fracture cluster unions and runtime attachments.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsMutableCompoundShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;
    typedef typename TBase::TPhysicsShapePtr TPhysicsShapePtr;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef typename CTPhysicsCompoundShape< T >::SChild SChild;
    typedef typename CTPhysicsCompoundShape< T >::SBvhNode SBvhNode;

    CTPhysicsMutableCompoundShape( void );
    explicit CTPhysicsMutableCompoundShape( const GUCEF::vector< SChild >& children );
    CTPhysicsMutableCompoundShape( const CTPhysicsMutableCompoundShape& src );
    virtual ~CTPhysicsMutableCompoundShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsMutableCompoundShape& operator=( const CTPhysicsMutableCompoundShape& src );

    /** Appends a child shape; returns its index or GUCEF_UINT32MAX if shape is null */
    UInt32 AddChild( const TPhysicsShapePtr& shape, const TTransform3& localTransform = TTransform3::Identity() );

    /** Removes child at index (preserves deterministic order via shift); returns false if out of range */
    bool RemoveChild( UInt32 index );

    /** Updates the local transform of child at index; returns false if out of range */
    bool ModifyChildTransform( UInt32 index, const TTransform3& localTransform );

    /** Clears all children */
    void ClearChildren( void );

    /** Commits pending mutations: refits BVH bounds (or rebuilds when topology changed) and updates mass properties */
    void CommitChanges( void );

    /** Forces a full BVH rebuild and mass recomputation */
    void RebuildDerived( void );

    bool HasPendingChanges( void ) const { return m_boundsDirty || m_topologyDirty; }
    UInt32 GetChildCount( void ) const { return static_cast< UInt32 >( m_children.size() ); }
    UInt32 GetBvhNodeCount( void ) const { return static_cast< UInt32 >( m_bvhNodes.size() ); }
    UInt32 GetRevision( void ) const { return m_revision; }

    const GUCEF::vector< SChild >& GetChildren( void ) const { return m_children; }
    const GUCEF::vector< SBvhNode >& GetBvhNodes( void ) const { return m_bvhNodes; }
    const GUCEF::vector< UInt32 >& GetBvhPrimitives( void ) const { return m_bvhPrimitives; }

    virtual bool IsConvex( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SupportsDynamicBody( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    static TAabb3 TransformAabb( const TAabb3& localBounds, const TTransform3& transform );
    void BuildChildBvh( void );
    void BuildBvhRecursive( UInt32 begin, UInt32 end );
    TAabb3 RefitBvhRecursive( UInt32 nodeIndex );
    void RecomputeMassAndBounds( void );

    GUCEF::vector< SChild > m_children;
    GUCEF::vector< SBvhNode > m_bvhNodes;
    GUCEF::vector< UInt32 > m_bvhPrimitives;
    bool m_boundsDirty;
    bool m_topologyDirty;
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsMutableCompoundShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H ? */

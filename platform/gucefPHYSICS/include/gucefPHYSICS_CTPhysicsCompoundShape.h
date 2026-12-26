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

#ifndef GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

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
 *  Immutable cooked compound shape holding child shapes with local similarity transforms
 *  and a static child BVH. Supports decorated offset-centre-of-mass compounds (including
 *  single-child compounds with a non-identity local transform).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsCompoundShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;
    typedef typename TBase::TPhysicsShapePtr TPhysicsShapePtr;
    typedef MATH::CTTransform3D< T > TTransform3;

    // GUCEF_STRUCT_JUSTIFIED: simple child record aggregate pairing a shared shape handle with its local transform and cached bounds
    struct SChild
    {
        TPhysicsShapePtr shape;
        TTransform3 localTransform;
        TAabb3 localBounds;

        SChild( void ) : shape(), localTransform(), localBounds() {}
        SChild( const TPhysicsShapePtr& s, const TTransform3& xf ) : shape( s ), localTransform( xf ), localBounds() {}
    };

    // GUCEF_STRUCT_JUSTIFIED: flattened static BVH node POD over compound children
    struct SBvhNode
    {
        TAabb3 bounds;
        UInt32 offset;
        UInt32 count;

        SBvhNode( void ) : bounds(), offset( 0 ), count( 0 ) {}
    };

    CTPhysicsCompoundShape( void );
    explicit CTPhysicsCompoundShape( const GUCEF::vector< SChild >& children );
    CTPhysicsCompoundShape( const CTPhysicsCompoundShape& src );
    virtual ~CTPhysicsCompoundShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsCompoundShape& operator=( const CTPhysicsCompoundShape& src );

    bool SetChildren( const GUCEF::vector< SChild >& children );

    const GUCEF::vector< SChild >& GetChildren( void ) const { return m_children; }
    const GUCEF::vector< SBvhNode >& GetBvhNodes( void ) const { return m_bvhNodes; }
    const GUCEF::vector< UInt32 >& GetBvhPrimitives( void ) const { return m_bvhPrimitives; }

    UInt32 GetChildCount( void ) const { return static_cast< UInt32 >( m_children.size() ); }
    UInt32 GetBvhNodeCount( void ) const { return static_cast< UInt32 >( m_bvhNodes.size() ); }

    /** Computes transformed child bounds, compound AABB, static child BVH, and combined mass properties */
    void RecomputeDerived( void );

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

    GUCEF::vector< SChild > m_children;
    GUCEF::vector< SBvhNode > m_bvhNodes;
    GUCEF::vector< UInt32 > m_bvhPrimitives;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCompoundShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCompoundShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsCompoundShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H ? */

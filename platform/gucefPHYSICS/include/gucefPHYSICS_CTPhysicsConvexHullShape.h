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

#ifndef GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H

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
 *  Immutable cooked convex polyhedron shape: vertices, outward-CCW polygon faces,
 *  cached face planes (n . p = offset), and optional convex radius.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsConvexHullShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;

    // GUCEF_STRUCT_JUSTIFIED: trivial POD plane equation (unit normal + signed offset) matching CTPlane layout for all numeric kinds
    struct SFacePlane
    {
        TVector3 normal;
        T offset;

        SFacePlane( void ) : normal(), offset( MATH::CTNumericTraits< T >::Zero() ) {}
        SFacePlane( const TVector3& n, const T& d ) : normal( n ), offset( d ) {}
    };

    CTPhysicsConvexHullShape( void );
    CTPhysicsConvexHullShape( const GUCEF::vector< TPoint3 >& vertices,
                              const GUCEF::vector< UInt32 >& faceIndices,
                              const GUCEF::vector< UInt32 >& faceSizes,
                              const T& convexRadius = MATH::CTNumericTraits< T >::Zero() );
    CTPhysicsConvexHullShape( const CTPhysicsConvexHullShape& src );
    virtual ~CTPhysicsConvexHullShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsConvexHullShape& operator=( const CTPhysicsConvexHullShape& src );

    bool SetGeometry( const GUCEF::vector< TPoint3 >& vertices,
                      const GUCEF::vector< UInt32 >& faceIndices,
                      const GUCEF::vector< UInt32 >& faceSizes,
                      const T& convexRadius = MATH::CTNumericTraits< T >::Zero() );

    const GUCEF::vector< TPoint3 >& GetVertices( void ) const { return m_vertices; }
    const GUCEF::vector< UInt32 >& GetFaceIndices( void ) const { return m_faceIndices; }
    const GUCEF::vector< UInt32 >& GetFaceSizes( void ) const { return m_faceSizes; }
    const GUCEF::vector< UInt32 >& GetFaceStarts( void ) const { return m_faceStarts; }
    const GUCEF::vector< SFacePlane >& GetFacePlanes( void ) const { return m_facePlanes; }

    UInt32 GetVertexCount( void ) const { return static_cast< UInt32 >( m_vertices.size() ); }
    UInt32 GetFaceCount( void ) const { return static_cast< UInt32 >( m_faceSizes.size() ); }

    /** Recomputes face starts, outward face planes, bounds, and unit-density mass properties */
    void RecomputeDerived( void );

    virtual bool IsConvex( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::vector< TPoint3 > m_vertices;
    GUCEF::vector< UInt32 > m_faceIndices;
    GUCEF::vector< UInt32 > m_faceSizes;
    GUCEF::vector< UInt32 > m_faceStarts;
    GUCEF::vector< SFacePlane > m_facePlanes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConvexHullShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConvexHullShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsConvexHullShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H ? */

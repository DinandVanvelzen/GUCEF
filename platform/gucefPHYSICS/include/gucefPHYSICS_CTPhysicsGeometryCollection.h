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

#ifndef GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H
#define GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: opaque per-face metadata for downstream renderers
struct SPhysicsFractureFaceMeta
{
    UInt32 m_materialId;
    bool m_isInternal;
    UInt64 m_userMetaTag;

    SPhysicsFractureFaceMeta( void )
        : m_materialId( 0U )
        , m_isInternal( false )
        , m_userMetaTag( 0ULL )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: immutable rest fragment record in a geometry collection
template < typename T >
struct SPhysicsFractureChunk
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef typename CTPhysicsShape< T >::TPhysicsShapePtr TPhysicsShapePtr;

    UInt32 m_chunkIndex;
    Int32 m_parentIndex;
    GUCEF::vector< UInt32 > m_childIndices;
    bool m_isLeaf;
    TPhysicsShapePtr m_shape;
    TTransform3 m_restLocalTransform;
    CTMassProperties< T > m_restMassProperties;
    T m_volume;
    GUCEF::vector< SPhysicsFractureFaceMeta > m_faceMeta;

    SPhysicsFractureChunk( void )
        : m_chunkIndex( 0U )
        , m_parentIndex( -1 )
        , m_childIndices()
        , m_isLeaf( true )
        , m_shape()
        , m_restLocalTransform( TTransform3::Identity() )
        , m_restMassProperties()
        , m_volume( TMathTraits::Zero() )
        , m_faceMeta()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Immutable rest asset storing hierarchical fracture chunks, convex shapes,
 *  mass properties, and opaque face metadata (design §24.1).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsGeometryCollection
{
    public:

    typedef T TValue;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef SPhysicsFractureChunk< T > TChunk;

    CTPhysicsGeometryCollection( void );
    ~CTPhysicsGeometryCollection();

    void Clear( void );

    void SetDensity( const T& density );
    const T& GetDensity( void ) const { return m_density; }

    UInt32 AddChunk( const TChunk& chunk );
    bool SetParentChild( UInt32 parentIdx, UInt32 childIdx );

    UInt32 GetChunkCount( void ) const { return static_cast< UInt32 >( m_chunks.size() ); }
    const TChunk& GetChunk( UInt32 idx ) const;

    void CollectLeafChunkIndices( GUCEF::vector< UInt32 >& outLeaves ) const;
    T ComputeTotalRestVolume( void ) const;
    T ComputeTotalRestMass( void ) const;
    UInt64 ComputeHash( void ) const;

    private:

    T m_density;
    GUCEF::vector< TChunk > m_chunks;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsGeometryCollection< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsGeometryCollection< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsGeometryCollection< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H ? */

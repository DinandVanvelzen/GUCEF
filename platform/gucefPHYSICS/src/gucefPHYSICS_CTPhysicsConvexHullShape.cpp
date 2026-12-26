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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsConvexHullShape.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConvexHullShape< T >::CTPhysicsConvexHullShape( void )
    : TBase( PHYSICSSHAPE_CONVEX_HULL )
    , m_vertices()
    , m_faceIndices()
    , m_faceSizes()
    , m_faceStarts()
    , m_facePlanes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConvexHullShape< T >::CTPhysicsConvexHullShape( const GUCEF::vector< TPoint3 >& vertices,
                                                         const GUCEF::vector< UInt32 >& faceIndices,
                                                         const GUCEF::vector< UInt32 >& faceSizes,
                                                         const T& convexRadius )
    : TBase( PHYSICSSHAPE_CONVEX_HULL )
    , m_vertices()
    , m_faceIndices()
    , m_faceSizes()
    , m_faceStarts()
    , m_facePlanes()
{GUCEF_TRACE;

    SetGeometry( vertices, faceIndices, faceSizes, convexRadius );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConvexHullShape< T >::CTPhysicsConvexHullShape( const CTPhysicsConvexHullShape& src )
    : TBase( src )
    , m_vertices( src.m_vertices )
    , m_faceIndices( src.m_faceIndices )
    , m_faceSizes( src.m_faceSizes )
    , m_faceStarts( src.m_faceStarts )
    , m_facePlanes( src.m_facePlanes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConvexHullShape< T >::~CTPhysicsConvexHullShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConvexHullShape< T >&
CTPhysicsConvexHullShape< T >::operator=( const CTPhysicsConvexHullShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_vertices = src.m_vertices;
        m_faceIndices = src.m_faceIndices;
        m_faceSizes = src.m_faceSizes;
        m_faceStarts = src.m_faceStarts;
        m_facePlanes = src.m_facePlanes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsConvexHullShape< T >::SetGeometry( const GUCEF::vector< TPoint3 >& vertices,
                                            const GUCEF::vector< UInt32 >& faceIndices,
                                            const GUCEF::vector< UInt32 >& faceSizes,
                                            const T& convexRadius )
{GUCEF_TRACE;

    const UInt32 vCount = static_cast< UInt32 >( vertices.size() );
    UInt32 expectedIndices = 0;
    for ( size_t f = 0; f < faceSizes.size(); ++f )
    {
        if ( faceSizes[ f ] < 3 )
            return false;
        expectedIndices += faceSizes[ f ];
    }
    if ( expectedIndices != static_cast< UInt32 >( faceIndices.size() ) )
        return false;
    for ( size_t i = 0; i < faceIndices.size(); ++i )
    {
        if ( faceIndices[ i ] >= vCount )
            return false;
    }

    m_vertices = vertices;
    m_faceIndices = faceIndices;
    m_faceSizes = faceSizes;
    TBase::SetConvexRadius( convexRadius > TBase::TMathTraits::Zero() ? convexRadius : TBase::TMathTraits::Zero() );
    RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsConvexHullShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    const UInt32 fCount = static_cast< UInt32 >( m_faceSizes.size() );
    m_faceStarts.clear();
    m_facePlanes.clear();
    m_faceStarts.reserve( fCount + 1 );
    m_facePlanes.reserve( fCount );

    UInt32 cursor = 0;
    m_faceStarts.push_back( 0 );
    for ( UInt32 f = 0; f < fCount; ++f )
    {
        const UInt32 size = m_faceSizes[ f ];
        cursor += size;
        m_faceStarts.push_back( cursor );
    }

    /* Newell face planes computed in Float64 for cross-kind precision */
    typedef CTPhysicsKindTraits< T > TTraits;
    for ( UInt32 f = 0; f < fCount; ++f )
    {
        const UInt32 first = m_faceStarts[ f ];
        const UInt32 size = m_faceSizes[ f ];
        if ( size < 3 || m_vertices.empty() )
        {
            m_facePlanes.push_back( SFacePlane() );
            continue;
        }
        const TPoint3& p0 = m_vertices[ m_faceIndices[ first ] ];
        const MATH::CTPoint3D< Float64 > o64( TTraits::ToFloat64( p0.x ), TTraits::ToFloat64( p0.y ), TTraits::ToFloat64( p0.z ) );
        MATH::CTVector3D< Float64 > normal64;
        MATH::CTVector3D< Float64 > sum64;
        for ( UInt32 k = 0; k < size; ++k )
        {
            const TPoint3& pk = m_vertices[ m_faceIndices[ first + k ] ];
            const TPoint3& pq = m_vertices[ m_faceIndices[ first + ( ( k + 1 ) % size ) ] ];
            const MATH::CTVector3D< Float64 > vp( TTraits::ToFloat64( pk.x ) - o64.x,
                                                  TTraits::ToFloat64( pk.y ) - o64.y,
                                                  TTraits::ToFloat64( pk.z ) - o64.z );
            const MATH::CTVector3D< Float64 > vq( TTraits::ToFloat64( pq.x ) - o64.x,
                                                  TTraits::ToFloat64( pq.y ) - o64.y,
                                                  TTraits::ToFloat64( pq.z ) - o64.z );
            normal64 = normal64 + vp.Cross( vq );
            sum64 = sum64 + vp;
        }

        MATH::CTVector3D< Float64 > unit64( 0.0, 1.0, 0.0 );
        const Float64 len = normal64.GetLength();
        if ( len > 0.0 )
            unit64 = normal64 / len;

        const Float64 invSize = 1.0 / static_cast< Float64 >( size );
        const MATH::CTVector3D< Float64 > centre64( o64.x + sum64.x * invSize,
                                                    o64.y + sum64.y * invSize,
                                                    o64.z + sum64.z * invSize );
        const Float64 offset64 = unit64.Dot( centre64 );

        const TVector3 nT( TTraits::FromFloat64( unit64.x ),
                           TTraits::FromFloat64( unit64.y ),
                           TTraits::FromFloat64( unit64.z ) );
        m_facePlanes.push_back( SFacePlane( nT, TTraits::FromFloat64( offset64 ) ) );
    }

    if ( !m_vertices.empty() )
    {
        TAabb3 bounds = TAabb3::FromPoints( &m_vertices[ 0 ], static_cast< UInt32 >( m_vertices.size() ) );
        if ( TBase::GetConvexRadius() > TBase::TMathTraits::Zero() )
            bounds = bounds.Expanded( TBase::GetConvexRadius() );
        TBase::SetLocalBounds( bounds );
    }
    else
    {
        TBase::SetLocalBounds( TAabb3() );
    }

    bool degenerate = false;
    TBase::SetUnitMassProperties( CMassPropertiesFunctions::ComputePolyhedron< T >(
        m_vertices.empty() ? GUCEF_NULL : &m_vertices[ 0 ],
        static_cast< UInt32 >( m_vertices.size() ),
        m_faceIndices.empty() ? GUCEF_NULL : &m_faceIndices[ 0 ],
        m_faceSizes.empty() ? GUCEF_NULL : &m_faceSizes[ 0 ],
        fCount,
        TBase::TMathTraits::One(),
        &degenerate ) );

    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( degenerate )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsConvexHullShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsConvexHullShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsConvexHullShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsConvexHullShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsConvexHullShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                          const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    CORE::CDataNode* vertsNode = domRootNode.FindOrAddChild( "vertices", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == vertsNode )
        return false;
    vertsNode->SetName( "vertices" );
    for ( size_t i = 0; i < m_vertices.size(); ++i )
    {
        CORE::CDataNode* ptNode = vertsNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == ptNode || !m_vertices[ i ].Serialize( *ptNode, settings ) )
            return false;
    }

    CORE::CDataNode* facesNode = domRootNode.FindOrAddChild( "faces", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == facesNode )
        return false;
    facesNode->SetName( "faces" );
    for ( size_t f = 0; f < m_faceSizes.size(); ++f )
    {
        CORE::CDataNode* faceNode = facesNode->AddChild( "face", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == faceNode )
            return false;
        CORE::CString idxText;
        const UInt32 start = m_faceStarts[ f ];
        const UInt32 size = m_faceSizes[ f ];
        for ( UInt32 k = 0; k < size; ++k )
        {
            if ( k > 0 )
                idxText += ",";
            idxText += CORE::UInt32ToString( m_faceIndices[ start + k ] );
        }
        if ( !faceNode->SetAttribute( CORE::CString( "indices" ), idxText ) )
            return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsConvexHullShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* vertsNode = domRootNode.FindChild( "vertices" );
    if ( GUCEF_NULL == vertsNode )
        return false;

    GUCEF::vector< TPoint3 > parsedVerts;
    CORE::CDataNode::const_iterator it = vertsNode->ConstBegin();
    while ( it != vertsNode->ConstEnd() )
    {
        TPoint3 pt;
        if ( !pt.Deserialize( *( *it ), settings ) )
            return false;
        parsedVerts.push_back( pt );
        ++it;
    }

    GUCEF::vector< UInt32 > parsedIndices;
    GUCEF::vector< UInt32 > parsedSizes;
    const CORE::CDataNode* facesNode = domRootNode.FindChild( "faces" );
    if ( GUCEF_NULL != facesNode )
    {
        CORE::CDataNode::const_iterator fit = facesNode->ConstBegin();
        while ( fit != facesNode->ConstEnd() )
        {
            const CORE::CDataNode::TKeyValuePair* attr = ( *fit )->GetAttribute( "indices" );
            if ( GUCEF_NULL == attr )
                return false;
            const CORE::CString::StringVector parts = attr->second.AsString().ParseElements( ',', false );
            if ( parts.size() < 3 )
                return false;
            for ( size_t k = 0; k < parts.size(); ++k )
            {
                const UInt32 idx = CORE::StringToUInt32( parts[ k ], GUCEF_UINT32MAX );
                if ( idx >= parsedVerts.size() )
                    return false;
                parsedIndices.push_back( idx );
            }
            parsedSizes.push_back( static_cast< UInt32 >( parts.size() ) );
            ++fit;
        }
    }

    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;

    m_vertices.swap( parsedVerts );
    m_faceIndices.swap( parsedIndices );
    m_faceSizes.swap( parsedSizes );

    if ( !TBase::IsCookedDataCurrent() )
    {
        RecomputeDerived();
    }
    else
    {
        /* Rebuild cached face starts and planes from validated vertices/faces */
        const UInt32 savedVersion = TBase::GetCookedFormatVersion();
        const UInt32 savedFlags = TBase::GetFlags();
        const TAabb3 savedBounds = TBase::GetLocalBounds();
        const typename TBase::TMassProps savedMass = TBase::GetUnitMassProperties();
        RecomputeDerived();
        TBase::SetCookedFormatVersion( savedVersion );
        TBase::SetFlags( savedFlags );
        TBase::SetLocalBounds( savedBounds );
        TBase::SetUnitMassProperties( savedMass );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConvexHullShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConvexHullShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConvexHullShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

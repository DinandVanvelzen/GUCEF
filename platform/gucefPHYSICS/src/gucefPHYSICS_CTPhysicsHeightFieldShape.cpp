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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsHeightFieldShape.h"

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
CTPhysicsHeightFieldShape< T >::CTPhysicsHeightFieldShape( void )
    : TBase( PHYSICSSHAPE_HEIGHTFIELD )
    , m_heights()
    , m_width( 0 )
    , m_depth( 0 )
    , m_origin()
    , m_cellSizeX( TBase::TMathTraits::One() )
    , m_cellSizeZ( TBase::TMathTraits::One() )
    , m_minHeight( TBase::TMathTraits::Zero() )
    , m_maxHeight( TBase::TMathTraits::Zero() )
    , m_activeEdgeFlags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsHeightFieldShape< T >::CTPhysicsHeightFieldShape( const GUCEF::vector< T >& heights,
                                                           UInt32 width,
                                                           UInt32 depth,
                                                           const TPoint3& origin,
                                                           const T& cellSizeX,
                                                           const T& cellSizeZ )
    : TBase( PHYSICSSHAPE_HEIGHTFIELD )
    , m_heights()
    , m_width( 0 )
    , m_depth( 0 )
    , m_origin()
    , m_cellSizeX( TBase::TMathTraits::One() )
    , m_cellSizeZ( TBase::TMathTraits::One() )
    , m_minHeight( TBase::TMathTraits::Zero() )
    , m_maxHeight( TBase::TMathTraits::Zero() )
    , m_activeEdgeFlags()
{GUCEF_TRACE;

    SetHeightData( heights, width, depth, origin, cellSizeX, cellSizeZ );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsHeightFieldShape< T >::CTPhysicsHeightFieldShape( const CTPhysicsHeightFieldShape& src )
    : TBase( src )
    , m_heights( src.m_heights )
    , m_width( src.m_width )
    , m_depth( src.m_depth )
    , m_origin( src.m_origin )
    , m_cellSizeX( src.m_cellSizeX )
    , m_cellSizeZ( src.m_cellSizeZ )
    , m_minHeight( src.m_minHeight )
    , m_maxHeight( src.m_maxHeight )
    , m_activeEdgeFlags( src.m_activeEdgeFlags )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsHeightFieldShape< T >::~CTPhysicsHeightFieldShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsHeightFieldShape< T >&
CTPhysicsHeightFieldShape< T >::operator=( const CTPhysicsHeightFieldShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_heights = src.m_heights;
        m_width = src.m_width;
        m_depth = src.m_depth;
        m_origin = src.m_origin;
        m_cellSizeX = src.m_cellSizeX;
        m_cellSizeZ = src.m_cellSizeZ;
        m_minHeight = src.m_minHeight;
        m_maxHeight = src.m_maxHeight;
        m_activeEdgeFlags = src.m_activeEdgeFlags;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsHeightFieldShape< T >::SetHeightData( const GUCEF::vector< T >& heights,
                                               UInt32 width,
                                               UInt32 depth,
                                               const TPoint3& origin,
                                               const T& cellSizeX,
                                               const T& cellSizeZ )
{GUCEF_TRACE;

    const T zero = TBase::TMathTraits::Zero();
    if ( width < 2 || depth < 2 || heights.size() != static_cast< size_t >( width ) * depth )
        return false;
    if ( !( cellSizeX > zero ) || !( cellSizeZ > zero ) )
        return false;

    m_heights = heights;
    m_width = width;
    m_depth = depth;
    m_origin = origin;
    m_cellSizeX = cellSizeX;
    m_cellSizeZ = cellSizeZ;
    RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTPhysicsHeightFieldShape< T >::GetTriangleCount( void ) const
{
    if ( m_width < 2 || m_depth < 2 )
        return 0;
    return 2 * ( m_width - 1 ) * ( m_depth - 1 );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt8
CTPhysicsHeightFieldShape< T >::GetTriangleActiveEdgeFlags( UInt32 triangleIndex ) const
{
    if ( triangleIndex >= m_activeEdgeFlags.size() )
        return 0;
    return m_activeEdgeFlags[ triangleIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsHeightFieldShape< T >::IsEdgeActive( UInt32 triangleIndex, UInt32 edgeIndex ) const
{
    if ( triangleIndex >= m_activeEdgeFlags.size() || edgeIndex >= 3 )
        return false;
    return 0 != ( m_activeEdgeFlags[ triangleIndex ] & static_cast< UInt8 >( 1u << edgeIndex ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
MATH::CTPoint3D< Float64 >
CTPhysicsHeightFieldShape< T >::ComputeVertexFloat64( UInt32 i, UInt32 j ) const
{
    typedef CTPhysicsKindTraits< T > TTraits;
    const Float64 h = TTraits::ToFloat64( m_heights[ static_cast< size_t >( j ) * m_width + i ] );
    return MATH::CTPoint3D< Float64 >(
        TTraits::ToFloat64( m_origin.x ) + static_cast< Float64 >( i ) * TTraits::ToFloat64( m_cellSizeX ),
        TTraits::ToFloat64( m_origin.y ) + h,
        TTraits::ToFloat64( m_origin.z ) + static_cast< Float64 >( j ) * TTraits::ToFloat64( m_cellSizeZ ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
MATH::CTVector3D< Float64 >
CTPhysicsHeightFieldShape< T >::ComputeCellTriangleNormalFloat64( UInt32 i, UInt32 j, UInt32 triInCell ) const
{
    const MATH::CTPoint3D< Float64 > v00 = ComputeVertexFloat64( i, j );
    const MATH::CTPoint3D< Float64 > v01 = ComputeVertexFloat64( i, j + 1 );
    const MATH::CTPoint3D< Float64 > v10 = ComputeVertexFloat64( i + 1, j );
    const MATH::CTPoint3D< Float64 > v11 = ComputeVertexFloat64( i + 1, j + 1 );

    MATH::CTVector3D< Float64 > cr;
    if ( 0 == triInCell )
        cr = ( v01 - v00 ).Cross( v11 - v00 );
    else
        cr = ( v11 - v00 ).Cross( v10 - v00 );

    const Float64 len = cr.GetLength();
    if ( len > 0.0 )
        return cr / len;
    return MATH::CTVector3D< Float64 >( 0.0, 1.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsHeightFieldShape< T >::IsInteriorEdgeActiveFloat64( const MATH::CTVector3D< Float64 >& nA,
                                                             const MATH::CTVector3D< Float64 >& nB,
                                                             const MATH::CTPoint3D< Float64 >& edgePoint,
                                                             const MATH::CTPoint3D< Float64 >& oppositeB )
{
    const Float64 coplanarCos = 0.999;
    const Float64 concaveTol = 1e-6;
    if ( nA.Dot( nB ) >= coplanarCos )
        return false;
    return ( oppositeB - edgePoint ).Dot( nA ) < -concaveTol;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsHeightFieldShape< T >::ComputeActiveEdgeFlags( void )
{GUCEF_TRACE;

    const UInt32 triCount = GetTriangleCount();
    m_activeEdgeFlags.assign( triCount, 0 );
    if ( 0 == triCount )
        return;

    const UInt32 cellsX = m_width - 1;
    const UInt32 cellsZ = m_depth - 1;

    for ( UInt32 j = 0; j < cellsZ; ++j )
    {
        for ( UInt32 i = 0; i < cellsX; ++i )
        {
            const UInt32 cellIdx = j * cellsX + i;
            const UInt32 t0Idx = 2 * cellIdx;
            const UInt32 t1Idx = t0Idx + 1;

            const MATH::CTPoint3D< Float64 > v00 = ComputeVertexFloat64( i, j );
            const MATH::CTPoint3D< Float64 > v01 = ComputeVertexFloat64( i, j + 1 );
            const MATH::CTPoint3D< Float64 > v10 = ComputeVertexFloat64( i + 1, j );
            const MATH::CTPoint3D< Float64 > v11 = ComputeVertexFloat64( i + 1, j + 1 );

            const MATH::CTVector3D< Float64 > n0 = ComputeCellTriangleNormalFloat64( i, j, 0 );
            const MATH::CTVector3D< Float64 > n1 = ComputeCellTriangleNormalFloat64( i, j, 1 );

            UInt8 flags0 = 0;
            UInt8 flags1 = 0;

            /* Shared cell diagonal (v00 <-> v11): edge 2 of t0, edge 0 of t1 */
            if ( IsInteriorEdgeActiveFloat64( n0, n1, v00, v10 ) )
            {
                flags0 |= EDGEFLAG_20;
                flags1 |= EDGEFLAG_01;
            }

            /* Left border (v00 -> v01): edge 0 of t0, touches tri 1 of cell (i-1, j) */
            if ( 0 == i )
                flags0 |= EDGEFLAG_01;
            else if ( IsInteriorEdgeActiveFloat64( n0, ComputeCellTriangleNormalFloat64( i - 1, j, 1 ), v00, ComputeVertexFloat64( i - 1, j ) ) )
                flags0 |= EDGEFLAG_01;

            /* Bottom border (v01 -> v11): edge 1 of t0, touches tri 1 of cell (i, j+1) */
            if ( j + 1 >= cellsZ )
                flags0 |= EDGEFLAG_12;
            else if ( IsInteriorEdgeActiveFloat64( n0, ComputeCellTriangleNormalFloat64( i, j + 1, 1 ), v01, ComputeVertexFloat64( i + 1, j + 2 ) ) )
                flags0 |= EDGEFLAG_12;

            /* Right border (v11 -> v10): edge 1 of t1, touches tri 0 of cell (i+1, j) */
            if ( i + 1 >= cellsX )
                flags1 |= EDGEFLAG_12;
            else if ( IsInteriorEdgeActiveFloat64( n1, ComputeCellTriangleNormalFloat64( i + 1, j, 0 ), v10, ComputeVertexFloat64( i + 2, j + 1 ) ) )
                flags1 |= EDGEFLAG_12;

            /* Top border (v10 -> v00): edge 2 of t1, touches tri 0 of cell (i, j-1) */
            if ( 0 == j )
                flags1 |= EDGEFLAG_20;
            else if ( IsInteriorEdgeActiveFloat64( n1, ComputeCellTriangleNormalFloat64( i, j - 1, 0 ), v00, ComputeVertexFloat64( i, j - 1 ) ) )
                flags1 |= EDGEFLAG_20;

            m_activeEdgeFlags[ t0Idx ] = flags0;
            m_activeEdgeFlags[ t1Idx ] = flags1;
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsHeightFieldShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    if ( m_width < 2 || m_depth < 2 || m_heights.size() != static_cast< size_t >( m_width ) * m_depth )
    {
        m_minHeight = TBase::TMathTraits::Zero();
        m_maxHeight = TBase::TMathTraits::Zero();
        m_activeEdgeFlags.clear();
        TBase::SetLocalBounds( TAabb3() );
        typename TBase::TMassProps fallback;
        fallback.SetUnitSphereFallback();
        TBase::SetUnitMassProperties( fallback );
        TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
        TBase::SetFlags( PHYSICSSHAPEFLAG_HAS_COOKED_DATA | PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTPhysicsHeightFieldShape: Degenerate heightfield dimensions" );
        return;
    }

    m_minHeight = m_heights[ 0 ];
    m_maxHeight = m_heights[ 0 ];
    for ( size_t i = 1; i < m_heights.size(); ++i )
    {
        if ( m_heights[ i ] < m_minHeight )
            m_minHeight = m_heights[ i ];
        if ( m_heights[ i ] > m_maxHeight )
            m_maxHeight = m_heights[ i ];
    }

    const T maxX = m_origin.x + m_cellSizeX * TBase::TMathTraits::FromInt32( static_cast< Int32 >( m_width - 1 ) );
    const T maxZ = m_origin.z + m_cellSizeZ * TBase::TMathTraits::FromInt32( static_cast< Int32 >( m_depth - 1 ) );
    TBase::SetLocalBounds( TAabb3( TPoint3( m_origin.x, m_origin.y + m_minHeight, m_origin.z ),
                                   TPoint3( maxX, m_origin.y + m_maxHeight, maxZ ) ) );

    ComputeActiveEdgeFlags();

    typename TBase::TMassProps fallback;
    fallback.SetUnitSphereFallback();
    TBase::SetUnitMassProperties( fallback );
    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    TBase::SetFlags( PHYSICSSHAPEFLAG_HAS_COOKED_DATA | PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsHeightFieldShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsHeightFieldShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsHeightFieldShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsHeightFieldShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsHeightFieldShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    if ( !domRootNode.SetAttribute( CORE::CString( "width" ), m_width ) ||
         !domRootNode.SetAttribute( CORE::CString( "depth" ), m_depth ) ||
         !TBase::WriteScalar( domRootNode, "cellSizeX", m_cellSizeX ) ||
         !TBase::WriteScalar( domRootNode, "cellSizeZ", m_cellSizeZ ) )
    {
        return false;
    }

    CORE::CDataNode* originNode = domRootNode.FindOrAddChild( "origin", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == originNode )
        return false;
    originNode->SetName( "origin" );
    if ( !m_origin.Serialize( *originNode, settings ) )
        return false;

    CORE::CString hText;
    for ( size_t i = 0; i < m_heights.size(); ++i )
    {
        if ( i > 0 )
            hText += ",";
        hText += TBase::TMathTraits::ToString( m_heights[ i ] );
    }
    if ( !domRootNode.SetAttribute( CORE::CString( "heights" ), hText ) )
        return false;

    CORE::CString edgeText;
    for ( size_t i = 0; i < m_activeEdgeFlags.size(); ++i )
    {
        if ( i > 0 )
            edgeText += ",";
        edgeText += CORE::UInt32ToString( static_cast< UInt32 >( m_activeEdgeFlags[ i ] ) );
    }
    return domRootNode.SetAttribute( CORE::CString( "activeEdgeFlags" ), edgeText );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsHeightFieldShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    UInt32 parsedWidth = 0;
    UInt32 parsedDepth = 0;
    T parsedCellX = TBase::TMathTraits::One();
    T parsedCellZ = TBase::TMathTraits::One();
    if ( !TBase::ReadUInt32( domRootNode, "width", parsedWidth ) ||
         !TBase::ReadUInt32( domRootNode, "depth", parsedDepth ) ||
         !TBase::ReadScalar( domRootNode, "cellSizeX", parsedCellX ) ||
         !TBase::ReadScalar( domRootNode, "cellSizeZ", parsedCellZ ) )
    {
        return false;
    }

    const CORE::CDataNode* originNode = domRootNode.FindChild( "origin" );
    const CORE::CDataNode::TKeyValuePair* hAttr = domRootNode.GetAttribute( "heights" );
    if ( GUCEF_NULL == originNode || GUCEF_NULL == hAttr )
        return false;

    TPoint3 parsedOrigin;
    if ( !parsedOrigin.Deserialize( *originNode, settings ) )
        return false;

    GUCEF::vector< T > parsedHeights;
    const CORE::CString hStr = hAttr->second.AsString();
    if ( !hStr.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector parts = hStr.ParseElements( ',', false );
        parsedHeights.reserve( parts.size() );
        for ( size_t i = 0; i < parts.size(); ++i )
        {
            T hVal = TBase::TMathTraits::Zero();
            if ( !TBase::TMathTraits::FromString( parts[ i ], hVal ) )
                return false;
            parsedHeights.push_back( hVal );
        }
    }
    if ( parsedHeights.size() != static_cast< size_t >( parsedWidth ) * parsedDepth )
        return false;

    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;

    m_width = parsedWidth;
    m_depth = parsedDepth;
    m_origin = parsedOrigin;
    m_cellSizeX = parsedCellX;
    m_cellSizeZ = parsedCellZ;
    m_heights.swap( parsedHeights );

    if ( !TBase::IsCookedDataCurrent() )
    {
        RecomputeDerived();
    }
    else
    {
        const UInt32 savedVersion = TBase::GetCookedFormatVersion();
        const UInt32 savedFlags = TBase::GetFlags();
        const TAabb3 savedBounds = TBase::GetLocalBounds();
        m_minHeight = m_heights.empty() ? TBase::TMathTraits::Zero() : m_heights[ 0 ];
        m_maxHeight = m_minHeight;
        for ( size_t i = 1; i < m_heights.size(); ++i )
        {
            if ( m_heights[ i ] < m_minHeight )
                m_minHeight = m_heights[ i ];
            if ( m_heights[ i ] > m_maxHeight )
                m_maxHeight = m_heights[ i ];
        }
        const CORE::CDataNode::TKeyValuePair* edgeAttr = domRootNode.GetAttribute( "activeEdgeFlags" );
        const UInt32 triCount = GetTriangleCount();
        bool loadedEdges = false;
        if ( GUCEF_NULL != edgeAttr && 0 != ( savedFlags & PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED ) )
        {
            const CORE::CString edgeStr = edgeAttr->second.AsString();
            if ( 0 == triCount && edgeStr.IsNULLOrEmpty() )
            {
                m_activeEdgeFlags.clear();
                loadedEdges = true;
            }
            else if ( !edgeStr.IsNULLOrEmpty() )
            {
                const CORE::CString::StringVector eParts = edgeStr.ParseElements( ',', false );
                if ( eParts.size() == triCount )
                {
                    m_activeEdgeFlags.resize( triCount );
                    for ( size_t i = 0; i < triCount; ++i )
                        m_activeEdgeFlags[ i ] = static_cast< UInt8 >( CORE::StringToUInt32( eParts[ i ], EDGEFLAG_ALL ) & EDGEFLAG_ALL );
                    loadedEdges = true;
                }
            }
        }
        if ( !loadedEdges )
            ComputeActiveEdgeFlags();

        TBase::SetCookedFormatVersion( savedVersion );
        TBase::SetFlags( savedFlags | PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED );
        TBase::SetLocalBounds( savedBounds );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

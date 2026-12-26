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

#include "gucefPHYSICS_CTPhysicsDebugDraw.h"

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

template < typename T, typename TPosition >
CTPhysicsDebugDraw< T, TPosition >::CTPhysicsDebugDraw( void )
    : m_lines()
    , m_points()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsDebugDraw< T, TPosition >::CTPhysicsDebugDraw( const CTPhysicsDebugDraw& src )
    : m_lines( src.m_lines )
    , m_points( src.m_points )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsDebugDraw< T, TPosition >::~CTPhysicsDebugDraw()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsDebugDraw< T, TPosition >&
CTPhysicsDebugDraw< T, TPosition >::operator=( const CTPhysicsDebugDraw& src )
{
    if ( this != &src )
    {
        m_lines = src.m_lines;
        m_points = src.m_points;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsDebugDraw< T, TPosition >::Clear( void )
{
    m_lines.clear();
    m_points.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsDebugDraw< T, TPosition >::Reserve( UInt32 lineCapacity, UInt32 pointCapacity )
{
    m_lines.reserve( lineCapacity );
    m_points.reserve( pointCapacity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsDebugDraw< T, TPosition >::AddLine( const TPosPoint3& start, const TPosPoint3& end, UInt32 colorRgba )
{
    m_lines.push_back( TLine( start, end, colorRgba ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsDebugDraw< T, TPosition >::AddPoint( const TPosPoint3& position, UInt32 colorRgba )
{
    m_points.push_back( TPoint( position, colorRgba ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsDebugDraw< T, TPosition >::AddAabb( const TPosAabb3& aabb, UInt32 colorRgba )
{
    const TPosPoint3& mn = aabb.min;
    const TPosPoint3& mx = aabb.max;

    const TPosPoint3 c000( mn.x, mn.y, mn.z );
    const TPosPoint3 c100( mx.x, mn.y, mn.z );
    const TPosPoint3 c010( mn.x, mx.y, mn.z );
    const TPosPoint3 c110( mx.x, mx.y, mn.z );
    const TPosPoint3 c001( mn.x, mn.y, mx.z );
    const TPosPoint3 c101( mx.x, mn.y, mx.z );
    const TPosPoint3 c011( mn.x, mx.y, mx.z );
    const TPosPoint3 c111( mx.x, mx.y, mx.z );

    /* Bottom face */
    AddLine( c000, c100, colorRgba );
    AddLine( c100, c101, colorRgba );
    AddLine( c101, c001, colorRgba );
    AddLine( c001, c000, colorRgba );

    /* Top face */
    AddLine( c010, c110, colorRgba );
    AddLine( c110, c111, colorRgba );
    AddLine( c111, c011, colorRgba );
    AddLine( c011, c010, colorRgba );

    /* Vertical edges */
    AddLine( c000, c010, colorRgba );
    AddLine( c100, c110, colorRgba );
    AddLine( c101, c111, colorRgba );
    AddLine( c001, c011, colorRgba );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

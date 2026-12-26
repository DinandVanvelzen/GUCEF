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

#ifndef GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H
#define GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_ETYPES_H
#include "gucefPHYSICS_ETypes.h"
#define GUCEF_PHYSICS_ETYPES_H
#endif /* GUCEF_PHYSICS_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ENUMERATIONS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Bit flags selecting which physics simulation elements are emitted into CTPhysicsDebugDraw (design §4.10, §11.1) */
enum EPhysicsDebugDrawFlags
{
    PHYSICSDEBUGDRAW_NONE           = 0      ,
    PHYSICSDEBUGDRAW_SHAPES         = 1 << 0 ,
    PHYSICSDEBUGDRAW_BOUNDS         = 1 << 1 ,
    PHYSICSDEBUGDRAW_CONTACTS       = 1 << 2 ,
    PHYSICSDEBUGDRAW_CONTACT_FORCES = 1 << 3 ,
    PHYSICSDEBUGDRAW_JOINTS         = 1 << 4 ,
    PHYSICSDEBUGDRAW_VELOCITIES     = 1 << 5 ,
    PHYSICSDEBUGDRAW_ALL            = 0x3F
};
typedef enum EPhysicsDebugDrawFlags TPhysicsDebugDrawFlags;

/*-------------------------------------------------------------------------//
//                                                                         //
//      PRIMITIVE TYPES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Single wireframe line primitive emitted by CTPhysicsWorld::GetDebugDraw */
template < typename TPosition >
// GUCEF_STRUCT_JUSTIFIED: plain debug-draw line segment POD
struct SPhysicsDebugLine
{
    MATH::CTPoint3D< TPosition > start;
    MATH::CTPoint3D< TPosition > end;
    UInt32 colorRgba;

    SPhysicsDebugLine( void )
        : start()
        , end()
        , colorRgba( 0xFFFFFFFFU )
    {
    }

    SPhysicsDebugLine( const MATH::CTPoint3D< TPosition >& s,
                       const MATH::CTPoint3D< TPosition >& e,
                       UInt32 color )
        : start( s )
        , end( e )
        , colorRgba( color )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Single point primitive emitted by CTPhysicsWorld::GetDebugDraw */
template < typename TPosition >
// GUCEF_STRUCT_JUSTIFIED: plain debug-draw point POD
struct SPhysicsDebugPoint
{
    MATH::CTPoint3D< TPosition > position;
    UInt32 colorRgba;

    SPhysicsDebugPoint( void )
        : position()
        , colorRgba( 0xFFFFFFFFU )
    {
    }

    SPhysicsDebugPoint( const MATH::CTPoint3D< TPosition >& p,
                        UInt32 color )
        : position( p )
        , colorRgba( color )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Renderer-agnostic container of wireframe debug lines and points captured from a physics world
 *  (design §4.10, §11.1). Call CTPhysicsWorld::GetDebugDraw( out, flags ) to populate it.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsDebugDraw
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef GEOMETRY::CTAxisAlignedBox3D< TPosition > TPosAabb3;
    typedef SPhysicsDebugLine< TPosition > TLine;
    typedef SPhysicsDebugPoint< TPosition > TPoint;

    CTPhysicsDebugDraw( void );
    CTPhysicsDebugDraw( const CTPhysicsDebugDraw& src );
    ~CTPhysicsDebugDraw();

    CTPhysicsDebugDraw& operator=( const CTPhysicsDebugDraw& src );

    void Clear( void );
    void Reserve( UInt32 lineCapacity, UInt32 pointCapacity );

    void AddLine( const TPosPoint3& start, const TPosPoint3& end, UInt32 colorRgba );
    void AddPoint( const TPosPoint3& position, UInt32 colorRgba );
    void AddAabb( const TPosAabb3& aabb, UInt32 colorRgba );

    UInt32 GetLineCount( void ) const { return static_cast< UInt32 >( m_lines.size() ); }
    UInt32 GetPointCount( void ) const { return static_cast< UInt32 >( m_points.size() ); }

    const GUCEF::vector< TLine >& GetLines( void ) const { return m_lines; }
    const GUCEF::vector< TPoint >& GetPoints( void ) const { return m_points; }

    GUCEF::vector< TLine >& GetLinesMutable( void ) { return m_lines; }
    GUCEF::vector< TPoint >& GetPointsMutable( void ) { return m_points; }

    private:

    GUCEF::vector< TLine > m_lines;
    GUCEF::vector< TPoint > m_points;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsDebugDraw< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSDEBUGDRAW_H ? */

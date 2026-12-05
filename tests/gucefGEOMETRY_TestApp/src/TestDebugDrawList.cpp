/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#include "TestGeometryAllocationCounter.h"
#include "TestDebugDrawList.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::GEOMETRY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CDebugDrawList::TPoint TPoint;
typedef CDebugDrawList::TVector TVector;

/*-------------------------------------------------------------------------*/

/** Fills a list with a fixed frame: 10 segments, 4 triangles, 3 spheres and 2 labels over layers 0, 3 and 31 */
static void
FillFrame( CDebugDrawList& list, const CORE::CString& name )
{
    for ( UInt32 i=0; i<10; ++i )
        list.AddSegment( TPoint( (Float32) i, 0, 0 ), TPoint( (Float32) i, 1, 0 ), 0xFF0000FF, (UInt8) ( i < 6 ? 0 : 3 ), (UInt8) ( 0 == i % 2 ? CDebugDrawList::DRAWFLAG_XRAY : 0 ) );
    for ( UInt32 i=0; i<4; ++i )
        list.AddTriangle( TPoint( 0, 0, (Float32) i ), TPoint( 1, 0, (Float32) i ), TPoint( 0, 1, (Float32) i ), 0x00FF00FF, 3, CDebugDrawList::DRAWFLAG_NONE );
    for ( UInt32 i=0; i<3; ++i )
        list.AddSphere( TPoint( 0, (Float32) i, 0 ), 0.25f, 0x0000FFFF, 31, (UInt8) ( CDebugDrawList::DRAWFLAG_XRAY | CDebugDrawList::DRAWFLAG_SOLID ) );
    list.AddLabel( TPoint( 1, 2, 3 ), name, 0xFFFFFFFF, 0, CDebugDrawList::DRAWFLAG_XRAY );
    list.AddLabel( TPoint( 4, 5, 6 ), "Bone_012 extra", 8, 0xFFFFFFFF, 3, CDebugDrawList::DRAWFLAG_NONE );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDebugDrawListTests( void )
{
    GUCEF_TESTFW_TESTCASE( "DebugDrawList: primitives keep their data; layer mask, per-layer and per-flag counts; label text is copied" )
    try
    {
        CDebugDrawList list;
        ASSERT_TRUE( list.IsEmpty() );
        ASSERT_TRUE( 0 == list.GetLayerMask() );
        FillFrame( list, "Bone_011" );
        ASSERT_FALSE( list.IsEmpty() );
        ASSERT_TRUE( 10 == list.GetSegmentCount() && 4 == list.GetTriangleCount() && 3 == list.GetSphereCount() && 2 == list.GetLabelCount() );
        ASSERT_TRUE( ( ( 1u << 0 ) | ( 1u << 3 ) | ( 1u << 31 ) ) == list.GetLayerMask() );
        ASSERT_TRUE( 6 + 1 == list.GetPrimitiveCount( 0 ) );
        ASSERT_TRUE( 4 + 4 + 1 == list.GetPrimitiveCount( 3 ) );
        ASSERT_TRUE( 3 == list.GetPrimitiveCount( 31 ) );
        ASSERT_TRUE( 0 == list.GetPrimitiveCount( 7 ) );
        ASSERT_TRUE( 5 + 3 + 1 == list.GetPrimitiveCountWithFlags( CDebugDrawList::DRAWFLAG_XRAY ) );
        ASSERT_TRUE( 3 == list.GetPrimitiveCountWithFlags( (UInt8) ( CDebugDrawList::DRAWFLAG_XRAY | CDebugDrawList::DRAWFLAG_SOLID ) ) );
        ASSERT_TRUE( 0 == strcmp( "Bone_011", list.GetLabelText( 0 ) ) && 8 == list.GetLabel( 0 ).textLength );
        ASSERT_TRUE( 0 == strcmp( "Bone_012", list.GetLabelText( 1 ) ) && 8 == list.GetLabel( 1 ).textLength );
        ASSERT_TRUE( 4.0f == list.GetSegment( 4 ).start.x && 1.0f == list.GetSegment( 4 ).end.y && 0xFF0000FF == list.GetSegment( 4 ).colour );
        ASSERT_TRUE( 0.25f == list.GetSphere( 2 ).radius && 31 == list.GetSphere( 2 ).layer );
        ASSERT_TRUE( 0x12345678 == CDebugDrawList::MakeColour( 0x12, 0x34, 0x56, 0x78 ) );

        /* a layer above 31 wraps into 0 .. 31 */
        list.AddSegment( TPoint(), TPoint( 1, 1, 1 ), 0, 37, 0 );
        ASSERT_TRUE( 5 == list.GetSegment( 10 ).layer );

        /* ClearLayer removes that layer only and keeps the order of the rest */
        list.ClearLayer( 3 );
        ASSERT_TRUE( 7 == list.GetSegmentCount() && 0 == list.GetTriangleCount() && 3 == list.GetSphereCount() && 1 == list.GetLabelCount() );
        ASSERT_TRUE( ( ( 1u << 0 ) | ( 1u << 5 ) | ( 1u << 31 ) ) == list.GetLayerMask() );
        bool ordered = true;
        for ( UInt32 i=0; i<6; ++i )
            ordered = ordered && (Float32) i == list.GetSegment( i ).start.x;
        ASSERT_TRUE( ordered );
        ASSERT_TRUE( 0 == strcmp( "Bone_011", list.GetLabelText( 0 ) ) );

        list.Clear();
        ASSERT_TRUE( list.IsEmpty() && 0 == list.GetLayerMask() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DebugDrawList: AddCircle gives a closed ring of segments at the radius, perpendicular to the axis; a zero axis adds nothing" )
    try
    {
        CDebugDrawList list;
        list.AddCircle( TPoint( 1, 2, 3 ), TVector( 0, 0, 2 ), 0.5f, 16, 0xFFFFFFFF, 2, 0 );
        ASSERT_TRUE( 16 == list.GetSegmentCount() );
        bool onCircle = true;
        for ( UInt32 i=0; i<16; ++i )
        {
            const CDebugDrawList::SSegment& s = list.GetSegment( i );
            const TVector r = s.start - TPoint( 1, 2, 3 );
            onCircle = onCircle && fabs( r.GetLength() - 0.5f ) < 1e-5f && fabs( r.z ) < 1e-6f;
            onCircle = onCircle && ( s.end - list.GetSegment( ( i + 1 ) % 16 ).start ).GetLength() < 1e-5f;
        }
        ASSERT_TRUE( onCircle );
        list.AddCircle( TPoint(), TVector(), 1.0f, 16, 0, 0, 0 );
        ASSERT_TRUE( 16 == list.GetSegmentCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DebugDrawList: once reserved, refilling every frame keeps the capacity and does not allocate" )
    GUCEF_TESTFW_SKIP_IF( !GeometryAllocationCounter::IsAvailable(), "no allocation counter with a sanitizer that replaces the allocator" );
    try
    {
        CDebugDrawList list;
        list.Reserve( 64, 16, 8, 4, 256 );
        const UInt32 segments = list.GetSegmentCapacity();
        const UInt32 triangles = list.GetTriangleCapacity();
        const UInt32 spheres = list.GetSphereCapacity();
        const UInt32 labels = list.GetLabelCapacity();
        const UInt32 text = list.GetTextCapacity();
        const CORE::CString name( "Bone_011" );

        GeometryAllocationCounter::StartCounting();
        for ( UInt32 frame=0; frame<50; ++frame )
        {
            list.Clear();
            FillFrame( list, name );
            list.AddCircle( TPoint(), TVector( 0, 1, 0 ), 1.0f, 32, 0, 1, 0 );
            list.ClearLayer( 1 );
        }
        const UInt32 allocations = GeometryAllocationCounter::StopCounting();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DebugDrawList: " << allocations << " allocations over 50 frames" );
        ASSERT_TRUE( 0 == allocations );
        ASSERT_TRUE( segments == list.GetSegmentCapacity() && triangles == list.GetTriangleCapacity() && spheres == list.GetSphereCapacity() );
        ASSERT_TRUE( labels == list.GetLabelCapacity() && text == list.GetTextCapacity() );
        ASSERT_TRUE( 10 == list.GetSegmentCount() && 2 == list.GetLabelCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

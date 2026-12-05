/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

/*
 *  The compiled build of the mesh bounding volume hierarchy: binned SAH, Float32 and
 *  Float64 overloads, the asynchronous build as a task of the task manager, and the exported instantiations of the
 *  mesh and the hierarchy, compiled here without floating-point contraction.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*
 *  The builder: ranges of the triangle order are split by the best of the 15 bin boundaries on each of the three axes
 *  (cost: triangle count times half the surface area on each side), into leaves of at most MaxLeafSize triangles. The
 *  ranges are processed from an explicit stack in depth-first order, so the first child of a node is the next node;
 *  the second child's index is written into its parent when that child is created.
 *
 *  Cost: one pass over a range bins it on all three axes at once; the bins also keep the bounds of their triangles and
 *  of their centroids, so a child gets its bounds and centroid bounds from the bins of its side (min and max are exact,
 *  so the boxes are the same as a pass over the child's triangles would give). A bin is set by its first triangle, so
 *  the bins are not cleared per node, and empty bins are skipped by the sweeps. When every triangle box and centroid is
 *  a proper box (no NaN), the bins grow by plain min and max, which is what Merged does for two proper boxes. The bin
 *  of each triangle on each axis is kept for the partition, which is stable through one scratch array: the build
 *  allocates a fixed number of arrays, not per node. The tree is the same as that of a pass per axis and per child.
 */
template < typename T >
class CTMeshBvhBuilder
{
    public:

    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef CTAxisAlignedBox3D< T > TBox;
    typedef CTMeshBvh< T > TBvh;
    typedef typename TBvh::SNode TNode;

    enum { BinCount = TBvh::BinCount, MaxLeafSize = TBvh::MaxLeafSize };

    static void Build( const CTTriangleMesh< T >& mesh, GUCEF::vector< TNode >& nodes, GUCEF::vector< UInt32 >& primitives, UInt32& depth );

    private:

    struct STask
    {
        UInt32 begin;
        UInt32 end;
        UInt32 parent;          /**< the node whose offset becomes this node's index (NoParent for a first child) */
        UInt32 depth;
        bool hasBounds;         /**< bounds and centroidBounds are known (from the bins of the parent) */
        TBox bounds;
        TBox centroidBounds;
    };

    static const UInt32 NoParent = 0xFFFFFFFF;

    static T HalfArea( const TBox& box )
    {
        if ( box.IsEmpty() )
            return TTraits::Zero();
        const TVector e = box.max - box.min;
        return ( e.x * e.y + e.y * e.z ) + e.z * e.x;
    }

    static UInt32 BinOf( const T& coordinate, const T& low, const T& scale )
    {
        const T position = ( coordinate - low ) * scale;
        if ( !( TTraits::Zero() < position ) )
            return 0;
        /* checked before the conversion: an infinite or huge position (a scale that overflowed) is not cast */
        const Float64 bin = TTraits::ToFloat64( position );
        if ( !( bin < (Float64) BinCount ) )
            return (UInt32) BinCount - 1;
        return (UInt32) bin;
    }
};

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTMeshBvhBuilder< T >::Build( const CTTriangleMesh< T >& mesh, GUCEF::vector< TNode >& nodes, GUCEF::vector< UInt32 >& primitives, UInt32& depth )
{
    const UInt32 count = mesh.GetTriangleCount();
    nodes.clear();
    primitives.resize( count );
    depth = 0;
    if ( 0 == count )
        return;

    GUCEF::vector< TBox > boxes( count );
    GUCEF::vector< TPoint > centroids( count );
    const T third = TTraits::One() / TTraits::FromInt32( 3 );
    STask root;
    root.begin = 0;
    root.end = count;
    root.parent = NoParent;
    root.depth = 1;
    root.hasBounds = true;
    bool proper = true;
    for ( UInt32 t=0; t<count; ++t )
    {
        const CTTriangle3D< T > triangle = mesh.GetTriangle( t );
        boxes[ t ] = triangle.GetBounds();
        centroids[ t ] = TPoint( ( ( triangle.a.ToPositionVector() + triangle.b.ToPositionVector() ) + triangle.c.ToPositionVector() ) * third );
        primitives[ t ] = t;
        root.bounds = root.bounds.Merged( boxes[ t ] );
        root.centroidBounds = root.centroidBounds.ExpandedToInclude( centroids[ t ] );
        if ( boxes[ t ].IsEmpty() || TBox( centroids[ t ], centroids[ t ] ).IsEmpty() )
            proper = false;
    }
    nodes.reserve( 2 * (size_t) count );

    /* per slot of the range: its bin on each axis; the right side of a partition waits in 'scratch' */
    GUCEF::vector< UInt8 > slotBins( 3 * (size_t) count );
    GUCEF::vector< UInt32 > scratch( count );

    /* the bins of one node, per axis */
    bool binned[ 3 ];
    T lows[ 3 ];
    T scales[ 3 ];
    UInt32 binCounts[ 3 ][ BinCount ];
    TBox binBoxes[ 3 ][ BinCount ];
    TBox binCentroids[ 3 ][ BinCount ];

    GUCEF::vector< STask > tasks;
    tasks.reserve( 128 );
    tasks.push_back( root );

    while ( !tasks.empty() )
    {
        const STask task = tasks.back();
        tasks.pop_back();

        const UInt32 index = (UInt32) nodes.size();
        nodes.push_back( TNode() );
        if ( NoParent != task.parent )
            nodes[ task.parent ].offset = index;
        if ( task.depth > depth )
            depth = task.depth;

        TBox bounds = task.bounds;
        TBox centroidBounds = task.centroidBounds;
        if ( !task.hasBounds )
        {
            for ( UInt32 i=task.begin; i<task.end; ++i )
            {
                bounds = bounds.Merged( boxes[ primitives[ i ] ] );
                centroidBounds = centroidBounds.ExpandedToInclude( centroids[ primitives[ i ] ] );
            }
        }
        nodes[ index ].bounds = bounds;
        const UInt32 rangeCount = task.end - task.begin;
        if ( rangeCount <= (UInt32) MaxLeafSize )
        {
            nodes[ index ].offset = task.begin;
            nodes[ index ].count = rangeCount;
            continue;
        }

        /* the axes with an extent, binned in one pass */
        bool anyAxis = false;
        for ( UInt32 axis=0; axis<3; ++axis )
        {
            lows[ axis ] = centroidBounds.min.GetComponent( axis );
            const T extent = centroidBounds.max.GetComponent( axis ) - lows[ axis ];
            binned[ axis ] = TTraits::Zero() < extent;
            scales[ axis ] = binned[ axis ] ? TTraits::FromInt32( BinCount ) / extent : TTraits::Zero();
            anyAxis = anyAxis || binned[ axis ];
            if ( !binned[ axis ] )
                continue;
            for ( UInt32 b=0; b<(UInt32) BinCount; ++b )
                binCounts[ axis ][ b ] = 0;
        }
        if ( anyAxis )
        {
            for ( UInt32 i=task.begin; i<task.end; ++i )
            {
                const UInt32 p = primitives[ i ];
                const TPoint& centroid = centroids[ p ];
                const TBox& box = boxes[ p ];
                UInt8* bins = &slotBins[ 3 * (size_t) i ];
                for ( UInt32 axis=0; axis<3; ++axis )
                {
                    if ( !binned[ axis ] )
                        continue;
                    const UInt32 bin = BinOf( centroid.GetComponent( axis ), lows[ axis ], scales[ axis ] );
                    bins[ axis ] = (UInt8) bin;
                    TBox& binBox = binBoxes[ axis ][ bin ];
                    TBox& binCentroid = binCentroids[ axis ][ bin ];
                    if ( 0 == binCounts[ axis ][ bin ]++ )
                    {
                        binBox = box;
                        binCentroid = TBox( centroid, centroid );
                    }
                    else if ( proper )
                    {
                        binBox.min = binBox.min.Min( box.min );
                        binBox.max = binBox.max.Max( box.max );
                        binCentroid.min = binCentroid.min.Min( centroid );
                        binCentroid.max = binCentroid.max.Max( centroid );
                    }
                    else
                    {
                        binBox = binBox.Merged( box );
                        binCentroid = binCentroid.ExpandedToInclude( centroid );
                    }
                }
            }
        }

        /* the best bin boundary over the three axes; the first one wins a tie */
        bool found = false;
        T bestCost = TTraits::Max();
        UInt32 bestAxis = 0;
        UInt32 bestSplit = 0;
        for ( UInt32 axis=0; axis<3; ++axis )
        {
            if ( !binned[ axis ] )
                continue;
            /* sweeps: the cost of the left part up to each boundary, then the right part; an empty bin changes neither the
               count nor the box of a side, so it keeps the cost before it */
            T leftCost[ BinCount ];
            UInt32 leftCount = 0;
            TBox leftBox;
            for ( UInt32 b=0; b+1<(UInt32) BinCount; ++b )
            {
                if ( 0 == binCounts[ axis ][ b ] && 0 < b )
                {
                    leftCost[ b ] = leftCost[ b - 1 ];
                    continue;
                }
                leftCount += binCounts[ axis ][ b ];
                if ( 0 < binCounts[ axis ][ b ] )
                    leftBox = leftBox.Merged( binBoxes[ axis ][ b ] );
                leftCost[ b ] = TTraits::FromInt32( (Int32) leftCount ) * HalfArea( leftBox );
            }
            UInt32 rightCount = 0;
            TBox rightBox;
            T rightCost = TTraits::Zero();
            for ( UInt32 b=(UInt32) BinCount-1; b>0; --b )
            {
                if ( 0 < binCounts[ axis ][ b ] )
                {
                    rightCount += binCounts[ axis ][ b ];
                    rightBox = rightBox.Merged( binBoxes[ axis ][ b ] );
                    rightCost = TTraits::FromInt32( (Int32) rightCount ) * HalfArea( rightBox );
                }
                const UInt32 leftPart = rangeCount - rightCount;
                if ( 0 == leftPart || 0 == rightCount )
                    continue;
                const T cost = leftCost[ b - 1 ] + rightCost;
                if ( !found || cost < bestCost || ( !( bestCost < cost ) && ( axis < bestAxis || ( axis == bestAxis && b < bestSplit ) ) ) )
                {
                    found = true;
                    bestCost = cost;
                    bestAxis = axis;
                    bestSplit = b;
                }
            }
        }

        UInt32 middle = task.begin + rangeCount / 2;
        bool split = false;
        STask second;
        STask first;
        second.hasBounds = false;
        first.hasBounds = false;
        if ( found )
        {
            /* stable partition: bins below the boundary to the front, the order within each side kept */
            UInt32 write = task.begin;
            UInt32 right = 0;
            for ( UInt32 i=task.begin; i<task.end; ++i )
            {
                const UInt32 p = primitives[ i ];
                if ( slotBins[ 3 * (size_t) i + bestAxis ] < bestSplit )
                    primitives[ write++ ] = p;
                else
                    scratch[ right++ ] = p;
            }
            for ( UInt32 i=0; i<right; ++i )
                primitives[ write + i ] = scratch[ i ];
            if ( write != task.begin && write != task.end )
            {
                middle = write;
                split = true;
            }
        }
        if ( split && proper )
        {
            /* the children's bounds from the bins of their side (a pass over their triangles when a box is not proper) */
            first.hasBounds = true;
            second.hasBounds = true;
            for ( UInt32 b=0; b<(UInt32) BinCount; ++b )
            {
                if ( 0 == binCounts[ bestAxis ][ b ] )
                    continue;
                STask& side = b < bestSplit ? first : second;
                side.bounds = side.bounds.Merged( binBoxes[ bestAxis ][ b ] );
                side.centroidBounds = side.centroidBounds.Merged( binCentroids[ bestAxis ][ b ] );
            }
        }

        nodes[ index ].count = 0;
        nodes[ index ].offset = 0;
        second.begin = middle;
        second.end = task.end;
        second.parent = index;
        second.depth = task.depth + 1;
        first.begin = task.begin;
        first.end = middle;
        first.parent = NoParent;
        first.depth = task.depth + 1;
        tasks.push_back( second );
        tasks.push_back( first );
    }
}

/*-------------------------------------------------------------------------*/

/** The asynchronous build: one cycle that runs the synchronous build on the pool thread */
template < typename T >
class CTMeshBvhBuildTask : public CORE::CTaskConsumer
{
    public:

    CTMeshBvhBuildTask( const CTTriangleMesh< T >& mesh, CTMeshBvh< T >& bvh )
        : CORE::CTaskConsumer(), m_mesh( &mesh ), m_bvh( &bvh )
    {GUCEF_TRACE;
    }

    virtual ~CTMeshBvhBuildTask() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return "GUCEF::GEOMETRY::CMeshBvhBuildTask";
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        static const CORE::CString typeName = "GUCEF::GEOMETRY::CMeshBvhBuildTask";
        return typeName;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        m_bvh->Build( *m_mesh );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    private:

    const CTTriangleMesh< T >* m_mesh;
    CTMeshBvh< T >* m_bvh;
};

/*-------------------------------------------------------------------------*/

template < typename T >
bool
BuildMeshBvhImpl( const CTTriangleMesh< T >& mesh, CTMeshBvh< T >& bvh, GUCEF::vector< typename CTMeshBvh< T >::SNode >& nodes,
                  GUCEF::vector< UInt32 >& primitives, UInt32& depth )
{
    if ( !mesh.IsValid() )
    {
        bvh.Clear();
        return false;
    }
    CTMeshBvhBuilder< T >::Build( mesh, nodes, primitives, depth );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CFutureResult
BuildMeshBvhAsyncImpl( const CTTriangleMesh< T >& mesh, CTMeshBvh< T >& bvh, CORE::ThreadPoolPtr threadPool )
{
    /* an invalid mesh fails at once, as Build: the hierarchy is cleared and the future has no future */
    if ( !mesh.IsValid() )
    {
        bvh.Clear();
        return CORE::CFutureResult( CORE::TASKSTATUS_TASKDATA_INVALID );
    }
    CORE::ThreadPoolPtr pool = threadPool;
    if ( pool.IsNULL() )
        pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool();
    if ( pool.IsNULL() )
        return CORE::CFutureResult( CORE::TASKSTATUS_SETUP_FAILED );
    CORE::CTSharedPtr< CTMeshBvhBuildTask< T >, MT::CMutex > task( GUCEF_NEW CTMeshBvhBuildTask< T >( mesh, bvh ) );
    return pool->StartTaskWithConsumer( task );
}

}  /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
BuildMeshBvh( const CTTriangleMesh< Float32 >& mesh, CTMeshBvh< Float32 >& bvh )
{
    if ( !BuildMeshBvhImpl( mesh, bvh, bvh.m_nodes, bvh.m_primitives, bvh.m_depth ) )
        return false;
    bvh.FinishBuild( mesh );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
BuildMeshBvh( const CTTriangleMesh< Float64 >& mesh, CTMeshBvh< Float64 >& bvh )
{
    if ( !BuildMeshBvhImpl( mesh, bvh, bvh.m_nodes, bvh.m_primitives, bvh.m_depth ) )
        return false;
    bvh.FinishBuild( mesh );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
BuildMeshBvhAsync( const CTTriangleMesh< Float32 >& mesh, CTMeshBvh< Float32 >& bvh, CORE::ThreadPoolPtr threadPool )
{GUCEF_TRACE;

    return BuildMeshBvhAsyncImpl( mesh, bvh, threadPool );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
BuildMeshBvhAsync( const CTTriangleMesh< Float64 >& mesh, CTMeshBvh< Float64 >& bvh, CORE::ThreadPoolPtr threadPool )
{GUCEF_TRACE;

    return BuildMeshBvhAsyncImpl( mesh, bvh, threadPool );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      INSTANTIATIONS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_INSTANTIATE_TEMPLATE_CLASS( CTTriangleMesh< Float32 > )
GUCEF_GEOMETRY_INSTANTIATE_TEMPLATE_CLASS( CTTriangleMesh< Float64 > )
GUCEF_GEOMETRY_INSTANTIATE_TEMPLATE_CLASS( CTMeshBvh< Float32 > )
GUCEF_GEOMETRY_INSTANTIATE_TEMPLATE_CLASS( CTMeshBvh< Float64 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

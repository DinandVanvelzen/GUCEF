/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#include "gucefVECTORGFX_CSphereMap.h"

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Per face: the normal, the axis of the columns and the axis of the rows: a point of the face is N + u U + v V */
const Float64 g_faces[ 6 ][ 3 ][ 3 ] =
{
    { {  1,  0,  0 }, {  0,  0, -1 }, {  0, -1,  0 } },
    { { -1,  0,  0 }, {  0,  0,  1 }, {  0, -1,  0 } },
    { {  0,  1,  0 }, {  1,  0,  0 }, {  0,  0,  1 } },
    { {  0, -1,  0 }, {  1,  0,  0 }, {  0,  0, -1 } },
    { {  0,  0,  1 }, {  1,  0,  0 }, {  0, -1,  0 } },
    { {  0,  0, -1 }, { -1,  0,  0 }, {  0, -1,  0 } }
};

/** Bakes every 'step'-th row of all faces, starting at 'first' */
class CBakeWorker : public MT::CActiveObject
{
    public:

    CBakeWorker( CSphereMap& map, const CFieldGraph& graph, UInt32 first, UInt32 step )
        : m_map( map ), m_graph( graph ), m_first( first ), m_step( step ), m_ok( true )
    {
    }

    virtual ~CBakeWorker() {}

    bool IsOk( void ) const { return m_ok; }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return this; }

    void Run( void )
    {
        CFieldGraph::CScratch scratch;
        const UInt32 rows = m_map.GetRowCount();
        for ( UInt32 r=m_first; r<6 * rows; r+=m_step )
            m_ok = m_map.BakeRows( m_graph, r / rows, r % rows, r % rows + 1, scratch ) && m_ok;
    }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        Run();
        return true;
    }

    private:

    CSphereMap& m_map;
    const CFieldGraph& m_graph;
    UInt32 m_first;
    UInt32 m_step;
    bool m_ok;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereMap::CSphereMap( void )
    : m_faceSize( 0 ) ,
      m_channels() ,
      m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereMap::Clear( void )
{GUCEF_TRACE;

    m_faceSize = 0;
    m_channels.clear();
    GUCEF::vector< Float32 >().swap( m_values );     // gives the memory back
}

/*-------------------------------------------------------------------------*/

bool
CSphereMap::Setup( UInt32 faceSize, const GUCEF::vector< CORE::CString >& channels )
{GUCEF_TRACE;

    Clear();
    if ( faceSize < 2 || faceSize > 4096 )
        return false;
    if ( channels.empty() )
        return false;
    m_faceSize = faceSize;
    m_channels = channels;
    m_values.assign( 6 * (size_t) ( faceSize + 2 ) * ( faceSize + 2 ) * channels.size(), 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereMap::GetFaceSize( void ) const
{GUCEF_TRACE;

    return m_faceSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereMap::GetRowCount( void ) const
{GUCEF_TRACE;

    return m_faceSize + 2;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CORE::CString >&
CSphereMap::GetChannels( void ) const
{GUCEF_TRACE;

    return m_channels;
}

/*-------------------------------------------------------------------------*/

Int32
CSphereMap::FindChannel( const CORE::CString& channel ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_channels.size(); ++c )
        if ( m_channels[ c ] == channel )
            return (Int32) c;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt64
CSphereMap::GetByteSize( void ) const
{GUCEF_TRACE;

    return (UInt64) m_values.size() * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

Float64
CSphereMap::GetMaxFrequency( void ) const
{GUCEF_TRACE;

    return m_faceSize / 4.0;
}

/*-------------------------------------------------------------------------*/

void
CSphereMap::TexelDirection( UInt32 face, UInt32 column, UInt32 row, Float64* direction ) const
{GUCEF_TRACE;

    const Float64 n = (Float64) m_faceSize;
    const Float64 u = ( ( (Float64) column - 1.0 ) + 0.5 ) / n * 2.0 - 1.0;
    const Float64 v = ( ( (Float64) row - 1.0 ) + 0.5 ) / n * 2.0 - 1.0;
    const Float64 (*f)[ 3 ] = g_faces[ face % 6 ];
    Float64 d[ 3 ];
    for ( UInt32 k=0; k<3; ++k )
        d[ k ] = f[ 0 ][ k ] + u * f[ 1 ][ k ] + v * f[ 2 ][ k ];
    const Float64 l = sqrt( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] );
    for ( UInt32 k=0; k<3; ++k )
        direction[ k ] = d[ k ] / l;
}

/*-------------------------------------------------------------------------*/

bool
CSphereMap::BakeRows( const CFieldGraph& graph, UInt32 face, UInt32 rowBegin, UInt32 rowEnd, CFieldGraph::CScratch& scratch )
{GUCEF_TRACE;

    const UInt32 rows = GetRowCount();
    if ( face > 5 || rowEnd > rows || m_channels.empty() )
        return false;
    GUCEF::vector< Float64 > points( 3 * (size_t) rows );
    GUCEF::vector< GUCEF::vector< Float64 > > values( m_channels.size(), GUCEF::vector< Float64 >( rows ) );
    GUCEF::vector< Float64* > outputs( m_channels.size() );
    for ( size_t c=0; c<m_channels.size(); ++c )
        outputs[ c ] = &values[ c ][ 0 ];
    const CFieldBatch batch( &points[ 0 ], rows, GetMaxFrequency() );
    for ( UInt32 row=rowBegin; row<rowEnd; ++row )
    {
        for ( UInt32 column=0; column<rows; ++column )
            TexelDirection( face, column, row, &points[ 3 * column ] );
        if ( !graph.Evaluate( batch, m_channels, &outputs[ 0 ], scratch ) )
            return false;
        const size_t channels = m_channels.size();
        Float32* target = &m_values[ ( (size_t) face * rows + row ) * rows * channels ];
        for ( UInt32 column=0; column<rows; ++column )
            for ( size_t c=0; c<channels; ++c )
                target[ column * channels + c ] = (Float32) values[ c ][ column ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereMap::Bake( const CFieldGraph& graph, UInt32 threads )
{GUCEF_TRACE;

    if ( m_channels.empty() )
        return false;
    if ( threads <= 1 )
    {
        CBakeWorker worker( *this, graph, 0, 1 );
        worker.Run();
        return worker.IsOk();
    }
    GUCEF::vector< CBakeWorker* > workers;
    for ( UInt32 t=0; t<threads; ++t )
        workers.push_back( GUCEF_NEW CBakeWorker( *this, graph, t, threads ) );
    for ( UInt32 t=0; t<threads; ++t )
        workers[ t ]->Activate( GUCEF_NULL, 0, 0 );
    bool ok = true;
    for ( UInt32 t=0; t<threads; ++t )
    {
        workers[ t ]->WaitForThreadToFinish( -1 );
        ok = workers[ t ]->IsOk() && ok;
        GUCEF_DELETE workers[ t ];
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CSphereMap::AccumulateFace( UInt32 face, Float64 x, Float64 y, Float64 z, Float64 along, Float64 weight, UInt32 first, UInt32 count, Float64* values ) const
{
    const Float64 (*f)[ 3 ] = g_faces[ face ];
    // ( u + 1 ) N / 2 + 1 / 2 with u the coordinate on the face
    const Float64 half = 0.5 * (Float64) m_faceSize;
    const Float64 scale = half / along;
    const UInt32 rows = m_faceSize + 2;
    Float64 fx = ( x * f[ 1 ][ 0 ] + y * f[ 1 ][ 1 ] + z * f[ 1 ][ 2 ] ) * scale + half + 0.5;
    Float64 fy = ( x * f[ 2 ][ 0 ] + y * f[ 2 ][ 1 ] + z * f[ 2 ][ 2 ] ) * scale + half + 0.5;
    const Float64 limit = (Float64) ( rows - 1 );
    fx = fx < 0.0 ? 0.0 : ( fx > limit ? limit : fx );
    fy = fy < 0.0 ? 0.0 : ( fy > limit ? limit : fy );
    UInt32 x0 = (UInt32) fx, y0 = (UInt32) fy;
    if ( x0 >= rows - 1 ) x0 = rows - 2;
    if ( y0 >= rows - 1 ) y0 = rows - 2;
    const Float64 tx = fx - x0, ty = fy - y0;
    const size_t channels = m_channels.size();
    const Float32* t00 = &m_values[ ( ( (size_t) face * rows + y0 ) * rows + x0 ) * channels ];
    const Float32* t01 = t00 + channels;
    const Float32* t10 = t00 + (size_t) rows * channels;
    const Float32* t11 = t10 + channels;
    for ( UInt32 c=first; c<first + count; ++c )
    {
        const Float64 top = t00[ c ] + ( t01[ c ] - t00[ c ] ) * tx;
        const Float64 bottom = t10[ c ] + ( t11[ c ] - t10[ c ] ) * tx;
        values[ c - first ] += weight * ( top + ( bottom - top ) * ty );
    }
}

/*-------------------------------------------------------------------------*/

void
CSphereMap::SampleRange( UInt32 first, UInt32 count, Float64 x, Float64 y, Float64 z, Float64* values ) const
{
    for ( UInt32 c=0; c<count; ++c )
        values[ c ] = 0.0;
    if ( 0 == m_faceSize || first + count > m_channels.size() )
        return;
    const Float64 d[ 3 ] = { x, y, z };
    const Float64 a[ 3 ] = { fabs( x ), fabs( y ), fabs( z ) };
    const Float64 major = a[ 0 ] >= a[ 1 ] && a[ 0 ] >= a[ 2 ] ? a[ 0 ] : ( a[ 1 ] >= a[ 2 ] ? a[ 1 ] : a[ 2 ] );
    if ( major <= 0.0 )
        return;

    // Each face interpolates its own grid, so two faces give slightly different values on their common edge. Within a texel of an
    // edge the faces that meet there are blended, equally on the edge itself, so the values (and the relief from them) are
    // continuous over the whole sphere. The gutter holds the values a face needs that far past its edge.
    const Float64 band = 1.0 / (Float64) m_faceSize;
    const Float64 near = ( 1.0 - band ) * major;
    UInt32 nearCount = 0, k0 = 0;
    for ( UInt32 k=0; k<3; ++k )
        if ( a[ k ] > near )
        {
            ++nearCount;
            k0 = k;
        }
    if ( 1 == nearCount )
    {
        // away from the edges: one face
        AccumulateFace( 2 * k0 + ( d[ k0 ] >= 0.0 ? 0 : 1 ), x, y, z, a[ k0 ], 1.0, first, count, values );
        return;
    }
    UInt32 faces[ 3 ];
    Float64 weights[ 3 ], along[ 3 ], total = 0.0;
    UInt32 used = 0;
    for ( UInt32 k=0; k<3; ++k )
    {
        const Float64 w = ( a[ k ] / major - ( 1.0 - band ) ) / band;
        if ( w <= 0.0 )
            continue;
        faces[ used ] = 2 * k + ( d[ k ] >= 0.0 ? 0 : 1 );
        weights[ used ] = w > 1.0 ? 1.0 : w;
        along[ used ] = a[ k ];
        total += weights[ used ];
        ++used;
    }
    for ( UInt32 i=0; i<used; ++i )
        AccumulateFace( faces[ i ], x, y, z, along[ i ], 1 == used ? 1.0 : weights[ i ] / total, first, count, values );
}

/*-------------------------------------------------------------------------*/

Float64
CSphereMap::Sample( UInt32 channel, Float64 x, Float64 y, Float64 z ) const
{
    Float64 value = 0.0;
    SampleRange( channel, 1, x, y, z, &value );
    return value;
}

/*-------------------------------------------------------------------------*/

void
CSphereMap::SampleAll( Float64 x, Float64 y, Float64 z, Float64* values ) const
{
    SampleRange( 0, (UInt32) m_channels.size(), x, y, z, values );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

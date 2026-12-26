/*
 *  gucefVECTORGFX: arranges a graph in layers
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDFOLDING_H
#include "gucefVECTORGFX_CBoardFolding.h"
#define GUCEF_VECTORGFX_CBOARDFOLDING_H
#endif /* GUCEF_VECTORGFX_CBOARDFOLDING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H
#include "gucefVECTORGFX_CBoardLayoutRequest.h"
#define GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#include "gucefVECTORGFX_CBoardLayoutPosition.h"
#define GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDTREELAYOUT_H
#include "gucefVECTORGFX_CBoardTreeLayout.h"
#define GUCEF_VECTORGFX_CBOARDTREELAYOUT_H
#endif /* GUCEF_VECTORGFX_CBOARDTREELAYOUT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#include "gucefVECTORGFX_CBoardLayeredLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A run of nodes of a layer that touch each other */
class CNodeRun
{
    public:

    CNodeRun( void )
        : m_first( 0 )
        , m_count( 0 )
        , m_sum( 0.0 )
        , m_position( 0.0 )
        , m_length( 0.0 )
    {
    }

    UInt32 GetFirst( void ) const { return m_first; }
    void SetFirst( UInt32 value ) { m_first = value; }

    UInt32 GetCount( void ) const { return m_count; }
    void SetCount( UInt32 value ) { m_count = value; }

    /** Of the wished starts of its nodes, each less its offset in the run */
    Float64 GetSum( void ) const { return m_sum; }
    void SetSum( Float64 value ) { m_sum = value; }

    Float64 GetPosition( void ) const { return m_position; }
    void SetPosition( Float64 value ) { m_position = value; }

    /** With the gap behind the last node */
    Float64 GetLength( void ) const { return m_length; }
    void SetLength( Float64 value ) { m_length = value; }

    private:

    UInt32 m_first;
    UInt32 m_count;
    Float64 m_sum;
    Float64 m_position;
    Float64 m_length;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The nodes as near to their wished starts as the gaps allow, in the given order */
void
PlaceLayer( const GUCEF::vector< UInt32 >& nodes, const GUCEF::vector< Float64 >& sizes, const GUCEF::vector< Float64 >& wished, Float64 gap, GUCEF::vector< Float64 >& starts )
{
    GUCEF::vector< CNodeRun > runs;
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        CNodeRun run;
        run.SetFirst( (UInt32) i );
        run.SetCount( 1 );
        run.SetSum( wished[ nodes[ i ] ] );
        run.SetPosition( run.GetSum() );
        run.SetLength( sizes[ nodes[ i ] ] + gap );
        while ( !runs.empty() && runs.back().GetPosition() + runs.back().GetLength() > run.GetPosition() )
        {
            CNodeRun& before = runs.back();
            before.SetSum( before.GetSum() + ( run.GetSum() - run.GetCount() * before.GetLength() ) );
            before.SetCount( before.GetCount() + run.GetCount() );
            before.SetLength( before.GetLength() + run.GetLength() );
            before.SetPosition( before.GetSum() / before.GetCount() );
            run = before;
            runs.pop_back();
        }
        runs.push_back( run );
    }
    for ( size_t i=0; i<runs.size(); ++i )
    {
        Float64 position = runs[ i ].GetPosition();
        for ( UInt32 n=0; n<runs[ i ].GetCount(); ++n )
        {
            const UInt32 node = nodes[ runs[ i ].GetFirst() + n ];
            starts[ node ] = position;
            position += sizes[ node ] + gap;
        }
    }
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CBoardLayeredLayout::Arrange( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request, TBoardLayoutPositionVector& positions )
{GUCEF_TRACE;

    positions.clear();
    GUCEF::vector< UInt64 > ids;
    TSceneRectVector rects;
    GUCEF::vector< GUCEF::vector< UInt32 > > targets;
    if ( !CBoardTreeLayout::GetGraph( context, folding, measure, request, ids, rects, targets ) )
        return false;
    const UInt32 count = (UInt32) ids.size();
    const bool isDown = BOARDLAYOUTDIRECTION_DOWN == request.GetDirection();

    // the order in which the connections lead to the nodes, without those that close a circle
    GUCEF::vector< UInt32 > incoming( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
        for ( size_t n=0; n<targets[ i ].size(); ++n )
            ++incoming[ targets[ i ][ n ] ];
    GUCEF::vector< UInt32 > visit;                      // a node before those it leads to first
    GUCEF::vector< UInt32 > finished;                   // a node behind all that it leads to
    GUCEF::vector< UInt32 > state( count, 0 );          // 1 on the way, 2 done
    GUCEF::vector< size_t > nextTarget( count, 0 );
    GUCEF::vector< GUCEF::vector< UInt32 > > forward( count );
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( UInt32 root=0; root<count; ++root )
        {
            if ( 0 != state[ root ] || ( 0 == pass && incoming[ root ] > 0 ) )
                continue;
            GUCEF::vector< UInt32 > open( 1, root );
            state[ root ] = 1;
            visit.push_back( root );
            while ( !open.empty() )
            {
                const UInt32 current = open.back();
                if ( nextTarget[ current ] >= targets[ current ].size() )
                {
                    state[ current ] = 2;
                    finished.push_back( current );
                    open.pop_back();
                    continue;
                }
                const UInt32 target = targets[ current ][ nextTarget[ current ]++ ];
                if ( 1 == state[ target ] )
                    continue;
                forward[ current ].push_back( target );
                if ( 0 == state[ target ] )
                {
                    state[ target ] = 1;
                    visit.push_back( target );
                    open.push_back( target );
                }
            }
        }
    }

    // each node one layer behind the last that leads to it
    GUCEF::vector< UInt32 > layer( count, 0 );
    GUCEF::vector< UInt32 > part( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
        part[ i ] = i;
    UInt32 layers = 1;
    for ( size_t i=finished.size(); i>0; --i )
    {
        const UInt32 current = finished[ i-1 ];
        for ( size_t n=0; n<forward[ current ].size(); ++n )
        {
            const UInt32 target = forward[ current ][ n ];
            if ( layer[ target ] <= layer[ current ] )
                layer[ target ] = layer[ current ] + 1;
            if ( layer[ target ] + 1 > layers )
                layers = layer[ target ] + 1;
            // both belong to the same connected part
            UInt32 a = current;
            UInt32 b = target;
            while ( part[ a ] != a )
                a = part[ a ];
            while ( part[ b ] != b )
                b = part[ b ];
            part[ a > b ? a : b ] = a > b ? b : a;
        }
    }
    GUCEF::vector< Float64 > sizes( count, 0.0 );
    GUCEF::vector< Float64 > depth( layers, 0.0 );
    for ( UInt32 i=0; i<count; ++i )
    {
        while ( part[ i ] != part[ part[ i ] ] )
            part[ i ] = part[ part[ i ] ];
        sizes[ i ] = isDown ? rects[ i ].GetWidth() : rects[ i ].GetHeight();
        const Float64 along = isDown ? rects[ i ].GetHeight() : rects[ i ].GetWidth();
        if ( along > depth[ layer[ i ] ] )
            depth[ layer[ i ] ] = along;
    }
    GUCEF::vector< Float64 > layerStart( layers, 0.0 );
    for ( UInt32 i=1; i<layers; ++i )
        layerStart[ i ] = layerStart[ i-1 ] + depth[ i-1 ] + request.GetLayerGap();

    GUCEF::vector< GUCEF::vector< UInt32 > > sources( count );
    for ( UInt32 i=0; i<count; ++i )
        for ( size_t n=0; n<forward[ i ].size(); ++n )
            sources[ forward[ i ][ n ] ].push_back( i );

    // the parts stand beside each other in the order in which they are reached
    GUCEF::vector< UInt32 > partOrder;
    GUCEF::vector< GUCEF::vector< GUCEF::vector< UInt32 > > > nodesOf( count );
    for ( size_t i=0; i<visit.size(); ++i )
    {
        GUCEF::vector< GUCEF::vector< UInt32 > >& own = nodesOf[ part[ visit[ i ] ] ];
        if ( own.empty() )
        {
            own.resize( layers );
            partOrder.push_back( part[ visit[ i ] ] );
        }
        own[ layer[ visit[ i ] ] ].push_back( visit[ i ] );
    }
    GUCEF::vector< Float64 > across( count, 0.0 );
    Float64 next = 0.0;
    for ( size_t p=0; p<partOrder.size(); ++p )
    {
        const GUCEF::vector< GUCEF::vector< UInt32 > >& own = nodesOf[ partOrder[ p ] ];
        GUCEF::vector< Float64 > wished( count, 0.0 );
        for ( UInt32 pass=0; pass<3; ++pass )
        {
            for ( UInt32 step=0; step<layers; ++step )
            {
                // down along the connections, back, and down again
                const UInt32 l = 1 == pass ? layers - 1 - step : step;
                for ( size_t i=0; i<own[ l ].size(); ++i )
                {
                    const UInt32 node = own[ l ][ i ];
                    const GUCEF::vector< UInt32 >& neighbours = 1 == pass ? forward[ node ] : sources[ node ];
                    if ( neighbours.empty() )
                    {
                        wished[ node ] = across[ node ];
                        continue;
                    }
                    Float64 middle = 0.0;
                    for ( size_t n=0; n<neighbours.size(); ++n )
                        middle += across[ neighbours[ n ] ] + sizes[ neighbours[ n ] ] * 0.5;
                    wished[ node ] = middle / neighbours.size() - sizes[ node ] * 0.5;
                }
                PlaceLayer( own[ l ], sizes, wished, request.GetNodeGap(), across );
            }
        }
        Float64 least = 1e300;
        Float64 most = -1e300;
        for ( UInt32 l=0; l<layers; ++l )
        {
            for ( size_t i=0; i<own[ l ].size(); ++i )
            {
                const UInt32 node = own[ l ][ i ];
                least = across[ node ] < least ? across[ node ] : least;
                most = across[ node ] + sizes[ node ] > most ? across[ node ] + sizes[ node ] : most;
            }
        }
        for ( UInt32 l=0; l<layers; ++l )
            for ( size_t i=0; i<own[ l ].size(); ++i )
                across[ own[ l ][ i ] ] += next - least;
        next += most - least + request.GetNodeGap();
    }

    Float64 left = rects[ 0 ].GetX();
    Float64 top = rects[ 0 ].GetY();
    for ( UInt32 i=1; i<count; ++i )
    {
        left = rects[ i ].GetX() < left ? rects[ i ].GetX() : left;
        top = rects[ i ].GetY() < top ? rects[ i ].GetY() : top;
    }
    positions.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        positions[ i ].SetElementId( ids[ i ] );
        positions[ i ].SetX( left + ( isDown ? across[ i ] : layerStart[ layer[ i ] ] ) );
        positions[ i ].SetY( top + ( isDown ? layerStart[ layer[ i ] ] : across[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

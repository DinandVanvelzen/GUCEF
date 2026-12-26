/*
 *  gucefVECTORGFX: arranges a tree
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

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#include "gucefVECTORGFX_CBoardLayoutPosition.h"
#define GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include "gucefVECTORGFX_CBoardTreeLayout.h"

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

bool
CBoardTreeLayout::GetGraph( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request,
                            GUCEF::vector< UInt64 >& ids, TSceneRectVector& rects, GUCEF::vector< GUCEF::vector< UInt32 > >& targets )
{GUCEF_TRACE;

    ids.clear();
    rects.clear();
    targets.clear();
    if ( GUCEF_NULL == context.GetDocument() )
        return false;
    const CSceneDocument& document = *context.GetDocument();
    GUCEF::set< UInt64 > hidden;
    if ( request.HidesFolded() )
        folding.GetHidden( document, hidden );
    GUCEF::vector< UInt64 > all;
    document.GetElementIds( all );
    GUCEF::map< UInt64, UInt32 > indexOf;
    for ( size_t i=0; i<all.size(); ++i )
    {
        const CSceneElement& element = *document.FindElement( all[ i ] );
        const CSceneValue* visible = element.FindProperty( CSceneProperties::Visible );
        CSceneRect rect;
        if ( ( !request.GetElementIds().empty() && request.GetElementIds().end() == request.GetElementIds().find( all[ i ] ) ) || hidden.end() != hidden.find( all[ i ] ) ||
             ( GUCEF_NULL != visible && !visible->GetBoolean( true ) ) || !context.IsGraphNode( element ) || !measure.GetBounds( context, all[ i ], rect ) )
            continue;
        indexOf[ all[ i ] ] = (UInt32) ids.size();
        ids.push_back( all[ i ] );
        rects.push_back( rect );
    }
    const CBoardGraphQuery graph( document );
    targets.resize( ids.size() );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        GUCEF::vector< UInt64 > below;
        graph.GetTargets( ids[ i ], below );
        for ( size_t n=0; n<below.size(); ++n )
        {
            GUCEF::map< UInt64, UInt32 >::const_iterator index = indexOf.find( below[ n ] );
            if ( index != indexOf.end() && (*index).second != i )
                targets[ i ].push_back( (*index).second );
        }
    }
    return !ids.empty();
}

/*-------------------------------------------------------------------------*/

bool
CBoardTreeLayout::Arrange( const CBoardContext& context, const CBoardFolding& folding, const CBoardMeasure& measure, const CBoardLayoutRequest& request, TBoardLayoutPositionVector& positions )
{GUCEF_TRACE;

    positions.clear();
    GUCEF::vector< UInt64 > ids;
    TSceneRectVector rects;
    GUCEF::vector< GUCEF::vector< UInt32 > > targets;
    if ( !GetGraph( context, folding, measure, request, ids, rects, targets ) )
        return false;
    const UInt32 count = (UInt32) ids.size();
    const bool isDown = BOARDLAYOUTDIRECTION_DOWN == request.GetDirection();

    // roots are the nodes that no other leads to; in a circle the first node is one
    GUCEF::vector< UInt32 > incoming( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
        for ( size_t n=0; n<targets[ i ].size(); ++n )
            ++incoming[ targets[ i ][ n ] ];
    GUCEF::vector< UInt32 > level( count, 0 );
    GUCEF::vector< UInt32 > order;
    GUCEF::vector< bool > seen( count, false );
    GUCEF::vector< GUCEF::vector< UInt32 > > children( count );
    GUCEF::vector< UInt32 > roots;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( UInt32 root=0; root<count; ++root )
        {
            if ( seen[ root ] || ( 0 == pass && incoming[ root ] > 0 ) )
                continue;
            roots.push_back( root );
            seen[ root ] = true;
            GUCEF::vector< UInt32 > open( 1, root );
            while ( !open.empty() )
            {
                const UInt32 current = open.back();
                open.pop_back();
                order.push_back( current );
                for ( size_t n=0; n<targets[ current ].size(); ++n )
                {
                    const UInt32 child = targets[ current ][ n ];
                    if ( seen[ child ] )
                        continue;
                    seen[ child ] = true;
                    level[ child ] = level[ current ] + 1;
                    children[ current ].push_back( child );
                }
                for ( size_t n=children[ current ].size(); n>0; --n )
                    open.push_back( children[ current ][ n-1 ] );
            }
        }
    }

    // the room of each node with all below it, from the leaves to the roots
    GUCEF::vector< Float64 > extent( count, 0.0 );
    GUCEF::vector< Float64 > below( count, 0.0 );
    GUCEF::vector< Float64 > depth;
    for ( size_t i=order.size(); i>0; --i )
    {
        const UInt32 current = order[ i-1 ];
        Float64 sum = 0.0;
        for ( size_t n=0; n<children[ current ].size(); ++n )
            sum += extent[ children[ current ][ n ] ] + ( n > 0 ? request.GetNodeGap() : 0.0 );
        below[ current ] = sum;
        const Float64 own = isDown ? rects[ current ].GetWidth() : rects[ current ].GetHeight();
        extent[ current ] = own > sum ? own : sum;
        const Float64 along = isDown ? rects[ current ].GetHeight() : rects[ current ].GetWidth();
        if ( depth.size() <= level[ current ] )
            depth.resize( level[ current ] + 1, 0.0 );
        if ( along > depth[ level[ current ] ] )
            depth[ level[ current ] ] = along;
    }
    GUCEF::vector< Float64 > levelStart( depth.size(), 0.0 );
    for ( size_t i=1; i<depth.size(); ++i )
        levelStart[ i ] = levelStart[ i-1 ] + depth[ i-1 ] + request.GetLayerGap();

    GUCEF::vector< Float64 > start( count, 0.0 );
    Float64 next = 0.0;
    for ( size_t i=0; i<roots.size(); ++i )
    {
        start[ roots[ i ] ] = next;
        next += extent[ roots[ i ] ] + request.GetNodeGap();
    }
    Float64 left = rects[ 0 ].GetX();
    Float64 top = rects[ 0 ].GetY();
    for ( UInt32 i=1; i<count; ++i )
    {
        left = rects[ i ].GetX() < left ? rects[ i ].GetX() : left;
        top = rects[ i ].GetY() < top ? rects[ i ].GetY() : top;
    }
    GUCEF::vector< Float64 > across( count, 0.0 );
    Float64 least = 0.0;
    for ( size_t i=0; i<order.size(); ++i )
    {
        const UInt32 current = order[ i ];
        across[ current ] = start[ current ] + ( extent[ current ] - ( isDown ? rects[ current ].GetWidth() : rects[ current ].GetHeight() ) ) * 0.5;
        least = 0 == i || across[ current ] < least ? across[ current ] : least;
        Float64 childStart = start[ current ] + ( extent[ current ] - below[ current ] ) * 0.5;
        for ( size_t n=0; n<children[ current ].size(); ++n )
        {
            start[ children[ current ][ n ] ] = childStart;
            childStart += extent[ children[ current ][ n ] ] + request.GetNodeGap();
        }
    }
    positions.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        positions[ i ].SetElementId( ids[ i ] );
        positions[ i ].SetX( left + ( isDown ? across[ i ] - least : levelStart[ level[ i ] ] ) );
        positions[ i ].SetY( top + ( isDown ? levelStart[ level[ i ] ] : across[ i ] - least ) );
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

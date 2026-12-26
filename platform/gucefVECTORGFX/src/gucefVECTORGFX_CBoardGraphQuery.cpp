/*
 *  gucefVECTORGFX: walks the connections of a board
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

#ifndef GUCEF_VECTORGFX_CSCENEORDERKEY_H
#include "gucefVECTORGFX_CSceneOrderKey.h"
#define GUCEF_VECTORGFX_CSCENEORDERKEY_H
#endif /* GUCEF_VECTORGFX_CSCENEORDERKEY_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#include "gucefVECTORGFX_CBoardGraphQuery.h"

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

/** By port, then by the order of the connections, then by id */
class CConnectionLess
{
    public:

    explicit CConnectionLess( EBoardDirection direction )
        : m_direction( direction )
    {
    }

    bool operator()( const CBoardConnector& a, const CBoardConnector& b ) const
    {
        const CBoardConnectorEnd& endA = BOARDDIRECTION_OUTPUT == m_direction ? a.GetSource() : a.GetTarget();
        const CBoardConnectorEnd& endB = BOARDDIRECTION_OUTPUT == m_direction ? b.GetSource() : b.GetTarget();
        const Int32 ports = CSceneOrderKey::Compare( endA.GetPortId(), 0, endB.GetPortId(), 0 );
        if ( 0 != ports )
            return ports < 0;
        // the order belongs to the output, where an input is concerned the id decides
        if ( BOARDDIRECTION_OUTPUT != m_direction )
            return a.GetId() < b.GetId();
        return CSceneOrderKey::Compare( a.GetOrder(), a.GetId(), b.GetOrder(), b.GetId() ) < 0;
    }

    private:

    EBoardDirection m_direction;
};

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardGraphQuery::CBoardGraphQuery( const CSceneDocument& document )
    : m_document( &document )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardGraphQuery::~CBoardGraphQuery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CBoardGraphQuery::GetNodeId( UInt64 elementId ) const
{GUCEF_TRACE;

    const CSceneElement* element = m_document->FindElement( elementId );
    return GUCEF_NULL != element && 0 != element->GetParentId() && GUCEF_NULL != element->FindProperty( CSceneProperties::Zone ) ? element->GetParentId() : elementId;
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetConnections( UInt64 elementId, EBoardDirection direction, const CORE::CString& portId, TBoardConnectorVector& connections ) const
{GUCEF_TRACE;

    connections.clear();
    const GUCEF::set< UInt64 >& referrers = m_document->GetReferrers( elementId );
    for ( GUCEF::set< UInt64 >::const_iterator i = referrers.begin(); i != referrers.end(); ++i )
    {
        const CSceneElement* element = m_document->FindElement( *i );
        CBoardConnector connector;
        if ( GUCEF_NULL == element || !CBoardConnector::FromElement( *element, connector ) )
            continue;
        const CBoardConnectorEnd& end = BOARDDIRECTION_OUTPUT == direction ? connector.GetSource() : connector.GetTarget();
        if ( end.GetElementId() == elementId && ( portId.IsNULLOrEmpty() || portId == end.GetPortId() ) )
            connections.push_back( connector );
    }
    std::sort( connections.begin(), connections.end(), CConnectionLess( direction ) );

    // those of its attachments come behind its own
    if ( !portId.IsNULLOrEmpty() )
        return;
    GUCEF::vector< UInt64 > children;
    m_document->GetChildren( elementId, children );
    for ( size_t i=0; i<children.size(); ++i )
    {
        if ( elementId != GetNodeId( children[ i ] ) || m_document->GetReferrers( children[ i ] ).empty() )
            continue;
        TBoardConnectorVector more;
        GetConnections( children[ i ], direction, portId, more );
        connections.insert( connections.end(), more.begin(), more.end() );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetTargets( UInt64 elementId, GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TBoardConnectorVector connections;
    GetConnections( elementId, BOARDDIRECTION_OUTPUT, CORE::CString(), connections );
    for ( size_t i=0; i<connections.size(); ++i )
    {
        const UInt64 id = GetNodeId( connections[ i ].GetTarget().GetElementId() );
        if ( 0 != id && ids.end() == std::find( ids.begin(), ids.end(), id ) )
            ids.push_back( id );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetSources( UInt64 elementId, GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TBoardConnectorVector connections;
    GetConnections( elementId, BOARDDIRECTION_INPUT, CORE::CString(), connections );
    for ( size_t i=0; i<connections.size(); ++i )
    {
        const UInt64 id = GetNodeId( connections[ i ].GetSource().GetElementId() );
        if ( 0 != id && ids.end() == std::find( ids.begin(), ids.end(), id ) )
            ids.push_back( id );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetRoots( GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    GUCEF::vector< UInt64 > all;
    m_document->GetElementIds( all );
    for ( size_t i=0; i<all.size(); ++i )
    {
        const CSceneElement* element = m_document->FindElement( all[ i ] );
        if ( CBoardContext::IsConnector( *element ) || CBoardContext::IsLayer( *element ) || all[ i ] != GetNodeId( all[ i ] ) )
            continue;
        TBoardConnectorVector connections;
        GetConnections( all[ i ], BOARDDIRECTION_INPUT, CORE::CString(), connections );
        if ( connections.empty() )
            ids.push_back( all[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetReachable( UInt64 elementId, GUCEF::set< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    GUCEF::vector< UInt64 > open( 1, elementId );
    GUCEF::vector< UInt64 > targets;
    while ( !open.empty() )
    {
        const UInt64 current = open.back();
        open.pop_back();
        GetTargets( current, targets );
        for ( size_t i=0; i<targets.size(); ++i )
            if ( targets[ i ] != elementId && ids.insert( targets[ i ] ).second )
                open.push_back( targets[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetExclusivelyBelow( const GUCEF::set< UInt64 >& elementIds, GUCEF::set< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    for ( GUCEF::set< UInt64 >::const_iterator i = elementIds.begin(); i != elementIds.end(); ++i )
    {
        GUCEF::set< UInt64 > below;
        GetReachable( *i, below );
        ids.insert( below.begin(), below.end() );
    }
    for ( GUCEF::set< UInt64 >::const_iterator i = elementIds.begin(); i != elementIds.end(); ++i )
        ids.erase( *i );

    // a node that an outside one leads to stays, and so does what is below it
    GUCEF::vector< UInt64 > leaving;
    GUCEF::vector< UInt64 > neighbours;
    for ( GUCEF::set< UInt64 >::const_iterator i = ids.begin(); i != ids.end(); ++i )
    {
        GetSources( *i, neighbours );
        for ( size_t n=0; n<neighbours.size(); ++n )
        {
            if ( ids.end() == ids.find( neighbours[ n ] ) && elementIds.end() == elementIds.find( neighbours[ n ] ) )
            {
                leaving.push_back( *i );
                break;
            }
        }
    }
    while ( !leaving.empty() )
    {
        const UInt64 id = leaving.back();
        leaving.pop_back();
        if ( 0 == ids.erase( id ) )
            continue;
        GetTargets( id, neighbours );
        for ( size_t n=0; n<neighbours.size(); ++n )
            if ( ids.end() != ids.find( neighbours[ n ] ) )
                leaving.push_back( neighbours[ n ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphQuery::GetPathToRoots( UInt64 elementId, GUCEF::set< UInt64 >& elementIds, GUCEF::set< UInt64 >& connectorIds ) const
{GUCEF_TRACE;

    elementIds.clear();
    connectorIds.clear();
    const UInt64 start = GetNodeId( elementId );
    elementIds.insert( start );
    GUCEF::vector< UInt64 > open( 1, start );
    TBoardConnectorVector connections;
    while ( !open.empty() )
    {
        const UInt64 current = open.back();
        open.pop_back();
        GetConnections( current, BOARDDIRECTION_INPUT, CORE::CString(), connections );
        for ( size_t i=0; i<connections.size(); ++i )
        {
            connectorIds.insert( connections[ i ].GetId() );
            const UInt64 source = GetNodeId( connections[ i ].GetSource().GetElementId() );
            if ( 0 != source && elementIds.insert( source ).second )
                open.push_back( source );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBoardGraphQuery::WouldMakeCycle( UInt64 sourceId, UInt64 targetId, UInt64 ignoredConnectorId ) const
{GUCEF_TRACE;

    const UInt64 source = GetNodeId( sourceId );
    const UInt64 target = GetNodeId( targetId );
    if ( 0 == source || 0 == target )
        return false;
    if ( source == target )
        return true;
    GUCEF::set< UInt64 > seen;
    GUCEF::vector< UInt64 > open( 1, target );
    TBoardConnectorVector connections;
    while ( !open.empty() )
    {
        const UInt64 current = open.back();
        open.pop_back();
        GetConnections( current, BOARDDIRECTION_OUTPUT, CORE::CString(), connections );
        for ( size_t i=0; i<connections.size(); ++i )
        {
            if ( connections[ i ].GetId() == ignoredConnectorId )
                continue;
            const UInt64 next = GetNodeId( connections[ i ].GetTarget().GetElementId() );
            if ( next == source )
                return true;
            if ( 0 != next && seen.insert( next ).second )
                open.push_back( next );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

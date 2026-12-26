/*
 *  gucefVECTORGFX: the rules that hold for every connection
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#include "gucefVECTORGFX_CBoardConnectionRequest.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CBoardBuiltInConnectionRule.h"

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

/** Whether the end can be used; 'hasPort' says whether it names one */
bool
CheckEnd( const CBoardContext& context, const CSceneDocument& document, const CBoardConnectorEnd& end, CBoardPort& port, bool& hasPort, CBoardConnectionAnswer& answer )
{
    hasPort = false;
    if ( 0 == end.GetElementId() )
        return true;
    const CSceneElement* element = document.FindElement( end.GetElementId() );
    if ( GUCEF_NULL == element || CBoardContext::IsConnector( *element ) || CBoardContext::IsLayer( *element ) )
    {
        answer = CBoardConnectionAnswer::Refuse( "missing", "There is nothing to connect to" );
        return false;
    }
    const CBoardElementType* type = context.FindType( *element );
    if ( end.GetPortId().IsNULLOrEmpty() )
    {
        // a node with ports is connected by them, a shape at its sides
        if ( GUCEF_NULL != type && !type->GetPorts().empty() )
        {
            answer = CBoardConnectionAnswer::Refuse( "port", "\"" + type->GetName() + "\" is connected at its ports" );
            return false;
        }
        return true;
    }
    // the ports of a type that is not known are kept as they are
    if ( GUCEF_NULL == type )
        return true;
    if ( !context.FindPort( document, end.GetElementId(), end.GetPortId(), port ) )
    {
        answer = CBoardConnectionAnswer::Refuse( "missing", "\"" + type->GetName() + "\" has no port \"" + end.GetPortId() + "\"" );
        return false;
    }
    hasPort = true;
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
HasRoom( const CBoardGraphQuery& graph, const CBoardConnectorEnd& end, const CBoardPort& port, UInt64 replacedConnectorId )
{
    if ( 0 == port.GetCapacity() )
        return true;
    TBoardConnectorVector connections;
    graph.GetConnections( end.GetElementId(), port.GetDirection(), port.GetId(), connections );
    UInt32 count = 0;
    for ( size_t i=0; i<connections.size(); ++i )
        if ( connections[ i ].GetId() != replacedConnectorId )
            ++count;
    return count < port.GetCapacity();
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardBuiltInConnectionRule::CBoardBuiltInConnectionRule( void )
    : CIBoardConnectionRule()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardBuiltInConnectionRule::~CBoardBuiltInConnectionRule()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardConnectionAnswer
CBoardBuiltInConnectionRule::CheckConnection( const CBoardContext& context, const CBoardConnectionRequest& request ) const
{GUCEF_TRACE;

    const CSceneDocument* document = GUCEF_NULL != request.GetDocument() ? request.GetDocument() : context.GetDocument();
    if ( GUCEF_NULL == document )
        return CBoardConnectionAnswer::Refuse( "missing", "There is no document" );
    CBoardConnectionAnswer answer;
    CBoardPort source;
    CBoardPort target;
    bool hasSource = false;
    bool hasTarget = false;
    if ( !CheckEnd( context, *document, request.GetSource(), source, hasSource, answer ) ||
         !CheckEnd( context, *document, request.GetTarget(), target, hasTarget, answer ) )
        return answer;

    if ( ( hasSource && BOARDDIRECTION_OUTPUT != source.GetDirection() ) || ( hasTarget && BOARDDIRECTION_INPUT != target.GetDirection() ) )
        return CBoardConnectionAnswer::Refuse( "direction", "A connection goes from an output to an input" );
    if ( 0 != request.GetSource().GetElementId() && context.GetNodeId( *document, request.GetSource().GetElementId() ) == context.GetNodeId( *document, request.GetTarget().GetElementId() ) )
        return CBoardConnectionAnswer::Refuse( "self", "A node cannot be connected to itself" );
    if ( hasSource && hasTarget && !context.GetPortTypes().Fits( source.GetTypeId(), target.GetTypeId() ) )
        return CBoardConnectionAnswer::Refuse( "type", "The output \"" + source.GetName() + "\" does not fit the input \"" + target.GetName() + "\"" );

    const CBoardGraphQuery graph( *document );
    if ( hasSource && !HasRoom( graph, request.GetSource(), source, request.GetReplacedConnectorId() ) )
        return CBoardConnectionAnswer::Refuse( "capacity", "The output \"" + source.GetName() + "\" takes no more connections than " + CORE::ToString( source.GetCapacity() ) );
    if ( hasTarget && !HasRoom( graph, request.GetTarget(), target, request.GetReplacedConnectorId() ) )
        return CBoardConnectionAnswer::Refuse( "capacity", "The input \"" + target.GetName() + "\" takes no more connections than " + CORE::ToString( target.GetCapacity() ) );
    return answer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

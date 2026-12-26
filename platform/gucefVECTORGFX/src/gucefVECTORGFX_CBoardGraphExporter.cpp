/*
 *  gucefVECTORGFX: the graph of a board as data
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#include "gucefVECTORGFX_CBoardConnectionOrder.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#include "gucefVECTORGFX_CBoardElementType.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENESTORAGE_H
#include "gucefVECTORGFX_CSceneStorage.h"
#define GUCEF_VECTORGFX_CSCENESTORAGE_H
#endif /* GUCEF_VECTORGFX_CSCENESTORAGE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#include "gucefVECTORGFX_CBoardGraphExporter.h"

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

void
WriteEnd( CORE::CDataNode& node, const char* name, const CBoardConnectorEnd& end )
{
    if ( 0 != end.GetElementId() )
        node.SetAttribute( name, CSceneId::ToText( end.GetElementId() ) );
    if ( !end.GetPortId().IsNULLOrEmpty() )
        node.SetAttribute( CORE::CString( name ) + "Port", end.GetPortId() );
}

/*-------------------------------------------------------------------------*/

void
AddOutlineLine( const CORE::CString& text, UInt32 level, UInt64 id, CORE::CString::StringVector& lines, GUCEF::vector< UInt64 >& ids )
{
    CORE::CString line;
    for ( UInt32 i=0; i<level; ++i )
        line += "  ";
    lines.push_back( line + text );
    ids.push_back( id );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CBoardGraphExporter::Export( const CBoardContext& context, bool withPositions, CORE::CDataNode& graph )
{GUCEF_TRACE;

    if ( GUCEF_NULL == context.GetDocument() )
        return false;
    const CSceneDocument& document = *context.GetDocument();
    graph.Clear();
    graph.SetName( "graph" );
    CORE::CDataNode* nodes = graph.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* connections = graph.AddChild( "connections", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == nodes || GUCEF_NULL == connections )
        return false;
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CSceneElement& element = *document.FindElement( ids[ i ] );
        CBoardConnector connector;
        if ( CBoardConnector::FromElement( element, connector ) )
        {
            CORE::CDataNode* node = connections->AddChild( CORE::CString::Empty );
            if ( GUCEF_NULL == node )
                return false;
            node->SetAttribute( "id", CSceneId::ToText( ids[ i ] ) );
            WriteEnd( *node, "source", connector.GetSource() );
            WriteEnd( *node, "target", connector.GetTarget() );
            const UInt32 number = CBoardConnectionOrder::GetNumber( document, ids[ i ] );
            if ( number > 0 )
                node->SetAttribute( "number", number );
            if ( !connector.GetLabel().IsNULLOrEmpty() )
                node->SetAttribute( "text", connector.GetLabel() );
            continue;
        }
        const bool isAttachment = context.IsAttachment( element );
        if ( !isAttachment && !context.IsGraphNode( element ) )
            continue;
        CORE::CDataNode* node = nodes->AddChild( CORE::CString::Empty );
        if ( GUCEF_NULL == node )
            return false;
        node->SetAttribute( "id", CSceneId::ToText( ids[ i ] ) );
        node->SetAttribute( "type", element.GetTypeId() );
        if ( isAttachment )
            node->SetAttribute( "node", CSceneId::ToText( element.GetParentId() ) );
        const TScenePropertyMap& properties = element.GetProperties();
        for ( TScenePropertyMap::const_iterator n = properties.begin(); n != properties.end(); ++n )
        {
            const CORE::CString& name = (*n).first;
            if ( !CSceneProperties::IsCommon( name ) || name == CSceneProperties::Name || name == CSceneProperties::Text || name == CSceneProperties::ApplicationKey || name == CSceneProperties::Zone )
                CSceneStorage::WriteValue( (*n).second, name, *node );
        }
        Float64 x = 0.0;
        Float64 y = 0.0;
        if ( withPositions && !isAttachment && document.GetAbsolutePosition( ids[ i ], x, y ) )
        {
            CSceneStorage::WriteValue( CSceneValue::FromPair( x, y ), CSceneProperties::Position, *node );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoardGraphExporter::GetOutline( const CBoardContext& context, CORE::CString::StringVector& lines, GUCEF::vector< UInt64 >& ids )
{GUCEF_TRACE;

    lines.clear();
    ids.clear();
    if ( GUCEF_NULL == context.GetDocument() )
        return;
    const CSceneDocument& document = *context.GetDocument();
    const CBoardGraphQuery query( document );
    // the roots, then what no root leads to because it is in a circle
    GUCEF::vector< UInt64 > starts;
    query.GetRoots( starts );
    GUCEF::vector< UInt64 > all;
    document.GetElementIds( all );
    starts.insert( starts.end(), all.begin(), all.end() );
    GUCEF::set< UInt64 > written;
    typedef std::pair< UInt64, UInt32 > TStep;
    GUCEF::vector< TStep > steps;
    for ( size_t start=0; start<starts.size(); ++start )
    {
        const CSceneElement* first = document.FindElement( starts[ start ] );
        if ( GUCEF_NULL == first || !context.IsGraphNode( *first ) || written.end() != written.find( starts[ start ] ) )
            continue;
        steps.push_back( TStep( starts[ start ], 0 ) );
        while ( !steps.empty() )
        {
            const TStep step = steps.back();
            steps.pop_back();
            const CSceneElement* element = document.FindElement( step.first );
            if ( GUCEF_NULL == element )
                continue;
            const CORE::CString title = CBoardMeasure::GetTitle( context, *element );
            if ( !written.insert( step.first ).second )
            {
                AddOutlineLine( title + " (see above)", step.second, step.first, lines, ids );
                continue;
            }
            AddOutlineLine( title, step.second, step.first, lines, ids );
            GUCEF::vector< UInt64 > children;
            document.GetChildren( step.first, children );
            for ( size_t i=0; i<children.size(); ++i )
            {
                const CSceneElement* child = document.FindElement( children[ i ] );
                if ( GUCEF_NULL != child && context.IsAttachment( *child ) )
                    AddOutlineLine( "- " + CBoardMeasure::GetRowText( context, *child ), step.second + 1, children[ i ], lines, ids );
            }
            GUCEF::vector< UInt64 > targets;
            query.GetTargets( step.first, targets );
            for ( size_t i=targets.size(); i>0; --i )
                steps.push_back( TStep( targets[ i-1 ], step.second + 1 ) );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

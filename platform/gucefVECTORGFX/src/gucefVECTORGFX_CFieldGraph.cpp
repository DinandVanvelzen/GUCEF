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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefVECTORGFX_DrawingIo.h"

#ifndef GUCEF_VECTORGFX_CGFXGLOBAL_H
#include "gucefVECTORGFX_CGfxGlobal.h"
#define GUCEF_VECTORGFX_CGFXGLOBAL_H
#endif /* GUCEF_VECTORGFX_CGFXGLOBAL_H ? */

#include "gucefVECTORGFX_CFieldGraph.h"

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

CFieldGraph::CScratch::CScratch( void )
    : m_buffers() ,
      m_order() ,
      m_orderFor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFieldGraph::CFieldGraph( void )
    : m_nodes() ,
      m_ids() ,
      m_inputIndices() ,
      m_byId() ,
      m_outputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFieldGraph::~CFieldGraph()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CFieldGraph::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nodes.size(); ++i )
        GUCEF_DELETE m_nodes[ i ];
    m_nodes.clear();
    m_ids.clear();
    m_inputIndices.clear();
    m_byId.clear();
    m_outputs.clear();
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::RegisterNodeKind( const CORE::CString& kind, TNodeCreator creator )
{GUCEF_TRACE;

    return CGfxGlobal::Instance()->GetFieldNodeKindRegistry().Register( kind, creator );
}

/*-------------------------------------------------------------------------*/

void
CFieldGraph::GetNodeKinds( GUCEF::vector< CORE::CString >& kinds )
{GUCEF_TRACE;

    CGfxGlobal::Instance()->GetFieldNodeKindRegistry().GetKinds( kinds );
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::Read( const CORE::CDataNode& field, const CDrawingParameters& parameters )
{GUCEF_TRACE;

    Clear();
    CFieldReadContext context( parameters );
    const CORE::CDataNode* nodes = field.FindChild( "nodes" );
    for ( const CORE::CDataNode* node = GUCEF_NULL != nodes ? nodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != node; node = node->GetNext() )
    {
        const CORE::CString id = DrawingReadText( *node, "id" );
        const CORE::CString kind = DrawingReadText( *node, "kind" );
        CFieldNode* made = id.Length() == 0 || m_byId.find( id ) != m_byId.end() ? GUCEF_NULL : CGfxGlobal::Instance()->GetFieldNodeKindRegistry().Create( kind );
        if ( GUCEF_NULL == made )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: node '" << id << "' has no id, an unknown kind '" << kind << "' or an id used before" );
            Clear();
            return false;
        }
        m_byId[ id ] = (UInt32) m_nodes.size();
        m_nodes.push_back( made );
        m_ids.push_back( id );
        if ( !made->Read( *node, context ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: node '" << id << "' (" << kind << ") is not valid" );
            Clear();
            return false;
        }
    }

    // the inputs by index, checked for kind: a coordinate input must be the points or a node that gives points
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        GUCEF::vector< Int32 > indices;
        const GUCEF::vector< CORE::CString >& inputs = m_nodes[ n ]->GetInputs();
        for ( size_t i=0; i<inputs.size(); ++i )
        {
            if ( inputs[ i ].Length() == 0 )
            {
                if ( !m_nodes[ n ]->IsPointInput( (UInt32) i ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: node '" << m_ids[ n ] << "' misses an input" );
                    Clear();
                    return false;
                }
                indices.push_back( -1 );
                continue;
            }
            GUCEF::map< CORE::CString, UInt32 >::const_iterator f = m_byId.find( inputs[ i ] );
            if ( f == m_byId.end() || m_nodes[ f->second ]->GivesPoints() != m_nodes[ n ]->IsPointInput( (UInt32) i ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: node '" << m_ids[ n ] << "' reads '" << inputs[ i ] << "', which is not there or of the wrong kind" );
                Clear();
                return false;
            }
            indices.push_back( (Int32) f->second );
        }
        m_inputIndices.push_back( indices );
    }

    const CORE::CDataNode* outputs = field.FindChild( "outputs" );
    for ( UInt32 i=0; GUCEF_NULL != outputs && i<outputs->GetAttCount(); ++i )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = outputs->GetAttribute( i );
        if ( GUCEF_NULL == attribute )
            continue;
        const CORE::CString nodeId = attribute->second.AsString();
        GUCEF::map< CORE::CString, UInt32 >::const_iterator f = m_byId.find( nodeId );
        if ( f == m_byId.end() || m_nodes[ f->second ]->GivesPoints() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: the channel '" << attribute->first << "' names '" << nodeId << "', which is not a scalar node" );
            Clear();
            return false;
        }
        m_outputs[ attribute->first ] = f->second;
    }

    // no cycles
    GUCEF::vector< CORE::CString > all;
    GetChannels( all );
    GUCEF::vector< UInt32 > order;
    if ( !Order( all, order ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: the nodes read each other in a circle" );
        Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::HasChannel( const CORE::CString& channel ) const
{GUCEF_TRACE;

    return m_outputs.find( channel ) != m_outputs.end();
}

/*-------------------------------------------------------------------------*/

void
CFieldGraph::GetChannels( GUCEF::vector< CORE::CString >& channels ) const
{GUCEF_TRACE;

    channels.clear();
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_outputs.begin(); i != m_outputs.end(); ++i )
        channels.push_back( i->first );
}

/*-------------------------------------------------------------------------*/

UInt32
CFieldGraph::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::Visit( UInt32 index, GUCEF::vector< UInt8 >& state, GUCEF::vector< UInt32 >& order ) const
{GUCEF_TRACE;

    if ( 2 == state[ index ] )
        return true;
    if ( 1 == state[ index ] )
        return false;
    state[ index ] = 1;
    const GUCEF::vector< Int32 >& inputs = m_inputIndices[ index ];
    for ( size_t i=0; i<inputs.size(); ++i )
    {
        if ( inputs[ i ] >= 0 && !Visit( (UInt32) inputs[ i ], state, order ) )
            return false;
    }
    state[ index ] = 2;
    order.push_back( index );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::Order( const GUCEF::vector< CORE::CString >& channels, GUCEF::vector< UInt32 >& order ) const
{GUCEF_TRACE;

    order.clear();
    GUCEF::vector< UInt8 > state( m_nodes.size(), 0 );
    for ( size_t c=0; c<channels.size(); ++c )
    {
        GUCEF::map< CORE::CString, UInt32 >::const_iterator f = m_outputs.find( channels[ c ] );
        if ( f != m_outputs.end() && !Visit( f->second, state, order ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldGraph::Evaluate( const CFieldBatch& batch, const GUCEF::vector< CORE::CString >& channels, Float64* const* outputs, CScratch& scratch ) const
{GUCEF_TRACE;

    if ( scratch.m_orderFor != channels || scratch.m_buffers.size() != m_nodes.size() )
    {
        if ( !Order( channels, scratch.m_order ) )
            return false;
        scratch.m_orderFor = channels;
        scratch.m_buffers.resize( m_nodes.size() );
    }
    GUCEF::vector< const Float64* > inputs;
    for ( size_t o=0; o<scratch.m_order.size(); ++o )
    {
        const UInt32 n = scratch.m_order[ o ];
        GUCEF::vector< Float64 >& buffer = scratch.m_buffers[ n ];
        const size_t size = ( m_nodes[ n ]->GivesPoints() ? 3 : 1 ) * (size_t) batch.GetCount();
        if ( buffer.size() < size )
            buffer.resize( size );
        const GUCEF::vector< Int32 >& indices = m_inputIndices[ n ];
        inputs.resize( indices.size() );
        for ( size_t i=0; i<indices.size(); ++i )
            inputs[ i ] = indices[ i ] < 0 ? batch.GetPoints() : &scratch.m_buffers[ indices[ i ] ][ 0 ];
        if ( size > 0 )
            m_nodes[ n ]->Evaluate( batch, inputs.empty() ? GUCEF_NULL : &inputs[ 0 ], &buffer[ 0 ] );
    }
    for ( size_t c=0; c<channels.size(); ++c )
    {
        GUCEF::map< CORE::CString, UInt32 >::const_iterator f = m_outputs.find( channels[ c ] );
        if ( f == m_outputs.end() )
        {
            for ( UInt32 i=0; i<batch.GetCount(); ++i )
                outputs[ c ][ i ] = 0.0;
            continue;
        }
        const GUCEF::vector< Float64 >& buffer = scratch.m_buffers[ f->second ];
        for ( UInt32 i=0; i<batch.GetCount(); ++i )
            outputs[ c ][ i ] = buffer[ i ];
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

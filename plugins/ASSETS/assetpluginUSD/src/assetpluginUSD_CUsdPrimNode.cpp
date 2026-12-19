/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include <string.h>

#include "assetpluginUSD_CUsdPrimNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes of the text without the terminator */
static UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

CUsdPrimNode::CUsdPrimNode( void )
    : m_layerStack( GUCEF_NULL )
    , m_path()
    , m_arc( ARC_ROOT )
    , m_isLocal( false )
    , m_offset( 0 )
    , m_scale( 1 )
    , m_mapFrom()
    , m_mapTo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUsdLayerStack*
CUsdPrimNode::GetLayerStack( void ) const
{GUCEF_TRACE;

    return m_layerStack;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::SetLayerStack( const CUsdLayerStack* layerStack )
{GUCEF_TRACE;

    m_layerStack = layerStack;
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimNode::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::SetPath( const CUsdPath& path )
{GUCEF_TRACE;

    m_path = path;
}

/*-------------------------------------------------------------------------*/

CUsdPrimNode::EArc
CUsdPrimNode::GetArc( void ) const
{GUCEF_TRACE;

    return m_arc;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::SetArc( EArc arc )
{GUCEF_TRACE;

    m_arc = arc;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimNode::IsLocal( void ) const
{GUCEF_TRACE;

    return m_isLocal;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::SetIsLocal( bool isLocal )
{GUCEF_TRACE;

    m_isLocal = isLocal;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdPrimNode::GetOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdPrimNode::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::SetTimeMap( Float64 offset, Float64 scale )
{GUCEF_TRACE;

    m_offset = offset;
    m_scale = scale;
}

/*-------------------------------------------------------------------------*/

void
CUsdPrimNode::AddPathMap( const CUsdPath& from, const CUsdPath& to )
{GUCEF_TRACE;

    m_mapFrom.push_back( from );
    m_mapTo.push_back( to );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdPrimNode::GetPathMapCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mapFrom.size();
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimNode::GetPathMapFrom( UInt32 index ) const
{GUCEF_TRACE;

    return m_mapFrom[ index ];
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdPrimNode::GetPathMapTo( UInt32 index ) const
{GUCEF_TRACE;

    return m_mapTo[ index ];
}

/*-------------------------------------------------------------------------*/

/** Replaces the prefix 'from' of 'text' by 'to'; false when 'text' does not start with the path 'from' (the next character has to end an element) */
static bool
ReplacePrefix( const CORE::CString& text, const CORE::CString& from, const CORE::CString& to, CORE::CString& result )
{GUCEF_TRACE;

    const UInt32 fromLength = ByteLength( from );
    const UInt32 textLength = ByteLength( text );
    if ( fromLength > textLength || 0 != memcmp( text.C_String(), from.C_String(), fromLength ) )
        return false;
    if ( fromLength < textLength )
    {
        const char next = text.C_String()[ fromLength ];
        if ( '/' != next && '.' != next && '{' != next && '[' != next )
            return false;
    }
    CORE::CString rest( text.C_String() + fromLength, textLength - fromLength );
    if ( to == "/" && !rest.IsNULLOrEmpty() && '/' == rest[ 0 ] )
        result = rest;
    else
        result = to + rest;
    return true;
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPrimNode::MapToStage( const CUsdPath& authored ) const
{GUCEF_TRACE;

    CUsdPath current = authored;
    for ( size_t i=0; i<m_mapFrom.size(); ++i )
    {
        if ( m_mapFrom[ i ].IsAbsoluteRoot() && m_mapTo[ i ].IsAbsoluteRoot() )
            continue;
        CORE::CString result;
        if ( ReplacePrefix( current.GetText(), m_mapFrom[ i ].GetText(), m_mapTo[ i ].GetText(), result ) )
            current = CUsdPath( result );
    }
    return current;
}

/*-------------------------------------------------------------------------*/

CUsdPrimNode
CUsdPrimNode::MakeChild( const CORE::CString& name ) const
{GUCEF_TRACE;

    CUsdPrimNode child( *this );
    child.m_path = m_path.AppendChild( name );
    return child;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdPrimNode::GetKey( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL == m_layerStack ? CORE::CString::Empty : m_layerStack->GetIdentifier() ) + "|" + m_path.GetText();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

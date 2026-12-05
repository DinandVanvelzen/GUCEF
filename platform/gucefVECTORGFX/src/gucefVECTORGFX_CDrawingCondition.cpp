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

#include "gucefVECTORGFX_CDrawingCondition.h"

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

CDrawingCondition::CDrawingCondition( void )
    : m_clauses()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingCondition::~CDrawingCondition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDrawingCondition::Clear( void )
{GUCEF_TRACE;

    m_clauses.clear();
}

/*-------------------------------------------------------------------------*/

void
CDrawingCondition::Set( const CORE::CString& parameter, const CORE::CString& allowed )
{GUCEF_TRACE;

    SClause clause;
    clause.parameter = parameter;
    clause.negate = false;
    const char* t = allowed.C_String();
    const size_t length = allowed.ByteSize() > 0 ? allowed.ByteSize() - 1 : 0;
    size_t start = 0;
    if ( length > 0 && '!' == t[ 0 ] )
    {
        clause.negate = true;
        start = 1;
    }
    size_t i = start;
    for ( ; i<=length; ++i )
    {
        if ( i == length || '|' == t[ i ] )
        {
            GUCEF::vector< char > piece( t + start, t + i );
            piece.push_back( '\0' );
            clause.values.push_back( CORE::CString( &piece[ 0 ] ) );
            start = i + 1;
        }
    }

    for ( size_t c=0; c<m_clauses.size(); ++c )
    {
        if ( m_clauses[ c ].parameter == parameter )
        {
            m_clauses[ c ] = clause;
            return;
        }
    }
    // sorted by the name of the parameter, so equal conditions are equal however they were made
    size_t at = 0;
    while ( at < m_clauses.size() && m_clauses[ at ].parameter < parameter )
        ++at;
    m_clauses.insert( m_clauses.begin() + at, clause );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingCondition::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_clauses.empty();
}

/*-------------------------------------------------------------------------*/

bool
CDrawingCondition::Evaluate( const CDrawingParameters& parameters ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_clauses.size(); ++c )
    {
        const SClause& clause = m_clauses[ c ];
        CORE::CString value;
        parameters.Get( clause.parameter, value );
        bool listed = false;
        for ( size_t v=0; v<clause.values.size() && !listed; ++v )
            listed = clause.values[ v ] == value;
        if ( listed == clause.negate )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingCondition::operator==( const CDrawingCondition& other ) const
{GUCEF_TRACE;

    if ( m_clauses.size() != other.m_clauses.size() )
        return false;
    for ( size_t c=0; c<m_clauses.size(); ++c )
    {
        if ( m_clauses[ c ].parameter != other.m_clauses[ c ].parameter || m_clauses[ c ].negate != other.m_clauses[ c ].negate || m_clauses[ c ].values != other.m_clauses[ c ].values )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingCondition::Write( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_clauses.size(); ++c )
    {
        CORE::CString text = m_clauses[ c ].negate ? "!" : "";
        for ( size_t v=0; v<m_clauses[ c ].values.size(); ++v )
        {
            if ( v > 0 )
                text += "|";
            text += m_clauses[ c ].values[ v ];
        }
        node.SetAttribute( m_clauses[ c ].parameter, CORE::CVariant( text ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingCondition::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<node.GetAttCount(); ++i )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = node.GetAttribute( i );
        if ( GUCEF_NULL != attribute )
            Set( attribute->first, attribute->second.AsString() );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

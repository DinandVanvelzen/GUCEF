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

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#include "gucefVECTORGFX_DrawingIo.h"

#include "gucefVECTORGFX_CFieldReadContext.h"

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

CFieldReadContext::CFieldReadContext( const CDrawingParameters& parameters )
    : m_parameters( parameters )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CDrawingParameters&
CFieldReadContext::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFieldReadContext::Text( const CORE::CDataNode& node, const char* name, const CORE::CString& fallback ) const
{GUCEF_TRACE;

    if ( !node.IsAttribute( name ) )
        return fallback;
    const CORE::CString text = node.GetAttributeValue( name ).AsString( fallback );
    if ( text.Length() > 1 && '$' == text.C_String()[ 0 ] )
    {
        CORE::CString value;
        if ( m_parameters.Get( CORE::CString( text.C_String() + 1 ), value ) )
            return value;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: the parameter " << text << " of '" << CORE::CString( name ) << "' is not there" );
        return fallback;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CFieldReadContext::NumberFromText( const CORE::CString& text, Float64& value ) const
{GUCEF_TRACE;

    if ( text.Length() > 1 && '=' == text.C_String()[ 0 ] )
        return CDrawingValue::Evaluate( CORE::CString( text.C_String() + 1 ), m_parameters, value );
    if ( text.Length() > 1 && '$' == text.C_String()[ 0 ] )
    {
        CORE::CString resolved;
        if ( !m_parameters.Get( CORE::CString( text.C_String() + 1 ), resolved ) )
            return false;
        return NumberFromText( resolved, value );
    }
    return CSvgPathData::ParseNumber( text, value );
}

/*-------------------------------------------------------------------------*/

bool
CFieldReadContext::Number( const CORE::CDataNode& node, const char* name, Float64 fallback, Float64& value ) const
{GUCEF_TRACE;

    value = fallback;
    if ( !node.IsAttribute( name ) )
        return true;
    const CORE::CString text = node.GetAttributeValue( name ).AsString();
    if ( NumberFromText( text, value ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: '" << CORE::CString( name ) << "' is not a number: " << text );
    return false;
}

/*-------------------------------------------------------------------------*/

namespace {

void
SplitWords( const CORE::CString& text, GUCEF::vector< CORE::CString >& words )
{
    const char* at = text.C_String();
    while ( GUCEF_NULL != at && '\0' != *at )
    {
        while ( ' ' == *at || '\t' == *at || ',' == *at || '\n' == *at || '\r' == *at )
            ++at;
        const char* start = at;
        while ( '\0' != *at && ' ' != *at && '\t' != *at && ',' != *at && '\n' != *at && '\r' != *at )
            ++at;
        if ( at > start )
            words.push_back( CORE::CString( start, (UInt32) ( at - start ) ) );
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CFieldReadContext::Vector( const CORE::CDataNode& node, const char* name, const char* fallback, UInt32 count, Float64* values ) const
{GUCEF_TRACE;

    CORE::CString text = node.IsAttribute( name ) ? node.GetAttributeValue( name ).AsString() : CORE::CString( fallback );
    // a whole vector from one parameter: "$stretch"
    if ( text.Length() > 1 && '$' == text.C_String()[ 0 ] && text.HasChar( ' ' ) < 0 )
    {
        CORE::CString resolved;
        if ( m_parameters.Get( CORE::CString( text.C_String() + 1 ), resolved ) && resolved.HasChar( ' ' ) >= 0 )
            text = resolved;
    }
    GUCEF::vector< CORE::CString > words;
    SplitWords( text, words );
    if ( words.size() != count )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: '" << CORE::CString( name ) << "' needs " << CORE::ToString( count ) << " numbers: " << text );
        return false;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !NumberFromText( words[ i ], values[ i ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: '" << CORE::CString( name ) << "' has a value that is not a number: " << words[ i ] );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldReadContext::List( const CORE::CDataNode& node, const char* name, GUCEF::vector< CORE::CString >& words ) const
{GUCEF_TRACE;

    words.clear();
    if ( node.IsAttribute( name ) )
    {
        SplitWords( node.GetAttributeValue( name ).AsString(), words );
        return true;
    }
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return true;
    // an array of texts: the codecs give its entries as children with a value, or as attributes of the array node
    for ( UInt32 i=0; i<list->GetAttCount(); ++i )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = list->GetAttribute( i );
        if ( GUCEF_NULL != attribute )
            words.push_back( attribute->second.AsString() );
    }
    for ( const CORE::CDataNode* item = list->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
    {
        if ( !item->GetValue().IsNULLOrEmpty() )
            words.push_back( item->GetValue().AsString() );
        else
        if ( item->GetAttCount() == 1 )
            words.push_back( item->GetAttribute( 0 )->second.AsString() );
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

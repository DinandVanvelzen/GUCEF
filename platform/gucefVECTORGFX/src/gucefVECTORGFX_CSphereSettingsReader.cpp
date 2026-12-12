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

#include "gucefVECTORGFX_CSphereSettingsReader.h"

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

CSphereSettingsReader::CSphereSettingsReader( const CFieldReadContext& context )
    : m_c( context )
    , m_ok( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSphereSettingsReader::IsOk( void ) const
{GUCEF_TRACE;

    return m_ok;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereSettingsReader::Number( const CORE::CDataNode* node, const char* name, Float64 fallback )
{GUCEF_TRACE;

    Float64 v = fallback;
    if ( GUCEF_NULL != node && !m_c.Number( *node, name, fallback, v ) )
        m_ok = false;
    return v;
}

/*-------------------------------------------------------------------------*/

bool
CSphereSettingsReader::Flag( const CORE::CDataNode* node, const char* name, bool fallback )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node || !node->IsAttribute( name ) )
        return fallback;
    const CORE::CString text = m_c.Text( *node, name, fallback ? "1" : "0" ).Lowercase();
    if ( text == "true" || text == "yes" )
        return true;
    if ( text == "false" || text == "no" )
        return false;
    Float64 v = 0.0;
    if ( !m_c.NumberFromText( text, v ) )
    {
        m_ok = false;
        return fallback;
    }
    return v > 0.5;
}

/*-------------------------------------------------------------------------*/

TSphereColour
CSphereSettingsReader::Colour( const CORE::CDataNode* node, const char* name, const char* fallback )
{GUCEF_TRACE;

    const CORE::CString text = GUCEF_NULL != node ? m_c.Text( *node, name, fallback ) : CORE::CString( fallback );
    return Parse( text );
}

/*-------------------------------------------------------------------------*/

TSphereColour
CSphereSettingsReader::Parse( const CORE::CString& text )
{GUCEF_TRACE;

    SRgba8 c;
    if ( !CDrawingValue::ParseColour( text, c ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: not a colour: " << text );
        m_ok = false;
        return MakeSphereColour( 0.0, 0.0, 0.0 );
    }
    return MakeSphereColour( c.r / 255.0, c.g / 255.0, c.b / 255.0 );
}

/*-------------------------------------------------------------------------*/

void
CSphereSettingsReader::Stops( const CORE::CDataNode& node, const char* name, CSphereColourRamp& stops )
{GUCEF_TRACE;

    stops.Clear();
    if ( node.IsAttribute( name ) )
    {
        const CORE::CString text = m_c.Text( node, name, "" );
        GUCEF::vector< CORE::CString > words;
        const char* at = text.C_String();
        while ( GUCEF_NULL != at && '\0' != *at )
        {
            while ( ' ' == *at || '\t' == *at || ',' == *at )
                ++at;
            const char* start = at;
            while ( '\0' != *at && ' ' != *at && '\t' != *at && ',' != *at )
                ++at;
            if ( at > start )
                words.push_back( CORE::CString( start, (UInt32) ( at - start ) ) );
        }
        if ( 0 != words.size() % 2 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: colour stops need a position and a colour each: " << text );
            m_ok = false;
            return;
        }
        for ( size_t i=0; i<words.size(); i+=2 )
        {
            Float64 position = 0.0;
            if ( !m_c.NumberFromText( words[ i ], position ) )
            {
                m_ok = false;
                return;
            }
            stops.AddStop( position, Parse( words[ i + 1 ] ) );
        }
        return;
    }
    const CORE::CDataNode* list = node.FindChild( name );
    for ( const CORE::CDataNode* s = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != s; s = s->GetNext() )
    {
        const Float64 position = Number( s, "at", 0.0 );
        stops.AddStop( position, Colour( s, "colour", "#000000" ) );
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

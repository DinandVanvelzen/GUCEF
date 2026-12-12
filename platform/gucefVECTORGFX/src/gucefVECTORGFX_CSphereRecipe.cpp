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

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#include "gucefVECTORGFX_DrawingIo.h"
#define GUCEF_VECTORGFX_DRAWINGIO_H
#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */

#include "gucefVECTORGFX_CSphereRecipe.h"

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

CSphereRecipe::CSphereRecipe( void )
    : m_valid( false ) ,
      m_defaults() ,
      m_rules() ,
      m_sphere()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereRecipe::Clear( void )
{GUCEF_TRACE;

    m_valid = false;
    m_defaults.Clear();
    m_rules.clear();
    m_sphere.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CSphereRecipe::Read( const CORE::CDataNode& document )
{GUCEF_TRACE;

    Clear();
    if ( DrawingReadText( document, "format" ) != "gupvgfx" )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereRecipe: the document is not a drawing" );
        return false;
    }
    const CORE::CDataNode* params = document.FindChild( "params" );
    if ( GUCEF_NULL != params && !m_defaults.Read( *params ) )
        return false;
    const CORE::CDataNode* rules = document.FindChild( "rules" );
    for ( const CORE::CDataNode* rule = GUCEF_NULL != rules ? rules->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != rule; rule = rule->GetNext() )
    {
        SDrawingParameterRule parsed;
        const CORE::CDataNode* when = rule->FindChild( "when" );
        const CORE::CDataNode* set = rule->FindChild( "set" );
        if ( ( GUCEF_NULL != when && !parsed.when.Read( *when ) ) || GUCEF_NULL == set || !parsed.set.Read( *set ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereRecipe: a rule is not valid" );
            return false;
        }
        m_rules.push_back( parsed );
    }
    const CORE::CDataNode* nodes = document.FindChild( "nodes" );
    for ( const CORE::CDataNode* node = GUCEF_NULL != nodes ? nodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != node; node = node->GetNext() )
    {
        if ( DrawingReadText( *node, "type" ) == "sphere" )
        {
            m_sphere.Copy( *node );
            m_valid = true;
            return true;
        }
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereRecipe: the drawing has no sphere node" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRecipe::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

void
CSphereRecipe::ResolveParameters( const CDrawingParameters& caller, CDrawingParameters& parameters ) const
{GUCEF_TRACE;

    // as CDrawing::ResolveParameters
    CDrawingParameters seen( m_defaults );
    seen.Merge( caller );
    parameters = m_defaults;
    for ( size_t i=0; i<m_rules.size(); ++i )
    {
        if ( !m_rules[ i ].when.Evaluate( seen ) )
            continue;
        CDrawingParameters view( parameters );
        view.Merge( caller );
        const CDrawingParameters::TParameterMap& set = m_rules[ i ].set.GetMap();
        for ( CDrawingParameters::TParameterMap::const_iterator s = set.begin(); s != set.end(); ++s )
        {
            CORE::CString expanded;
            if ( s->second.HasSubstr( "$" ) >= 0 && CDrawingValue::Expand( s->second, view, expanded ) )
                parameters.Set( s->first, expanded );
            else
                parameters.Set( s->first, s->second );
        }
    }
    parameters.Merge( caller );
}

/*-------------------------------------------------------------------------*/

const CDrawingParameters&
CSphereRecipe::GetDefaults( void ) const
{GUCEF_TRACE;

    return m_defaults;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CSphereRecipe::GetSphereNode( void ) const
{GUCEF_TRACE;

    return m_sphere;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

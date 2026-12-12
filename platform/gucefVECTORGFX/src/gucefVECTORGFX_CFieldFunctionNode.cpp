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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CSPLITMIX64_H
#include "gucefMATH_CSplitMix64.h"
#define GUCEF_MATH_CSPLITMIX64_H
#endif /* GUCEF_MATH_CSPLITMIX64_H ? */

#ifndef GUCEF_MATH_CPERLINNOISE_H
#include "gucefMATH_CPerlinNoise.h"
#define GUCEF_MATH_CPERLINNOISE_H
#endif /* GUCEF_MATH_CPERLINNOISE_H ? */

#ifndef GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#include "gucefVECTORGFX_FieldFunctions.h"
#define GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_FIELDFUNCTIONS_H ? */

#include "gucefVECTORGFX_CFieldFunctionNode.h"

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

CFieldFunctionNode::CFieldFunctionNode( EFunction function )
    : m_function( function )
    , m_a( 0.0 )
    , m_b( 1.0 )
    , m_c( 0.0 )
    , m_d( 1.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldFunctionNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    const CORE::CString input = c.Text( node, "input", "" );
    if ( input.Length() == 0 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: a function node needs an input" );
        return false;
    }
    AddInput( input, false );
    switch ( m_function )
    {
        case FUNCTION_CLAMP: return c.Number( node, "min", 0.0, m_a ) && c.Number( node, "max", 1.0, m_b );
        case FUNCTION_ABS: return true;
        case FUNCTION_POW: return c.Number( node, "exponent", 1.0, m_a );
        case FUNCTION_SMOOTHSTEP: return c.Number( node, "edge0", 0.0, m_a ) && c.Number( node, "edge1", 1.0, m_b );
        case FUNCTION_REMAP:
        {
            Float64 from[ 2 ], to[ 2 ];
            if ( !c.Vector( node, "from", "-1 1", 2, from ) || !c.Vector( node, "to", "0 1", 2, to ) )
                return false;
            m_a = from[ 0 ]; m_b = from[ 1 ]; m_c = to[ 0 ]; m_d = to[ 1 ];
            return true;
        }
        case FUNCTION_CURVE:
        {
            const CORE::CDataNode* stops = node.FindChild( "stops" );
            for ( const CORE::CDataNode* s = GUCEF_NULL != stops ? stops->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != s; s = s->GetNext() )
            {
                Float64 at, value;
                if ( !c.Number( *s, "at", 0.0, at ) || !c.Number( *s, "value", 0.0, value ) )
                    return false;
                m_xs.push_back( at );
                m_ys.push_back( value );
            }
            return !m_xs.empty();
        }
        case FUNCTION_TERRACE: return c.Number( node, "steps", 6.0, m_a ) && c.Number( node, "sharpness", 0.6, m_b );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFieldFunctionNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* x = inputs[ 0 ];
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        const Float64 v = x[ i ];
        Float64 r = v;
        switch ( m_function )
        {
            case FUNCTION_CLAMP: r = Clamp( v, m_a, m_b ); break;
            case FUNCTION_ABS: r = fabs( v ); break;
            case FUNCTION_POW: r = ( v < 0.0 ? -1.0 : ( v > 0.0 ? 1.0 : 0.0 ) ) * pow( fabs( v ), m_a ); break;
            case FUNCTION_SMOOTHSTEP: r = Smooth( m_a, m_b, v ); break;
            case FUNCTION_REMAP: r = m_c + ( v - m_a ) * ( m_d - m_c ) / ( m_b - m_a ); break;
            case FUNCTION_CURVE: r = Interpolate( v ); break;
            case FUNCTION_TERRACE:
            {
                const Float64 s = v * m_a;
                const Float64 fl = floor( s );
                const Float64 fr = Clamp( ( s - fl - 0.5 ) * ( 1.0 + m_b * 8.0 ) + 0.5, 0.0, 1.0 );
                r = ( fl + fr ) / m_a;
                break;
            }
        }
        output[ i ] = r;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFunctionNode::Interpolate( Float64 x ) const
{GUCEF_TRACE;

    if ( x <= m_xs[ 0 ] )
        return m_ys[ 0 ];
    for ( size_t k=1; k<m_xs.size(); ++k )
    {
        if ( x <= m_xs[ k ] )
        {
            const Float64 span = m_xs[ k ] - m_xs[ k - 1 ];
            return span > 0.0 ? m_ys[ k - 1 ] + ( x - m_xs[ k - 1 ] ) * ( m_ys[ k ] - m_ys[ k - 1 ] ) / span : m_ys[ k ];
        }
    }
    return m_ys[ m_ys.size() - 1 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

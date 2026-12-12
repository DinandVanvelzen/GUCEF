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

#include "gucefVECTORGFX_CFieldCoordNode.h"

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

CFieldCoordNode::CFieldCoordNode( void )
    : m_axis( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldCoordNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    const CORE::CString axis = c.Text( node, "axis", "y" );
    if ( axis == "x" ) m_axis = 0;
    else if ( axis == "y" ) m_axis = 1;
    else if ( axis == "z" ) m_axis = 2;
    else if ( axis == "lat" ) m_axis = 3;
    else if ( axis == "lon" ) m_axis = 4;
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: unknown axis of coord: " << axis );
        return false;
    }
    AddInput( CORE::CString(), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldCoordNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* p = inputs[ 0 ];
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        Float64 l = LoadPoint( &p[ 3 * i ] ).GetLength();
        if ( l < 1e-9 )
            l = 1e-9;
        const Float64 x = p[ 3 * i ] / l, y = p[ 3 * i + 1 ] / l, z = p[ 3 * i + 2 ] / l;
        switch ( m_axis )
        {
            case 0: output[ i ] = x; break;
            case 1: output[ i ] = y; break;
            case 2: output[ i ] = z; break;
            case 3: output[ i ] = asin( Clamp( y, -1.0, 1.0 ) ) / ( FIELD_PI / 2.0 ); break;
            default: output[ i ] = atan2( x, z ) / FIELD_PI; break;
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

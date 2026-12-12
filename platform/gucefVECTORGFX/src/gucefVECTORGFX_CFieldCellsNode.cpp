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

#include "gucefVECTORGFX_CFieldCellsNode.h"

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

CFieldCellsNode::CFieldCellsNode( void )
    : m_frequency( 4.0 )
    , m_jitter( 0.9 )
    , m_seed( 2 )
    , m_output( OUTPUT_F1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldCellsNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    Float64 seed;
    if ( !c.Number( node, "frequency", 4.0, m_frequency ) || !c.Number( node, "jitter", 0.9, m_jitter ) || !c.Number( node, "seed", 2.0, seed ) )
        return false;
    m_seed = (UInt32) (Int64) seed;
    const CORE::CString output = c.Text( node, "output", "f1" );
    if ( output == "f1" ) m_output = OUTPUT_F1;
    else if ( output == "f2" ) m_output = OUTPUT_F2;
    else if ( output == "f2-f1" ) m_output = OUTPUT_F2F1;
    else if ( output == "id" ) m_output = OUTPUT_ID;
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: unknown output of cells: " << output );
        return false;
    }
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldCellsNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    static const Float64 means[ 4 ] = { 0.55, 0.85, 0.3, 0.5 };
    const Float64* q = inputs[ 0 ];
    // cells below about two pixels fade to their mean value: no shimmer, no aliasing
    Float64 fade = 1.0;
    if ( batch.GetMaxFrequency() > 0.0 && m_frequency > 0.5 * batch.GetMaxFrequency() )
        fade = Clamp( ( batch.GetMaxFrequency() - m_frequency ) / ( 0.5 * batch.GetMaxFrequency() ), 0.0, 1.0 );
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        Float64 f1, f2, id;
        CFieldNoise::Cells( q[ 3 * i ] * m_frequency, q[ 3 * i + 1 ] * m_frequency, q[ 3 * i + 2 ] * m_frequency, m_seed, m_jitter, f1, f2, id );
        Float64 v = OUTPUT_F1 == m_output ? f1 : ( OUTPUT_F2 == m_output ? f2 : ( OUTPUT_F2F1 == m_output ? f2 - f1 : id ) );
        if ( fade < 1.0 )
            v = means[ m_output ] + fade * ( v - means[ m_output ] );
        output[ i ] = v;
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

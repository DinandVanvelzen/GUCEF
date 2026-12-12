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

#include "gucefVECTORGFX_CFieldCombineNode.h"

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

CFieldCombineNode::CFieldCombineNode( EOperation operation )
    : m_operation( operation )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldCombineNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > inputs, weights;
    if ( !c.List( node, "inputs", inputs ) || !c.List( node, "weights", weights ) )
        return false;
    if ( inputs.empty() || ( !weights.empty() && weights.size() != inputs.size() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: a combining node needs inputs, and a weight for each input when it has weights" );
        return false;
    }
    for ( size_t i=0; i<inputs.size(); ++i )
    {
        Float64 w = 1.0;
        if ( !weights.empty() && !c.NumberFromText( weights[ i ], w ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: a weight is not a number: " << weights[ i ] );
            return false;
        }
        m_weights.push_back( w );
        AddInput( inputs[ i ], false );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldCombineNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        Float64 r = inputs[ 0 ][ i ] * m_weights[ 0 ];
        for ( size_t k=1; k<m_weights.size(); ++k )
        {
            const Float64 v = inputs[ k ][ i ] * m_weights[ k ];
            switch ( m_operation )
            {
                case OPERATION_ADD: r = r + v; break;
                case OPERATION_MUL: r = r * v; break;
                case OPERATION_MAX: r = v > r ? v : r; break;
                case OPERATION_MIN: r = v < r ? v : r; break;
            }
        }
        output[ i ] = r;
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

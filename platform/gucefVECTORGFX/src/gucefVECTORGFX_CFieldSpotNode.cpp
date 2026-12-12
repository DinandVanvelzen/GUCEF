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

#include "gucefVECTORGFX_CFieldSpotNode.h"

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

CFieldSpotNode::CFieldSpotNode( void )
    : m_radius( 0.2 )
{GUCEF_TRACE;

    m_centre[ 0 ] = 0.0; m_centre[ 1 ] = 0.0; m_centre[ 2 ] = 1.0;
    m_scale[ 0 ] = m_scale[ 1 ] = m_scale[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

bool
CFieldSpotNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    if ( !c.Vector( node, "centre", "0 0 1", 3, m_centre ) || !c.Vector( node, "scale", "1 1 1", 3, m_scale ) || !c.Number( node, "radius", 0.2, m_radius ) )
        return false;
    StorePoint( LoadPoint( m_centre ) / LoadPoint( m_centre ).GetLength(), m_centre );
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldSpotNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* q = inputs[ 0 ];
    const CVector3D centre = LoadPoint( m_centre );
    const CVector3D scale = LoadPoint( m_scale );
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        const CVector3D point = LoadPoint( &q[ 3 * i ] );
        Float64 l = point.GetLength();
        if ( l < 1e-9 )
            l = 1e-9;
        const Float64 r = Clamp( 1.0 - ( point / l - centre ).ComponentDivide( scale ).GetLength() / m_radius, 0.0, 1.0 );
        output[ i ] = r * r * ( 3.0 - 2.0 * r );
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

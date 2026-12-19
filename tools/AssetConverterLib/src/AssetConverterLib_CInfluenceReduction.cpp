/*
 *  AssetConverterLib: what reducing the influences of vertices costs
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

#include "AssetConverterLib_CInfluenceReduction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInfluenceReduction::CInfluenceReduction( void )
    : m_reducedVertices( 0 )
    , m_mostInfluences( 0 )
    , m_lostWeightSum( 0.0 )
    , m_lostWeightMax( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInfluenceReduction::Clear( void )
{GUCEF_TRACE;

    *this = CInfluenceReduction();
}

/*-------------------------------------------------------------------------*/

void
CInfluenceReduction::AddReducedVertex( UInt32 influences )
{GUCEF_TRACE;

    ++m_reducedVertices;
    if ( influences > m_mostInfluences )
        m_mostInfluences = influences;
}

/*-------------------------------------------------------------------------*/

void
CInfluenceReduction::AddLostWeight( Float32 part )
{GUCEF_TRACE;

    m_lostWeightSum += part;
    if ( part > m_lostWeightMax )
        m_lostWeightMax = part;
}

/*-------------------------------------------------------------------------*/

UInt32
CInfluenceReduction::GetReducedVertices( void ) const
{GUCEF_TRACE;

    return m_reducedVertices;
}

/*-------------------------------------------------------------------------*/

UInt32
CInfluenceReduction::GetMostInfluences( void ) const
{GUCEF_TRACE;

    return m_mostInfluences;
}

/*-------------------------------------------------------------------------*/

Float64
CInfluenceReduction::GetMeanLostWeight( void ) const
{GUCEF_TRACE;

    return m_reducedVertices > 0 ? m_lostWeightSum / (Float64) m_reducedVertices : 0.0;
}

/*-------------------------------------------------------------------------*/

Float32
CInfluenceReduction::GetMaxLostWeight( void ) const
{GUCEF_TRACE;

    return m_lostWeightMax;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

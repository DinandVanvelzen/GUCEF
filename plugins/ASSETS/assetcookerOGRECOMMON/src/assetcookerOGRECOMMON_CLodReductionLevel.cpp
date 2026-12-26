/*
 *  assetcookerOGRECOMMON: a generated level of detail of the reduction plan of a mesh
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

#include "assetcookerOGRECOMMON_CLodReductionLevel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodReductionLevel::CLodReductionLevel( void )
    : m_lodIndex( 0 )
    , m_target( 0.0f )
    , m_remaining( 0.0f )
    , m_height( 0.0f )
    , m_pixelError( 0.0f )
    , m_maxDeviation( 0.0f )
    , m_meshLevel( 0 )
    , m_measuresVertices( false )
    , m_heightStated( false )
    , m_weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CLodReductionLevel::GetLodIndex( void ) const
{GUCEF_TRACE;

    return m_lodIndex;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetLodIndex( UInt32 index )
{GUCEF_TRACE;

    m_lodIndex = index;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionLevel::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetTarget( Float32 part )
{GUCEF_TRACE;

    m_target = part;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionLevel::GetRemaining( void ) const
{GUCEF_TRACE;

    return m_remaining;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetRemaining( Float32 part )
{GUCEF_TRACE;

    m_remaining = part;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionLevel::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetHeight( Float32 height )
{GUCEF_TRACE;

    m_height = height;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionLevel::GetPixelError( void ) const
{GUCEF_TRACE;

    return m_pixelError;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetPixelError( Float32 pixels )
{GUCEF_TRACE;

    m_pixelError = pixels;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionLevel::GetMaxDeviation( void ) const
{GUCEF_TRACE;

    return m_maxDeviation;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetMaxDeviation( Float32 deviation )
{GUCEF_TRACE;

    m_maxDeviation = deviation;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CMeshSimplifyWeights&
CLodReductionLevel::GetWeights( void ) const
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetWeights( const ASSETCONVERTER::CMeshSimplifyWeights& weights )
{GUCEF_TRACE;

    m_weights = weights;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodReductionLevel::GetMeshLevel( void ) const
{GUCEF_TRACE;

    return m_meshLevel;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetMeshLevel( UInt32 level )
{GUCEF_TRACE;

    m_meshLevel = level;
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionLevel::MeasuresVertices( void ) const
{GUCEF_TRACE;

    return m_measuresVertices;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetMeasuresVertices( bool vertices )
{GUCEF_TRACE;

    m_measuresVertices = vertices;
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionLevel::IsHeightStated( void ) const
{GUCEF_TRACE;

    return m_heightStated;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionLevel::SetHeightStated( bool stated )
{GUCEF_TRACE;

    m_heightStated = stated;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

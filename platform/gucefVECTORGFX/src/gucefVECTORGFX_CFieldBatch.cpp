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

#include "gucefVECTORGFX_CFieldBatch.h"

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

CFieldBatch::CFieldBatch( void )
    : m_points( GUCEF_NULL )
    , m_count( 0 )
    , m_maxFrequency( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFieldBatch::CFieldBatch( const Float64* points, UInt32 count, Float64 maxFrequency )
    : m_points( points )
    , m_count( count )
    , m_maxFrequency( maxFrequency )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Float64*
CFieldBatch::GetPoints( void ) const
{GUCEF_TRACE;

    return m_points;
}

/*-------------------------------------------------------------------------*/

UInt32
CFieldBatch::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldBatch::GetMaxFrequency( void ) const
{GUCEF_TRACE;

    return m_maxFrequency;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

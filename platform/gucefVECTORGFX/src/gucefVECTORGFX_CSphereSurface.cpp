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

#include "gucefVECTORGFX_CSphereSurface.h"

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

const Float32 CSphereSurface::ColourRange = 4.0f;
const Float32 CSphereSurface::SlopeScale = 2048.0f;

/*-------------------------------------------------------------------------*/

CSphereSurface::CSphereSurface( void )
    : m_height( 0 ) ,
      m_width( 0 ) ,
      m_clouds( false ) ,
      m_texels() ,
      m_cloud()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereSurface::Clear( void )
{GUCEF_TRACE;

    m_height = 0;
    m_width = 0;
    m_clouds = false;
    GUCEF::vector< CTexel >().swap( m_texels );
    GUCEF::vector< UInt8 >().swap( m_cloud );
}

/*-------------------------------------------------------------------------*/

bool
CSphereSurface::Setup( UInt32 height, bool clouds )
{GUCEF_TRACE;

    Clear();
    if ( height < MinHeight || height > MaxHeight )
        return false;
    m_height = height;
    m_width = 2 * height;
    m_clouds = clouds;
    const CTexel zero;
    m_texels.assign( (size_t) m_width * m_height, zero );
    if ( clouds )
        m_cloud.assign( (size_t) m_width * m_height, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereSurface::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereSurface::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

bool
CSphereSurface::HasClouds( void ) const
{GUCEF_TRACE;

    return m_clouds;
}

/*-------------------------------------------------------------------------*/

UInt64
CSphereSurface::GetByteSize( void ) const
{GUCEF_TRACE;

    return (UInt64) m_texels.size() * sizeof( CTexel ) + m_cloud.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

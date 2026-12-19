/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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
#include <string.h>

#include "gucefLIGHTBAKE_CBakeMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeMaterial::CBakeMaterial( void )
    : m_albedoFactor( 0.8f, 0.8f, 0.8f )
    , m_emission( 0.0f, 0.0f, 0.0f )
    , m_alphaCutoff( 0.5f )
    , m_textureWidth( 0 )
    , m_textureHeight( 0 )
    , m_texture()
    , m_isEmissionTwoSided( false )
    , m_isAlphaMasked( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CBakeMaterial::SetAlbedoTexture( UInt32 width, UInt32 height, const Float32* rgba )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height || GUCEF_NULL == rgba )
    {
        m_textureWidth = 0;
        m_textureHeight = 0;
        m_texture.clear();
        return;
    }
    m_textureWidth = width;
    m_textureHeight = height;
    m_texture.assign( rgba, rgba + (size_t) width * height * 4 );
}

/*-------------------------------------------------------------------------*/

void
CBakeMaterial::SampleTexture( Float32 u, Float32 v, Float32 ( &rgba )[ 4 ] ) const
{GUCEF_TRACE;

    // bilinear filtering with texel centres at half integers and repeat addressing
    const Float32 x = u * (Float32) m_textureWidth - 0.5f;
    const Float32 y = v * (Float32) m_textureHeight - 0.5f;
    const Float32 fx = floorf( x );
    const Float32 fy = floorf( y );
    const Float32 tx = x - fx;
    const Float32 ty = y - fy;
    const Int64 w = (Int64) m_textureWidth;
    const Int64 h = (Int64) m_textureHeight;
    Int64 x0 = (Int64) fx % w; if ( x0 < 0 ) x0 += w;
    Int64 y0 = (Int64) fy % h; if ( y0 < 0 ) y0 += h;
    const Int64 x1 = ( x0 + 1 ) % w;
    const Int64 y1 = ( y0 + 1 ) % h;

    const Float32* t00 = &m_texture[ (size_t) ( y0 * w + x0 ) * 4 ];
    const Float32* t10 = &m_texture[ (size_t) ( y0 * w + x1 ) * 4 ];
    const Float32* t01 = &m_texture[ (size_t) ( y1 * w + x0 ) * 4 ];
    const Float32* t11 = &m_texture[ (size_t) ( y1 * w + x1 ) * 4 ];
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 top = t00[ c ] + ( t10[ c ] - t00[ c ] ) * tx;
        const Float32 bottom = t01[ c ] + ( t11[ c ] - t01[ c ] ) * tx;
        rgba[ c ] = top + ( bottom - top ) * ty;
    }
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeMaterial::EvaluateAlbedo( Float32 u, Float32 v ) const
{GUCEF_TRACE;

    if ( !HasAlbedoTexture() )
        return m_albedoFactor;

    Float32 rgba[ 4 ];
    SampleTexture( u, v, rgba );
    return TVector3( m_albedoFactor.x * rgba[ 0 ], m_albedoFactor.y * rgba[ 1 ], m_albedoFactor.z * rgba[ 2 ] );
}

/*-------------------------------------------------------------------------*/

Float32
CBakeMaterial::EvaluateOpacity( Float32 u, Float32 v ) const
{GUCEF_TRACE;

    if ( !HasAlbedoTexture() )
        return 1.0f;

    Float32 rgba[ 4 ];
    SampleTexture( u, v, rgba );
    return rgba[ 3 ];
}

/*-------------------------------------------------------------------------*/

bool
CBakeMaterial::IsOpaqueAt( Float32 u, Float32 v ) const
{GUCEF_TRACE;

    if ( !m_isAlphaMasked )
        return true;
    return EvaluateOpacity( u, v ) >= m_alphaCutoff;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

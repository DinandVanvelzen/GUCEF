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

#include "gucefLIGHTBAKE_CLightmapPage.h"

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

CLightmapPage::CLightmapPage( void )
    : m_width( 0 )
    , m_height( 0 )
    , m_coverage()
    , m_position()
    , m_normal()
    , m_geometricNormal()
    , m_radiance()
    , m_direction()
    , m_shadowMask()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CLightmapPage::Initialize( UInt32 width, UInt32 height, bool hasDirection, bool hasShadowMask )
{GUCEF_TRACE;

    m_width = width;
    m_height = height;
    const size_t texels = (size_t) width * height;
    m_coverage.assign( texels, 0 );
    m_position.assign( texels * 3, 0.0f );
    m_normal.assign( texels * 3, 0.0f );
    m_geometricNormal.assign( texels * 3, 0.0f );
    m_radiance.assign( texels * 3, 0.0f );
    m_direction.assign( hasDirection ? texels * 4 : 0, 0.0f );
    m_shadowMask.assign( hasShadowMask ? texels * MaxShadowMaskChannels : 0, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CLightmapPage::GetDirection( UInt32 texel, Float32 ( &xyzw )[ 4 ] ) const
{GUCEF_TRACE;

    const Float32* p = &m_direction[ (size_t) texel * 4 ];
    xyzw[ 0 ] = p[ 0 ]; xyzw[ 1 ] = p[ 1 ]; xyzw[ 2 ] = p[ 2 ]; xyzw[ 3 ] = p[ 3 ];
}

/*-------------------------------------------------------------------------*/

void
CLightmapPage::SetDirection( UInt32 texel, const Float32 ( &xyzw )[ 4 ] )
{GUCEF_TRACE;

    Float32* p = &m_direction[ (size_t) texel * 4 ];
    p[ 0 ] = xyzw[ 0 ]; p[ 1 ] = xyzw[ 1 ]; p[ 2 ] = xyzw[ 2 ]; p[ 3 ] = xyzw[ 3 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefVECTORGFX_CSphereGpuLayout.h"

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

CSphereGpuLayout::CSphereGpuLayout( void )
    : m_textureCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<CH_COUNT; ++c )
    {
        m_slot[ c ] = -1;
        m_wide[ c ] = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuLayout::Build( const CSphereShadingSettings& s )
{GUCEF_TRACE;

    bool used[ CH_COUNT ];
    for ( UInt32 c=0; c<CH_COUNT; ++c )
    {
        used[ c ] = false;
        m_slot[ c ] = -1;
        m_wide[ c ] = false;
    }
    if ( s.IsLuminous() )
    {
        used[ CH_GRAIN ] = true;
        used[ CH_SPOTS ] = true;
    }
    else
    {
        // the elevation and the overlay make the relief: their small differences need more than 8 bits
        used[ CH_ELEVATION ] = true;
        m_wide[ CH_ELEVATION ] = true;
        if ( s.GetOverlayElevation() != 0.0 )
        {
            used[ CH_OVERLAY ] = true;
            m_wide[ CH_OVERLAY ] = true;
        }
        used[ CH_HUMIDITY ] = !s.IsRampMode() || s.HasPolarCap();
        used[ CH_EMISSIVE ] = s.HasEmissive();
        used[ CH_TINT ] = s.HasTint();
        used[ CH_CLOUD ] = s.HasClouds();
        if ( s.IsRampMode() && s.GetRampChannelIndex() >= 0 )
        {
            const Int32 c = s.GetRampChannelIndex();
            if ( CH_HUMIDITY == c || CH_EMISSIVE == c || CH_TINT == c || CH_SHADE == c )
                used[ c ] = true;
        }
    }
    UInt32 next = 0;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        // the wide channels first, so that both of their bytes are in one texture
        for ( UInt32 c=0; c<CH_COUNT; ++c )
        {
            if ( !used[ c ] || !s.HasChannel( c ) || m_wide[ c ] != ( 0 == pass ) )
                continue;
            m_slot[ c ] = (Int32) next;
            next += m_wide[ c ] ? 2 : 1;
        }
    }
    m_textureCount = ( next + 3 ) / 4;
}

/*-------------------------------------------------------------------------*/

Int32
CSphereGpuLayout::GetSlot( UInt32 channel ) const
{GUCEF_TRACE;

    return channel < CH_COUNT ? m_slot[ channel ] : -1;
}

/*-------------------------------------------------------------------------*/

bool
CSphereGpuLayout::IsWide( UInt32 channel ) const
{GUCEF_TRACE;

    return channel < CH_COUNT && m_wide[ channel ];
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuLayout::GetTextureCount( void ) const
{GUCEF_TRACE;

    return m_textureCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefVECTORGFX_CBevelEffect.h"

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

CBevelEffect::CBevelEffect( void )
    : m_depth( 2.0 )
    , m_soften( 0.0 )
    , m_lightX( -0.70710678118654752 )
    , m_lightY( -0.70710678118654752 )
    , m_highlight( 255, 255, 255, 160 )
    , m_shade( 0, 0, 0, 160 )
    , m_strength( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetDepth( Float64 depth )
{GUCEF_TRACE;

    m_depth = depth;
}

/*-------------------------------------------------------------------------*/

Float64
CBevelEffect::GetDepth( void ) const
{GUCEF_TRACE;

    return m_depth;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetSoften( Float64 soften )
{GUCEF_TRACE;

    m_soften = soften;
}

/*-------------------------------------------------------------------------*/

Float64
CBevelEffect::GetSoften( void ) const
{GUCEF_TRACE;

    return m_soften;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetLightX( Float64 lightX )
{GUCEF_TRACE;

    m_lightX = lightX;
}

/*-------------------------------------------------------------------------*/

Float64
CBevelEffect::GetLightX( void ) const
{GUCEF_TRACE;

    return m_lightX;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetLightY( Float64 lightY )
{GUCEF_TRACE;

    m_lightY = lightY;
}

/*-------------------------------------------------------------------------*/

Float64
CBevelEffect::GetLightY( void ) const
{GUCEF_TRACE;

    return m_lightY;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetHighlight( const SRgba8& highlight )
{GUCEF_TRACE;

    m_highlight = highlight;
}

/*-------------------------------------------------------------------------*/

const SRgba8&
CBevelEffect::GetHighlight( void ) const
{GUCEF_TRACE;

    return m_highlight;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetShade( const SRgba8& shade )
{GUCEF_TRACE;

    m_shade = shade;
}

/*-------------------------------------------------------------------------*/

const SRgba8&
CBevelEffect::GetShade( void ) const
{GUCEF_TRACE;

    return m_shade;
}

/*-------------------------------------------------------------------------*/

void
CBevelEffect::SetStrength( Float32 strength )
{GUCEF_TRACE;

    m_strength = strength;
}

/*-------------------------------------------------------------------------*/

Float32
CBevelEffect::GetStrength( void ) const
{GUCEF_TRACE;

    return m_strength;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

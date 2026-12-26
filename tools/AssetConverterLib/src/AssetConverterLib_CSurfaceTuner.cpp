/*
 *  AssetConverterLib: makes the colours of a baked texture easier to read from above and from afar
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CSurfaceTuner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {
/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The highest point gets lighter by this part of what the lowest one gets darker */
const Float32 LighterPart = 0.5f;

Float32
Between( Float32 low, Float32 value, Float32 high )
{GUCEF_TRACE;

    return std::max( low, std::min( high, value ) );
}

void
AddStrength( CORE::CString& text, const char* name, Float32 strength )
{GUCEF_TRACE;

    if ( strength > 0.0f )
        text += ( text.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + name + " " + CORE::ToString( strength );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceTuner::CSurfaceTuner( const CSurfaceTransferSettings& settings )
    : m_colourOcclusion( Between( 0.0f, settings.m_colourOcclusion, 1.0f ) )
    , m_heightGradient( Between( 0.0f, settings.m_heightGradient, 1.0f ) )
    , m_curvature( Between( 0.0f, settings.m_curvature, 1.0f ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTuner::~CSurfaceTuner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTuner::IsActive( void ) const
{GUCEF_TRACE;

    return m_colourOcclusion > 0.0f || m_heightGradient > 0.0f || m_curvature > 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CSurfaceTuner::GetFactor( Float32 occlusion, Float32 height, Float32 curvature ) const
{GUCEF_TRACE;

    return ( 1.0f - m_colourOcclusion * ( 1.0f - Between( 0.0f, occlusion, 1.0f ) ) ) *
           ( 1.0f + m_heightGradient * ( ( 1.0f + LighterPart ) * Between( 0.0f, height, 1.0f ) - 1.0f ) ) *
           ( 1.0f + m_curvature * Between( -1.0f, curvature, 1.0f ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTuner::ToString( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    AddStrength( text, "occlusion", m_colourOcclusion );
    AddStrength( text, "height", m_heightGradient );
    AddStrength( text, "curvature", m_curvature );
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefVECTORGFX_CSphereInstance.h"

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

CSphereInstance::CSphereInstance( void )
    : m_baseRotation()
    , m_overlayRotation()
    , m_cloudRotation()
    , m_axisTilt()
    , m_liquidShift( 0.0 )
    , m_polarCapShift( 0.0 )
    , m_hueShift( 0.0 )
    , m_saturationScale( 1.0 )
    , m_rampShift( 0.0 )
    , m_rampScale( 1.0 )
    , m_cloudSpeed( 1.0 )
    , m_phase( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetBaseRotation( const CMatrix3D& baseRotation )
{GUCEF_TRACE;

    m_baseRotation = baseRotation;
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CSphereInstance::GetBaseRotation( void ) const
{GUCEF_TRACE;

    return m_baseRotation;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetOverlayRotation( const CMatrix3D& overlayRotation )
{GUCEF_TRACE;

    m_overlayRotation = overlayRotation;
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CSphereInstance::GetOverlayRotation( void ) const
{GUCEF_TRACE;

    return m_overlayRotation;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetCloudRotation( const CMatrix3D& cloudRotation )
{GUCEF_TRACE;

    m_cloudRotation = cloudRotation;
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CSphereInstance::GetCloudRotation( void ) const
{GUCEF_TRACE;

    return m_cloudRotation;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetAxisTilt( const CMatrix3D& axisTilt )
{GUCEF_TRACE;

    m_axisTilt = axisTilt;
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CSphereInstance::GetAxisTilt( void ) const
{GUCEF_TRACE;

    return m_axisTilt;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetLiquidShift( Float64 liquidShift )
{GUCEF_TRACE;

    m_liquidShift = liquidShift;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetLiquidShift( void ) const
{GUCEF_TRACE;

    return m_liquidShift;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetPolarCapShift( Float64 polarCapShift )
{GUCEF_TRACE;

    m_polarCapShift = polarCapShift;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetPolarCapShift( void ) const
{GUCEF_TRACE;

    return m_polarCapShift;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetHueShift( Float64 hueShift )
{GUCEF_TRACE;

    m_hueShift = hueShift;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetHueShift( void ) const
{GUCEF_TRACE;

    return m_hueShift;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetSaturationScale( Float64 saturationScale )
{GUCEF_TRACE;

    m_saturationScale = saturationScale;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetSaturationScale( void ) const
{GUCEF_TRACE;

    return m_saturationScale;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetRampShift( Float64 rampShift )
{GUCEF_TRACE;

    m_rampShift = rampShift;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetRampShift( void ) const
{GUCEF_TRACE;

    return m_rampShift;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetRampScale( Float64 rampScale )
{GUCEF_TRACE;

    m_rampScale = rampScale;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetRampScale( void ) const
{GUCEF_TRACE;

    return m_rampScale;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetCloudSpeed( Float64 cloudSpeed )
{GUCEF_TRACE;

    m_cloudSpeed = cloudSpeed;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetCloudSpeed( void ) const
{GUCEF_TRACE;

    return m_cloudSpeed;
}

/*-------------------------------------------------------------------------*/

void
CSphereInstance::SetPhase( Float64 phase )
{GUCEF_TRACE;

    m_phase = phase;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereInstance::GetPhase( void ) const
{GUCEF_TRACE;

    return m_phase;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetcookerOGRECOMMON: a level of detail of a cooked mesh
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

#include "assetcookerOGRECOMMON_CLodLevel.h"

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

CLodLevel::CLodLevel( void )
    : m_screenRelativeHeight( 0.0f )
    , m_manualMeshName()
    , m_reduction( 0.0f )
    , m_hysteresis( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CLodLevel::GetScreenRelativeHeight( void ) const
{GUCEF_TRACE;

    return m_screenRelativeHeight;
}

/*-------------------------------------------------------------------------*/

void
CLodLevel::SetScreenRelativeHeight( Float32 height )
{GUCEF_TRACE;

    m_screenRelativeHeight = height;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLodLevel::GetManualMeshName( void ) const
{GUCEF_TRACE;

    return m_manualMeshName;
}

/*-------------------------------------------------------------------------*/

void
CLodLevel::SetManualMeshName( const CORE::CString& name )
{GUCEF_TRACE;

    m_manualMeshName = name;
}

/*-------------------------------------------------------------------------*/

Float32
CLodLevel::GetReduction( void ) const
{GUCEF_TRACE;

    return m_reduction;
}

/*-------------------------------------------------------------------------*/

void
CLodLevel::SetReduction( Float32 reduction )
{GUCEF_TRACE;

    m_reduction = reduction;
}

/*-------------------------------------------------------------------------*/

Float32
CLodLevel::GetHysteresis( void ) const
{GUCEF_TRACE;

    return m_hysteresis;
}

/*-------------------------------------------------------------------------*/

void
CLodLevel::SetHysteresis( Float32 hysteresis )
{GUCEF_TRACE;

    m_hysteresis = hysteresis;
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

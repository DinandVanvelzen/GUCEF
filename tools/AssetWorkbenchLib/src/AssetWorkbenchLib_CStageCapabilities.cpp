/*
 *  AssetWorkbenchLib: what a stage backend can do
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

#include "AssetWorkbenchLib_CStageCapabilities.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageCapabilities::CStageCapabilities( void )
    : m_flags( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CStageCapabilities::Has( ECapability capability ) const
{GUCEF_TRACE;

    if ( (Int32) capability < 0 || capability >= CAPABILITY_COUNT )
        return false;
    return 0 != ( m_flags & ( 1u << (UInt32) capability ) );
}

/*-------------------------------------------------------------------------*/

void
CStageCapabilities::Set( ECapability capability, bool available )
{GUCEF_TRACE;

    if ( (Int32) capability < 0 || capability >= CAPABILITY_COUNT )
        return;
    if ( available )
        m_flags |= ( 1u << (UInt32) capability );
    else
        m_flags &= ~( 1u << (UInt32) capability );
}

/*-------------------------------------------------------------------------*/

void
CStageCapabilities::SetAll( void )
{GUCEF_TRACE;

    m_flags = ( 1u << (UInt32) CAPABILITY_COUNT ) - 1u;
}

/*-------------------------------------------------------------------------*/

void
CStageCapabilities::Clear( void )
{GUCEF_TRACE;

    m_flags = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageCapabilities::GetCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32) CAPABILITY_COUNT; ++i )
        if ( 0 != ( m_flags & ( 1u << i ) ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

const char*
CStageCapabilities::GetName( ECapability capability )
{GUCEF_TRACE;

    static const char* const names[ CAPABILITY_COUNT ] =
    {
        "directSourceImport",
        "sceneFiles",
        "materialPreview",
        "shadows",
        "skinWeightDisplay",
        "poseEditing",
        "particles",
        "effects",
        "multiView",
        "orthographic",
        "backgroundImage",
        "blockCompressedTextures",
        "forcedLod",
    };
    if ( (Int32) capability < 0 || capability >= CAPABILITY_COUNT )
        return "";
    return names[ capability ];
}

/*-------------------------------------------------------------------------*/

bool
CStageCapabilities::operator==( const CStageCapabilities& other ) const
{GUCEF_TRACE;

    return m_flags == other.m_flags;
}

/*-------------------------------------------------------------------------*/

bool
CStageCapabilities::operator!=( const CStageCapabilities& other ) const
{GUCEF_TRACE;

    return m_flags != other.m_flags;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL: Maps the resolved parameters of a material to a metal-roughness material of the scene by a table of rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H
#include "assetpluginUNREAL_CUnrealMaterialSlot.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMaterialSlot::CUnrealMaterialSlot( void )
    : m_known( false )
    , m_texture()
    , m_channel( -1 )
    , m_linear( true )
    , m_several( false )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        m_white[ c ] = 1.0f;
        m_black[ c ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialSlot::HasTexture( void ) const
{GUCEF_TRACE;

    return !m_texture.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlot
CUnrealMaterialSlot::Of( const CORE::CString& texture, Int32 channel, Float32 white )
{GUCEF_TRACE;

    CUnrealMaterialSlot slot = Constant( white );
    slot.m_texture = texture;
    slot.m_channel = channel;
    for ( UInt32 c=0; c<3; ++c )
        slot.m_black[ c ] = 0.0f;
    return slot;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlot
CUnrealMaterialSlot::Constant( Float32 value )
{GUCEF_TRACE;

    CUnrealMaterialSlot slot;
    slot.m_known = true;
    for ( UInt32 c=0; c<3; ++c )
        slot.m_white[ c ] = slot.m_black[ c ] = value;
    return slot;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

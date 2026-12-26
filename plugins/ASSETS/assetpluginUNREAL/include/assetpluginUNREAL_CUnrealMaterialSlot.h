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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What one output of a material graph (BaseColor, Roughness, ...) takes from the textures: a value per colour component
 *  that runs from 'black' to 'white' while the texel of one texture does. An output that takes nothing from a texture
 *  has the constant 'white'.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialSlot
{
    public:

    CUnrealMaterialSlot( void );

    bool HasTexture( void ) const;

    /** The slot of a texture that a name tells: 'white' in every component, 'black' 0 */
    static CUnrealMaterialSlot Of( const CORE::CString& texture, Int32 channel, Float32 white );

    static CUnrealMaterialSlot Constant( Float32 value );

    /** Whether the output is connected and was evaluated; the other members hold nothing otherwise */
    bool IsKnown( void ) const { return m_known; }
    void SetIsKnown( bool value ) { m_known = value; }

    /** Object path of the texture, empty for a constant */
    const CORE::CString& GetTexture( void ) const { return m_texture; }
    void SetTexture( const CORE::CString& value ) { m_texture = value; }

    /** The channel of the texture that drives the output, -1 when its colour does */
    Int32 GetChannel( void ) const { return m_channel; }
    void SetChannel( Int32 value ) { m_channel = value; }

    /** The output where the texture is 1; a scalar output has equal components */
    Float32 GetWhite( UInt32 index ) const { return m_white[ index ]; }
    void SetWhite( UInt32 index, Float32 value ) { m_white[ index ] = value; }

    /** The output where the texture is 0 */
    Float32 GetBlack( UInt32 index ) const { return m_black[ index ]; }
    void SetBlack( UInt32 index, Float32 value ) { m_black[ index ] = value; }

    /** Whether the output is half way where the texture is */
    bool IsLinear( void ) const { return m_linear; }
    void SetIsLinear( bool value ) { m_linear = value; }

    /** Whether other textures change the output too */
    bool HasOtherTextures( void ) const { return m_several; }
    void SetHasOtherTextures( bool value ) { m_several = value; }

    private:

    bool m_known;
    CORE::CString m_texture;
    Int32 m_channel;
    Float32 m_white[ 3 ];
    Float32 m_black[ 3 ];
    bool m_linear;
    bool m_several;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H ? */

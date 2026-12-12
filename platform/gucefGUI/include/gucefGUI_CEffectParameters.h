/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CEFFECTPARAMETERS_H
#define GUCEF_GUI_CEFFECTPARAMETERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The values one draw of an effect uses (CDrawSurface::DrawEffect()): the aliases of the textures, one per sampler of the effect
 *  in the order of its samplers (textures registered with CGUIContext::RegisterTexture()), and the numbers of its uniforms after each
 *  other, in the order and the sizes of its uniforms (CGuiEffect::GetValueCount()). Fill them with CGuiEffect::SetTexture() and
 *  CGuiEffect::SetUniform()
 */
class GUCEF_GUI_PUBLIC_CPP CEffectParameters
{
    public:

    typedef GUCEF::vector< CString > TTextureAliasVector;
    typedef GUCEF::vector< Float32 > TValueVector;

    CEffectParameters( void );

    TTextureAliasVector& GetTextures( void );

    const TTextureAliasVector& GetTextures( void ) const;

    TValueVector& GetValues( void );

    const TValueVector& GetValues( void ) const;

    bool operator==( const CEffectParameters& other ) const;

    bool operator!=( const CEffectParameters& other ) const;

    private:

    TTextureAliasVector m_textures;
    TValueVector m_values;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CEFFECTPARAMETERS_H ? */

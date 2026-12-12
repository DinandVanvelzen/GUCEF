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

#ifndef GUCEF_GUI_CTEXTUREDESCRIPTION_H
#define GUCEF_GUI_CTEXTUREDESCRIPTION_H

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
 *  What a texture for effects is (CGUIContext::RegisterTexture()): a 2D picture or the 6 faces of a cube, RGBA with 8 bits per
 *  channel. Unlike images, which are drawn as they are, textures are read by effects: filtered, with mipmaps, wrapped or clamped
 */
class GUCEF_GUI_PUBLIC_CPP CTextureDescription
{
    public:

    enum ETextureType
    {
        TEXTURETYPE_2D     = 0 ,
        TEXTURETYPE_CUBE   = 1     /**< 6 square faces in the order +X, -X, +Y, -Y, +Z, -Z (the GL order) */
    };
    typedef enum ETextureType TTextureType;

    CTextureDescription( void );

    /** 2D picture or cube */
    void SetType( TTextureType type );

    TTextureType GetType( void ) const;

    /** Bilinear sampling, else nearest */
    void SetLinear( bool linear );

    bool GetLinear( void ) const;

    /** Samples between the levels of detail; with 1 level the driver makes the smaller levels */
    void SetMipmaps( bool mipmaps );

    bool GetMipmaps( void ) const;

    /** 2D: the coordinates wrap around, else they are clamped to the edge */
    void SetRepeat( bool repeat );

    bool GetRepeat( void ) const;

    /** The levels of detail the pictures hold, each half the size of the one before (1: the full size only) */
    void SetLevels( UInt32 levels );

    UInt32 GetLevels( void ) const;

    private:

    TTextureType m_type;
    bool m_linear;
    bool m_mipmaps;
    bool m_repeat;
    UInt32 m_levels;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTEXTUREDESCRIPTION_H ? */

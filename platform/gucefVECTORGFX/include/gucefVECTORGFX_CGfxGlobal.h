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

#ifndef GUCEF_VECTORGFX_CGFXGLOBAL_H
#define GUCEF_VECTORGFX_CGFXGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGlyphOutlineRegistry;
class CFieldNodeKindRegistry;
class CModule;

/**
 *  Singleton providing access to the module wide systems of gucefVECTORGFX. It makes sure the global classes of the modules this
 *  module depends on exist first. Every module wide object of this module is owned here, so creation and release order is explicit.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CGfxGlobal
{
    public:

    /** The instance, created on first use. Thread safe */
    static CGfxGlobal* Instance( void );

    /** The glyph outline extractors of the plugins and the fonts that drawings use by name */
    CGlyphOutlineRegistry& GetGlyphOutlineRegistry( void );

    /** The kinds of node of field graphs */
    CFieldNodeKindRegistry& GetFieldNodeKindRegistry( void );

    private:

    friend class CModule;

    static void Deinstance( void );

    CGfxGlobal( void );
    CGfxGlobal( const CGfxGlobal& src );
    ~CGfxGlobal();
    CGfxGlobal& operator=( const CGfxGlobal& src );

    private:

    CGlyphOutlineRegistry* m_glyphOutlineRegistry;
    CFieldNodeKindRegistry* m_fieldNodeKindRegistry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CGFXGLOBAL_H ? */

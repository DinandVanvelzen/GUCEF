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

#ifndef GUCEF_VECTORGFX_CDRAWINGLOADER_H
#define GUCEF_VECTORGFX_CDRAWINGLOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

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


/**
 *  Reads drawings from files of the VFS and makes the fonts that they name available. The document is JSON, or XML when its first
 *  character is '<', read with the data store codec plugins that are loaded.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingLoader
{
    public:

    /** Reads the file at the VFS path as a drawing; false when it cannot be read or is not a valid drawing (the drawing is not changed then) */
    static bool Load( const CORE::CString& vfsPath, CDrawing& drawing );

    /** Reads a drawing from the bytes of a document */
    static bool Parse( const void* data, UInt32 size, CDrawing& drawing );

    /**
     *  Opens the fonts that the drawing names, from the paths in the drawing relative to the file the drawing came from ('vfsPath'),
     *  and registers each with CGlyphOutlineRegistry under its name unless a font of that name is registered already. Needs a loaded
     *  plugin that reads the font files. False when a font cannot be made.
     */
    static bool EnsureFonts( const CORE::CString& vfsPath, const CDrawing& drawing );

    private:

    CDrawingLoader( void );
    ~CDrawingLoader();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGLOADER_H ? */

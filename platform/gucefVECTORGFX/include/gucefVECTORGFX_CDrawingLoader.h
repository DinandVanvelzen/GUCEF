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
 *
 *  The 'use' nodes of a drawing name other drawings (a path relative to the file of the drawing, with .. allowed). Load() loads those too, with the ones they use in turn, and
 *  gives every node the drawing it places. A drawing that is used many times is read once per Load(). A drawing that uses itself, directly or through others, is refused (false, and
 *  an error in the log), and so is a chain of more than GUCEF_VECTORGFX_MAXUSEDEPTH drawings in drawings.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingLoader
{
    public:

    /**
     *  Where the drawings of 'use' nodes come from: reads the drawing at the VFS path without loading what it uses (the loader does that) and gives false when there is none.
     *  The default reads the files of the VFS.
     */
    typedef bool ( *TDrawingSource )( const CORE::CString& vfsPath, CDrawing& drawing, void* userData );

    /** Reads the file at the VFS path as a drawing, with the drawings it uses; false when it cannot be read, is not a valid drawing or its uses cannot be loaded (the drawing is not changed then) */
    static bool Load( const CORE::CString& vfsPath, CDrawing& drawing );

    /** Reads the file at the VFS path as a drawing and nothing else: the 'use' nodes of the drawing are left without drawings */
    static bool LoadSingle( const CORE::CString& vfsPath, CDrawing& drawing );

    /**
     *  Gives every 'use' node of the drawing (at 'vfsPath', the place that its relative paths start from) the drawing it names, from the source ('source' NULL is the files of the VFS).
     *  False when one of them cannot be loaded, a drawing is used by itself or the chain gets too deep; the nodes that could be resolved keep their drawings.
     */
    static bool ResolveUses( const CORE::CString& vfsPath, CDrawing& drawing, TDrawingSource source = GUCEF_NULL, void* userData = GUCEF_NULL );

    /** The path that a relative path names from the file at 'vfsPath': the folder of that file with the path after it, with '.' and '..' folded away */
    static CORE::CString MakePath( const CORE::CString& vfsPath, const CORE::CString& relativePath );

    /** Reads a drawing from the bytes of a document */
    static bool Parse( const void* data, UInt32 size, CDrawing& drawing );

    /**
     *  Reads the bytes of a document (XML or JSON, through the codec plugins of CORE) into a data tree and gives the document node: the root,
     *  or the only child of the root for a codec that puts the document under its root. For content that is no CDrawing, such as a CSphereRecipe.
     */
    static bool ParseDocument( const void* data, UInt32 size, CORE::CDataNode& document );

    /** Reads the file at the VFS path as a document, as ParseDocument() does; false when it cannot be read or parsed */
    static bool LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document );

    /**
     *  Opens the fonts that the drawing names, from the paths in the drawing relative to the file the drawing came from ('vfsPath'),
     *  and registers each with CGlyphOutlineRegistry under its name unless a font of that name is registered already. Needs a loaded
     *  plugin that reads the font files. False when a font cannot be made. The fonts of the drawings that the drawing uses are opened too, from the paths relative to their files.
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

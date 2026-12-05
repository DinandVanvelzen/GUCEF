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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#include "gucefVECTORGFX_CGfxGlobal.h"
#include "gucefVECTORGFX_CDrawingLoader.h"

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

bool
CDrawingLoader::Load( const CORE::CString& vfsPath, CDrawing& drawing )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, vfsPath, "rb" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: Cannot read the drawing " << vfsPath );
        return false;
    }
    if ( !Parse( content.GetConstBufferPtr(), content.GetDataSize(), drawing ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The file " << vfsPath << " is not a valid drawing" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::Parse( const void* data, UInt32 size, CDrawing& drawing )
{GUCEF_TRACE;

    if ( GUCEF_NULL == data || 0 == size )
        return false;
    const char* text = static_cast< const char* >( data );
    UInt32 first = 0;
    while ( first < size && ( ' ' == text[ first ] || '\t' == text[ first ] || '\r' == text[ first ] || '\n' == text[ first ] ) )
        ++first;
    // a byte order mark is not part of the document
    if ( size - first >= 3 && '\xEF' == text[ first ] && '\xBB' == text[ first + 1 ] && '\xBF' == text[ first + 2 ] )
        first += 3;
    const bool xml = first < size && '<' == text[ first ];

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( xml ? "xml" : "json", codec, false ) || codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The codec plugin for " << ( xml ? "XML" : "JSON" ) << " is not loaded" );
        return false;
    }
    CORE::CDynamicBuffer copy;
    copy.CopyFrom( size, data );
    CORE::CDynamicBufferAccess access( copy );
    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &access ) )
        return false;
    // a codec may give the document as the root or as its only child
    const CORE::CDataNode* document = &tree;
    if ( !tree.IsAttribute( "format" ) && 1 == tree.GetNrOfChildNodes() )
        document = *tree.ConstBegin();
    return drawing.Deserialize( *document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::EnsureFonts( const CORE::CString& vfsPath, const CDrawing& drawing )
{GUCEF_TRACE;

    CGlyphOutlineRegistry& registry = CGfxGlobal::Instance()->GetGlyphOutlineRegistry();

    // the folder of the drawing: everything up to the last slash
    CORE::CString folder;
    const char* p = vfsPath.C_String();
    const size_t length = vfsPath.ByteSize() > 0 ? vfsPath.ByteSize() - 1 : 0;
    size_t slash = length;
    while ( slash > 0 && '/' != p[ slash - 1 ] && '\\' != p[ slash - 1 ] )
        --slash;
    if ( slash > 0 )
    {
        GUCEF::vector< char > head( p, p + slash );
        head.push_back( '\0' );
        folder = CORE::CString( &head[ 0 ] );
    }

    bool ok = true;
    for ( CDrawing::TFontMap::const_iterator i = drawing.GetFonts().begin(); i != drawing.GetFonts().end(); ++i )
    {
        if ( !registry.FindFont( i->first ).IsNULL() )
            continue;
        const CORE::CString fontPath = folder + i->second;
        CORE::CDynamicBuffer fontData;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( fontData, fontPath, "rb" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: Cannot read the font " << fontPath << " of " << vfsPath );
            ok = false;
            continue;
        }
        TGlyphOutlineFontPtr font = registry.OpenFont( fontData );
        if ( font.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: No loaded plugin reads the font " << fontPath << " (is fontpluginFREETYPE loaded?; " << registry.GetExtractorCount() << " outline extractors are registered, the file has " << fontData.GetDataSize() << " bytes)" );
            ok = false;
            continue;
        }
        registry.RegisterFont( i->first, font );
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

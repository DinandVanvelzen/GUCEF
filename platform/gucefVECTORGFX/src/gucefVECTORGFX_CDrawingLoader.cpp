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

namespace {

/** The folder of a path: everything up to and with the last slash, empty when there is none */
CORE::CString
FolderOf( const CORE::CString& path )
{
    const char* p = path.C_String();
    const size_t length = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    size_t slash = length;
    while ( slash > 0 && '/' != p[ slash - 1 ] && '\\' != p[ slash - 1 ] )
        --slash;
    if ( 0 == slash )
        return CORE::CString();
    GUCEF::vector< char > head( p, p + slash );
    head.push_back( '\0' );
    return CORE::CString( &head[ 0 ] );
}

bool
ReadFileSource( const CORE::CString& vfsPath, CDrawing& drawing, void* )
{
    return CDrawingLoader::LoadSingle( vfsPath, drawing );
}

typedef GUCEF::map< CORE::CString, TDrawingNoLockPtr > TDrawingCache;
typedef GUCEF::vector< CORE::CString > TPathStack;

/**
 *  Loads the drawings the 'use' nodes name, with what they use in turn: 'cache' holds the drawings loaded so far by path, 'stack' the paths
 *  of the drawings being resolved, the one of 'nodes' last
 */
bool
ResolveNodes( CDrawingLoader::TDrawingSource source, void* userData, TDrawingCache& cache, TPathStack& stack,
              const CORE::CString& ownerPath, GUCEF::vector< CDrawingNode* >& nodes )
{GUCEF_TRACE;

    bool ok = true;
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        CDrawingNode& node = *nodes[ i ];
        if ( DRAWINGNODE_USE == node.kind )
        {
            const CORE::CString path = CDrawingLoader::MakePath( ownerPath, node.useDrawingPath );
            bool cycle = false;
            for ( size_t s=0; s<stack.size(); ++s )
                cycle = cycle || stack[ s ] == path;
            if ( cycle )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The drawing " << path << " uses itself (used from " << ownerPath << ")" );
                ok = false;
                continue;
            }
            if ( stack.size() > GUCEF_VECTORGFX_MAXUSEDEPTH )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The drawings use each other more than " << (UInt32) GUCEF_VECTORGFX_MAXUSEDEPTH << " levels deep at " << path << " (used from " << ownerPath << ")" );
                ok = false;
                continue;
            }
            TDrawingCache::iterator known = cache.find( path );
            if ( known == cache.end() )
            {
                TDrawingNoLockPtr used( GUCEF_NEW CDrawing() );
                if ( !source( path, *used, userData ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: Cannot load the drawing " << path << " that " << ownerPath << " uses" );
                    ok = false;
                    continue;
                }
                stack.push_back( path );
                const bool usedOk = ResolveNodes( source, userData, cache, stack, path, used->GetNodes() );
                stack.pop_back();
                ok = usedOk && ok;
                if ( !usedOk )
                    continue;
                known = cache.insert( std::make_pair( path, used ) ).first;
            }
            node.useDrawing = known->second;
            node.useResolvedPath = path;
        }
        ok = ResolveNodes( source, userData, cache, stack, ownerPath, node.children ) && ok;
    }
    return ok;
}

}

/*-------------------------------------------------------------------------*/

CORE::CString
CDrawingLoader::MakePath( const CORE::CString& vfsPath, const CORE::CString& relativePath )
{GUCEF_TRACE;

    // the pieces of the folder and of the relative path, '.' dropped and '..' taking the piece before it away
    const CORE::CString joined = ( relativePath.Length() > 0 && ( '/' == relativePath.C_String()[ 0 ] ) ) ? relativePath : FolderOf( vfsPath ) + relativePath;
    GUCEF::vector< CORE::CString > pieces;
    const char* t = joined.C_String();
    const size_t length = joined.ByteSize() > 0 ? joined.ByteSize() - 1 : 0;
    size_t start = 0;
    for ( size_t i=0; i<=length; ++i )
    {
        if ( i == length || '/' == t[ i ] || '\\' == t[ i ] )
        {
            if ( i > start )
            {
                GUCEF::vector< char > word( t + start, t + i );
                word.push_back( '\0' );
                const CORE::CString piece( &word[ 0 ] );
                if ( piece == ".." )
                {
                    if ( !pieces.empty() )
                        pieces.pop_back();
                }
                else if ( piece != "." )
                    pieces.push_back( piece );
            }
            start = i + 1;
        }
    }
    CORE::CString result = ( length > 0 && '/' == t[ 0 ] ) ? CORE::CString( "/" ) : CORE::CString();
    for ( size_t i=0; i<pieces.size(); ++i )
        result += ( i > 0 ? CORE::CString( "/" ) : CORE::CString() ) + pieces[ i ];
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::ResolveUses( const CORE::CString& vfsPath, CDrawing& drawing, TDrawingSource source, void* userData )
{GUCEF_TRACE;

    TDrawingCache cache;
    TPathStack stack;
    stack.push_back( vfsPath );
    return ResolveNodes( GUCEF_NULL != source ? source : &ReadFileSource, userData, cache, stack, vfsPath, drawing.GetNodes() );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::Load( const CORE::CString& vfsPath, CDrawing& drawing )
{GUCEF_TRACE;

    CDrawing read;
    if ( !LoadSingle( vfsPath, read ) )
        return false;
    if ( !ResolveUses( vfsPath, read ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The drawings that " << vfsPath << " uses cannot be loaded" );
        return false;
    }
    drawing = read;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::LoadSingle( const CORE::CString& vfsPath, CDrawing& drawing )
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
CDrawingLoader::ParseDocument( const void* data, UInt32 size, CORE::CDataNode& document )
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
    if ( !tree.IsAttribute( "format" ) && 1 == tree.GetNrOfChildNodes() )
        document = *(*tree.ConstBegin());
    else
        document = tree;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, vfsPath, "rb" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: Cannot read the document " << vfsPath );
        return false;
    }
    if ( !ParseDocument( content.GetConstBufferPtr(), content.GetDataSize(), document ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingLoader: The file " << vfsPath << " is not a valid document" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::Parse( const void* data, UInt32 size, CDrawing& drawing )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !ParseDocument( data, size, document ) )
        return false;
    return drawing.Deserialize( document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingLoader::EnsureFonts( const CORE::CString& vfsPath, const CDrawing& drawing )
{GUCEF_TRACE;

    CGlyphOutlineRegistry& registry = CGfxGlobal::Instance()->GetGlyphOutlineRegistry();

    // the folder of the drawing: everything up to the last slash
    const CORE::CString folder = FolderOf( vfsPath );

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

    // the fonts of the drawings that this one uses, named relative to their own files
    GUCEF::vector< const CDrawingNode* > pending;
    for ( UInt32 n=0; n<drawing.GetNodeCount(); ++n )
        pending.push_back( &drawing.GetNode( n ) );
    GUCEF::set< const CDrawing* > seen;
    while ( !pending.empty() )
    {
        const CDrawingNode* node = pending.back();
        pending.pop_back();
        for ( size_t c=0; c<node->children.size(); ++c )
            pending.push_back( node->children[ c ] );
        if ( DRAWINGNODE_USE == node->kind && !node->useDrawing.IsNULL() && seen.insert( node->useDrawing.GetPointer() ).second )
            ok = EnsureFonts( node->useResolvedPath, *node->useDrawing ) && ok;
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

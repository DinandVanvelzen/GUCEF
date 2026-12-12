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


#ifndef GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H
#define GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#include "gucefVECTORGFX_STextLayoutOptions.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#include "gucefVECTORGFX_STextLayoutResult.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H ? */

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

typedef CORE::CTSharedPtr< STextLayoutResult, MT::CNoLock >  TTextLayoutResultNoLockPtr;

/**
 *  Keeps the layouts that CTextLayout::Layout() made, so text that is drawn every frame in the same font, size and options costs a lookup.
 *  An entry is identified by the font (the object, not its name), the text and every option of the layout (the size, letter spacing, box
 *  width, alignment, line height and kerning, exactly: a size that differs by the last bit is another size).
 *
 *  - The cache holds on to the fonts of its entries, so a font that is replaced in the registry is not mistaken for the new one; an entry
 *    goes when the cache drops it or RemoveFont() is called.
 *  - Layouts are handed out as shared pointers: an evicted layout stays valid for whoever still holds it, and what a pointer points at is
 *    never changed.
 *  - Entries are dropped least recently used first when the layouts together take more than the budget.
 *  - Not thread safe: one cache per drawing thread, as CDrawingMeshCache.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CTextLayoutCache
{
    public:

    /** 'maxBytes' is the budget for the layouts that the cache holds on to */
    explicit CTextLayoutCache( UInt32 maxBytes = 1024 * 1024 );

    ~CTextLayoutCache();

    /** The layout of the text. Lays out on a miss; an empty pointer when there is no font or the layout fails (a failure is not kept) */
    TTextLayoutResultNoLockPtr Get( const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options );

    /** As above, with the font of that name in the registry; an empty pointer when the registry does not have it */
    TTextLayoutResultNoLockPtr Get( const CGlyphOutlineRegistry& registry, const CORE::CString& fontName, const CORE::CString& text, const STextLayoutOptions& options );

    /** The layout of an earlier Get() when it is still held; an empty pointer when not. Does not lay out */
    TTextLayoutResultNoLockPtr Find( const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options );

    /** Drops every entry of the font, for every size, text and option */
    void RemoveFont( const TGlyphOutlineFontPtr& font );

    void Clear( void );

    void SetMaxBytes( UInt32 maxBytes );

    UInt32 GetMaxBytes( void ) const;

    /** What the held layouts take together, in bytes */
    UInt32 GetByteSize( void ) const;

    UInt32 GetEntryCount( void ) const;

    UInt32 GetHitCount( void ) const;

    UInt32 GetMissCount( void ) const;

    private:

    CTextLayoutCache( const CTextLayoutCache& src );
    CTextLayoutCache& operator=( const CTextLayoutCache& src );

    struct SEntry
    {
        TGlyphOutlineFontPtr font;
        TTextLayoutResultNoLockPtr layout;
        UInt32 bytes;
        UInt64 lastUse;

        SEntry( void ) : font(), layout(), bytes( 0 ), lastUse( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;

    static void MakeKey( const CGlyphOutlineFont* font, const CORE::CString& text, const STextLayoutOptions& options, CORE::CString& key );
    static UInt32 SizeOf( const STextLayoutResult& layout );
    void Trim( const CORE::CString& keep );

    TEntryMap m_entries;
    CORE::CString m_key;
    UInt32 m_maxBytes;
    UInt32 m_bytes;
    UInt64 m_clock;
    UInt32 m_hits;
    UInt32 m_misses;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H ? */

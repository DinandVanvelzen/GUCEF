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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUT_H
#include "gucefVECTORGFX_CTextLayout.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUT_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUT_H ? */

#include "gucefVECTORGFX_CTextLayoutCache.h"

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

void
AppendNumber( CORE::CString& key, Float64 value )
{
    union { Float64 number; UInt64 bits; } u;
    u.number = value;
    key += CORE::UInt64ToString( u.bits );
    key += ',';
}

}

/*-------------------------------------------------------------------------*/

CTextLayoutCache::CTextLayoutCache( UInt32 maxBytes )
    : m_entries()        ,
      m_key()            ,
      m_maxBytes( maxBytes ) ,
      m_bytes( 0 )       ,
      m_clock( 0 )       ,
      m_hits( 0 )        ,
      m_misses( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextLayoutCache::~CTextLayoutCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextLayoutCache::MakeKey( const CGlyphOutlineFont* font, const CORE::CString& text, const STextLayoutOptions& options, CORE::CString& key )
{GUCEF_TRACE;

    // the unit separator keeps the parts from running into each other; the text is last as it can contain anything
    key = CORE::CString::Empty;
    key += CORE::UInt64ToString( (UInt64) reinterpret_cast< size_t >( font ) );
    key += '\x1f';
    AppendNumber( key, options.size );
    AppendNumber( key, options.letterSpacing );
    AppendNumber( key, options.boxWidth );
    AppendNumber( key, options.lineHeight );
    key += CORE::UInt32ToString( (UInt32) options.align );
    key += options.kerning ? 'k' : 'n';
    key += '\x1f';
    key += text;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::SizeOf( const STextLayoutResult& layout )
{GUCEF_TRACE;

    return (UInt32) ( sizeof( STextLayoutResult ) + layout.outline.GetCommandCount() + layout.outline.GetPointCount() * 2 * sizeof( Float64 ) );
}

/*-------------------------------------------------------------------------*/

TTextLayoutResultNoLockPtr
CTextLayoutCache::Find( const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options )
{GUCEF_TRACE;

    if ( font.IsNULL() )
        return TTextLayoutResultNoLockPtr();

    MakeKey( font.GetPointerAlways(), text, options, m_key );
    TEntryMap::iterator i = m_entries.find( m_key );
    if ( i == m_entries.end() )
        return TTextLayoutResultNoLockPtr();

    (*i).second.lastUse = ++m_clock;
    return (*i).second.layout;
}

/*-------------------------------------------------------------------------*/

TTextLayoutResultNoLockPtr
CTextLayoutCache::Get( const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options )
{GUCEF_TRACE;

    if ( font.IsNULL() )
        return TTextLayoutResultNoLockPtr();

    MakeKey( font.GetPointerAlways(), text, options, m_key );
    TEntryMap::iterator i = m_entries.find( m_key );
    if ( i != m_entries.end() )
    {
        ++m_hits;
        (*i).second.lastUse = ++m_clock;
        return (*i).second.layout;
    }

    ++m_misses;
    TTextLayoutResultNoLockPtr layout( GUCEF_NEW STextLayoutResult() );
    if ( !CTextLayout::Layout( *font, text, options, *layout ) )
        return TTextLayoutResultNoLockPtr();

    SEntry& entry = m_entries[ m_key ];
    entry.font = font;
    entry.layout = layout;
    entry.bytes = SizeOf( *layout );
    entry.lastUse = ++m_clock;
    m_bytes += entry.bytes;

    const CORE::CString keep = m_key;
    Trim( keep );
    return layout;
}

/*-------------------------------------------------------------------------*/

TTextLayoutResultNoLockPtr
CTextLayoutCache::Get( const CGlyphOutlineRegistry& registry, const CORE::CString& fontName, const CORE::CString& text, const STextLayoutOptions& options )
{GUCEF_TRACE;

    return Get( registry.FindFont( fontName ), text, options );
}

/*-------------------------------------------------------------------------*/

void
CTextLayoutCache::Trim( const CORE::CString& keep )
{GUCEF_TRACE;

    // the entry that was just made is kept even when it alone is over the budget
    while ( m_bytes > m_maxBytes && m_entries.size() > 1 )
    {
        TEntryMap::iterator oldest = m_entries.end();
        for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            if ( (*i).first == keep )
                continue;
            if ( oldest == m_entries.end() || (*i).second.lastUse < (*oldest).second.lastUse )
                oldest = i;
        }
        if ( oldest == m_entries.end() )
            return;
        m_bytes -= (*oldest).second.bytes;
        m_entries.erase( oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CTextLayoutCache::RemoveFont( const TGlyphOutlineFontPtr& font )
{GUCEF_TRACE;

    TEntryMap::iterator i = m_entries.begin();
    while ( i != m_entries.end() )
    {
        if ( (*i).second.font.GetPointerAlways() == font.GetPointerAlways() )
        {
            m_bytes -= (*i).second.bytes;
            m_entries.erase( i++ );
        }
        else
        {
            ++i;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTextLayoutCache::Clear( void )
{GUCEF_TRACE;

    m_entries.clear();
    m_bytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CTextLayoutCache::SetMaxBytes( UInt32 maxBytes )
{GUCEF_TRACE;

    m_maxBytes = maxBytes;
    Trim( CORE::CString() );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::GetMaxBytes( void ) const
{GUCEF_TRACE;

    return m_maxBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::GetByteSize( void ) const
{GUCEF_TRACE;

    return m_bytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::GetHitCount( void ) const
{GUCEF_TRACE;

    return m_hits;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextLayoutCache::GetMissCount( void ) const
{GUCEF_TRACE;

    return m_misses;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

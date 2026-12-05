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

#include "gucefMT_CScopeMutex.h"

#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"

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

CGlyphOutlineRegistry::CGlyphOutlineRegistry( void )
    : m_extractors() ,
      m_fonts()      ,
      m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGlyphOutlineRegistry::~CGlyphOutlineRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGlyphOutlineRegistry::RegisterExtractor( CGlyphOutlineExtractor* extractor )
{GUCEF_TRACE;

    if ( GUCEF_NULL == extractor )
        return false;
    MT::CScopeMutex lock( m_lock );
    const CORE::CString name = extractor->GetName();
    if ( m_extractors.find( name ) != m_extractors.end() )
        return false;
    m_extractors[ name ] = extractor;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGlyphOutlineRegistry::GetExtractorCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_extractors.size();
}

/*-------------------------------------------------------------------------*/

bool
CGlyphOutlineRegistry::UnregisterExtractor( const CORE::CString& name )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return 0 != m_extractors.erase( name );
}

/*-------------------------------------------------------------------------*/

bool
CGlyphOutlineRegistry::HasExtractors( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_extractors.empty();
}

/*-------------------------------------------------------------------------*/

TGlyphOutlineFontPtr
CGlyphOutlineRegistry::OpenFont( const CORE::CDynamicBuffer& fontData ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TExtractorMap::const_iterator i = m_extractors.begin(); i != m_extractors.end(); ++i )
    {
        if ( i->second->CanOpen( fontData ) )
        {
            TGlyphOutlineFontPtr font = i->second->Open( fontData );
            if ( !font.IsNULL() )
                return font;
        }
    }
    return TGlyphOutlineFontPtr();
}

/*-------------------------------------------------------------------------*/

bool
CGlyphOutlineRegistry::RegisterFont( const CORE::CString& name, const TGlyphOutlineFontPtr& font )
{GUCEF_TRACE;

    if ( font.IsNULL() || 0 == name.Length() )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_fonts[ name ] = font;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGlyphOutlineRegistry::UnregisterFont( const CORE::CString& name )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return 0 != m_fonts.erase( name );
}

/*-------------------------------------------------------------------------*/

TGlyphOutlineFontPtr
CGlyphOutlineRegistry::FindFont( const CORE::CString& name ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TFontMap::const_iterator i = m_fonts.find( name );
    return i == m_fonts.end() ? TGlyphOutlineFontPtr() : i->second;
}

/*-------------------------------------------------------------------------*/

CGlyphOutlineRegistry::TStringSet
CGlyphOutlineRegistry::GetFontNames( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStringSet names;
    for ( TFontMap::const_iterator i = m_fonts.begin(); i != m_fonts.end(); ++i )
        names.insert( i->first );
    return names;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

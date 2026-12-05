/*
 *  fontpluginFREETYPE: GUCEF GUI plugin that rasterizes TrueType and OpenType fonts with FreeType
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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "fontpluginFREETYPE_CFreeTypeGlyphOutlineFont.h"

#include "fontpluginFREETYPE_CFreeTypeGlyphOutlineExtractor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace FONTPLUGINFREETYPE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFreeTypeGlyphOutlineExtractor::CFreeTypeGlyphOutlineExtractor( void )
    : VECTORGFX::CGlyphOutlineExtractor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFreeTypeGlyphOutlineExtractor::~CFreeTypeGlyphOutlineExtractor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CFreeTypeGlyphOutlineExtractor::GetName( void ) const
{GUCEF_TRACE;

    return "FreeType";
}

/*-------------------------------------------------------------------------*/

bool
CFreeTypeGlyphOutlineExtractor::CanOpen( const CORE::CDynamicBuffer& fontData ) const
{GUCEF_TRACE;

    if ( fontData.GetDataSize() < 4 )
        return false;

    // TrueType, OpenType with CFF outlines, Apple TrueType, font collections
    const UInt8* tag = static_cast< const UInt8* >( fontData.GetConstBufferPtr() );
    return ( 0x00 == tag[ 0 ] && 0x01 == tag[ 1 ] && 0x00 == tag[ 2 ] && 0x00 == tag[ 3 ] ) ||
           0 == memcmp( tag, "OTTO", 4 ) ||
           0 == memcmp( tag, "true", 4 ) ||
           0 == memcmp( tag, "ttcf", 4 );
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TGlyphOutlineFontPtr
CFreeTypeGlyphOutlineExtractor::Open( const CORE::CDynamicBuffer& fontData )
{GUCEF_TRACE;

    if ( !CanOpen( fontData ) )
        return VECTORGFX::TGlyphOutlineFontPtr();
    CFreeTypeGlyphOutlineFont* font = GUCEF_NEW CFreeTypeGlyphOutlineFont( fontData );
    if ( !font->IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FreeTypeGlyphOutlineExtractor: Cannot read the font" );
        GUCEF_DELETE font;
        return VECTORGFX::TGlyphOutlineFontPtr();
    }
    return VECTORGFX::TGlyphOutlineFontPtr( font );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FONTPLUGINFREETYPE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

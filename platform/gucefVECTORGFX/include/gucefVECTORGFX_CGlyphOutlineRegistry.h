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

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H
#include "gucefVECTORGFX_CGlyphOutlineExtractor.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H ? */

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
 *  The extractors that the loaded plugins provide, and the fonts that were opened and given a name, which is how drawings refer to
 *  a font ("ui-bold"). The host reads the font data (from the VFS, say), opens it here and registers the font under the name.
 *  All calls are safe to make from several threads.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CGlyphOutlineRegistry
{
    public:

    typedef GUCEF::set< CORE::CString > TStringSet;

    CGlyphOutlineRegistry( void );

    ~CGlyphOutlineRegistry();

    /** The extractor stays the plugin's; false when its name is taken */
    bool RegisterExtractor( CGlyphOutlineExtractor* extractor );

    /** How many extractors are registered */
    UInt32 GetExtractorCount( void ) const;

    bool UnregisterExtractor( const CORE::CString& name );

    bool HasExtractors( void ) const;

    /** Opens the font data with the first extractor that can read it; NULL when none can */
    TGlyphOutlineFontPtr OpenFont( const CORE::CDynamicBuffer& fontData ) const;

    /** Gives an opened font a name, replacing the font that had it */
    bool RegisterFont( const CORE::CString& name, const TGlyphOutlineFontPtr& font );

    bool UnregisterFont( const CORE::CString& name );

    /** The font of the name, NULL pointer when there is none */
    TGlyphOutlineFontPtr FindFont( const CORE::CString& name ) const;

    TStringSet GetFontNames( void ) const;

    private:

    CGlyphOutlineRegistry( const CGlyphOutlineRegistry& src );
    CGlyphOutlineRegistry& operator=( const CGlyphOutlineRegistry& src );

    private:

    typedef GUCEF::map< CORE::CString, CGlyphOutlineExtractor* >  TExtractorMap;
    typedef GUCEF::map< CORE::CString, TGlyphOutlineFontPtr >     TFontMap;

    TExtractorMap m_extractors;
    TFontMap m_fonts;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

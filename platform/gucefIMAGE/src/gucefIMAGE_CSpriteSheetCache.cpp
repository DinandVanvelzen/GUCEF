/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#include "gucefIMAGE_CSpriteSheetCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt64 CSpriteSheetCache::DefaultBudgetInBytes = (UInt64) 96 * 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheetCache::CSpriteSheetCache( CISpriteSheetSource& source, UInt64 budgetInBytes )
    : m_source( source )
    , m_budget( budgetInBytes )
    , m_used( 0 )
    , m_held( 0 )
    , m_useCounter( 0 )
    , m_pages()
    , m_heldSheets()
    , m_sets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheetCache::~CSpriteSheetCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::SetBudgetInBytes( UInt64 budgetInBytes )
{GUCEF_TRACE;

    m_budget = budgetInBytes;
    MakeRoom( 0 );
}

/*-------------------------------------------------------------------------*/

UInt64
CSpriteSheetCache::GetBudgetInBytes( void ) const
{GUCEF_TRACE;

    return m_budget;
}

/*-------------------------------------------------------------------------*/

UInt64
CSpriteSheetCache::GetUsedBytes( void ) const
{GUCEF_TRACE;

    return m_used;
}

/*-------------------------------------------------------------------------*/

UInt64
CSpriteSheetCache::GetHeldBytes( void ) const
{GUCEF_TRACE;

    return m_held;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetCache::HasPage( const CORE::CString& pagePath ) const
{GUCEF_TRACE;

    const TPageMap::const_iterator i = m_pages.find( pagePath );
    return i != m_pages.end() && !(*i).second.pixels.IsNULL();
}

/*-------------------------------------------------------------------------*/

TSpriteSheetSetPtr
CSpriteSheetCache::GetSheets( const CORE::CString& path, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    const TSetMap::const_iterator known = m_sets.find( path );
    if ( known != m_sets.end() )
        return (*known).second;
    TSpriteSheetSetPtr sheets( GUCEF_NEW CSpriteSheetSet() );
    if ( !sheets->Load( path, m_source, reason ) )
        return TSpriteSheetSetPtr();
    m_sets[ path ] = sheets;
    return sheets;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetCache::ChooseTier( const CSpriteSheetSet& sheets, UInt32 width, UInt32 height, UInt32& tier ) const
{GUCEF_TRACE;

    const UInt64 room = m_held < m_budget ? m_budget - m_held : 0;
    tier = sheets.GetTierForSize( width, height );
    for ( ;; )
    {
        const CSpriteSheet* sheet = sheets.GetTier( tier );
        if ( GUCEF_NULL == sheet )
            return false;
        // the memory of a sheet that is held already is counted already
        if ( sheet->GetSizeInBytes() <= room || m_heldSheets.find( sheet->GetPath() ) != m_heldSheets.end() )
            return true;
        if ( 0 == tier )
            return false;
        --tier;
    }
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::Hold( const CSpriteSheet& sheet )
{GUCEF_TRACE;

    SHeldSheet& held = m_heldSheets[ sheet.GetPath() ];
    if ( 0 == held.holds )
    {
        held.bytes = sheet.GetSizeInBytes();
        m_held += held.bytes;
    }
    ++held.holds;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::Release( const CSpriteSheet& sheet )
{GUCEF_TRACE;

    const THeldMap::iterator i = m_heldSheets.find( sheet.GetPath() );
    if ( i == m_heldSheets.end() || --(*i).second.holds > 0 )
        return;
    m_held -= (*i).second.bytes;
    m_heldSheets.erase( i );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetCache::LockPage( const CSpriteSheet& sheet, UInt32 page, TPixelMapPtr& pixels, CORE::CString& reason )
{GUCEF_TRACE;

    const CSpriteSheet::SPage* wanted = sheet.GetPage( page );
    if ( GUCEF_NULL == wanted )
    {
        reason = "the sheet \"" + sheet.GetPath() + "\" has no page " + CORE::UInt32ToString( page );
        return false;
    }
    TPageMap::iterator i = m_pages.find( wanted->path );
    if ( i == m_pages.end() )
    {
        const UInt64 bytes = sheet.GetPageSizeInBytes( page );
        UInt64 locked = 0;
        for ( TPageMap::const_iterator p = m_pages.begin(); p != m_pages.end(); ++p )
        {
            if ( (*p).second.locks > 0 )
                locked += (*p).second.bytes;
        }
        if ( locked + bytes > m_budget )
        {
            reason = "the page \"" + wanted->path + "\" takes " + CORE::UInt64ToString( bytes ) + " bytes and the pages in use take " + CORE::UInt64ToString( locked ) +
                     " of the budget of " + CORE::UInt64ToString( m_budget );
            return false;
        }
        MakeRoom( bytes );
        i = m_pages.insert( TPageMap::value_type( wanted->path, SPageEntry() ) ).first;
        SPageEntry& entry = (*i).second;
        if ( Decode( *wanted, entry.pixels, entry.problem ) )
        {
            entry.bytes = bytes;
            m_used += bytes;
            OnPageLoaded( (*i).first, entry.pixels );
        }
        else
        {
            entry.pixels.Unlink();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpriteSheetCache: " << entry.problem );
        }
    }
    SPageEntry& entry = (*i).second;
    if ( entry.pixels.IsNULL() )
    {
        reason = entry.problem;
        return false;
    }
    entry.lastUse = ++m_useCounter;
    ++entry.locks;
    pixels = entry.pixels;
    reason.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::UnlockPage( const CSpriteSheet& sheet, UInt32 page )
{GUCEF_TRACE;

    const CSpriteSheet::SPage* locked = sheet.GetPage( page );
    if ( GUCEF_NULL == locked )
        return;
    const TPageMap::iterator i = m_pages.find( locked->path );
    if ( i == m_pages.end() || 0 == (*i).second.locks )
        return;
    // it was in use until this moment
    (*i).second.lastUse = ++m_useCounter;
    if ( 0 == --(*i).second.locks )
        MakeRoom( 0 );
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::DropUnused( void )
{GUCEF_TRACE;

    for ( TPageMap::iterator i = m_pages.begin(); i != m_pages.end(); )
    {
        const TPageMap::iterator current = i++;
        if ( (*current).second.locks > 0 )
            continue;
        if ( !(*current).second.pixels.IsNULL() )
        {
            OnPageDropped( (*current).first );
            m_used -= (*current).second.bytes;
        }
        m_pages.erase( current );
    }
    for ( TSetMap::iterator i = m_sets.begin(); i != m_sets.end(); )
    {
        const TSetMap::iterator current = i++;
        if ( (*current).second.GetReferenceCount() < 2 )
            m_sets.erase( current );
    }
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::OnPageLoaded( const CORE::CString& pagePath, const TPixelMapPtr& pixels )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::OnPageDropped( const CORE::CString& pagePath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetCache::Decode( const CSpriteSheet::SPage& page, TPixelMapPtr& pixels, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString type = CORE::ExtractFileExtention( page.path ).Lowercase();
    CImageCodecCapabilities::SImageCodecInfo codec;
    if ( !CImageCodecCapabilities::TryGetCodec( type, codec ) || !codec.canDecode )
    {
        reason = "there is no codec that reads \"" + page.path + "\": load an image codec plugin that reads " + type;
        return false;
    }
    CORE::CDynamicBuffer bytes;
    if ( !m_source.GetFile( page.path, bytes ) || 0 == bytes.GetDataSize() )
    {
        reason = "the page \"" + page.path + "\" is missing";
        return false;
    }
    CORE::CDynamicBufferAccess access( &bytes, false );
    CImage image;
    if ( !image.Load( access, type, true, false ) || !image.TryGetPixelMap( 0, 0, pixels ) || pixels.IsNULL() )
    {
        reason = "the page \"" + page.path + "\" cannot be read as " + type;
        return false;
    }
    if ( pixels->GetWidthInPixels() != page.width || pixels->GetHeightInPixels() != page.height )
    {
        reason = "the page \"" + page.path + "\" is " + CORE::UInt32ToString( pixels->GetWidthInPixels() ) + " x " + CORE::UInt32ToString( pixels->GetHeightInPixels() ) +
                 " pixels, its sheet says " + CORE::UInt32ToString( page.width ) + " x " + CORE::UInt32ToString( page.height );
        return false;
    }
    if ( ( PSF_RGBA != pixels->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != pixels->GetPixelComponentDataType() ) && !pixels->ConvertFormatTo( PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
    {
        reason = "the page \"" + page.path + "\" cannot be made RGBA";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetCache::MakeRoom( UInt64 extraBytes )
{GUCEF_TRACE;

    while ( m_used + extraBytes > m_budget )
    {
        TPageMap::iterator oldest = m_pages.end();
        for ( TPageMap::iterator i = m_pages.begin(); i != m_pages.end(); ++i )
        {
            if ( 0 == (*i).second.locks && !(*i).second.pixels.IsNULL() && ( oldest == m_pages.end() || (*i).second.lastUse < (*oldest).second.lastUse ) )
                oldest = i;
        }
        if ( oldest == m_pages.end() )
            return;
        OnPageDropped( (*oldest).first );
        m_used -= (*oldest).second.bytes;
        m_pages.erase( oldest );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

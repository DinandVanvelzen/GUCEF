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

#ifndef GUCEF_IMAGE_CSPRITESHEETCACHE_H
#define GUCEF_IMAGE_CSPRITESHEETCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#include "gucefIMAGE_CISpriteSheetSource.h"
#define GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#endif /* GUCEF_IMAGE_CISPRITESHEETSOURCE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEET_H
#include "gucefIMAGE_CSpriteSheet.h"
#define GUCEF_IMAGE_CSPRITESHEET_H
#endif /* GUCEF_IMAGE_CSPRITESHEET_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEETSET_H
#include "gucefIMAGE_CSpriteSheetSet.h"
#define GUCEF_IMAGE_CSPRITESHEETSET_H
#endif /* GUCEF_IMAGE_CSPRITESHEETSET_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Keeps the pages of sprite sheets in memory, as RGBA with 8 bits per channel, within a budget. A page is read and decoded when
 *  it is locked for the first time. When there is no room for another one, the pages that nobody has locked go, the least
 *  recently used first. Reading and decoding is done in the call.
 *
 *  Who shows a sprite asks ChooseTier() for the size to show, holds that sheet while it shows it, and locks the page it draws from:
 *    - Hold() reserves the budget for all pages of a sheet, so that ChooseTier() gives others what is left and an animation that
 *      goes round does not read its pages over and over. Showing the same sheet twice costs its memory once;
 *    - LockPage() keeps a page in memory until UnlockPage(). It is refused when the locked pages leave no room for the page: the
 *      budget is not exceeded, except by pages that were locked already when SetBudgetInBytes() made it smaller.
 *
 *  A driver that has a copy of a page on the GPU needs that memory beside the budget. For one thread.
 */
class GUCEF_IMAGE_EXPORT_CPP CSpriteSheetCache
{
    public:

    static const UInt64 DefaultBudgetInBytes;       /**< 96 MB */

    /** The source has to outlive the cache */
    explicit CSpriteSheetCache( CISpriteSheetSource& source, UInt64 budgetInBytes = DefaultBudgetInBytes );

    virtual ~CSpriteSheetCache();

    void SetBudgetInBytes( UInt64 budgetInBytes );

    UInt64 GetBudgetInBytes( void ) const;

    /** What the pages in memory take */
    UInt64 GetUsedBytes( void ) const;

    /** What Hold() has reserved */
    UInt64 GetHeldBytes( void ) const;

    /** Whether a page is in memory */
    bool HasPage( const CORE::CString& pagePath ) const;

    /** The sprite of a sidecar in all its sizes (CSpriteSheetSet::Load()), read once; NULL with the reason when it is refused */
    TSpriteSheetSetPtr GetSheets( const CORE::CString& path, CORE::CString& reason );

    /**
     *  The tier for a size in pixels: CSpriteSheetSet::GetTierForSize(), or the largest one below it that fits in the budget next to
     *  what others hold. False when not even the smallest one does: 'tier' is that one then, and showing it can mean that its
     *  pages take turns in memory. Who holds a tier of the sprite releases it first
     */
    bool ChooseTier( const CSpriteSheetSet& sheets, UInt32 width, UInt32 height, UInt32& tier ) const;

    void Hold( const CSpriteSheet& sheet );

    /** Undoes one Hold() */
    void Release( const CSpriteSheet& sheet );

    /**
     *  The pixels of a page, which stay in memory until UnlockPage(). False with the reason when there is no room, or when the file is not a
     *  picture of the size the sheet says; such a file is not read again before DropUnused()
     */
    bool LockPage( const CSpriteSheet& sheet, UInt32 page, TPixelMapPtr& pixels, CORE::CString& reason );

    /** Undoes one LockPage(); the page stays while there is room for it */
    void UnlockPage( const CSpriteSheet& sheet, UInt32 page );

    /** Drops the pages nobody has locked and the sprites nobody but the cache has */
    void DropUnused( void );

    protected:

    /** A page came into memory, or is about to leave it. Not called for the pages that are there when the cache is destroyed */
    virtual void OnPageLoaded( const CORE::CString& pagePath, const TPixelMapPtr& pixels );
    virtual void OnPageDropped( const CORE::CString& pagePath );

    private:

    CSpriteSheetCache( const CSpriteSheetCache& src );
    CSpriteSheetCache& operator=( const CSpriteSheetCache& src );

    class SPageEntry
    {
        public:

        TPixelMapPtr pixels;        /**< NULL for a file that cannot be used */
        CORE::CString problem;      /**< why it cannot be used */
        UInt64 bytes;
        UInt64 lastUse;
        UInt32 locks;

        SPageEntry( void ) : pixels(), problem(), bytes( 0 ), lastUse( 0 ), locks( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, SPageEntry > TPageMap;

    class SHeldSheet
    {
        public:

        UInt64 bytes;
        UInt32 holds;

        SHeldSheet( void ) : bytes( 0 ), holds( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, SHeldSheet > THeldMap;
    typedef GUCEF::map< CORE::CString, TSpriteSheetSetPtr > TSetMap;

    bool Decode( const CSpriteSheet::SPage& page, TPixelMapPtr& pixels, CORE::CString& reason );

    /** Drops unlocked pages, the least recently used first, until 'extraBytes' fit too or none is left */
    void MakeRoom( UInt64 extraBytes );

    private:

    CISpriteSheetSource& m_source;
    UInt64 m_budget;
    UInt64 m_used;
    UInt64 m_held;
    UInt64 m_useCounter;
    TPageMap m_pages;
    THeldMap m_heldSheets;
    TSetMap m_sets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CSPRITESHEETCACHE_H ? */

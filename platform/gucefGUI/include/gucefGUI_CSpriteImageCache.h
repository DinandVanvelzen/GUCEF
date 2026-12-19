/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CSPRITEIMAGECACHE_H
#define GUCEF_GUI_CSPRITEIMAGECACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CSPRITESHEETCACHE_H
#include "gucefIMAGE_CSpriteSheetCache.h"
#define GUCEF_IMAGE_CSPRITESHEETCACHE_H
#endif /* GUCEF_IMAGE_CSPRITESHEETCACHE_H ? */

#ifndef GUCEF_GUI_ETYPES_H
#include "gucefGUI_ETypes.h"
#define GUCEF_GUI_ETYPES_H
#endif /* GUCEF_GUI_ETYPES_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;

/**
 *  The pages of the sprite sheets a GUI context shows, within a budget (see IMAGE::CSpriteSheetCache), read from the virtual file
 *  system. While a page is in memory it is an image of the context, by the name GetImageAlias() gives, so every driver draws from
 *  it as from any other image and frees its texture when the page goes. The context has one: CGUIContext::GetSpriteImages().
 */
class GUCEF_GUI_PUBLIC_CPP CSpriteImageCache : public IMAGE::CSpriteSheetCache
{
    public:

    explicit CSpriteImageCache( CGUIContext& context );

    virtual ~CSpriteImageCache();

    /** The name of the image of a page */
    static CString GetImageAlias( const CString& pagePath );

    protected:

    virtual void OnPageLoaded( const CString& pagePath, const IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPageDropped( const CString& pagePath ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSpriteImageCache( const CSpriteImageCache& src );
    CSpriteImageCache& operator=( const CSpriteImageCache& src );

    private:

    CGUIContext& m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSPRITEIMAGECACHE_H ? */

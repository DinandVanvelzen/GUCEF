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

#ifndef GUCEF_GUI_CTICKERPLACEDITEM_H
#define GUCEF_GUI_CTICKERPLACEDITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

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

/**
 *  An item of a ticker strip that is on screen: the index of the item, its room and where its picture and text are, in the
 *  coordinates of the viewport of the strip (CTickerStrip). The strip fills the room and gives the text the whole room;
 *  code that draws an icon in front of the text sets the icon and text rectangles.
 */
class GUCEF_GUI_PUBLIC_CPP CTickerPlacedItem
{
    public:

    CTickerPlacedItem( void );

    CTickerPlacedItem( UInt32 index, const CRect& rect, const CRect& iconRect, const CRect& textRect );

    UInt32 GetIndex( void ) const;

    const CRect& GetRect( void ) const;

    /** Empty for an item without an icon */
    const CRect& GetIconRect( void ) const;

    void SetIconRect( const CRect& iconRect );

    const CRect& GetTextRect( void ) const;

    void SetTextRect( const CRect& textRect );

    private:

    UInt32 m_index;
    CRect m_rect;
    CRect m_iconRect;
    CRect m_textRect;
};

typedef GUCEF::vector< CTickerPlacedItem > TTickerPlacedItemVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTICKERPLACEDITEM_H ? */

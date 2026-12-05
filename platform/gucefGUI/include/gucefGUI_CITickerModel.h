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

#ifndef GUCEF_GUI_CITICKERMODEL_H
#define GUCEF_GUI_CITICKERMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_GUI_CTICKERITEM_H
#include "gucefGUI_CTickerItem.h"
#define GUCEF_GUI_CTICKERITEM_H
#endif /* GUCEF_GUI_CTICKERITEM_H ? */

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
 *  The items a CTicker scrolls: prices of a portfolio, headlines, announcements, alerts. The application implements it on its
 *  own data; the ticker knows nothing of what an item is. The model gives a copy of an item (GetItem()) and tells that the items
 *  changed with ItemsChangedEvent, which it raises on the thread the GUI runs on; the ticker then reads the items again and keeps
 *  scrolling from where it was, so the strip does not jump when a price changes.
 */
class GUCEF_GUI_PUBLIC_CPP CITickerModel : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent ItemsChangedEvent;    /**< no data: items were added, removed or changed */

    static void RegisterEvents( void );

    CITickerModel( void );

    virtual ~CITickerModel() GUCEF_VIRTUAL_OVERRIDE;

    /** How many items there are */
    virtual UInt32 GetItemCount( void ) const = 0;

    /** The item with the index; false (and 'item' untouched) for an index that is no item */
    virtual bool GetItem( UInt32 index, CTickerItem& item ) const = 0;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CITickerModel( const CITickerModel& src );
    CITickerModel& operator=( const CITickerModel& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CITICKERMODEL_H ? */

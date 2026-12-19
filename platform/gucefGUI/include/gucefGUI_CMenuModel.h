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

#ifndef GUCEF_GUI_CMENUMODEL_H
#define GUCEF_GUI_CMENUMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CMENUITEM_H
#include "gucefGUI_CMenuItem.h"
#define GUCEF_GUI_CMENUITEM_H
#endif /* GUCEF_GUI_CMENUITEM_H ? */

#ifndef GUCEF_GUI_CCONTEXTMENUITEM_H
#include "gucefGUI_CContextMenuItem.h"
#define GUCEF_GUI_CCONTEXTMENUITEM_H
#endif /* GUCEF_GUI_CCONTEXTMENUITEM_H ? */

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
 *  The commands of a menu with what the menu is for (the subject, a detail line and an icon) and the item that has the
 *  focus when a keyboard or gamepad opens it. The same model is shown as a ring (CRadialMenu) or a list (CListMenu).
 *
 *  The model is a value: a menu copies it into storage it keeps, so the application can fill the next model while a menu
 *  shows the previous one. A copy into a model that held one of the same size and texts allocates nothing.
 *
 *  Opening focus: the item named with SetOpeningFocusId(), else the primary item, else the first enabled item in compass
 *  order (N, NE, E, SE, S, SW, W, NW, then the items without a direction in model order); never an item that asks for a
 *  confirmation and never the close item. List order: the primary item first, then the items with a direction in the row
 *  order of the compass keys (NW, N, NE, W, E, SW, S, SE), then the items without a direction in model order.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuModel
{
    public:

    typedef GUCEF::vector< CMenuItem > TMenuItemVector;
    typedef GUCEF::vector< UInt32 > TIndexVector;

    CMenuModel( void );

    void SetSubject( const CString& subject );
    const CString& GetSubject( void ) const;

    void SetSubjectDetail( const CString& detail );
    const CString& GetSubjectDetail( void ) const;

    void SetSubjectIcon( const CString& iconName );
    const CString& GetSubjectIcon( void ) const;

    /** Takes all items out; the storage is kept */
    void Clear( void );

    /** Adds a copy of the item at the end; the reference is good until the next item is added */
    CMenuItem& AddItem( const CMenuItem& item );

    /** Removes the item; the items after it move up one place */
    bool RemoveItem( UInt32 index );

    UInt32 GetItemCount( void ) const;

    const CMenuItem& GetItem( UInt32 index ) const;

    /** Replaces an item; false for an index out of range */
    bool SetItem( UInt32 index, const CMenuItem& item );

    /** The item of the id, NULL when there is none. The revision goes up as the caller may change it */
    CMenuItem* FindItem( const CString& id );
    const CMenuItem* FindItem( const CString& id ) const;

    /** The index of the item of the id, -1 when there is none */
    Int32 FindItemIndex( const CString& id ) const;

    /** The index of the item with the compass direction, -1 when no item has it */
    Int32 FindItemByDirection( CMenuItem::ECompassDirection direction ) const;

    /** The index of the primary item, -1 when there is none */
    Int32 GetPrimaryIndex( void ) const;

    /** The item to focus when a keyboard or gamepad opens the menu; empty: the rule of GetOpeningFocusIndex() */
    void SetOpeningFocusId( const CString& itemId );
    const CString& GetOpeningFocusId( void ) const;

    /** The index of the opening focus by the rule of the class, -1 when no item can have it */
    Int32 GetOpeningFocusIndex( void ) const;

    /** The indices of the items in the list order of the class, into 'order' (cleared first, its capacity kept) */
    void GetListOrder( TIndexVector& order ) const;

    /** False with a description of the first problem: two items on one direction, more than eight items in a model with directions, two primary items */
    bool Validate( CString& problem ) const;

    /** Goes up on every change */
    UInt32 GetRevision( void ) const;

    /** Replaces the items with those of a context menu: id, text, shortcut text, enabled and the separators (as the separator before the next item) */
    void FromContextMenuItems( const TContextMenuItemVector& items );

    private:

    TMenuItemVector m_items;
    CString m_subject;
    CString m_subjectDetail;
    CString m_subjectIcon;
    CString m_openingFocusId;
    UInt32 m_itemCount;             /**< the items in use; m_items can hold more from an earlier, larger model */
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUMODEL_H ? */

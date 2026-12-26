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
#ifndef GUCEF_GUI_CICONTENTITEMDECORATOR_H
#define GUCEF_GUI_CICONTENTITEMDECORATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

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
 *  What the application says about the state of the items a CContentBrowserForm lists, beyond their type: whether an item
 *  can be browsed into (a disclosure chevron at the end of its row, in the corner of its tile), is busy (a spinner in the
 *  place of the chevron), failed (a warning over its icon), stands out (the accent colour), a small badge over its icon, a
 *  short label and a status text for the tooltip. The form asks for the items that are in view only, with
 *  DecorateItems(), on the GUI thread: answer from what the application already knows, without reading anything.
 *
 *  When the state of items changes (an operation finished, a failure came in) the decorator notifies ItemsChangedEvent,
 *  on the GUI thread, and the form asks again for the items in view; the form asks for items that scroll into view as
 *  well. The form does not poll.
 *
 *  The decorator is not owned by the form and has to be there for as long as the form has it (SetItemDecorator( NULL )
 *  lets go).
 */
class GUCEF_GUI_PUBLIC_CPP CIContentItemDecorator : public CORE::CObservingNotifier
{
    public:

    /** No data: the state of some of the items changed, the form asks for the items in view again */
    static const CORE::CEvent ItemsChangedEvent;

    static void RegisterEvents( void );

    /** The bits of the flags of an item */
    enum EItemFlags
    {
        ITEMFLAG_NONE       = 0 ,
        ITEMFLAG_BROWSABLE  = 1 ,   /**< a disclosure chevron at the end of the row, in the corner of the tile */
        ITEMFLAG_BUSY       = 2 ,   /**< a spinner in the place of the chevron */
        ITEMFLAG_ERROR      = 4 ,   /**< a warning over the icon */
        ITEMFLAG_ACCENT     = 8     /**< the chevron and the badge are drawn in the accent colour */
    };

    /**
     *  The badge names the form draws itself, without a registered image (the name of a registered image of the GUI context is
     *  used as it is: a badge is drawn from the image when the context has one of that name)
     */
    static const char* const BadgeCheck;        /**< a check mark */
    static const char* const BadgeCircle;       /**< a hollow circle */

    /**
     *  An item in view as the form asks for it. Path, name, directory and type are what the form knows; the rest is what the
     *  form shows now and what the decorator changes (it starts as the last answer)
     */
    class GUCEF_GUI_PUBLIC_CPP SDecoratedItem
    {
        public:

        CString path;               /**< a path of the file system of the root the form browses */
        CString name;
        bool isDirectory;
        CString typeName;

        UInt32 flags;               /**< EItemFlags bits */
        CString badgeIconName;      /**< a small badge over the icon: a registered image, or BadgeCheck, BadgeCircle; empty for none */
        CString badgeText;          /**< a short label: a column of the details, under the thumbnail; empty for none */
        CString statusText;         /**< the tooltip of the item; empty for none */

        SDecoratedItem( void );
    };
    typedef class SDecoratedItem TDecoratedItem;
    typedef GUCEF::vector< TDecoratedItem > TDecoratedItemVector;

    CIContentItemDecorator( void );

    virtual ~CIContentItemDecorator();

    /**
     *  Sets the state of the items in view: 'folderPath' is the folder that is open, 'items' the items that are in view, in the
     *  order they are shown. The vector is the form's own: change the answers of the items, do not add or remove items
     */
    virtual void DecorateItems( const CString& folderPath, TDecoratedItemVector& items ) = 0;

    /**
     *  The name of a registered image for a segment of the path of the folder that is open (an archive glyph for a segment that is a
     *  pack), empty for none; 'segmentPath' is the folder the segment names, 'folderPath' the folder that is open. The default has none
     */
    virtual CString GetSegmentIconName( const CString& folderPath, const CString& segmentPath );

    /**
     *  Whether a file is listed, next to the filters of the form; folders are always listed. Asked for every file of the folder when the
     *  list is made: it has to be cheap. The form is told with CContentBrowserForm::RefreshFilter() when the answers changed. The default
     *  lists everything
     */
    virtual bool IsItemListed( const CString& path ) const;

    private:

    CIContentItemDecorator( const CIContentItemDecorator& src );
    CIContentItemDecorator& operator=( const CIContentItemDecorator& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CICONTENTITEMDECORATOR_H ? */

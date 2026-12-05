/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CNEWSCAROUSELMODEL_H
#define LAUNCHER_CNEWSCAROUSELMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CICAROUSELMODEL_H
#include "gucefGUI_CICarouselModel.h"
#define GUCEF_GUI_CICAROUSELMODEL_H
#endif /* GUCEF_GUI_CICAROUSELMODEL_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#include "gucefPRODMAN_CResolvedNewsItem.h"
#define GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#endif /* GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The slides of the news carousel: one card per news item the content feed selected (CContentSelector: the window of time,
 *  the store, the product and the language are the feed's business). A card has the image of the item, its title, its text in
 *  a CRichTextView and, for an item whose action is one of the fixed set of PRODMAN::CNewsAction, a button with the word of
 *  the action. The model only makes the cards and tells which item a pressed button belongs to (ActionRequestedEvent with the
 *  id of the item); what the action does is for CNewsActionRunner.
 *
 *  The images are read from the art mount: the path of the image of an item is relative to the folder of the pack, the base path
 *  (SetArtBasePath()) is that folder in the VFS. An item without an image gets a card without one. A card is light: it is
 *  made when it is next to the slide in view and kept.
 *
 *  For the thread of the GUI.
 */
class CNewsCarouselModel : public GUI::CICarouselModel
{
    public:

    static const CORE::CEvent ActionRequestedEvent;     /**< CORE::TCloneableString: the id of the news item whose button was pressed */

    static void RegisterEvents( void );

    CNewsCarouselModel( void );

    virtual ~CNewsCarouselModel() GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the news; raises SlidesChangedEvent when they differ from those held */
    void SetItems( const PRODMAN::CResolvedNewsItem::TVector& items );

    const PRODMAN::CResolvedNewsItem::TVector& GetItems( void ) const;

    /** The item with the id; false when it is not there */
    bool FindItem( const CORE::CString& itemId, PRODMAN::CResolvedNewsItem& item ) const;

    /** The cards are made again (the language changed, the words on the buttons are new) */
    void RaiseSlidesChanged( void );

    /** The VFS folder the image paths of the items are relative to */
    void SetArtBasePath( const CORE::CString& vfsFolder );

    const CORE::CString& GetArtBasePath( void ) const;

    /** The word on the button of an action kind of the fixed set; empty for a kind that is not in it (no button) */
    static CORE::CString GetActionLabel( const CORE::CString& actionKind );

    virtual UInt32 GetSlideCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CWidget* CreateSlideWidget( UInt32 index, GUI::CGUIContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseSlideWidget( UInt32 index, GUI::CWidget* widget ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetSlideTitle( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CNewsCarouselModel > TEventCallback;
    typedef GUCEF::map< GUI::CWidget*, UInt32 > TButtonMap;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CNewsCarouselModel( const CNewsCarouselModel& src );                /**< not implemented */
    CNewsCarouselModel& operator=( const CNewsCarouselModel& src );     /**< not implemented */

    PRODMAN::CResolvedNewsItem::TVector m_items;
    CORE::CString m_artBasePath;
    TButtonMap m_buttons;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CNEWSCAROUSELMODEL_H ? */

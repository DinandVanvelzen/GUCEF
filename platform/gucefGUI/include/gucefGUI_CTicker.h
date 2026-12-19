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

#ifndef GUCEF_GUI_CTICKER_H
#define GUCEF_GUI_CTICKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CITICKERMODEL_H
#include "gucefGUI_CITickerModel.h"
#define GUCEF_GUI_CITICKERMODEL_H
#endif /* GUCEF_GUI_CITICKERMODEL_H ? */

#ifndef GUCEF_GUI_CTICKERSTRIP_H
#include "gucefGUI_CTickerStrip.h"
#define GUCEF_GUI_CTICKERSTRIP_H
#endif /* GUCEF_GUI_CTICKERSTRIP_H ? */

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
 *  A strip of the items of a CITickerModel that scrolls by itself: share prices, headlines, announcements, alerts. Registered
 *  as "Ticker". An item is a text (bold or not) with an optional icon in front of it, a colour and a link.
 *
 *  The strip moves Speed pixels per second in the Direction (Left: the items go to the left, so new ones come in from the right;
 *  Right, Up, Down). With Loop the strip comes round again after Spacing pixels behind its last item and never ends; without it the
 *  strip comes in at the far edge, scrolls through once and is done (IsFinished()). It stops while the pointer is over it
 *  (PauseOnHover), while Paused is set, while it is not visible and for as long as a frame took more than MAX_UPDATE_STEP_MS (the
 *  window was not drawn). ReducedMotion switches the motion off: the items stand where they start, and the wheel moves them.
 *
 *  A click on an item routes an ItemActivatedEvent (index and text) and, for an item with a link, raises LinkActivatedEvent with
 *  the link (TCloneableString). The items are read again when the model says they changed; the strip keeps its place.
 *
 *  Properties: Direction, Speed, PauseOnHover, Loop, Spacing, ReducedMotion, Paused, ScrollStep (pixels per notch of the wheel),
 *  Font, BoldFont, TextColour, LinkColour, HoverColour, BackgroundColour, Padding, Clip. Runtime: HoverIndex (the item under the pointer).
 *  The model must outlive the ticker or be taken away with SetModel( NULL ) before it goes.
 */
class GUCEF_GUI_PUBLIC_CPP CTicker : public CWidget
{
    public:

    static const CORE::CEvent LinkActivatedEvent;
    typedef CORE::TCloneableString TLinkActivatedEventData;

    static void RegisterEvents( void );

    /** A frame that took longer than this was not drawn: it does not count for the motion */
    enum ELimits
    {
        MAX_UPDATE_STEP_MS = 2000
    };

    enum EDirection
    {
        DIRECTION_LEFT = 0  ,
        DIRECTION_RIGHT     ,
        DIRECTION_UP        ,
        DIRECTION_DOWN
    };

    /** An item on screen: where it is and where its picture and text are, relative to the ticker */
    typedef CTickerPlacedItem CPlacedItem;
    typedef TTickerPlacedItemVector TPlacedItemVector;

    public:

    CTicker( void );

    virtual ~CTicker();

    /** The items; not owned */
    void SetModel( CITickerModel* model );

    CITickerModel* GetModel( void ) const;

    UInt32 GetItemCount( void ) const;

    /** A copy of an item as the ticker has it; false for an index that is no item */
    bool GetItem( UInt32 index, CTickerItem& item ) const;

    /** How far the strip has scrolled along its direction, in pixels (with Loop between 0 and GetCycleLength()) */
    Float32 GetOffset( void ) const;

    /** Puts the strip at an offset (the wheel does this too); the motion goes on from there */
    void SetOffset( Float32 offset );

    /** The length of all items and the gaps between them, along the direction of the strip */
    Int32 GetStripLength( void ) const;

    /** The strip and one gap: the distance after which a loop shows the same again */
    Int32 GetCycleLength( void ) const;

    /** The length of the room of the strip along its direction */
    Int32 GetViewportLength( void ) const;

    /** Whether the strip stands still now (Paused, the pointer on it, not visible, no motion, a strip that is done) */
    bool IsPaused( void ) const;

    /** Without Loop: every item has scrolled by */
    bool IsFinished( void ) const;

    bool IsMotionReduced( void ) const;

    bool IsVertical( void ) const;

    /** The room of the ticker minus the padding, relative to the ticker */
    CRect GetViewportRect( void ) const;

    /** The items that are on screen now, in the order they are drawn; with Loop an item may be there more than once */
    void GetPlacedItems( TPlacedItemVector& items ) const;

    /** The items that are on screen now, placed into a vector the ticker keeps: valid until the next call, no allocation once warm */
    const TPlacedItemVector& PlaceItems( void ) const;

    /** The item as the ticker has it, without a copy; NULL for an index that is no item. Valid until the items change */
    const CTickerItem* GetItemPtr( UInt32 index ) const;

    /** The item at a point relative to the ticker, -1 where there is none */
    Int32 GetItemAt( Int32 localX, Int32 localY ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "Ticker"; }

    static CWidget* Create( void );

    static CString DirectionToString( EDirection direction );

    static EDirection StringToDirection( const CString& value, EDirection fallback );

    protected:

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CTicker > TEventCallback;
    typedef GUCEF::vector< CTickerItem > TItemVector;

    void OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void EnsureMetrics( void ) const;
    const CTickerStrip& SyncStrip( void ) const;
    void FitIcons( TPlacedItemVector& items ) const;
    Int32 GetLineHeight( void ) const;
    EDirection GetDirection( void ) const;
    void NormalizeOffset( void );
    CString GetItemFont( const CTickerItem& item ) const;

    CTicker( const CTicker& src );
    CTicker& operator=( const CTicker& src );

    private:

    CITickerModel* m_model;
    mutable TItemVector m_items;
    mutable CTickerStrip m_tickerStrip;     /**< the motion and placement; its items are the lengths of m_items along the direction */
    mutable TPlacedItemVector m_placed;     /**< scratch of PlaceItems() */
    mutable Int32 m_lineHeight;
    mutable bool m_metricsValid;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTICKER_H ? */

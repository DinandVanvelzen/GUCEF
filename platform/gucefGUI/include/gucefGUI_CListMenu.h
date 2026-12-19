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

#ifndef GUCEF_GUI_CLISTMENU_H
#define GUCEF_GUI_CLISTMENU_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CMENUMETRICS_H
#include "gucefGUI_CMenuMetrics.h"
#define GUCEF_GUI_CMENUMETRICS_H
#endif /* GUCEF_GUI_CMENUMETRICS_H ? */

#ifndef GUCEF_GUI_CMENUINTERACTION_H
#include "gucefGUI_CMenuInteraction.h"
#define GUCEF_GUI_CMENUINTERACTION_H
#endif /* GUCEF_GUI_CMENUINTERACTION_H ? */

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

class CWidgetTypeRegistry;

/**
 *  A list menu: the items of a CMenuModel as rows, with icons, shortcut texts or key badges, check marks, sub-menu arrows,
 *  the reasons of disabled items and the warning frame of consequential items. It opens at a point (flipped at the edges
 *  of the safe area), anchored to a rectangle (below, else above, else beside it) or as a sheet at the bottom of the safe
 *  area (the form for narrow portrait screens). Sub-menus replace the rows, with a back row on top.
 *
 *  It has the behaviour of CRadialMenu (CMenuInteraction): the same events, the same protection of consequential items,
 *  sound cues, haptic requests and announcements; it raises the events of CRadialMenu (CRadialMenu::MenuOpenedEvent ...).
 *  It is the menu of drivers without a radial menu and of screens with long labels. CListMenuPainter draws it.
 *
 *  Like the radial menu it is a popup root over the whole context while it is open; mouse and keys come through the
 *  routed events, touch, pen and gamepad through the Handle*() entry points.
 */
class GUCEF_GUI_PUBLIC_CPP CListMenu : public CWidget ,
                                       public CIMenuInteractionHost
{
    public:

    enum EListPlacement
    {
        LISTPLACEMENT_AT_POINT  = 0 ,
        LISTPLACEMENT_ANCHORED  = 1 ,
        LISTPLACEMENT_SHEET     = 2
    };

    /** What a row is when it is not an item */
    enum ERowKind
    {
        ROW_BACK        = -2 ,      /**< the back row of a sub-menu */
        ROW_TITLE       = -4        /**< the subject and its detail */
    };

    static const Int32 HIT_PANEL;               /**< -1: on the menu but not on a row (the title, the handle of the sheet) */
    static const Int32 HIT_OUTSIDE;             /**< -3 */
    static const Int32 SheetMaximumWidth;       /**< 560 logical pixels */
    static const Int32 SheetHandleHeight;
    static const Int32 SwipeCloseDistance;      /**< a drag down from the handle of the sheet this far closes it */
    static const Int32 SeparatorGap;

    CListMenu( void );
    virtual ~CListMenu();

    static CWidget* Create( void );
    static const char* GetRegisteredTypeName( void ) { return "ListMenu"; }
    static bool RegisterWidgetType( CWidgetTypeRegistry& registry );

    /** Adds "ListMenu": the drivers that paint widgets with CWidgetPainter call it from their GetCapabilities() */
    static void GetCapabilities( GUCEF::set< CString >& capabilities );

    void SetModel( const CMenuModel& model );
    const CMenuModel& GetModel( void ) const;
    bool SetSubMenu( const CString& itemId, const CMenuModel* subMenu );

    bool ShowAtPoint( Int32 x, Int32 y, TMenuOpenTrigger trigger, UInt32 pointerId = 0 );
    bool ShowForRect( const CRect& anchor, TMenuOpenTrigger trigger );
    bool ShowAsSheet( TMenuOpenTrigger trigger );
    void Close( void );
    bool IsOpen( void ) const;

    bool SetFocusedItem( const CString& itemId );
    Int32 GetFocusedIndex( void ) const;

    /** In context coordinates: the item index of the row, ROW_BACK, HIT_PANEL or HIT_OUTSIDE */
    Int32 HitTest( Int32 x, Int32 y ) const;

    /*
     *  What CListMenuPainter draws
     */

    EListPlacement GetPlacement( void ) const;
    TMenuSizeClass GetSizeClass( void ) const;
    const CMenuMetrics& GetMetrics( void ) const;
    CRect GetPanelRect( void ) const;
    UInt32 GetRowCount( void ) const;
    CRect GetRowRect( UInt32 row ) const;

    /** The item index of a row, or ROW_BACK, ROW_TITLE */
    Int32 GetRowItem( UInt32 row ) const;

    Int32 GetPressedIndex( void ) const;
    bool IsHolding( void ) const;
    Float32 GetHoldProgress( void ) const;
    bool AreKeyHintsShown( void ) const;

    /** The text at the right of a row: the shortcut text, else the slot key of its direction while key hints are shown */
    CString GetRowKeyText( Int32 index ) const;

    /** The hint of the focused row (its reason, "Hold", "Press twice" ...), and whether it is in the warning colour */
    void GetFocusHint( CString& hint, bool& warning ) const;

    /** Whether the back row of a sub-menu has the focus (the keys moved onto it) */
    bool IsBackFocused( void ) const;

    const CMenuInteraction& GetInteraction( void ) const;

    /*
     *  Input entry points, as CRadialMenu
     */

    void SetOpeningInputDevice( TMenuInputDevice device );
    bool HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button );
    bool HandleNavigation( TNavigation navigation, TMenuInputDevice device );
    bool HandleSlotAction( CMenuItem::ECompassDirection direction, TMenuInputDevice device );
    bool HandleAccept( bool down, TMenuInputDevice device, UInt32 control );
    void AdvanceTime( UInt32 deltaInMs );
    void SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured, Float32 screenDiagonalInches );
    void SetSafeAreaInsets( Int32 left, Int32 top, Int32 right, Int32 bottom );
    void SetAcceptGlyph( const CString& glyph );

    /** Lays the open menu out again for the size of the context now (a rotation): focus kept */
    void Relayout( void );

    /*
     *  CWidget
     */

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetVisibility( const bool isVisible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIMenuInteractionHost
     */

    virtual void OnMenuInteractionClose( TMenuCloseReason reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnMenuInteractionChanged( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnMenuInteractionLevelChanged( TMenuInputDevice device ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CListMenu( const CListMenu& src );
    CListMenu& operator=( const CListMenu& src );

    bool Open( EListPlacement placement, const CRect& anchor, TMenuOpenTrigger trigger, UInt32 pointerId );
    void ReadSettings( void );
    void LayOut( void );
    CRect GetSafeArea( void ) const;
    TMenuInputDevice DeviceOfTrigger( TMenuOpenTrigger trigger ) const;
    Int32 RowOfItem( Int32 index ) const;
    Int32 NextRow( Int32 fromRow, bool down ) const;
    void FocusRow( Int32 row, TMenuFocusSource source, TMenuInputDevice device );
    bool PressOutside( TMenuInputDevice device, TMouseButton button );
    void Repaint( void );

    CMenuInteraction m_interaction;
    CMenuMetrics m_metrics;
    CMenuModel::TIndexVector m_order;
    GUCEF::vector< Int32 > m_rowItems;
    GUCEF::vector< CRect > m_rowRects;
    CRect m_panel;
    CRect m_anchor;
    CRect m_insets;
    CString m_acceptGlyph;
    UInt64 m_nowMs;
    Int32 m_pressedRow;
    Int32 m_pressY;
    UInt32 m_trackedPointer;
    UInt32 m_revision;
    TMenuInputDevice m_openingDevice;
    TMenuSizeClass m_sizeClass;
    TMenuSizeClass m_requestedSizeClass;
    TMenuKeyHints m_keyHints;
    EListPlacement m_placement;
    CWidget* m_previousFocus;
    bool m_outsidePasses;
    bool m_tracking;
    bool m_pressedHandle;
    bool m_backFocused;
    bool m_closing;
    bool m_inRoutedMouse;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CLISTMENU_H ? */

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

#ifndef GUCEF_GUI_CRADIALMENU_H
#define GUCEF_GUI_CRADIALMENU_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#ifndef GUCEF_GUI_CMENUMETRICS_H
#include "gucefGUI_CMenuMetrics.h"
#define GUCEF_GUI_CMENUMETRICS_H
#endif /* GUCEF_GUI_CMENUMETRICS_H ? */

#ifndef GUCEF_GUI_CRADIALLAYOUT_H
#include "gucefGUI_CRadialLayout.h"
#define GUCEF_GUI_CRADIALLAYOUT_H
#endif /* GUCEF_GUI_CRADIALLAYOUT_H ? */

#ifndef GUCEF_GUI_CRADIALSELECTOR_H
#include "gucefGUI_CRadialSelector.h"
#define GUCEF_GUI_CRADIALSELECTOR_H
#endif /* GUCEF_GUI_CRADIALSELECTOR_H ? */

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
class CISkin;

/**
 *  A radial (pie) menu: the items of a CMenuModel on a ring around a hub, in one of three styles (RadialStyle: Tile, boxes
 *  on the ring; Round, circles on the ring; Wedge, the ring cut into sectors). One layout (CRadialLayout) and one selector
 *  (CRadialSelector) serve every style; a style changes the skin parts that are drawn and the shape of the hit areas.
 *
 *  The menu is a popup root over the whole context while it is open: it sees every press and decides itself what is inside
 *  (an item's sector and label, the hub, a neutral zone) and what is outside. Mouse input comes through the routed events of
 *  the widget; keys through KeyDownEvent (the compass slot keys of GetSlotKeys() and GetNumpadSlotKeys()) and the navigation
 *  events (arrows directional, Tab and Shift+Tab cycle, Enter runs, Escape closes or goes back). Touch, pen, gamepad and
 *  host-owned presses come through the Handle*() entry points, which take the pointer id and the device of each input.
 *
 *  Consequential items are protected (CMenuInteraction): slot keys, flicks and hold-release only focus them, a mouse click
 *  and Enter run them, gamepad and touch confirm them with a hold or two presses.
 *
 *  Sizes come from the size class chosen at open (CMenuMetrics, theme properties per class), the parts from the skins the
 *  theme sets per style class ('Tile', 'Round', 'Wedge'); the widget sets its style classes to the style and the size class
 *  at open. Without skins it draws plain boxes. Texts are drawn by the widget, never by the drawings.
 *
 *  The events are routed CMenuEventData; CListMenu raises the same events.
 */
class GUCEF_GUI_PUBLIC_CPP CRadialMenu : public CDrawSurface ,
                                         public CIMenuInteractionHost
{
    public:

    static const CORE::CEvent MenuOpenedEvent;
    static const CORE::CEvent MenuClosedEvent;
    static const CORE::CEvent FocusChangedEvent;
    static const CORE::CEvent ItemRefusedEvent;
    static const CORE::CEvent HoldStartedEvent;
    static const CORE::CEvent HoldCompletedEvent;
    static const CORE::CEvent HoldCanceledEvent;
    static const CORE::CEvent SubMenuRequestedEvent;
    static const CORE::CEvent SoundCueEvent;
    static const CORE::CEvent AnnouncementEvent;
    static const CORE::CEvent HapticRequestedEvent;
    /* an item that runs raises the ItemActivatedEvent of CWidget with a CMenuEventData */

    static void RegisterEvents( void );

    static const UInt32 DoubleActivationTimeMs;     /**< a second press this soon after the open, at the opening point, runs the primary item */
    static const Int32 DoubleActivationSlop;        /**< logical pixels of a pointer; a finger gets three times as much */
    static const UInt32 SubMenuPauseMs;             /**< a drag that rests this long on an item with a sub-menu opens it */
    static const UInt32 OpenAnimationMs;
    static const UInt32 OpenStaggerMs;
    static const UInt32 ReducedMotionFadeMs;
    static const UInt32 RefusalMs;
    static const Float32 DefaultAngularHysteresis;  /**< degrees */
    static const Float32 LabelGrowFactor;           /**< how much wider than LabelMaxWidth a label may become, at the smallest text size, before it is shortened */
    static const Float32 HubTextRadius;             /**< the part of the hub radius the hub texts stay inside */

    enum ECloseItem
    {
        CLOSEITEM_NONE          = 0 ,
        CLOSEITEM_ALWAYS        = 1 ,
        CLOSEITEM_TOUCH_ONLY    = 2
    };

    enum EGamepadSelect
    {
        GAMEPADSELECT_TAP           = 0 ,
        GAMEPADSELECT_HOLD_RELEASE  = 1
    };

    CRadialMenu( void );
    virtual ~CRadialMenu();

    static CWidget* Create( void );
    static const char* GetRegisteredTypeName( void ) { return "RadialMenu"; }
    static bool RegisterWidgetType( CWidgetTypeRegistry& registry );

    /** Adds "RadialMenu": the drivers that draw draw surfaces call it from their GetCapabilities() */
    static void GetCapabilities( GUCEF::set< CString >& capabilities );

    /** Takes a copy of the model and warms the meshes of the size class of the last open (or the pointer class) */
    void SetModel( const CMenuModel& model );

    /** The model of the level shown */
    const CMenuModel& GetModel( void ) const;

    /** Sets the sub-menu of a deferred item of the top level, from a SubMenuRequestedEvent handler */
    bool SetSubMenu( const CString& itemId, const CMenuModel* subMenu );

    /** Opens the ring with its hub on a point (cursor screens) */
    bool ShowAtPoint( Int32 x, Int32 y, TMenuOpenTrigger trigger, UInt32 pointerId = 0 );

    /** Opens the ring for a rectangle, normally a focused widget (focus screens): the hub on its centre, the tether to it */
    bool ShowForRect( const CRect& subjectRect, TMenuOpenTrigger trigger );

    /** The press that opened the menu ended (gamepad hold-release mode, or a host that owns the press) */
    void EndOpeningPress( void );

    /** Closes for the host (MENUCLOSE_HOST) */
    void Close( void );

    bool IsOpen( void ) const;

    bool SetFocusedItem( const CString& itemId );
    Int32 GetFocusedIndex( void ) const;

    /** Hit test of the final layout in context coordinates, without input: the item index, -1 hub, -2 neutral, -3 outside */
    Int32 HitTest( Int32 x, Int32 y ) const;

    /** Selection of a stick vector without input (screen directions, y down), for tests and tools */
    Int32 SelectByVector( Float32 x, Float32 y ) const;

    const CRadialLayout& GetLayout( void ) const;
    const CMenuMetrics& GetMetrics( void ) const;
    TMenuSizeClass GetSizeClass( void ) const;
    TRadialMenuStyle GetStyle( void ) const;

    /** The actions a prompt bar shows for the current focus: accept or hold-accept, cancel, cycle; with their labels */
    void GetPromptActions( GUCEF::vector< CString >& actionIds, GUCEF::vector< CString >& labels ) const;

    /** The hint line of the hub as it is drawn, and whether it is in the warning colour */
    void GetHubHint( CString& hint, bool& warning ) const;

    /**
     *  How the label of an item is drawn after the open laid the menu out. A label that is wider than LabelMaxWidth goes on two
     *  lines of whole words, then gets a smaller size of LabelFont, down to MinimumTextScale of it (fonts registered as font files;
     *  a bitmap font keeps its size), then may grow to LabelGrowFactor times LabelMaxWidth; only a label that fits none of these is
     *  shortened with "...", and the hub shows it whole when it has the focus. 'secondLine' is empty for one line. True when
     *  the text was shortened
     */
    bool GetLabelFit( UInt32 index, CString& font, CString& firstLine, CString& secondLine ) const;

    /**
     *  The lines of the hub as they are drawn: the subject, its detail, the label of the focused item and the hint, each on up to two
     *  lines, inside the circle of HubTextRadius of the hub. Texts that do not fit get smaller sizes of their fonts (down to
     *  MinimumTextScale); when that is not enough the detail and then the subject are left out, and only then lines are shortened
     */
    UInt32 GetHubLineCount( void ) const;
    const CString& GetHubLine( UInt32 index ) const;
    const CString& GetHubLineFont( UInt32 index ) const;

    /** Whether key badges and key hints are shown now (KeyHints, and the device of the last input) */
    bool AreKeyHintsShown( void ) const;

    /** The badge text of an item: its shortcut text, else the slot key of its direction */
    CString GetKeyBadge( Int32 index ) const;

    /*
     *  Input entry points. The pointer id tells fingers apart; x and y are context coordinates. Each returns whether the
     *  menu used the input (an outside press with OutsideClick CloseAndPass is not used, so the host passes it on)
     */

    /** The device an open by Show*() comes from when the trigger does not say (a host that opens on a touch: MENUINPUTDEVICE_TOUCH) */
    void SetOpeningInputDevice( TMenuInputDevice device );

    bool HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button );

    /** ui.up/down/left/right (directional), ui.next/previous (cycle), ui.accept, ui.cancel; from a keyboard or a gamepad D-pad */
    bool HandleNavigation( TNavigation navigation, TMenuInputDevice device );

    /** ui.slot.n .. ui.slot.nw */
    bool HandleSlotAction( CMenuItem::ECompassDirection direction, TMenuInputDevice device );

    /** The accept control of a gamepad (or any control that confirms by holding): press and release */
    bool HandleAccept( bool down, TMenuInputDevice device, UInt32 control );

    /** A processed sample of the stick of ui.select2d */
    bool HandleStickSample( const INPUT::CInputAxisSample& sample );

    /** Moves the clock of the menu on without a frame of the context (hosts that drive it, tests) */
    void AdvanceTime( UInt32 deltaInMs );

    /** The physical size of a logical pixel and the screen diagonal, when the platform knows them */
    void SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured, Float32 screenDiagonalInches );

    /** Logical pixels at the edges of the context that the menu keeps clear (notches, system bars) */
    void SetSafeAreaInsets( Int32 left, Int32 top, Int32 right, Int32 bottom );

    /** Lays the open menu out again for the size of the context now (a rotation): same size class and items, focus kept */
    void Relayout( void );

    /** The glyph of the accept binding for the hold hint ("Hold (A)"), empty for none */
    void SetAcceptGlyph( const CString& glyph );

    /** The slot actions by key position (W E D C X Z A Q by default) and on the numpad (8 9 6 3 2 1 4 7); action ids "ui.slot.n" .. "ui.slot.nw" */
    CKeyboardShortcutMap& GetSlotKeys( void );
    CKeyboardShortcutMap& GetNumpadSlotKeys( void );

    /** Draws what changed now instead of at the next frame */
    void FlushDrawing( void );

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

    CRadialMenu( const CRadialMenu& src );
    CRadialMenu& operator=( const CRadialMenu& src );

    enum EPart
    {
        PART_ITEM       = 0 ,
        PART_WEDGE      = 1 ,
        PART_HUB        = 2 ,
        PART_LABEL      = 3 ,
        PART_HOLD       = 4 ,
        PART_TETHER     = 5 ,
        PART_ICON       = 6 ,
        PART_NEUTRAL    = 7 ,

        PART_COUNT      = 8
    };

    enum EFont
    {
        FONT_LABEL      = 0 ,
        FONT_HUB        = 1 ,
        FONT_HUBLABEL   = 2 ,

        FONT_COUNT      = 3
    };

    bool Open( const CRadialLayout::TPoint& subject, bool hasSubject, TMenuOpenTrigger trigger, UInt32 pointerId );
    void ReadSettings( void );
    void LayOut( void );
    CRect GetSafeArea( void ) const;
    TMenuInputDevice DeviceOfTrigger( TMenuOpenTrigger trigger ) const;
    Int32 ItemAtDirection( CMenuItem::ECompassDirection direction ) const;
    Int32 NextItem( Int32 from, bool clockwise ) const;
    void FocusDirection( Float32 dx, Float32 dy, TMenuFocusSource source, TMenuInputDevice device );
    bool PressOutside( TMenuInputDevice device, TMouseButton button );
    void ReleaseOpeningPress( TMenuInputDevice device, Int32 x, Int32 y );
    void SetFocusTo( Int32 index, TMenuFocusSource source, TMenuInputDevice device );
    void MarkDirty( bool base );
    void Warm( void );

    void Draw( void );
    void DrawBase( void );
    void DrawOverlay( void );
    void DrawItem( UInt32 index, const char* state, Float32 alpha, Int32 dx, Int32 dy, bool warm );
    void DrawEmptySector( UInt32 sector, Float32 alpha, bool warm );
    void DrawLabel( UInt32 index, const char* state, Float32 alpha, Int32 dx, Int32 dy );
    void DrawHub( bool warm, Int32 focus );
    void DrawHubTexts( void );
    void DrawHold( void );
    void DrawTether( void );
    void ComposeItemParameters( UInt32 index, const char* state, CString& parameters ) const;
    bool DrawPart( EPart part, const CRect& rect, const CString& parameters, const CColour& tint, bool warm );
    void DrawTextInRect( EFont font, const CString& text, const CRect& rect, Int32 alignment, const CColour& colour );

    enum
    {
        HUB_MAX_LINES   = 8     /**< subject, detail, focused label and hint, two lines each */
    };

    enum EHubTone
    {
        HUBTONE_LABEL   = 0 ,
        HUBTONE_HINT    = 1 ,
        HUBTONE_WARNING = 2
    };

    void FitLabel( UInt32 index, Float32 maxWidth );
    bool FitTwoLines( const CString& font, const CString& text, Int32 maxWidth, bool allowTwo, CString& first, CString& second, Int32& width );
    void ShortenTwoLines( const CString& font, const CString& text, Int32 maxWidth, CString& first, CString& second, Int32& width );
    UInt32 GetFontStepCount( const CString& font ) const;
    CString GetFontAtStep( const CString& font, UInt32 step, UInt32 stepCount ) const;
    void FitHubTexts( const CString& hint, bool warning, Int32 focus );
    bool PlaceHubTexts( const CString* const* texts, const EFont* fonts, const EHubTone* tones, UInt32 count, UInt32 step, bool shorten );
    Float32 ItemAlpha( UInt32 index, Float32& slide ) const;
    bool IsAnimating( void ) const;
    const char* FormName( void ) const;

    CMenuInteraction m_interaction;
    CMenuMetrics m_metrics;
    CRadialLayout m_layout;
    CRadialSelector m_selector;
    CKeyboardShortcutMap m_slotKeys;
    CKeyboardShortcutMap m_numpadSlotKeys;
    CString m_parts[ PART_COUNT ];
    CString m_fonts[ FONT_COUNT ];
    CString m_parameters;
    CString m_itemParameters;
    CString m_acceptGlyph;
    CString m_text;
    CString m_labelFonts[ CRadialLayout::MAX_ITEMS ];
    CString m_labelLines[ 2 * CRadialLayout::MAX_ITEMS ];
    bool m_labelShortened[ CRadialLayout::MAX_ITEMS ];
    CString m_hubLines[ HUB_MAX_LINES ];
    CString m_hubLineFonts[ HUB_MAX_LINES ];
    EHubTone m_hubLineTones[ HUB_MAX_LINES ];
    UInt32 m_hubLineCount;
    CString m_hubFitHint;
    Int32 m_hubFitFocus;
    bool m_hubFitWarning;
    bool m_hubFitValid;
    Float32 m_minimumTextScale;
    TCommandVector m_skinCommands;
    CColour m_labelColour;
    CColour m_hintColour;
    CColour m_warningColour;
    CColour m_itemColour;
    CColour m_focusColour;
    CColour m_rimColour;
    CRadialLayout::TPoint m_subject;
    CRect m_insets;
    UInt64 m_nowMs;
    UInt64 m_restMs;
    Float32 m_takeover;
    Float32 m_mmPerLogicalPixel;
    Float32 m_screenDiagonal;
    Int32 m_pressX;
    Int32 m_pressY;
    Int32 m_lastX;
    Int32 m_lastY;
    Int32 m_openX;
    Int32 m_openY;
    Int32 m_pressedItem;
    UInt32 m_trackedPointer;
    UInt32 m_closeItemDirection;
    TMenuInputDevice m_openingDevice;
    TMenuInputDevice m_trackedDevice;
    TMenuSizeClass m_sizeClass;
    TMenuSizeClass m_requestedSizeClass;
    TRadialMenuStyle m_style;
    TRadialMenuPlacement m_placement;
    TMenuKeyHints m_keyHints;
    ECloseItem m_closeItem;
    EGamepadSelect m_gamepadSelect;
    CWidget* m_previousFocus;
    bool m_measured;
    bool m_reducedMotion;
    bool m_hubCloses;
    bool m_outsidePasses;
    bool m_flickGestures;
    bool m_doubleActivation;
    bool m_showTether;
    bool m_hasSubject;
    bool m_tracking;
    bool m_pressedHub;
    bool m_flick;
    bool m_doubleActivationUsed;
    bool m_openingPressHeld;
    bool m_closeItemAdded;
    bool m_closing;
    bool m_inRoutedMouse;
    bool m_baseDirty;
    bool m_overlayDirty;
    bool m_animating;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRADIALMENU_H ? */

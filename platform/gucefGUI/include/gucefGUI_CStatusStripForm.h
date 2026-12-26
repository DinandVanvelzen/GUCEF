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

#ifndef GUCEF_GUI_CSTATUSSTRIPFORM_H
#define GUCEF_GUI_CSTATUSSTRIPFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CACTIVITYINDICATORFORM_H
#include "gucefGUI_CActivityIndicatorForm.h"
#define GUCEF_GUI_CACTIVITYINDICATORFORM_H
#endif /* GUCEF_GUI_CACTIVITYINDICATORFORM_H ? */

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
 *  The status strip at the bottom of a window: one line with the activity of the application (a CActivityIndicatorForm in the
 *  first cell, which takes the room the other cells leave) and named cells the application adds at the right (a count of jobs,
 *  the state of a connection, a badge of messages). A cell is a flat button with a text, optionally a badge (a pill with a short
 *  text, a count) at its right end and a tooltip; a click on it notifies CellClickedEvent with its name (open the page it stands
 *  for). Cells keep the order they were added in, from the left, at the right end of the strip.
 *
 *  A cell is shown while it is visible (SetCellVisible(), the default) and has something to say (a text or a badge): a cell
 *  without either takes no room. A cell is as wide as its text and badge with padding, at least its minimum width. When the
 *  cells together are wider than the strip leaves them (the activity keeps ActivityMinWidth), the widest ones are narrowed,
 *  their text ending in an ellipsis, so that every cell stays on screen. The strip follows changes at once; it does nothing
 *  per frame: an application whose window changes its size calls Relayout().
 *
 *  A cell may have an action (SetCellAction()): a second button joined to its right side for what is done at once, such as a
 *  pause of what the cell stands for. It is shown with its cell.
 *
 *  Events:
 *      CellClickedEvent    TCloneableString: the name of the cell
 *      CellActionEvent     TCloneableString: the name of the cell whose action was pressed
 *
 *  Widgets (by name): Activity (the host of the activity indicator), Cell_<name> (the button of a cell), Cell_<name>/Badge,
 *  CellAction_<name> (the button of the action of a cell).
 */
class GUCEF_GUI_PUBLIC_CPP CStatusStripForm : public CFormEx
{
    public:

    static const CORE::CEvent CellClickedEvent;
    static const CORE::CEvent CellActionEvent;

    static void RegisterEvents( void );

    enum EDefaults
    {
        StripHeight = 26        ,   /**< the height the form is made for, logical pixels */
        CellSpacing = 4         ,   /**< between the cells, and at the ends */
        CellPadding = 8         ,   /**< left and right of the text of a cell */
        BadgePadding = 5        ,   /**< left and right of the text of a badge */
        BadgeGap = 6            ,   /**< between the text and the badge */
        BadgeMargin = 4         ,   /**< above and below a badge, less when the text of the badge needs the height */
        ActivityMinWidth = 160  ,   /**< what the cells leave the activity at least */
        NarrowCellWidth = 60        /**< a narrowed cell is not made narrower than this */
    };

    CStatusStripForm( void );

    explicit CStatusStripForm( CIGUIContext* context );

    virtual ~CStatusStripForm();

    /** Makes the form in the place of 'placeholder', which it fills; cells added before are made then */
    bool Build( CWidget* placeholder );

    /** The service whose operations the first cell shows (CActivityIndicatorForm::SetService()); NULL: none */
    void SetActivityService( CActivityService* service );

    CActivityIndicatorForm& GetActivityIndicator( void );

    /** Adds a cell at the right end; false for a name that is empty, has a '/' or is there already */
    bool AddCell( const CString& name, const CString& tooltip = CString::Empty, UInt32 minWidth = 0 );

    bool RemoveCell( const CString& name );

    bool HasCell( const CString& name ) const;

    UInt32 GetCellCount( void ) const;

    bool SetCellText( const CString& name, const CString& text );

    CString GetCellText( const CString& name ) const;

    /** A badge at the right end of the cell: empty for none, else a short text (a count) in a pill */
    bool SetCellBadge( const CString& name, const CString& badge );

    CString GetCellBadge( const CString& name ) const;

    bool SetCellTooltip( const CString& name, const CString& tooltip );

    /** Whether the cell may be shown; it is shown when it also has a text or a badge */
    bool SetCellVisible( const CString& name, bool visible );

    bool IsCellVisible( const CString& name ) const;

    /** Whether the cell is on screen now: visible, with a text or a badge */
    bool IsCellShown( const CString& name ) const;

    /** The action of a cell: an empty text takes it away */
    bool SetCellAction( const CString& name, const CString& text, const CString& tooltip = CString::Empty );

    CString GetCellActionText( const CString& name ) const;

    /** Does what a click on the action does (CellActionEvent); false for a cell that is not shown or has no action */
    bool ClickCellAction( const CString& name );

    /** Where the cell is, in the coordinates of the context; empty for a cell that is not shown or before a layout */
    CRect GetCellRect( const CString& name );

    /** Does what a click on the cell does (CellClickedEvent); false for a cell that is not shown */
    bool ClickCell( const CString& name );

    /** Places the cells again (done on every change and when the size of the strip or its line height changes; public for an application that changed fonts) */
    void Relayout( void );

    static UInt32 GetPreferredHeight( void ) { return (UInt32) StripHeight; }

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CStatusStripForm > TEventCallback;

    class SCell
    {
        public:

        CString name;
        CString text;
        CString badge;
        CString tooltip;
        CString action;
        CString actionTooltip;
        UInt32 minWidth;
        bool visible;

        SCell( void )
            : name()
            , text()
            , badge()
            , tooltip()
            , action()
            , actionTooltip()
            , minWidth( 0 )
            , visible( false )
        {}
    };
    typedef class SCell TCell;
    typedef GUCEF::vector< TCell > TCellVector;

    Int32 FindCell( const CString& name ) const;
    void MakeCellWidgets( const TCell& cell );
    void UpdateCellWidgets( const TCell& cell );
    static bool IsShown( const TCell& cell );

    void OnCellActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnActionActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CStatusStripForm( const CStatusStripForm& src );
    CStatusStripForm& operator=( const CStatusStripForm& src );

    private:

    TCellVector m_cells;
    CActivityIndicatorForm m_activity;
    Int32 m_laidOutWidth;           /**< the size of the strip the cells are placed for */
    Int32 m_laidOutHeight;
    Int32 m_laidOutLineHeight;      /**< the height of a line of text the cells are placed for */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSTATUSSTRIPFORM_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CVECTORSKIN_H
#include "gucefGUI_CVectorSkin.h"
#define GUCEF_GUI_CVECTORSKIN_H
#endif /* GUCEF_GUI_CVECTORSKIN_H ? */

#ifndef GUCEF_GUI_CLISTMENU_H
#include "gucefGUI_CListMenu.h"
#define GUCEF_GUI_CLISTMENU_H
#endif /* GUCEF_GUI_CLISTMENU_H ? */

#include "gucefGUI_CListMenuPainter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CWidgetPainter::TCommandVector TCommands;

const Int32 Padding = 8;

void
Fill( TCommands& commands, const CRect& rect, const CColour& colour )
{GUCEF_TRACE;

    if ( rect.IsEmpty() || 0 == colour.a )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_FILLRECT;
    command.rect = rect;
    command.colour = colour;
    commands.push_back( command );
}

/*-------------------------------------------------------------------------*/

void
Stroke( TCommands& commands, const CRect& rect, const CColour& colour )
{GUCEF_TRACE;

    if ( rect.IsEmpty() || 0 == colour.a )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_STROKERECT;
    command.rect = rect;
    command.colour = colour;
    command.thickness = 1;
    commands.push_back( command );
}

/*-------------------------------------------------------------------------*/

void
Text( TCommands& commands, CGUIContext& context, const CString& font, const CString& text, Int32 x, Int32 y, Int32 maxWidth, const CColour& colour )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || maxWidth <= 0 )
        return;
    bool cut = false;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_TEXT;
    command.font = font;
    command.text = CWidgetPainter::FitText( context, font, text, maxWidth, cut );
    command.x0 = x;
    command.y0 = y;
    command.colour = colour;
    command.textFlags = cut ? CDrawSurface::TEXTFLAG_ELIDED : CDrawSurface::TEXTFLAG_NONE;
    command.textArea = CRect( x, y, maxWidth, context.GetLineHeight( font ) );
    commands.push_back( command );
}

/*-------------------------------------------------------------------------*/

Int32
TextWidth( CGUIContext& context, const CString& font, const CString& text )
{GUCEF_TRACE;

    Int32 width = 0;
    Int32 height = 0;
    if ( text.IsNULLOrEmpty() || !context.MeasureText( font, text, 0, width, height ) )
        return 0;
    return width;
}

/*-------------------------------------------------------------------------*/

/** A part drawn by a skin: a vector skin gets the parameters after its own; false when there is no such skin */
bool
Part( TCommands& commands, CGUIContext& context, const CWidget& widget, const CString& skinName, const CRect& rect, const CString& parameters )
{GUCEF_TRACE;

    if ( skinName.IsNULLOrEmpty() || rect.IsEmpty() )
        return false;
    const CISkin* skin = context.FindSkin( skinName );
    const CString* drawing = GUCEF_NULL;
    CString allParameters;
    CDrawSurface::EVectorFit fit = CDrawSurface::VECTORFIT_STRETCH;
    if ( GUCEF_NULL != skin )
    {
        if ( skin->GetKind() != "vector" )
            return skin->PaintInState( widget, context, rect, commands, 0 );
        const CVectorSkin* vectorSkin = static_cast< const CVectorSkin* >( skin );
        drawing = &vectorSkin->GetDrawing();
        fit = vectorSkin->GetFit();
        allParameters = vectorSkin->GetParameters();
    }
    else
    if ( context.HasVectorDrawing( skinName ) )
    {
        drawing = &skinName;
        fit = CDrawSurface::VECTORFIT_CONTAIN;
    }
    if ( GUCEF_NULL == drawing || !context.HasVectorDrawing( *drawing ) )
        return false;
    if ( !parameters.IsNULLOrEmpty() )
    {
        if ( !allParameters.IsNULLOrEmpty() )
            allParameters += ';';
        allParameters += parameters;
    }
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_VECTOR;
    command.image = *drawing;
    command.rect = rect;
    command.text = allParameters;
    command.x0 = (Int32) fit;
    command.y0 = (Int32) context.GetVectorRevision();
    command.colour = CColour( 255, 255, 255, 255 );
    commands.push_back( command );
    return true;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CListMenuPainter::Paint( const CListMenu& menu, CGUIContext& context, const CRect& area, TCommandVector& commands )
{GUCEF_TRACE;

    if ( !menu.IsOpen() || area.IsEmpty() )
        return;

    const CMenuModel& model = menu.GetModel();
    const CString& font = menu.GetPropertyRef( EWidgetProperty_Font );
    const CColour labelColour = menu.GetColourProperty( "LabelColour" );
    const CColour hintColour = menu.GetColourProperty( "HintColour" );
    const CColour warningColour = menu.GetColourProperty( "WarningColour" );
    const CColour focusColour = menu.GetColourProperty( "FocusColour" );
    const CColour rimColour = menu.GetColourProperty( "RimColour" );
    const CString& iconDrawing = menu.GetPropertyRef( "IconDrawing" );
    const CString& rowSkin = menu.GetPropertyRef( "ListRowSkin" );
    const Int32 lineHeight = context.GetLineHeight( font );
    const bool sheet = CListMenu::LISTPLACEMENT_SHEET == menu.GetPlacement();

    // the panel or the sheet; the sheet has a grab handle on top
    const CRect panel = menu.GetPanelRect();
    if ( !Part( commands, context, menu, menu.GetPropertyRef( sheet ? "ListSheetSkin" : "ListPanelSkin" ), panel, sheet ? "handle=on" : "" ) )
    {
        Fill( commands, panel, menu.GetColourProperty( "PanelColour" ) );
        Stroke( commands, panel, rimColour );
        if ( sheet )
            Fill( commands, CRect( panel.left + panel.width / 2 - 20, panel.top + CListMenu::SheetHandleHeight / 2 - 2, 40, 4 ), rimColour );
    }

    const Int32 focus = menu.GetFocusedIndex();
    const Int32 pressed = menu.GetPressedIndex();
    CString hint;
    bool hintWarning = false;
    menu.GetFocusHint( hint, hintWarning );

    for ( UInt32 r=0; r<menu.GetRowCount(); ++r )
    {
        const CRect row = menu.GetRowRect( r );
        const Int32 index = menu.GetRowItem( r );
        const Int32 textTop = row.top + ( ( index >= 0 ? (Int32) menu.GetMetrics().GetSizes().Get( CMenuMetrics::CSizes::SIZE_ROWHEIGHT ) : row.height ) - lineHeight ) / 2;
        if ( CListMenu::ROW_TITLE == index )
        {
            Text( commands, context, font, model.GetSubject(), row.left + Padding, row.top + Padding / 2, row.width - 2 * Padding, labelColour );
            Text( commands, context, font, model.GetSubjectDetail(), row.left + Padding, row.top + Padding / 2 + lineHeight, row.width - 2 * Padding, hintColour );
            Fill( commands, CRect( row.left + Padding, row.Bottom() - 1, row.width - 2 * Padding, 1 ), rimColour );
            continue;
        }
        if ( CListMenu::ROW_BACK == index )
        {
            if ( menu.IsBackFocused() && !Part( commands, context, menu, rowSkin, row, "state=focus;accent=none" ) )
                Fill( commands, row, focusColour );
            Text( commands, context, font, "< " + menu.GetProperty( "BackText" ), row.left + Padding, textTop, row.width - 2 * Padding, labelColour );
            continue;
        }

        const CMenuItem& item = model.GetItem( (UInt32) index );
        if ( item.HasSeparatorBefore() && r > 0 )
            Fill( commands, CRect( row.left + Padding, row.top - CListMenu::SeparatorGap / 2 - 1, row.width - 2 * Padding, 1 ), rimColour );

        const bool isFocus = index == focus;
        const char* state = index == pressed ? "pressed" : ( !item.IsEnabled() ? "disabled" : ( isFocus ? "focus" : "normal" ) );
        CString parameters = "state=";
        parameters += state;
        parameters += item.IsConsequential() ? ";accent=warn" : ";accent=none";
        if ( !Part( commands, context, menu, rowSkin, row, parameters ) )
        {
            if ( isFocus || index == pressed )
                Fill( commands, row, index == pressed ? labelColour : focusColour );
        }
        if ( item.IsConsequential() )
            Fill( commands, CRect( row.left + 1, row.top + 2, 3, row.height - 4 ), warningColour );

        // icon, label, key text or hint, check mark, sub-menu arrow
        const Int32 rowHeight = (Int32) menu.GetMetrics().GetSizes().Get( CMenuMetrics::CSizes::SIZE_ROWHEIGHT );
        const Int32 iconSide = ( rowHeight * 3 ) / 5;
        const Int32 iconLeft = row.left + Padding;
        const CRect iconRect( iconLeft, row.top + ( rowHeight - iconSide ) / 2, iconSide, iconSide );
        CString iconName = item.IsEnabled() ? item.GetIcon() : CString( "lock" );
        if ( item.IsChecked() )
            iconName = "ok";
        if ( !iconName.IsNULLOrEmpty() )
        {
            CString iconParameters = "icon=";
            iconParameters += iconName;
            iconParameters += ";state=";
            iconParameters += state;
            if ( !Part( commands, context, menu, iconDrawing, iconRect, iconParameters ) && item.IsChecked() )
                Fill( commands, CRect( iconRect.left + iconSide / 4, iconRect.top + iconSide / 4, iconSide / 2, iconSide / 2 ), labelColour );
        }
        const Int32 textLeft = iconLeft + rowHeight;
        CString right = isFocus && !hint.IsNULLOrEmpty() ? hint : menu.GetRowKeyText( index );
        const CColour rightColour = isFocus && hintWarning ? warningColour : hintColour;
        Int32 rightWidth = TextWidth( context, font, right );
        Int32 arrowWidth = 0;
        if ( item.HasSubMenu() )
        {
            arrowWidth = TextWidth( context, font, ">" ) + Padding;
            Text( commands, context, font, ">", row.Right() - Padding - arrowWidth + Padding, textTop, arrowWidth, labelColour );
        }
        const Int32 rightLeft = row.Right() - Padding - arrowWidth - rightWidth;
        Text( commands, context, font, right, rightLeft, textTop, rightWidth + 1, rightColour );
        const CColour textColour = item.IsEnabled() ? ( index == pressed ? CColour( 20, 20, 24, 255 ) : labelColour ) : hintColour;
        Text( commands, context, font, item.GetLabel(), textLeft, textTop, rightLeft - textLeft - Padding, textColour );
        if ( !item.IsEnabled() && !item.GetDisabledReason().IsNULLOrEmpty() )
            Text( commands, context, font, item.GetDisabledReason(), textLeft, textTop + lineHeight, row.Right() - Padding - textLeft, warningColour );

        // the hold progress along the bottom of the row
        if ( isFocus && menu.IsHolding() )
            Fill( commands, CRect( row.left, row.Bottom() - 3, (Int32) ( (Float32) row.width * menu.GetHoldProgress() ), 3 ), warningColour );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

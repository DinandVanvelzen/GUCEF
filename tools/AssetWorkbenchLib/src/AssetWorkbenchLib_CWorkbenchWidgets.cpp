/*
 *  AssetWorkbenchLib: the widgets the panels of the workbench are made of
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#include "AssetWorkbenchLib_CWorkbenchWidgets.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

GUI::CWidget*
Make( GUI::CGUIContext& context, const char* type, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size )
{GUCEF_TRACE;

    GUI::CWidget* widget = context.CreateWidget( type, name, parent );
    if ( GUCEF_NULL == widget )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchWidgets: There is no widget of the type " << type << " for " << name );
        return GUCEF_NULL;
    }
    widget->SetProperty( GUI::EWidgetProperty_Position, position );
    widget->SetProperty( GUI::EWidgetProperty_Size, size );
    return widget;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchWidgets::MakePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size )
{GUCEF_TRACE;

    GUI::CWidget* panel = Make( context, "Panel", name, parent, position, size );
    if ( GUCEF_NULL != panel )
        panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return panel;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchWidgets::MakeLabel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* label = Make( context, "Label", name, parent, position, size );
    if ( GUCEF_NULL == label )
        return GUCEF_NULL;
    label->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    label->SetProperty( GUI::EWidgetProperty_TextColour, "176,182,196,255" );
    label->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    label->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
    label->SetProperty( GUI::EWidgetProperty_Text, text );
    return label;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchWidgets::MakeTitle( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* label = MakeLabel( context, name, parent, position, size, text );
    if ( GUCEF_NULL != label )
        label->SetProperty( GUI::EWidgetProperty_TextColour, "226,230,238,255" );
    return label;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchWidgets::MakeButton( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CWidget* button = Make( context, "Button", name, parent, position, size );
    if ( GUCEF_NULL == button )
        return GUCEF_NULL;
    button->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    button->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    button->SetProperty( GUI::EWidgetProperty_Text, text );
    return button;
}
/*-------------------------------------------------------------------------*/

GUI::CWidget*
CWorkbenchWidgets::MakeEditbox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CWidget* box = Make( context, "Editbox", name, parent, position, size );
    if ( GUCEF_NULL != box )
        box->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return box;
}
/*-------------------------------------------------------------------------*/

GUI::CCombobox*
CWorkbenchWidgets::MakeCombobox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CCombobox* box = GUI::CWidget::As< GUI::CCombobox >( Make( context, "Combobox", name, parent, position, size ) );
    if ( GUCEF_NULL != box )
        box->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return box;
}
/*-------------------------------------------------------------------------*/

GUI::CListbox*
CWorkbenchWidgets::MakeListbox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CListbox* list = GUI::CWidget::As< GUI::CListbox >( Make( context, "Listbox", name, parent, position, size ) );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    list->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    list->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return list;
}
/*-------------------------------------------------------------------------*/

GUI::CGridView*
CWorkbenchWidgets::MakeGrid( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CGridView* grid = GUI::CWidget::As< GUI::CGridView >( Make( context, "GridView", name, parent, position, size ) );
    if ( GUCEF_NULL == grid )
        return GUCEF_NULL;
    grid->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    grid->SetProperty( GUI::EWidgetProperty_SelectionMode, "Cell" );
    grid->SetProperty( GUI::EWidgetProperty_CellEditing, "true" );
    grid->SetProperty( GUI::EWidgetProperty_CellClipboard, "true" );
    grid->SetProperty( GUI::EWidgetProperty_FitMode, "Fill" );
    grid->SetProperty( GUI::EWidgetProperty_ResizableColumns, "true" );
    grid->SetProperty( GUI::EWidgetProperty_MovableColumns, "true" );
    grid->SetProperty( GUI::EWidgetProperty_ScrollBars, "true" );
    grid->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return grid;
}
/*-------------------------------------------------------------------------*/

GUI::CSplitter*
CWorkbenchWidgets::MakeSplitter( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, bool isVertical, const char* ratio, const char* firstMin, const char* secondMin )
{GUCEF_TRACE;

    GUI::CSplitter* split = GUI::CWidget::As< GUI::CSplitter >( Make( context, "Splitter", name, parent, "0,0 0,0", "1,0 1,0" ) );
    if ( GUCEF_NULL == split )
        return GUCEF_NULL;
    if ( isVertical )
        split->SetProperty( GUI::EWidgetProperty_Orientation, "Vertical" );
    split->SetProperty( GUI::EWidgetProperty_DefaultSplitRatio, ratio );
    split->SetProperty( GUI::EWidgetProperty_SplitRatio, ratio );
    split->SetProperty( GUI::EWidgetProperty_HandleSize, "5" );
    split->SetProperty( GUI::EWidgetProperty_FirstMinSize, firstMin );
    split->SetProperty( GUI::EWidgetProperty_SecondMinSize, secondMin );
    split->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return split;
}
/*-------------------------------------------------------------------------*/

GUI::CFoldablePanel*
CWorkbenchWidgets::MakeFoldable( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* dock, const CORE::CString& title, const CORE::CString& tooltip )
{GUCEF_TRACE;

    GUI::CFoldablePanel* panel = GUI::CWidget::As< GUI::CFoldablePanel >( Make( context, "FoldablePanel", name, parent, "0,0 0,0", "1,0 1,0" ) );
    if ( GUCEF_NULL == panel )
        return GUCEF_NULL;
    panel->SetProperty( GUI::EWidgetProperty_Dock, dock );
    panel->SetProperty( GUI::EWidgetProperty_TitleHeight, "22" );
    panel->SetProperty( GUI::EWidgetProperty_Title, title );
    panel->SetProperty( GUI::EWidgetProperty_Tooltip, tooltip );
    return panel;
}
/*-------------------------------------------------------------------------*/

void
CWorkbenchWidgets::SetText( GUI::CWidget* widget, const CORE::CString& text )
{GUCEF_TRACE;

    if ( GUCEF_NULL != widget && widget->GetProperty( GUI::EWidgetProperty_Text ) != text )
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

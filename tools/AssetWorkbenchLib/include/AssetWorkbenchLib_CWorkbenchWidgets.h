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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI { class CGUIContext; class CWidget; class CSplitter; class CFoldablePanel; class CGridView; class CCombobox; class CListbox; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the widgets of a panel with the look that the panels of the workbench share. Places and sizes are texts as in a
 *  layout file: "scale,offset scale,offset". Every function returns NULL when the widget cannot be made.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchWidgets
{
    public:

    static GUI::CWidget* MakePanel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size );

    static GUI::CWidget* MakeLabel( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text );

    /** A label for a title: brighter than the others */
    static GUI::CWidget* MakeTitle( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text );

    static GUI::CWidget* MakeButton( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& text, const CORE::CString& tooltip );

    static GUI::CWidget* MakeEditbox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip );

    static GUI::CCombobox* MakeCombobox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip );

    static GUI::CListbox* MakeListbox( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip );

    /** A table for a model: cells can be selected and, where the model allows it, edited, and columns be resized, moved and chosen */
    static GUI::CGridView* MakeGrid( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const CORE::CString& position, const CORE::CString& size, const CORE::CString& tooltip );

    /** Fills its parent. 'firstMin' and 'secondMin' are pixels */
    static GUI::CSplitter* MakeSplitter( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, bool isVertical, const char* ratio, const char* firstMin, const char* secondMin );

    static GUI::CFoldablePanel* MakeFoldable( GUI::CGUIContext& context, const CORE::CString& name, GUI::CWidget* parent, const char* dock, const CORE::CString& title, const CORE::CString& tooltip );

    /** Sets the text of a widget when it differs, so that nothing is drawn again without a need */
    static void SetText( GUI::CWidget* widget, const CORE::CString& text );

    private:

    CWorkbenchWidgets( void );   /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

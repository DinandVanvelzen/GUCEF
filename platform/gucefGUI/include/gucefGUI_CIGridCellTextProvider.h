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

#ifndef GUCEF_GUI_CIGRIDCELLTEXTPROVIDER_H
#define GUCEF_GUI_CIGRIDCELLTEXTPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

class CGridView;

/**
 *  The whole text of the cells of a grid whose string list holds a shortened or flattened form of it (a row of the
 *  string list is one line: a text of several lines is shown as one). The grid asks it for what leaves the grid as
 *  text: the copies of the standard context menu and the CSV export (CGridView::SetCellTextProvider()). A grid with a
 *  model does not ask it, the model gives the text of its cells itself. The provider is not owned by the grid
 */
class GUCEF_GUI_PUBLIC_CPP CIGridCellTextProvider
{
    public:

    CIGridCellTextProvider( void );

    virtual ~CIGridCellTextProvider();

    /**
     *  The whole text of a cell: the row in the order of the grid and the column of the data. False when the text the
     *  grid has is the whole text
     */
    virtual bool GetCellFullText( const CGridView& grid, Int32 row, Int32 column, CString& text ) const = 0;

    private:

    CIGridCellTextProvider( const CIGridCellTextProvider& src );
    CIGridCellTextProvider& operator=( const CIGridCellTextProvider& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIGRIDCELLTEXTPROVIDER_H ? */

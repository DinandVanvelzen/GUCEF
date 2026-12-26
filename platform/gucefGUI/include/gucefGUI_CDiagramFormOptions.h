/*
 *  gucefGUI: which parts of a diagram form are shown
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

#ifndef GUCEF_GUI_CDIAGRAMFORMOPTIONS_H
#define GUCEF_GUI_CDIAGRAMFORMOPTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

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

/** which parts of a diagram form are shown */
class GUCEF_GUI_PUBLIC_CPP CDiagramFormOptions
{
    public:

    CDiagramFormOptions( void );

    bool HasToolBar( void ) const { return m_toolBar; }
    void SetHasToolBar( bool value ) { m_toolBar = value; }

    bool HasPalette( void ) const { return m_palette; }
    void SetHasPalette( bool value ) { m_palette = value; }

    bool HasLayerList( void ) const { return m_layerList; }
    void SetHasLayerList( bool value ) { m_layerList = value; }

    bool HasInspector( void ) const { return m_inspector; }
    void SetHasInspector( bool value ) { m_inspector = value; }

    bool HasProblemList( void ) const { return m_problemList; }
    void SetHasProblemList( bool value ) { m_problemList = value; }

    private:

    bool m_toolBar;
    bool m_palette;
    bool m_layerList;
    bool m_inspector;
    bool m_problemList;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMFORMOPTIONS_H ? */

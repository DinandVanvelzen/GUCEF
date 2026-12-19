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

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#define GUCEF_GUI_STANDARDTHEMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A dark theme (a GUITheme tree for CGUIContext::SetTheme()) in the style of current game engine tools: dark
 *  grey surfaces, light text, a blue accent for focus, selection and progress. 'fontName' is the font every
 *  widget uses, a font registered with the context. The forms gucefGUI comes with are made for it.
 */
GUCEF_GUI_PUBLIC_CPP void BuildDarkTheme( CORE::CDataNode& theme, const CString& fontName );

/**
 *  Adds the neutral default skins of the menus (CRadialMenu in its three styles, CListMenu) to a theme: plain grey tiles,
 *  circles and wedges, the hub, the label plates, the hold arc, the tether, the list panel, sheet and rows, and an icon set
 *  of generic commands (info, ok, cancel, close, plus, minus, search, settings, arrow, back, more, lock, open, edit, copy,
 *  delete, share). The drawings are read from 'vfsFolder' when the theme is set: the folder "gucefGUI/skins/menus" once
 *  the data of gucefGUI is mounted (CGuiGlobal::MountData()); reading them needs a JSON codec. Products bring their own
 *  drawings with the same parameters.
 */
GUCEF_GUI_PUBLIC_CPP void AddDefaultMenuSkins( CORE::CDataNode& theme, const CString& vfsFolder );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

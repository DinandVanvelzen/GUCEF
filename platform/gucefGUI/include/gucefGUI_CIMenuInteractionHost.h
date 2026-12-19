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

#ifndef GUCEF_GUI_CIMENUINTERACTIONHOST_H
#define GUCEF_GUI_CIMENUINTERACTIONHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MENUTYPES_H
#include "gucefGUI_MenuTypes.h"
#define GUCEF_GUI_MENUTYPES_H
#endif /* GUCEF_GUI_MENUTYPES_H ? */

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
 *  What CMenuInteraction asks of the menu widget it serves: to take itself off the screen, to draw again, and to lay out
 *  again for another level of sub-menu
 */
class GUCEF_GUI_PUBLIC_CPP CIMenuInteractionHost
{
    public:

    CIMenuInteractionHost( void );
    virtual ~CIMenuInteractionHost();

    /** Takes the menu off the screen; the interaction raises the events of the close itself */
    virtual void OnMenuInteractionClose( TMenuCloseReason reason ) = 0;

    /** The focus, the pressed item, the hold or a hint changed: the menu draws again */
    virtual void OnMenuInteractionChanged( void ) = 0;

    /** A sub-menu was entered or left: the menu lays itself out again for the items of GetModel() */
    virtual void OnMenuInteractionLevelChanged( TMenuInputDevice device ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIMENUINTERACTIONHOST_H ? */

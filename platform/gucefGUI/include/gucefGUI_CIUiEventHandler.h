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


#ifndef GUCEF_GUI_CIUIEVENTHANDLER_H
#define GUCEF_GUI_CIUIEVENTHANDLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CUIEVENTCALL_H
#include "gucefGUI_CUiEventCall.h"
#define GUCEF_GUI_CUIEVENTCALL_H
#endif /* GUCEF_GUI_CUIEVENTCALL_H ? */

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
 *  What an application implements to answer the events that a layout binds by name: it registers itself with
 *  CUiEventBindings::RegisterHandler() under the names that the Bindings properties of the layout use.
 */
class GUCEF_GUI_PUBLIC_CPP CIUiEventHandler
{
    public:

    CIUiEventHandler( void );

    virtual ~CIUiEventHandler();

    /** An event that is bound to one of the names of this handler happened */
    virtual void OnUiEvent( const CUiEventCall& call ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIUIEVENTHANDLER_H ? */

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

#ifndef GUCEF_GUI_CIGUITARGETLOCATOR_H
#define GUCEF_GUI_CIGUITARGETLOCATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_GUI_CGUITARGET_H
#include "gucefGUI_CGuiTarget.h"
#define GUCEF_GUI_CGUITARGET_H
#endif /* GUCEF_GUI_CGUITARGET_H ? */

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
 *  Resolves a CGuiTarget into a logical screen rectangle and visibility flag.
 */
class GUCEF_GUI_PUBLIC_CPP CIGuiTargetLocator
{
    public:

    virtual ~CIGuiTargetLocator() {}

    virtual bool CanLocate( const CORE::CString& scheme ) const = 0;

    virtual bool Locate( const CGuiTarget& target, CRect& rectOut, bool& visibleOut ) const = 0;

    virtual bool BringIntoView( const CGuiTarget& target )
    {
        (void) target;
        return false;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIGUITARGETLOCATOR_H ? */

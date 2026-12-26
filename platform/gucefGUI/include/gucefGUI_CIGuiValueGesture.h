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

#ifndef GUCEF_GUI_CIGUIVALUEGESTURE_H
#define GUCEF_GUI_CIGUIVALUEGESTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICHOREOGRAPHY_H
#include "gucefGUI_CGuiChoreography.h"
#define GUCEF_GUI_CGUICHOREOGRAPHY_H
#endif /* GUCEF_GUI_CGUICHOREOGRAPHY_H ? */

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
 *  Extension interface that translates a STEP_SET_VALUE step on a matching target
 *  into a custom sequence of choreography steps.
 */
class GUCEF_GUI_PUBLIC_CPP CIGuiValueGesture
{
    public:

    virtual ~CIGuiValueGesture() {}

    virtual bool CanHandle( const CGuiTarget& target ) const = 0;

    virtual bool BuildGesture( const CGuiTarget& target     ,
                               const CORE::CString& value   ,
                               CGuiChoreography& stepsOut   ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIGUIVALUEGESTURE_H ? */

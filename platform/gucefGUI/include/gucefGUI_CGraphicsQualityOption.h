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

#ifndef GUCEF_GUI_CGRAPHICSQUALITYOPTION_H
#define GUCEF_GUI_CGRAPHICSQUALITYOPTION_H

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

/**
 *  One option of the graphics quality of an application, like the detail of its spheres: what the player can pick
 *  and what each preset makes of it. The picks are text; what a value means is up to the application.
 */
class GUCEF_GUI_PUBLIC_CPP CGraphicsQualityOption
{
    public:

    typedef GUCEF::vector< CString > TStringVector;

    CGraphicsQualityOption( void );

    /** The key in the video settings and the name of the widget, no spaces */
    void SetName( const CString& name );

    const CString& GetName( void ) const;

    /** What the player reads */
    void SetLabel( const CString& label );

    const CString& GetLabel( void ) const;

    /** What can be picked, in the order of the list, the cheapest first */
    void SetChoices( const TStringVector& choices );

    const TStringVector& GetChoices( void ) const;

    /** The choice of the presets Low, Medium, High and Ultra, in that order */
    void SetPresetValues( const TStringVector& presetValues );

    const TStringVector& GetPresetValues( void ) const;

    private:

    CString m_name;
    CString m_label;
    TStringVector m_choices;
    TStringVector m_presetValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGRAPHICSQUALITYOPTION_H ? */

/*
 *  AssetWorkbenchLib: the colour legend of the skin weight views, as a form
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H
#define ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The legend of the views of skin weights: for the heat map a title that names the bones
 *  and the colour ramp from 0 to 1 with its contour lines; for "dominant bone" the title only, that says what the colours are.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightLegendForm : public GUI::CFormEx
{
    public:

    /** The steps of the ramp: a contour step each */
    enum { Steps = 20, Width = 300, Height = 62 };

    CWeightLegendForm( void );
    explicit CWeightLegendForm( GUI::CIGUIContext* context );
    virtual ~CWeightLegendForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** What the legend says; 'ramp': with the colour ramp (the heat map) */
    void Show( const CORE::CString& title, bool ramp );

    CORE::CString GetTitle( void ) const;
    bool IsRampShown( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWeightLegendForm( const CWeightLegendForm& src );
    CWeightLegendForm& operator=( const CWeightLegendForm& src );

    private:

    CORE::CString m_title;
    bool m_ramp;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTLEGENDFORM_H ? */

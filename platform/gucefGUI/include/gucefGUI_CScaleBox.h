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


#ifndef GUCEF_GUI_CSCALEBOX_H
#define GUCEF_GUI_CSCALEBOX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CPANEL_H
#include "gucefGUI_CPanel.h"
#define GUCEF_GUI_CPANEL_H
#endif /* GUCEF_GUI_CPANEL_H ? */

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
 *  A panel that scales its content to the room it has: the children are laid out at their own size (their design size, the size
 *  of the largest one) and every pixel length below the box is multiplied by the factor the stretch rule gives, as in a
 *  ScaledCanvas. The content is placed in the box by the slots of the children (centred when a child has none).
 *
 *  Properties:
 *  - Stretch: None (factor 1), Fill (each axis gets the factor that makes the design size the size of the box), ScaleToFit (the
 *    smaller of the two factors: the content fits), ScaleToFitX and ScaleToFitY (the factor of one axis for both),
 *    UserSpecified (StretchScale).
 *  - StretchDirection: Both, DownOnly (the content is never made larger than its design size), UpOnly (never smaller).
 *  - StretchScale: the factor of UserSpecified.
 */
class GUCEF_GUI_PUBLIC_CPP CScaleBox : public CPanel
{
    public:

    CScaleBox( void );

    CScaleBox( const CString& widgetTypeName );

    virtual ~CScaleBox();

    /** Sets the factors without a design size: 1 and 1, which is what the context uses to measure the children at their design size */
    void ResetContentScale( void );

    /** Makes the factors from the rectangle of the box and the design size of its content */
    void UpdateContentScale( Int32 designWidth, Int32 designHeight );

    /**
     *  The factors of a stretch rule for a box of 'boxWidth' x 'boxHeight' and a design size of 'designWidth' x 'designHeight'.
     *  'stretch' and 'direction' are the words of the properties; a design size of 0 or less, or an unknown word, gives 1 and 1.
     */
    static void ComputeScale( const CString& stretch, const CString& direction, Float32 userScale, Int32 boxWidth, Int32 boxHeight, Int32 designWidth, Int32 designHeight, Float32& scaleX, Float32& scaleY );

    virtual bool GetNaturalSize( Int32& width, Int32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetContentScale( Float32& scaleX, Float32& scaleY ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "ScaleBox"; }

    static CWidget* Create( void );

    private:

    CScaleBox( const CScaleBox& src );
    CScaleBox& operator=( const CScaleBox& src );

    private:

    Float32 m_scaleX;
    Float32 m_scaleY;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSCALEBOX_H ? */

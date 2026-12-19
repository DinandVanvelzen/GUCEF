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

#ifndef GUCEF_GUI_CMENUMETRICS_H
#define GUCEF_GUI_CMENUMETRICS_H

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
 *  The sizes of a menu: the size class chosen when it opens (kept while it is open), the sizes of that class in logical
 *  pixels (the defaults of the class or what a theme sets), times the menu scale, and the physical rules where the
 *  density of the screen is measured:
 *  - touch: the item body is kept between 9 and 12 mm (the whole ring scales with it, so its shape stays), text at least
 *    1.9 mm, the close mark of the hub at least 7 mm;
 *  - gamepad: text at least 9 window pixels per 800 window pixels of height, and at least 1.6 mm;
 *  - pointer: text at least 18 window pixels at 1080 lines of window, scaled by the window height.
 *  The subject line of the hub is never smaller than the labels. No allocation.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuMetrics
{
    public:

    /** The sizes of one size class, in logical pixels */
    class GUCEF_GUI_PUBLIC_CPP CSizes
    {
        public:

        enum ESize
        {
            SIZE_ITEM           = 0 ,   /**< the side of a tile; a round item is 1.1 times as wide */
            SIZE_RINGRADIUS     = 1 ,   /**< the distance of the item centres from the hub centre */
            SIZE_HUBDIAMETER    = 2 ,
            SIZE_WEDGEINNER     = 3 ,   /**< the inner radius of a wedge */
            SIZE_WEDGEOUTER     = 4 ,
            SIZE_LABEL          = 5 ,   /**< the text height of the labels */
            SIZE_LABELMAXWIDTH  = 6 ,
            SIZE_HUBSUBJECT     = 7 ,   /**< the text height of the subject in the hub */
            SIZE_HUBLABEL       = 8 ,   /**< the text height of the label of the focused item in the hub */
            SIZE_HUBHINT        = 9 ,
            SIZE_ROWHEIGHT      = 10,   /**< a row of a list menu */

            SIZE_COUNT          = 11
        };

        CSizes( void );

        void Set( ESize size, Float32 value );
        Float32 Get( ESize size ) const;

        /** The name of the theme property of a size: ItemSize, RingRadius, HubDiameter, WedgeInner, WedgeOuter, LabelSize, LabelMaxWidth, HubSubjectSize, HubLabelSize, HubHintSize, RowHeight */
        static const char* GetPropertyName( ESize size );

        private:

        Float32 m_values[ SIZE_COUNT ];
    };

    CMenuMetrics( void );

    /** The sizes the classes have in logical pixels when a theme sets none */
    static void GetClassDefaults( TMenuSizeClass sizeClass, CSizes& sizes );

    /** The name of a size class: Auto, Pointer, Gamepad, Touch, TouchPortrait */
    static const char* GetSizeClassName( TMenuSizeClass sizeClass );

    /** The size class of a name (any case); MENUSIZECLASS_AUTO for anything else */
    static TMenuSizeClass ParseSizeClass( const CString& name );

    /** Multiplies every size; kept between 0.8 and 1.5 */
    void SetScale( Float32 scale );
    Float32 GetScale( void ) const;

    /**
     *  The physical size of a logical pixel in millimetres and whether it is measured (else a fallback of the platform, which
     *  the physical rules ignore). 0 is unknown
     */
    void SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured );
    Float32 GetMillimetresPerLogicalPixel( void ) const;
    bool IsMeasured( void ) const;

    /** The height of the window in window pixels and the window pixels per logical pixel, for the text rules of the gamepad and pointer classes */
    void SetWindowHeight( Float32 windowPixels, Float32 windowPixelsPerLogicalPixel );

    /** The diagonal of the screen of the window in inches, 0 when unknown; under 10 inches is a handheld */
    void SetScreenDiagonal( Float32 inches );
    bool IsHandheldScreen( void ) const;

    /**
     *  The size class for an open: the requested one, or for MENUSIZECLASS_AUTO the one of the device that opened the menu:
     *  touch opens Touch (TouchPortrait when the safe area is taller than wide), a gamepad Gamepad, a mouse, pen or key
     *  Pointer, or Gamepad on a handheld screen
     */
    TMenuSizeClass ChooseSizeClass( TMenuSizeClass requested, TMenuInputDevice device, const CRect& safeArea ) const;

    /** Works out the sizes of the class from 'baseSizes' (the class sizes in logical pixels) for the style; GetSizes() has them */
    void Apply( TMenuSizeClass sizeClass, TRadialMenuStyle style, const CSizes& baseSizes );

    TMenuSizeClass GetSizeClass( void ) const;

    const CSizes& GetSizes( void ) const;

    /** The side of the close mark of the hub */
    Float32 GetCloseMarkSize( void ) const;

    /** The size of the drawn body of an item in millimetres (the tile, the circle, the chord of a wedge at its middle radius); 0 when the density is unknown */
    Float32 GetItemBodyMillimetres( void ) const;

    /** The drawn body of an item in logical pixels for the style of the last Apply() */
    Float32 GetItemBodyPixels( void ) const;

    private:

    Float32 ItemBody( const CSizes& sizes ) const;

    private:

    CSizes m_sizes;
    TMenuSizeClass m_sizeClass;
    TRadialMenuStyle m_style;
    Float32 m_scale;
    Float32 m_mmPerLogicalPixel;
    Float32 m_windowHeight;
    Float32 m_windowPixelsPerLogicalPixel;
    Float32 m_screenDiagonal;
    Float32 m_closeMarkSize;
    bool m_measured;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUMETRICS_H ? */

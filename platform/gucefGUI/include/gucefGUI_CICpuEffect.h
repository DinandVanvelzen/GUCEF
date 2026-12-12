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

#ifndef GUCEF_GUI_CICPUEFFECT_H
#define GUCEF_GUI_CICPUEFFECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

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

class CGUIContext;

/**
 *  The CPU version of an effect: fills pixels as the fragment program of the effect would. Drivers that draw on the CPU (the
 *  software renderer, the null driver) use it; it is optional, without one these drivers draw nothing for the effect.
 */
class GUCEF_GUI_PUBLIC_CPP CICpuEffect
{
    public:

    virtual ~CICpuEffect();

    /**
     *  Fills 'height' rows of 'width' pixels (RGBA, 8 bits per channel, premultiplied, 'rowBytes' apart) of the rectangle the effect
     *  covers: pixel (x,y) of the rows is pixel (left + x, top + y) of a rectangle of 'rectWidth' x 'rectHeight' frame pixels, so uv
     *  of its centre is ( ( left + x + 0.5 ) / rectWidth, ( top + y + 0.5 ) / rectHeight ). 'scale' is the render scale. False when
     *  nothing could be drawn
     */
    virtual bool RenderCpu( const CGuiEffect& effect, const CEffectParameters& parameters, const CGUIContext& context,
                            UInt32 rectWidth, UInt32 rectHeight, UInt32 left, UInt32 top, UInt32 width, UInt32 height,
                            Float32 scale, UInt8* rgba, UInt32 rowBytes ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CICPUEFFECT_H ? */

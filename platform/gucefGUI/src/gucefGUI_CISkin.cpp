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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefGUI_CISkin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CISkin::CISkin( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CISkin::~CISkin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CISkin::Paint( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands ) const
{GUCEF_TRACE;

    return PaintInState( widget, context, area, commands, widget.GetState() );
}

/*-------------------------------------------------------------------------*/

const char*
CISkin::GetStateName( UInt32 state )
{GUCEF_TRACE;

    if ( 0 != ( state & CWidget::STATE_DISABLED ) )
        return "disabled";
    if ( 0 != ( state & CWidget::STATE_PRESSED ) && 0 != ( state & CWidget::STATE_HOVERED ) )
        return "pressed";
    if ( 0 != ( state & CWidget::STATE_HOVERED ) )
        return "hover";
    return "normal";
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

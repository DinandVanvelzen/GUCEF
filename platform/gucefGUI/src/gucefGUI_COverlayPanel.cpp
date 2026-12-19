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
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefGUI_COverlayPanel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COverlayPanel::COverlayPanel( void )
    : CPanel( "Overlay" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COverlayPanel::COverlayPanel( const CString& widgetTypeName )
    : CPanel( widgetTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COverlayPanel::~COverlayPanel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
COverlayPanel::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW COverlayPanel();
}

/*-------------------------------------------------------------------------*/

bool
COverlayPanel::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    return GetExtentNaturalSize( width, height );
}

/*-------------------------------------------------------------------------*/

const CString&
COverlayPanel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::COverlayPanel";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

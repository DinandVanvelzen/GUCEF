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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CICarouselModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CICarouselModel::SlidesChangedEvent = "GUCEF::GUI::CICarouselModel::SlidesChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CICarouselModel::RegisterEvents( void )
{GUCEF_TRACE;

    SlidesChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CICarouselModel::CICarouselModel( void )
    : CORE::CObservingNotifier()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CICarouselModel::~CICarouselModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CICarouselModel::ReleaseSlideWidget( UInt32 index, CWidget* widget )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget )
        return;
    CGUIContext* context = widget->GetContext();
    if ( GUCEF_NULL != context )
        context->DestroyWidget( widget );
}

/*-------------------------------------------------------------------------*/

bool
CICarouselModel::IsSlideHeavy( UInt32 index ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CString
CICarouselModel::GetSlideTitle( UInt32 index ) const
{GUCEF_TRACE;

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CString&
CICarouselModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CICarouselModel";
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

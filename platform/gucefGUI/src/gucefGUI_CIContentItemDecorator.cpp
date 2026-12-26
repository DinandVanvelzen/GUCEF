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

#include "gucefGUI_CIContentItemDecorator.h"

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

const CORE::CEvent CIContentItemDecorator::ItemsChangedEvent = "GUCEF::GUI::CIContentItemDecorator::ItemsChangedEvent";

const char* const CIContentItemDecorator::BadgeCheck = "check";
const char* const CIContentItemDecorator::BadgeCircle = "circle";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CIContentItemDecorator::RegisterEvents( void )
{GUCEF_TRACE;

    ItemsChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CIContentItemDecorator::SDecoratedItem::SDecoratedItem( void )
    : path()
    , name()
    , isDirectory( false )
    , typeName()
    , flags( ITEMFLAG_NONE )
    , badgeIconName()
    , badgeText()
    , statusText()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIContentItemDecorator::CIContentItemDecorator( void )
    : CORE::CObservingNotifier()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CIContentItemDecorator::~CIContentItemDecorator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CIContentItemDecorator::GetSegmentIconName( const CString& folderPath, const CString& segmentPath )
{GUCEF_TRACE;

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CIContentItemDecorator::IsItemListed( const CString& path ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

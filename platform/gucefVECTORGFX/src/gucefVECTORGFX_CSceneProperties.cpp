/*
 *  gucefVECTORGFX: the names of the properties that every element can have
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefVECTORGFX_CSceneProperties.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CSceneProperties::Parent = "parent";
const CORE::CString CSceneProperties::Order = "order";
const CORE::CString CSceneProperties::Position = "position";
const CORE::CString CSceneProperties::Size = "size";
const CORE::CString CSceneProperties::Layer = "layer";
const CORE::CString CSceneProperties::Locked = "locked";
const CORE::CString CSceneProperties::Visible = "visible";
const CORE::CString CSceneProperties::Name = "name";
const CORE::CString CSceneProperties::Text = "text";
const CORE::CString CSceneProperties::Fill = "fill";
const CORE::CString CSceneProperties::Stroke = "stroke";
const CORE::CString CSceneProperties::Outline = "outline";
const CORE::CString CSceneProperties::ApplicationKey = "key";
const CORE::CString CSceneProperties::ApplicationData = "data";
const CORE::CString CSceneProperties::Zone = "zone";
const CORE::CString CSceneProperties::TiedTo = "tiedTo";
const CORE::CString CSceneProperties::Source = "source";
const CORE::CString CSceneProperties::Target = "target";
const CORE::CString CSceneProperties::ConnectionOrder = "connectionOrder";
const CORE::CString CSceneProperties::RouteStyle = "route";
const CORE::CString CSceneProperties::Marks = "marks";
const CORE::CString CSceneProperties::FileMembers = "fileMembers";

/*-------------------------------------------------------------------------*/

bool
CSceneProperties::IsCommon( const CORE::CString& name )
{GUCEF_TRACE;

    return name == Parent || name == Order || name == Position || name == Size || name == Layer || name == Locked ||
           name == Visible || name == Name || name == Text || name == Fill || name == Stroke || name == Outline || name == ApplicationKey ||
           name == ApplicationData || name == Zone || name == TiedTo || name == Source || name == Target ||
           name == ConnectionOrder || name == RouteStyle || name == Marks || name == FileMembers;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

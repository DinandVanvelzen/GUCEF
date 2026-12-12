/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTMAPPING_H
#define GUCEF_INPUT_CINPUTMAPPING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONDEFINITION_H
#include "gucefINPUT_CInputActionDefinition.h"
#define GUCEF_INPUT_CINPUTACTIONDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTACTIONDEFINITION_H ? */

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Binds one control to one action. The modifiers change the value of the control before it reaches the action,
 *  the triggers decide for this mapping alone when the action is active.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputMapping
{
    public:

    CInputMapping( void );

    CInputMapping( const CString& actionName, const CInputControlPath& control );

    bool Deserialize( const CORE::CDataNode& node );

    bool Serialize( CORE::CDataNode& node ) const;

    bool operator==( const CInputMapping& other ) const;

    bool operator!=( const CInputMapping& other ) const;

    CString actionName;
    CInputControlPath control;
    CInputActionDefinition::TModifierVector modifiers;
    CInputActionDefinition::TTriggerVector triggers;
    CString mappableName;       /**< the name under which a player can rebind the mapping, empty when it cannot be rebound */
    CString displayName;        /**< the name shown to a player for the mapping */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTMAPPING_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputActionMapImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CInputActionMapImporter::Import( const CORE::CDataNode& mapNode            ,
                                 CInputMappingContext& context              ,
                                 CInputBindingSet::TActionVector& actions   ,
                                 TStringVector& errors                      )
{GUCEF_TRACE;

    const CORE::CDataNode* map = &mapNode;
    if ( map->GetName() != "InputActionMap" )
        map = mapNode.FindChild( "InputActionMap" );
    if ( GUCEF_NULL == map )
    {
        errors.push_back( "the node is no InputActionMap" );
        return false;
    }

    for ( CORE::CDataNode::const_iterator i = map->ConstBegin(); i != map->ConstEnd(); ++i )
    {
        const CORE::CDataNode& entry = *(*i);
        const CString& kind = entry.GetName();

        const bool isKey = kind == "KeyboardKeyDown" || kind == "KeyboardKeyUp";
        const bool isButton = kind == "MouseButtonDown" || kind == "MouseButtonUp";
        if ( !isKey && !isButton )
        {
            errors.push_back( "the entry \"" + kind + "\" is not known and is left out" );
            continue;
        }

        const Int32 index = CInputConfigSupport::ReadInt32( entry, isKey ? "KeyIndex" : "ButtonIndex", -1 );
        if ( index < 0 )
        {
            errors.push_back( "the entry \"" + kind + "\" has no " + ( isKey ? "KeyIndex" : "ButtonIndex" ) );
            continue;
        }

        CInputControlPath control;
        if ( isKey )
        {
            if ( !CInputControlPath::FromKeyCode( (KeyCode) index, control ) )
            {
                errors.push_back( "the key code " + CORE::Int32ToString( index ) + " has no name and is left out" );
                continue;
            }
        }
        else
        {
            control = CInputControlPath::FromMouseButton( (UInt32) index );
            if ( !control.IsValid() )
            {
                errors.push_back( "the mouse button " + CORE::Int32ToString( index ) + " has no name and is left out" );
                continue;
            }
        }

        CString actionName = CInputConfigSupport::ReadString( entry, "ActionName" );
        if ( actionName.IsNULLOrEmpty() )
        {
            const Int32 actionIndex = CInputConfigSupport::ReadInt32( entry, "ActionIndex", -1 );
            if ( actionIndex < 0 )
            {
                errors.push_back( "the entry \"" + kind + "\" for \"" + control.GetPath() + "\" names no action" );
                continue;
            }
            actionName = "action" + CORE::Int32ToString( actionIndex );
        }

        bool hasAction = false;
        for ( size_t a=0; a<actions.size() && !hasAction; ++a )
            hasAction = actions[ a ].name == actionName;
        if ( !hasAction )
            actions.push_back( CInputActionDefinition( actionName, INPUTVALUETYPE_BOOL ) );

        const bool isDown = kind == "KeyboardKeyDown" || kind == "MouseButtonDown";
        CInputMapping mapping( actionName, control );
        mapping.triggers.push_back( CInputTriggerDefinition( isDown ? INPUTTRIGGER_PRESSED : INPUTTRIGGER_RELEASED ) );
        mapping.mappableName = actionName;
        context.AddMapping( mapping );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

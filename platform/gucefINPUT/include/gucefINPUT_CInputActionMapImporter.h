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

#ifndef GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H
#define GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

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
 *  Converts the configuration of a CInputActionMap (an "InputActionMap" node with KeyboardKeyDown, KeyboardKeyUp,
 *  MouseButtonDown and MouseButtonUp children) into mappings of a context and the actions they name:
 *
 *  - KeyboardKeyDown / KeyboardKeyUp with KeyIndex (a KeyCode) map "keyboard/<key>" with a pressed or released trigger;
 *  - MouseButtonDown / MouseButtonUp with ButtonIndex map "mouse/<button>" in the same way;
 *  - ActionName names the action, "action<ActionIndex>" when it is missing; the mapping can be rebound under that name;
 *  - the count attributes of the map are not needed and are ignored.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputActionMapImporter
{
    public:

    typedef CString::StringVector TStringVector;

    /**
     *  Adds the mappings of the map to the context and a boolean action for every action name that is not in the list yet
     *  @param errors receives a line for every entry that cannot be converted
     *  @return false when the node is no InputActionMap
     */
    static bool Import( const CORE::CDataNode& mapNode                 ,
                        CInputMappingContext& context                   ,
                        CInputBindingSet::TActionVector& actions        ,
                        TStringVector& errors                           );

    private:

    CInputActionMapImporter( void );    /**< not implemented, only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H ? */

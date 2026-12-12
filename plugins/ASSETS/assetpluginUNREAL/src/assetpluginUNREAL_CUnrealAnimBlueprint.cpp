/*
 *  assetpluginUNREAL: An AnimBlueprint of Unreal as the reader gives it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealAnimBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::SPoseNode::SPoseNode( void )
    : className()
    , exportIndex( -1 )
    , node()
    , pins()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::SState::SState( void )
    : name()
    , exportIndex( -1 )
    , resultNode( -1 )
    , conduit( false )
    , alias( false )
    , globalAlias( false )
    , aliasedStates()
    , alwaysResetOnEntry( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::STransition::STransition( void )
    : exportIndex( -1 )
    , fromState( -1 )
    , toState( -1 )
    , crossfade( 0.2 )
    , blendMode()
    , logicType()
    , priority( 1 )
    , automaticRule( false )
    , bidirectional( false )
    , automaticRuleTime( -1.0 )
    , ruleResultNode( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::SStateMachine::SStateMachine( void )
    : name()
    , exportIndex( -1 )
    , entryState( -1 )
    , states()
    , transitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::SVariable::SVariable( void )
    : name()
    , category()
    , subCategory()
    , subCategoryObject()
    , defaultText()
    , hasCdoValue( false )
    , cdoValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimBlueprint::CUnrealAnimBlueprint( void )
    : name()
    , skeletonPath()
    , nodes()
    , machines()
    , variables()
    , rootNode( -1 )
    , variablesWrittenByLogic()
    , baked()
    , notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

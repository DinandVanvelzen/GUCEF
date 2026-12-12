/*
 *  assetpluginUNREAL: A Blueprint as the source states it: the component tree, the defaults and the counts of its graphs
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */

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

CUnrealBlueprint::SComponent::SComponent( void )
    : name()
    , className()
    , templateExport( -1 )
    , parentIndex( -1 )
    , parentNativeName()
    , attachSocket()
    , properties( "properties" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBlueprint::SComponentOverride::SComponentOverride( void )
    : ownerClass()
    , variableName()
    , className()
    , properties( "properties" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBlueprint::CUnrealBlueprint( void )
    : name()
    , kind( KIND_BLUEPRINT )
    , parentClassPath()
    , generatedClassName()
    , components()
    , overrides()
    , defaults( "defaults" )
    , eventGraphNodes( 0 )
    , functions( 0 )
    , macros( 0 )
    , timelines( 0 )
    , addComponentNodes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBlueprint::EKind
CUnrealBlueprint::KindOfClass( const CORE::CString& className )
{GUCEF_TRACE;

    if ( "Blueprint" == className )
        return KIND_BLUEPRINT;
    if ( "AnimBlueprint" == className )
        return KIND_ANIMBLUEPRINT;
    if ( "WidgetBlueprint" == className )
        return KIND_WIDGETBLUEPRINT;
    if ( "ControlRigBlueprint" == className )
        return KIND_CONTROLRIGBLUEPRINT;
    if ( "EditorUtilityBlueprint" == className || "EditorUtilityWidgetBlueprint" == className )
        return KIND_EDITORUTILITY;
    return KIND_OTHER;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealBlueprint::GetLogicCount( void ) const
{GUCEF_TRACE;

    return eventGraphNodes + functions + macros + timelines + addComponentNodes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

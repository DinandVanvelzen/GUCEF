/*
 *  assetpluginUNREAL: The interface through which a level sequence finds the nodes of the objects it animates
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Resolves the bindings of a level sequence to nodes of the scene that is being converted: an object path of an actor (a possessable
 *  of the sequence, or a target of a LevelSequenceActor binding override) to the nodes of that actor, and the name of a component of
 *  an actor node to the node of the component. The level converter implements it from the state of the level (CUnrealLevelSequenceBinder);
 *  the standalone conversion of a sequence implements it by making unbound nodes.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CIUnrealSequenceBinder
{
    public:

    virtual ~CIUnrealSequenceBinder() {}

    /** The nodes of the actor at an object path ( "<world package>.<world>:PersistentLevel.<Actor>", a "UEDPIE_<n>_" prefix is ignored ); false when the path names no actor of the scene */
    virtual bool BindActor( const CORE::CString& objectPath, GUCEF::vector< UInt32 >& nodes ) = 0;

    /** The node of the component of an actor node by the name of the component; false when the actor has no such component */
    virtual bool BindComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32& node ) = 0;

    /**
     *  The nodes that a LevelSequenceActor binding override gives the binding with this guid; replacesDefault tells whether they replace the
     *  objects the sequence binds to by itself or are added to them. False when the guid has no override.
     */
    virtual bool BindOverride( const CORE::CString& bindingGuid, GUCEF::vector< UInt32 >& nodes, bool& replacesDefault ) = 0;
};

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H ? */

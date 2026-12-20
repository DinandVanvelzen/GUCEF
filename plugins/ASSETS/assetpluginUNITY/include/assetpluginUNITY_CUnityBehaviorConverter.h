/*
 *  assetpluginUNITY: the shared part of the behavior tree readers of the Unity formats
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CDVString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CUnityProject;

/**
 *  Finds the behavior trees of a Unity project and adds them to the scene of an import as data objects: the tree, its
 *  blackboard, its view data and the descriptions of the node classes. Unity has no format of its own for them, these are
 *  the forms of the packages that projects use; each has a reader.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorConverter
{
    public:

    /** Whether the .asset file holds a behavior tree */
    static bool IsTreeAsset( CUnityProject& project, const CORE::CString& vfsPath );

    /** Imports the tree of the .asset file */
    static bool ImportTreeAsset( CUnityProject& project, const CORE::CString& vfsPath );

    /**
     *  Imports the trees that the components of a prefab or a scene hold themselves, named "<file>.<object>".
     *  @return the number of the trees
     */
    static UInt32 ImportComponentTrees( CUnityProject& project, const CORE::CString& vfsPath );

    private:

    CUnityBehaviorConverter( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORCONVERTER_H ? */

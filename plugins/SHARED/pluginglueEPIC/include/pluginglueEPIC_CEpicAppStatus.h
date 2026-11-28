/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_EPICAPPSTATE_H
#include "pluginglueEPIC_EpicAppState.h"
#define GUCEF_PLUGINGLUE_EPIC_EPICAPPSTATE_H
#endif /* GUCEF_PLUGINGLUE_EPIC_EPICAPPSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_MACROS_H
#include "pluginglueEPIC_macros.h"
#define GUCEF_PLUGINGLUE_EPIC_MACROS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What is known about one app of the Epic launcher on this machine: installed, running, where it is installed, which app it is
 *  and the state of the install. The shape is the one a store integration of a launcher maps to its own generic description
 *  of an install (installed, running, install path, app id, state); the glue library of another store has a class of the same
 *  shape for its own states.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicAppStatus
{
    public:

    bool installed;                 /**< the app is installed completely and its install folder is there */
    bool running;                   /**< this very process is the app and the launcher started it (the launcher has no query for other processes) */
    bool launchedByLauncher;        /**< the launcher started this process (-epicapp, see CEpicLaunchArguments) */
    CORE::CString appId;            /**< the AppName of the app in the launcher; empty when it is not known */
    CORE::CString namespaceId;      /**< the catalog namespace; empty when it is not known */
    CORE::CString itemId;           /**< the catalog item; empty when it is not known */
    CORE::CString name;             /**< the display name of the item manifest; empty without one */
    CORE::CString version;
    CORE::CString installPath;      /**< the folder of the install; empty when it is not known */
    TEpicAppState state;

    CEpicAppStatus( void );

    void Clear( void );
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H ? */

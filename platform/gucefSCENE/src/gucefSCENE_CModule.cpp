/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#include <string.h>

#include "gucefSCENE_CModule.h"
#include "gucefSCENE_CSceneGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_SCENE_STRINGIFY2( x ) #x
#define GUCEF_SCENE_STRINGIFY( x ) GUCEF_SCENE_STRINGIFY2( x )

static bool g_sceneModuleLoaded = false;

bool
CModule::Load( void )
{GUCEF_TRACE;

    g_sceneModuleLoaded = true;
    CSceneGlobal::Instance();
    return true;
}

bool
CModule::Unload( void )
{GUCEF_TRACE;

    g_sceneModuleLoaded = false;
    CSceneGlobal::Deinstance();
    return true;
}

bool
SceneModuleLoadProbe( void )
{GUCEF_TRACE;

    return g_sceneModuleLoaded;
}

bool
SceneModulePublicSpecProbe( void )
{GUCEF_TRACE;

    #ifdef GUCEF_SCENE_BUILD_MODULE
    return 0 == strcmp( GUCEF_SCENE_STRINGIFY( GUCEF_SCENE_PUBLIC_CPP ), GUCEF_SCENE_STRINGIFY( GUCEF_EXPORT ) );
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CModule.h"

#ifndef GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#include "gucefPHYSICS_CPhysicsGlobal.h"
#define GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#endif /* GUCEF_PHYSICS_CPHYSICSGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_PHYSICS_STRINGIFY2( x ) #x
#define GUCEF_PHYSICS_STRINGIFY( x ) GUCEF_PHYSICS_STRINGIFY2( x )

/*-------------------------------------------------------------------------*/

static bool g_moduleLoaded = false;

/*-------------------------------------------------------------------------*/

bool
CModule::Load( void )
{GUCEF_TRACE;

    g_moduleLoaded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModule::Unload( void )
{GUCEF_TRACE;

    g_moduleLoaded = false;
    CPhysicsGlobal::Deinstance();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
PhysicsModuleLoadProbe( void )
{GUCEF_TRACE;

    return g_moduleLoaded;
}

/*-------------------------------------------------------------------------*/

bool
PhysicsModulePublicSpecProbe( void )
{GUCEF_TRACE;

    #ifdef GUCEF_PHYSICS_BUILD_MODULE
    return 0 == strcmp( GUCEF_PHYSICS_STRINGIFY( GUCEF_PHYSICS_PUBLIC_CPP ), GUCEF_PHYSICS_STRINGIFY( GUCEF_EXPORT ) );
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

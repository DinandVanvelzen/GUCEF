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

#ifndef GUCEF_PHYSICS_CMODULE_H
#define GUCEF_PHYSICS_CMODULE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"         /* often used gucefPHYSICS macros */
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Entry points that shared module initialisation calls when the library is loaded and unloaded.
 */
class GUCEF_PHYSICS_PRIVATE_CPP CModule
{
    public:

    /** Loading more than once is harmless: the work is done the first time. Exported for tests of the module */
    GUCEF_PHYSICS_PUBLIC_CPP static bool Load( void );

    GUCEF_PHYSICS_PUBLIC_CPP static bool Unload( void );

    private:

    CModule( void );
    CModule( const CModule& src );
    ~CModule();
    CModule& operator=( const CModule& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Probe for tests: true once CModule::Load() has run and CModule::Unload() has not.
 *  Being exported and callable from another module also verifies the export specification.
 */
GUCEF_PHYSICS_PUBLIC_CPP bool
PhysicsModuleLoadProbe( void );

/**
 *  Probe for tests: true when GUCEF_PHYSICS_PUBLIC_CPP expands to GUCEF_EXPORT inside the module build.
 */
GUCEF_PHYSICS_PUBLIC_CPP bool
PhysicsModulePublicSpecProbe( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CMODULE_H ? */

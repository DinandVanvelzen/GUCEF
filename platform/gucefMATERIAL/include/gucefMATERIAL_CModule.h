/*
 *  gucefMATERIAL: GUCEF module providing the engine-neutral material graph: the IR, its CPU evaluator, the intrinsics and parameter collections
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

#ifndef GUCEF_MATERIAL_CMODULE_H
#define GUCEF_MATERIAL_CMODULE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Entry points that the shared module initialisation calls when the library is loaded and unloaded.
 */
class GUCEF_MATERIAL_PRIVATE_CPP CModule
{
    public:

    /** Loading more than once is harmless. Exported for the tests of the module */
    GUCEF_MATERIAL_PUBLIC_CPP static bool Load( void );

    GUCEF_MATERIAL_PUBLIC_CPP static bool Unload( void );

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
 *  Probe for the tests: true once CModule::Load() has run and CModule::Unload() has not.
 *  Being exported and callable from another module is also the proof that the export specification of the module works.
 */
GUCEF_MATERIAL_PUBLIC_CPP bool
MaterialModuleLoadProbe( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace MATERIAL */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMODULE_H ? */

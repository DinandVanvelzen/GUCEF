/*
 *  computebridgePHYSICS: GUCEF compute bridge plugin for gucefPHYSICS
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

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_H
#define GUCEF_COMPUTEBRIDGEPHYSICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H
#include "computebridgePHYSICS_macros.h"
#define GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H
#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMPUTEBRIDGEPHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
  #define COMPUTEBRIDGEPHYSICS_ENTRY( func ) computebridgePHYSICS_##func
#else
  #define COMPUTEBRIDGEPHYSICS_ENTRY( func ) func
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*-------------------------------------------------------------------------*/

/**
 *  Installs the COMPUTE::CCpuParallelFor-backed physics executor, registers MULTICORE bit-exact
 *  providers for PHYSICS.* batch kernels, and attaches CPhysicsCpuStepAccelerator to CPhysicsGlobal.
 */
COMPUTEBRIDGEPHYSICS_PUBLIC_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/** Restores the previous physics executor and accelerator and unregisters all bridge providers */
COMPUTEBRIDGEPHYSICS_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

COMPUTEBRIDGEPHYSICS_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

COMPUTEBRIDGEPHYSICS_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

COMPUTEBRIDGEPHYSICS_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

COMPUTEBRIDGEPHYSICS_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
COMPUTEBRIDGEPHYSICS_ENTRY( GUCEFPlugin_GetLinkBackModuleDependencies )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------*/

#ifdef __cplusplus
}
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace COMPUTEBRIDGEPHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_H ? */

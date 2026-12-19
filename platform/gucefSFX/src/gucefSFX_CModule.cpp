/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#include "gucefSFX_CModule.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_SFX_STRINGIFY2( x ) #x
#define GUCEF_SFX_STRINGIFY( x ) GUCEF_SFX_STRINGIFY2( x )

/*-------------------------------------------------------------------------*/

static bool g_moduleLoaded = false;

/*-------------------------------------------------------------------------*/

bool
CModule::Load( void )
{
    g_moduleLoaded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModule::Unload( void )
{
    g_moduleLoaded = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SfxModuleLoadProbe( void )
{
    return g_moduleLoaded;
}

/*-------------------------------------------------------------------------*/

bool
SfxModulePublicSpecProbe( void )
{
    #ifdef GUCEF_SFX_BUILD_MODULE
    return 0 == strcmp( GUCEF_SFX_STRINGIFY( GUCEF_SFX_PUBLIC_CPP ), GUCEF_SFX_STRINGIFY( GUCEF_EXPORT ) );
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace SFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

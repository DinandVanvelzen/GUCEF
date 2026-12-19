/*
 *  assetpluginASSIMP: CAssimpFormats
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

#include "assetpluginASSIMP_CAssimpFormats.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const g_extensions[] =
{
    "dae", "zae",                                   // Collada
    "3ds", "ase", "ask", "dxf", "3mf", "amf", "ply", "stl", "off", "x",
    "lwo", "lxo", "lws",                            // LightWave and Modo
    "ms3d", "cob", "sib", "ndo", "nff", "enff", "ogex", "xgl", "zgl", "b3d", "irr", "irrmesh", "ac", "acc", "ac3d",
    "md2", "md3", "mdc", "md5mesh", "mdl", "hmp", "smd", "iqm", "pmx", "q3o", "q3s", "ter", "csm",
    GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

const char* const*
CAssimpFormats::GetExtensions( void )
{GUCEF_TRACE;

    return g_extensions;
}

/*-------------------------------------------------------------------------*/

bool
CAssimpFormats::IsClaimed( const CORE::CString& extension )
{GUCEF_TRACE;

    for ( const char* const* e = g_extensions; GUCEF_NULL != *e; ++e )
        if ( 0 == strcmp( *e, extension.C_String() ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

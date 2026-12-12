/*
 *  assetpluginUNREAL: A Cascade particle system as the source states it: its emitters and their modules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H
#include "assetpluginUNREAL_CUnrealCascade.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealCascade::SModule::SModule( void )
    : className()
    , exportIndex( -1 )
    , enabled( true )
    , spawn( false )
    , update( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealCascade::SEmitter::SEmitter( void )
    : name()
    , exportIndex( -1 )
    , enabled( true )
    , requiredExport( -1 )
    , spawnExport( -1 )
    , typeDataClass()
    , typeDataExport( -1 )
    , modules()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealCascade::CUnrealCascade( void )
    : name()
    , emitters()
    , warmupTime( 0.0 )
    , delay( 0.0 )
    , updateFps( 0.0 )
    , hasFixedBounds( false )
{GUCEF_TRACE;

    fixedBoundsMin[ 0 ] = 0.0; fixedBoundsMin[ 1 ] = 0.0; fixedBoundsMin[ 2 ] = 0.0;
    fixedBoundsMax[ 0 ] = 0.0; fixedBoundsMax[ 1 ] = 0.0; fixedBoundsMax[ 2 ] = 0.0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

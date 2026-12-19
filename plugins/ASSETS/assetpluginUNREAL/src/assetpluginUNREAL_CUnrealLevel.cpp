/*
 *  assetpluginUNREAL: The actors, components and streaming levels of a level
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#include "assetpluginUNREAL_CUnrealLevel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealLevel::SComponent::SComponent( void )
    : name()
    , className()
    , exportIndex( -1 )
    , packageSlot( 0 )
    , parent( -1 )
    , attachSocket()
    , properties()
    , archetype()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLevel::SActor::SActor( void )
    : name()
    , label()
    , className()
    , classPath()
    , exportIndex( -1 )
    , packageSlot( 0 )
    , rootComponent( -1 )
    , attachParentActor( -1 )
    , components()
    , properties()
    , archetype()
    , editorOnly( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLevel::SStreamingLevel::SStreamingLevel( void )
    : worldPath()
    , className()
{GUCEF_TRACE;

    translation[ 0 ] = translation[ 1 ] = translation[ 2 ] = 0.0;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0;
    rotation[ 3 ] = 1.0;
    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

CUnrealLevel::CUnrealLevel( void )
    : name()
    , packageName()
    , usesExternalActors( false )
    , partitioned( false )
    , actors()
    , components()
    , streamingLevels()
    , externalPackages()
    , worldSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealLevel::Clear( void )
{GUCEF_TRACE;

    name.Clear();
    packageName.Clear();
    usesExternalActors = false;
    partitioned = false;
    actors.clear();
    components.clear();
    streamingLevels.clear();
    externalPackages.clear();
    worldSettings.Clear();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

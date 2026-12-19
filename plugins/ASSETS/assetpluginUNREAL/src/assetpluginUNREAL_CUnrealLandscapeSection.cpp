/*
 *  assetpluginUNREAL: What one package holds of one landscape: the components with their heights and layer weights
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#include "assetpluginUNREAL_CUnrealLandscapeSection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H ? */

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

CUnrealLandscapeSection::SLayerWeights::SLayerWeights( void )
    : layerInfoPath()
    , weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLandscapeSection::SComponent::SComponent( void )
    : sectionBaseX( 0 )
    , sectionBaseY( 0 )
    , componentSizeQuads( 0 )
    , subsectionSizeQuads( 0 )
    , numSubsections( 1 )
    , heights()
    , layers()
    , hasOverrideMaterial( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLandscapeSection::CUnrealLandscapeSection( void )
    : landscapeGuid()
    , isProxy( false )
    , actorName()
    , materialPath()
    , castShadows( true )
    , lod0ScreenSize( 0.0f )
    , lod0Distribution( 0.0f )
    , lodDistribution( 0.0f )
    , editLayerCount( 0 )
    , runtimeVirtualTextures()
    , components()
    , notes()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CUnrealLandscapeSection::Clear( void )
{GUCEF_TRACE;

    landscapeGuid = CORE::CString::Empty;
    isProxy = false;
    actorName = CORE::CString::Empty;
    rootLocation[ 0 ] = rootLocation[ 1 ] = rootLocation[ 2 ] = 0.0;
    rootRotation[ 0 ] = rootRotation[ 1 ] = rootRotation[ 2 ] = 0.0;
    rootRotation[ 3 ] = 1.0;
    rootScale[ 0 ] = rootScale[ 1 ] = rootScale[ 2 ] = 1.0;
    sectionOffset[ 0 ] = sectionOffset[ 1 ] = 0;
    materialPath = CORE::CString::Empty;
    castShadows = true;
    lod0ScreenSize = lod0Distribution = lodDistribution = 0.0f;
    editLayerCount = 0;
    runtimeVirtualTextures.clear();
    components.clear();
    notes.clear();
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

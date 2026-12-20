/*
 *  assetcookerOGRECOMMON: A runtime virtual texture volume of a cooked scene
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include "assetcookerOGRECOMMON_CRuntimeVirtualTextureVolume.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRuntimeVirtualTextureVolume::CRuntimeVirtualTextureVolume( void )
    : name()
    , node( 0 )
    , nodeName()
    , terrainNodeName()
    , hasWorldHeight( false )
    , hasSurface( false )
    , levels( 0 )
    , resolution( 0 )
    , firstLevelSide( 0.0f )
    , mipCount( 0 )
    , isCompressed( true )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
        size[ a ] = worldSize[ a ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRuntimeVirtualTextureVolume::GetKindName( void ) const
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume TVolume;
    if ( hasWorldHeight )
        return TVolume::GetKindName( hasSurface ? TVolume::KIND_WORLD_HEIGHT_AND_SURFACE : TVolume::KIND_WORLD_HEIGHT );
    return TVolume::GetKindName( TVolume::KIND_SURFACE );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

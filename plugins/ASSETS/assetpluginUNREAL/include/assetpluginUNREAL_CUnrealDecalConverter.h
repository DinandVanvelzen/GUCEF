/*
 *  assetpluginUNREAL: Converts a DecalComponent to a decal of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a DecalComponent to a CAssetDecal on a child node of the component node, named "<component>.decal". The decal
 *  box of Unreal is +-DecalSize (half extents in cm, default 128 x 256 x 256) times the world scale of the component, with
 *  the projection along the -X axis of the component, U along Y and V along Z. The decal of the scene projects along the
 *  forward axis of its node, so the child node turns the forward axis onto -X; the scale of the component is part of the
 *  size of the decal, so the child carries the inverse of the world scale and the derived scale of the node is 1.
 *  The orientation of U and V on the surface is not verified against a capture.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDecalConverter
{
    public:

    /**
     *  @param component the properties of the DecalComponent
     *  @param componentNode the node of the component
     *  @param worldScale the world scale of the component
     *  @param material the scene material of the decal material, -1 when it has none
     *  @return the index of the decal in the scene, -1 when it could not be made
     */
    static Int32 AddToScene( const CUnrealObjectProperties& component, UInt32 componentNode, const Float64 worldScale[ 3 ], Int32 material, ASSETCONVERTER::CAssetScene& scene );

    private:

    CUnrealDecalConverter( void );  /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H ? */

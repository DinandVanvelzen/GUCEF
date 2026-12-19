/*
 *  assetcookerOGRECOMMON: Finds the node of a scene that shows a mesh or a skin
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Finds the node of a scene that a runtime resource of a character belongs to: the cloth, hair and rig logic cooks set their
 *  scene node property (gucefCloth, gucefHair, gucefRigLogic) on the node that shows the character, which is the entity that the
 *  runtime attaches the resource to. The first node in scene order wins.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSceneNodeFinder
{
    public:

    /** The first node that shows the mesh; -1 when no node does, or for a mesh index below 0 */
    static Int32 FindNodeOfMesh( const ASSETCONVERTER::CAssetScene& scene, Int32 mesh );

    /** The first node that shows a mesh with the skin, else the first node that has the skin; -1 when no node does, or for a skin index below 0 */
    static Int32 FindNodeOfSkin( const ASSETCONVERTER::CAssetScene& scene, Int32 skin );

    private:

    CSceneNodeFinder( void );                                       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H ? */

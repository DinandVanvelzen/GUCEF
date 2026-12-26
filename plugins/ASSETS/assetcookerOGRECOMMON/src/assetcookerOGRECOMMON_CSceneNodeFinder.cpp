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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetcookerOGRECOMMON_CSceneNodeFinder.h"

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

Int32
CSceneNodeFinder::FindNodeOfMesh( const ASSETCONVERTER::CAssetScene& scene, Int32 mesh )
{GUCEF_TRACE;

    if ( mesh < 0 )
        return -1;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == mesh )
            return (Int32) n;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CSceneNodeFinder::FindNodeOfSkin( const ASSETCONVERTER::CAssetScene& scene, Int32 skin )
{GUCEF_TRACE;

    if ( skin < 0 )
        return -1;
    Int32 withSkin = -1;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( scene.m_nodes[ n ].skin != skin )
            continue;
        if ( scene.m_nodes[ n ].mesh >= 0 )
            return (Int32) n;
        if ( withSkin < 0 )
            withSkin = (Int32) n;
    }
    return withSkin;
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

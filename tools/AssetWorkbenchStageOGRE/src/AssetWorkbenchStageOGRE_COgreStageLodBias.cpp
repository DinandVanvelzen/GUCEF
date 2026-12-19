/*
 *  AssetWorkbenchStageOGRE: the mesh level of detail bias that the Ogre 1.x line remembers per entity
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

#include <Ogre.h>

#include "AssetWorkbenchStageOGRE_COgreStageLodBias.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const MeshLodBiasKey = "AssetWorkbench/MeshLodBias";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
COgreStageLodBias::SetMeshLodBias( Ogre::Entity& entity, const SMeshLodBias& bias )
{GUCEF_TRACE;

    entity.setMeshLodBias( bias.factor, bias.maxDetailIndex, bias.minDetailIndex );
    entity.getUserObjectBindings().setUserAny( MeshLodBiasKey, Ogre::Any( bias ) );
}

/*-------------------------------------------------------------------------*/

COgreStageLodBias::SMeshLodBias
COgreStageLodBias::GetMeshLodBias( const Ogre::Entity& entity )
{GUCEF_TRACE;

    const Ogre::Any& stored = entity.getUserObjectBindings().getUserAny( MeshLodBiasKey );
    if ( !stored.has_value() )
        return SMeshLodBias();
    try
    {
        return Ogre::any_cast< SMeshLodBias >( stored );
    }
    catch ( const std::exception& )
    {
        return SMeshLodBias();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

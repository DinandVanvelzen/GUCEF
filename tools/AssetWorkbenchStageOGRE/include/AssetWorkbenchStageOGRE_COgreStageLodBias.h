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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreEntity.h>

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The mesh level of detail bias of an entity: Ogre has no getter for it, so the workbench sets the bias of its entities through
 *  here and the stage reads it back when it freezes a scene for a photo and gives the bias back afterwards.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageLodBias
{
    public:

    /** The arguments of Ogre::Entity::setMeshLodBias(); a plain value of three members, as the arguments are */
    struct SMeshLodBias
    {
        Float32 factor;
        UInt16 maxDetailIndex;
        UInt16 minDetailIndex;

        SMeshLodBias( void ) : factor( 1.0f ), maxDetailIndex( 0 ), minDetailIndex( 99 ) {}     /**< the defaults of Ogre */
    };

    /** Sets the bias of an entity and remembers it with the entity */
    static void SetMeshLodBias( Ogre::Entity& entity, const SMeshLodBias& bias );

    /** The bias that SetMeshLodBias() gave the entity; the defaults of Ogre for an entity it was not given to */
    static SMeshLodBias GetMeshLodBias( const Ogre::Entity& entity );

    private:

    COgreStageLodBias( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H ? */

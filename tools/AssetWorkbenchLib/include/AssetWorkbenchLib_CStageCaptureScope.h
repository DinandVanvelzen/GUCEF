/*
 *  AssetWorkbenchLib: a frozen scene for the passes and tiles of a photo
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

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#define ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreEntity.h>
#include <OgreParticleSystem.h>
#include <OgreSceneNode.h>

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchStage;

/**
 *  Keeps the scene of a stage identical for all passes and tiles of a photo, and gives it back as it was when it ends. Made
 *  on the renderer thread when a capture starts, destroyed when the last tile has been read:
 *
 *    - the time factor of the controllers of Ogre is 0 (texture animation, scrolling);
 *    - the particle systems below the content node have a speed factor of 0;
 *    - the entities below the content node draw their most detailed mesh level of detail (the bias they had is the one that
 *      SetMeshLodBias() gave them);
 *    - the stage says that it is frozen (CWorkbenchStage::IsCaptureFrozen()), so the time line does not move the pose.
 *
 *  Scopes nest: only the outermost one changes and restores the scene. What is attached below the content node while a scope
 *  is open is not touched.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageCaptureScope
{
    public:

    explicit CStageCaptureScope( CWorkbenchStage& stage );

    ~CStageCaptureScope();

    /** The arguments of Ogre::Entity::setMeshLodBias() */
    struct SMeshLodBias
    {
        Float32 factor;
        UInt16 maxDetailIndex;
        UInt16 minDetailIndex;

        SMeshLodBias( void ) : factor( 1.0f ), maxDetailIndex( 0 ), minDetailIndex( 99 ) {}     /**< the defaults of Ogre */
    };

    /**
     *  Sets the mesh level of detail bias of an entity and remembers it with the entity, so that a scope can give it back: Ogre
     *  has no getter for it. The workbench sets the bias of its entities through here
     */
    static void SetMeshLodBias( Ogre::Entity& entity, const SMeshLodBias& bias );

    /** The bias that SetMeshLodBias() gave the entity; the defaults of Ogre for an entity it was not given to */
    static SMeshLodBias GetMeshLodBias( const Ogre::Entity& entity );

    private:

    CStageCaptureScope( const CStageCaptureScope& src );
    CStageCaptureScope& operator=( const CStageCaptureScope& src );

    void Collect( Ogre::SceneNode* node );

    struct SParticleState
    {
        Ogre::ParticleSystem* system;
        Float32 speedFactor;
    };

    struct SEntityState
    {
        Ogre::Entity* entity;
        SMeshLodBias bias;
    };

    typedef GUCEF::vector< SParticleState > TParticleStateVector;
    typedef GUCEF::vector< SEntityState > TEntityStateVector;

    private:

    CWorkbenchStage& m_stage;
    bool m_outermost;
    Float32 m_timeFactor;
    TParticleStateVector m_particles;
    TEntityStateVector m_entities;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H ? */

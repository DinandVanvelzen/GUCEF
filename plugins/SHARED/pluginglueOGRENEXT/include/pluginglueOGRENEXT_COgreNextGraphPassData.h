/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreVector3.h>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the material graphs read of a pass besides the data of the stock HLMS: the matrices of the camera, the time, the viewport and the sun
 *  (GucefGraph_passBuffer in GucefGraph_piece_all.any). COgreNextHlmsPbs has one of its own.
 *
 *  The time is that of the controllers of OgreNext (Ogre::ControllerManager) until SetTime() is called.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextGraphPassData : public COgreNextHlmsPassFeature
{
    public:

    /** Before the data of all other features */
    static const Int32 Order = -1000000;

    COgreNextGraphPassData( void );

    virtual ~COgreNextGraphPassData();

    /** The real time and the game time in seconds, and the game time of the last frame */
    void SetTime( Float32 realTime, Float32 gameTime, Float32 gameDelta );

    /** The exposure that the graphs see, 1 by default */
    void SetExposure( Float32 exposure );

    /** The unit vector to the sun and its illuminance */
    void SetSun( const Ogre::Vector3& direction, const Ogre::Vector3& illuminance );

    /** The direction the wind blows to, its strength (0 for none) and its speed (1 for a light wind): what bends the objects with a sway (COgreNextLevelFade) */
    void SetWind( const Ogre::Vector3& direction, Float32 strength, Float32 speed );

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextGraphPassData( const COgreNextGraphPassData& src );              /**< not implemented */
    COgreNextGraphPassData& operator=( const COgreNextGraphPassData& src );   /**< not implemented */

    private:

    bool m_hasTime;
    Float32 m_time[ 3 ];
    Float32 m_exposure;
    Ogre::Vector3 m_sunDirection;
    Ogre::Vector3 m_sunIlluminance;
    Float32 m_wind[ 4 ];                    /**< the level direction, the strength and the speed */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H ? */

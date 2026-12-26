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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCommon.h"
#include "OgreVector3.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
 *  A terrain in a scene, made by a CIOgreNextTerrainFactory. Use from the thread that renders, with a COgreNextRenderContextScope
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CIOgreNextTerrain
{
    public:

    CIOgreNextTerrain( void );

    virtual ~CIOgreNextTerrain();

    /** The name of the definition */
    virtual const CORE::CString& GetName( void ) const = 0;

    /** Before a frame: the detail for the place of the camera, and the shadow for the light of the scene. All views of the frame show the same detail */
    virtual void Update( const Ogre::Camera& camera ) = 0;

    virtual void SetVisible( bool isVisible ) = 0;

    /** The height of the ground in the world. False beyond the terrain and in a hole */
    virtual bool GetHeight( Float32 worldX, Float32 worldZ, Float32& height ) const = 0;

    /** The box in the world around the terrain */
    virtual void GetBounds( Ogre::Vector3& lowest, Ogre::Vector3& highest ) const = 0;

    /** What the terrain is drawn without, as text */
    virtual const CORE::CString::StringVector& GetProblems( void ) const = 0;

    private:

    CIOgreNextTerrain( const CIOgreNextTerrain& src );              /**< not implemented */
    CIOgreNextTerrain& operator=( const CIOgreNextTerrain& src );   /**< not implemented */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H ? */

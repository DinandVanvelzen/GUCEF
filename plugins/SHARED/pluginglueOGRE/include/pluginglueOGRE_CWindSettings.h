/*
 *  pluginglueOGRE: the wind of the scene, published to the material graphs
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CMaterialParameterCollectionRegistry;

/**
 *  The wind of the scene: a direction (a unit vector in the axes of the engine), the speed, the strength and the gusts
 *  (minimum, maximum, frequency), as a WindDirectionalSource of an Unreal level or a Unity WindZone gives them. Every
 *  change is written to the reserved collection "gucef:wind" of the registry, so material graphs read the wind with
 *  plain collectionParam entries: "direction" (float4: xyz the direction, w 0), "speed", "strength", "minGust",
 *  "maxGust" and "gustFrequency" (floats). Owned by COgreGlobal, which hands it its registry.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CWindSettings
{
    public:

    /** Writes the defaults (direction +X, speed 0, strength 0, no gusts) to the registry */
    explicit CWindSettings( CMaterialParameterCollectionRegistry& registry );

    ~CWindSettings();

    /** The direction is normalised; a zero vector keeps the current direction */
    void SetDirection( const MATH::TFloat32Vector3D& direction );
    const MATH::TFloat32Vector3D& GetDirection( void ) const;

    void SetSpeed( Float32 speed );
    Float32 GetSpeed( void ) const;

    void SetStrength( Float32 strength );
    Float32 GetStrength( void ) const;

    void SetGusts( Float32 minGust, Float32 maxGust, Float32 gustFrequency );
    Float32 GetMinGust( void ) const;
    Float32 GetMaxGust( void ) const;
    Float32 GetGustFrequency( void ) const;

    private:

    CWindSettings( const CWindSettings& src );              /**< not implemented */
    CWindSettings& operator=( const CWindSettings& src );   /**< not implemented */

    void Publish( void );

    CMaterialParameterCollectionRegistry& m_registry;
    MATH::TFloat32Vector3D m_direction;
    Float32 m_speed;
    Float32 m_strength;
    Float32 m_minGust;
    Float32 m_maxGust;
    Float32 m_gustFrequency;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

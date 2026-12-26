/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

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
 *  How one layer of a terrain lies on the ground: the size, offset and rotation of its pictures and how it meets the layers beside it.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP CTerrainLayer
{
    public:

    enum EBlending
    {
        BLENDING_WEIGHT = 0,        /**< by the weights alone */
        BLENDING_HEIGHT,            /**< the high places of the picture come through first */
        BLENDING_HEIGHT_TRANSITION, /**< the highest layer wins, with a border of the width of the transition */
        BLENDING_OPACITY            /**< lies over the layers before it, the weight is its opacity */
    };

    CTerrainLayer( void );

    /** The metres after which the pictures repeat */
    void SetRepeat( Float32 x, Float32 z );

    Float32 GetRepeatX( void ) const;

    Float32 GetRepeatZ( void ) const;

    /** Metres that are added before the rotation */
    void SetOffset( Float32 x, Float32 z );

    Float32 GetOffsetX( void ) const;

    Float32 GetOffsetZ( void ) const;

    void SetRotation( Float32 radians );

    Float32 GetRotation( void ) const;

    void SetBlending( EBlending blending, Float32 transition );

    EBlending GetBlending( void ) const;

    Float32 GetTransition( void ) const;

    /** The slice of the arrays of the pictures */
    void SetSlice( UInt32 slice );

    UInt32 GetSlice( void ) const;

    /** Whether the slice of the metalness, roughness and occlusion is this layer's. Without it the roughness is 1 minus the alpha of the colour */
    void SetHasSurface( bool hasSurface );

    bool HasSurface( void ) const;

    /** The factor on the slopes of the normal picture */
    void SetNormalStrength( Float32 strength );

    Float32 GetNormalStrength( void ) const;

    /** The number of the material graph that makes the layer, -1 for its pictures */
    void SetGraph( Int32 graph );

    Int32 GetGraph( void ) const;

    private:

    Float32 m_repeatX;
    Float32 m_repeatZ;
    Float32 m_offsetX;
    Float32 m_offsetZ;
    Float32 m_rotation;
    EBlending m_blending;
    Float32 m_transition;
    UInt32 m_slice;
    bool m_hasSurface;
    Float32 m_normalStrength;
    Int32 m_graph;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H ? */

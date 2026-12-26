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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  What the shaders of GUCEF know of one drawn object besides its transform and its material: twelve float4 values in the object data
 *  buffer. The shaders read them with GucefObjectData0 to GucefObjectData11 of the piece file GucefObjectData_piece_all.any.
 *
 *      0: the scale (xy) and the bias (zw) of the lightmap UVs
 *      1: the lightmap slice or -1, the probe record, the offset of the graph parameters of the object, flags
 *      2: the distances where the object starts to fade and where it is gone, a random value from 0 to 1, the fade factor
 *      3: the first four values for the materials of the application
 *      4: the scale (xy) and the bias (zw) of the UVs of the shadow mask
 *      5: the slice of the lightmap direction or -1, the slice of the shadow mask or -1, the UV set of both, the channels of the mask as bits
 *      6: the distance from which on the object is drawn, 0 for all; the slice of the sky occlusion of the lightmap or -1, that of its ambient
 *         occlusion mask or -1, the scale of its direction
 *      7 to 9: the other twelve values for the materials of the application
 *      10: the lower and the upper limit of the pattern of pixels that shows the object (COgreNextLevelFade), and those for shadow maps
 *      11: the sway in the wind: the height of the foot in the world, one divided by the height above it, the way of the top in a wind of strength 1, the phase
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextObjectData
{
    public:

    static const UInt32 VectorCount = 12;       /**< float4 values of a record */
    static const UInt32 UserValueCount = 16;    /**< the values for the materials of the application */

    /** The flags that the shaders of GUCEF read; a material graph can have others */
    enum EFlags
    {
        FLAG_NO_DECALS = 1,         /**< decals with settings or without leave the object out, when one of the scene has settings */
        FLAG_DECAL_LAYER = 256      /**< the first of 8 layers of COgreNextDecals; an object without any has all decals */
    };

    /** No lightmap, no probe record, no parameters, no fading */
    COgreNextObjectData( void );

    void SetLightmap( Float32 scaleU, Float32 scaleV, Float32 biasU, Float32 biasV, UInt32 slice );

    /** The slice of the dominant direction of the lightmap, -1 for none */
    void SetLightmapDirection( Int32 slice );

    /** The factor on the stored direction, 1 for a direction from -0.5 to 0.5 */
    void SetLightmapDirectionScale( Float32 scale );

    /** The slices of the maps of the sky occlusion and of the ambient occlusion that go with the lightmap, -1 for none */
    void SetLightmapOcclusion( Int32 skySlice, Int32 ambientSlice );

    /** The place of the object in the shadow masks. Bit n of 'channels' is there when the channel n has a light */
    void SetShadowMask( Float32 scaleU, Float32 scaleV, Float32 biasU, Float32 biasV, UInt32 slice, UInt32 channels );

    /** The UV set of the mesh for the lightmap and the shadow mask, 0 at first */
    void SetBakedUvSet( UInt32 uvSet );

    void SetProbeRecord( UInt32 record );

    void SetParameterOffset( UInt32 offset );

    /** The offset of the graph parameters of the object in the parameter buffer, 0 for those of the material */
    UInt32 GetParameterOffset( void ) const;

    void SetFlags( UInt32 flags );

    UInt32 GetFlags( void ) const;

    void SetFadeRange( Float32 start, Float32 end );

    /** The pixels of the object nearer to the camera than this are left out (COgreNextDistanceFade), 0 for none */
    void SetNearDistance( Float32 distance );

    /** The part of the pattern of pixels that shows the object, 0 to 1 for all (COgreNextLevelFade): the pixels with low <= value < high */
    void SetLevelWindow( Float32 low, Float32 high, Float32 shadowLow, Float32 shadowHigh );

    /** Bends the object in the wind (COgreNextLevelFade): 'way' is that of a point 'height' above the foot in a wind of strength 1, 0 for none */
    void SetSway( Float32 foot, Float32 height, Float32 way, Float32 phase );

    void SetRandom( Float32 random );

    void SetFade( Float32 fade );

    /** A value for the materials of the application. The node dynamicParameter of a material graph reads those from 4 * group on */
    void SetUserValue( UInt32 index, Float32 value );

    Float32 GetUserValue( UInt32 index ) const;

    /** The record as the buffer has it: 4 * VectorCount floats */
    const Float32* GetValues( void ) const;

    void SetValues( const Float32* values );

    private:

    Float32 m_values[ 4 * VectorCount ];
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

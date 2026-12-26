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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextSurfaceMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H ? */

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
 *  Ground of several kinds, or a wall with strata, on the PBS of GUCEF. Kinds of ground lie where a map of weights has them; each shows a
 *  layer of three texture arrays, and another layer where it is steep. A wall has strata at heights of the world and a cover where it is flat.
 *
 *      surface.Create( hlms, datablock, COgreNextLayeredSurface::KIND_GROUND, problem );
 *      surface.SetMapArea( 0, 0, 384, 384 );
 *      surface.SetTexture( COgreNextLayeredSurface::TEXTURE_WEIGHTS, weights.GetTexture() );
 *      surface.SetGroundKind( 0, 2, 5 );
 *      surface.SetLayer( 2, 12.0f, tint );
 *      surface.Apply();
 *
 *  Without a texture its part of the surface is plain: a layer then has its tint, no relief and the roughness of SetLayerSurface().
 *
 *  SetDetail() chooses between the short form, one layer from above without the parts of EFeature, and the full one. All forms have the same
 *  textures and values.
 *
 *  The four values of the vertices: how much light from around arrives (1 all), the distance to the edge, the height in a wall from the foot (0) to
 *  the lip (1), a value for the application.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLayeredSurface : public COgreNextSurfaceMaterial
{
    public:

    static const UInt32 MaxGroundKinds = 8;
    static const UInt32 MaxLayers = 12;
    static const UInt32 MaxStrata = 8;
    static const UInt32 MaxBlendedLayers = 3;

    enum EKind
    {
        KIND_GROUND = 1,
        KIND_WALL = 2
    };

    /** All textures are arrays. The first three have a slice per layer, repeat, and need mipmaps */
    enum ETexture
    {
        TEXTURE_COLOUR = 0,     /**< the colour in sRGB, the height in alpha */
        TEXTURE_NORMAL,         /**< the normal in x and y. x goes along +X or +Z, y along +Z on ground and up on walls */
        TEXTURE_SURFACE,        /**< roughness, occlusion, porosity (how much it darkens when it is wet), emission */
        TEXTURE_WEIGHTS,        /**< map: the weights of the kinds 0 to 3, in a second slice those of 4 to 7 */
        TEXTURE_STATE,          /**< map: burnt, wet, hot, dusty */
        TEXTURE_STRESS,         /**< map: the stress in the first channel, a quarter per stage */
        TEXTURE_VARIATION,      /**< repeats, one slice: what is added to the brightness and the hue, 0.5 for nothing. Without it there is noise */

        TEXTURE_COUNT
    };

    /** The parts of the full form, all on at first. State and stress need their textures as well */
    enum EFeature
    {
        FEATURE_EDGE_NOISE = 1,     /**< the borders between the kinds wander */
        FEATURE_SLOPE = 2,          /**< the second layer of a kind, where it is steep */
        FEATURE_VARIATION = 4,      /**< slow changes of brightness and hue */
        FEATURE_FAR = 8,            /**< the layers once more in another size, far away */
        FEATURE_HEX_TILING = 16,    /**< the strongest layer without a visible repetition, for three times its samples. Off at first */
        FEATURE_STATE = 32,
        FEATURE_STATE_GLOW = 64,    /**< heat lights what is within some metres */
        FEATURE_STRESS = 128
    };

    COgreNextLayeredSurface( void );

    virtual ~COgreNextLayeredSurface();

    /** Makes the surface of a datablock, with values that show something. Its textures are taken out */
    bool Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, EKind kind, CORE::CString& problem );

    /** The layers that a pixel has at most (1 to 3, for a wall 2), and whether steep places have the pictures from two sides instead of one */
    void SetDetail( UInt32 blendedLayers, bool hasTwoProjections );

    /** The short form: one layer, one projection and the state */
    void SetShortForm( void );

    void EnableFeature( EFeature feature, bool isOn );

    bool IsFeatureEnabled( EFeature feature ) const;

    /** NULL takes a texture out */
    bool SetTexture( ETexture texture, Ogre::TextureGpu* gpuTexture );

    void SetGroundKindCount( UInt32 count );

    /** The layers of a kind of ground, on flat and on steep places */
    void SetGroundKind( UInt32 kind, UInt32 layer, UInt32 steepLayer );

    /** The metres that the picture of a layer covers, and a linear colour that it is multiplied by */
    void SetLayer( UInt32 layer, Float32 width, const Float32 tint[ 3 ] );

    /** The roughness is that of the texture times the factor plus the offset; without the texture it is their sum */
    void SetLayerSurface( UInt32 layer, Float32 roughnessFactor, Float32 roughnessOffset, Float32 normalStrength, Float32 porosity, Float32 metalness = 0.0f, Float32 emission = 0.0f );

    /** What the height of the texture counts against the other layers */
    void SetLayerHeight( UInt32 layer, Float32 factor, Float32 offset );

    /** The band of heights in which layers mix, the share of the heights against the weights, and the metres that the borders of the kinds wander */
    void SetBlending( Float32 band, Float32 heightShare, Float32 edgeNoise );

    /** The y of the normal from which on the pictures come from above only */
    void SetProjectionLimit( Float32 normalY );

    void SetVariation( Float32 size, Float32 strength );

    /** The metres per pixel from which on the far layer comes, its largest share, and its size against that of the near one */
    void SetFarLayer( Float32 metresPerPixel, Float32 share, Float32 scale );

    /** The layers of the strata and of the cover, and the y of the normal where the cover starts and where it is complete */
    void SetWallLayers( UInt32 first, UInt32 second, UInt32 cover, Float32 coverStart, Float32 coverEnd );

    /** The strata from the height 0 on, which repeat: their number, the height of each, the metres of their waves, the strength of streaks and of dust */
    void SetStrata( UInt32 count, Float32 height, Float32 waves, Float32 streaks, Float32 dust );

    /** The linear colour of a stratum, which is multiplied into that of the layer, and whether it has the second layer */
    void SetStratum( UInt32 index, const Float32 colour[ 3 ], bool hasSecondLayer );

    /** The colour that burnt ground is multiplied by, and its roughness */
    void SetBurnt( const Float32 colour[ 3 ], Float32 roughness );

    void SetDust( const Float32 colour[ 3 ], Float32 roughness );

    /** The part of its colour that wet ground loses at the porosity 1, and its roughness */
    void SetWet( Float32 darkness, Float32 roughness );

    /** The linear light of the hottest places, and the share of it that what is around gets */
    void SetHeat( const Float32 light[ 3 ], Float32 around );

    /** The colour of the lines and cracks and the light in open ones; the size of the pieces in metres, the speed of the lines in pieces per second, the
     *  width of the cracks as a share of a piece and the strength of their raised borders */
    void SetStress( const Float32 colour[ 3 ], Float32 light, Float32 size, Float32 speed, Float32 crackWidth, Float32 lift );

    /** The specular value of the surface (0.5 reflects 4 percent) and the strength of all occlusion */
    void SetReflection( Float32 specular, Float32 occlusion );

    virtual UInt32 GetUserValueIndex( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetUserTexturePiece( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void AddProperties( COgreNextMaterialExtension& extension ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextLayeredSurface( const COgreNextLayeredSurface& src );              /**< not implemented */
    COgreNextLayeredSurface& operator=( const COgreNextLayeredSurface& src );   /**< not implemented */

    EKind m_kind;
    UInt32 m_features;
    UInt32 m_blendedLayers;
    bool m_hasTwoProjections;
    UInt32 m_kindCount;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H ? */

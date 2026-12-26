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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H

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
 *  The surface of something that flows, on the PBS of GUCEF: a liquid that one can look into, or a crust on something that shines. Its patterns move
 *  by exactly the speed that a map has in metres per second, so the picture tells where and how fast it goes. Streaks along the flow get longer and
 *  denser with the speed: a still picture tells it too.
 *
 *      surface.Create( hlms, datablock, COgreNextFlowSurface::KIND_LIQUID, problem );
 *      surface.SetMapArea( 0, 0, 384, 384 );
 *      surface.SetTexture( COgreNextFlowSurface::TEXTURE_FLOW, flow.GetTexture() );
 *      surface.Apply();
 *
 *  The time is the game time of COgreNextGraphPassData::SetTime() (COgreNextHlmsPbs::GetGraphPassData()): when it stands, the flow does.
 *
 *  A liquid blends over what is behind it. The refraction and the depth of the scene need the workspace of COgreNextSceneLook and a render queue group from
 *  COgreNextSceneLook::AfterOpaqueQueue on; elsewhere the depth is that of the vertices.
 *
 *  The four values of the vertices: the depth, the distance to the bank, to what stands in the flow and to a drop, each as a share of its
 *  range. SetDepth() has the range of the depth. Places steeper than 60 degrees fall, whatever the map has there.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextFlowSurface : public COgreNextSurfaceMaterial
{
    public:

    enum EKind
    {
        KIND_LIQUID = 1,
        KIND_CRUST = 2
    };

    /** All textures are arrays, the first slice is used */
    enum ETexture
    {
        TEXTURE_FLOW = 0,       /**< map in a float format: the speed along x and z in metres per second, the temperature from 0 to 1 */
        TEXTURE_NORMAL,         /**< liquid: ripples, repeats */
        TEXTURE_COLOUR,         /**< crust: its picture, repeats, as large as a plate */

        TEXTURE_COUNT
    };

    enum EFeature
    {
        FEATURE_FOAM = 1,           /**< at banks, obstacles and drops. On at first */
        FEATURE_TEMPERATURE = 2,    /**< the third channel of the flow map; without it the crust is hot everywhere */
        FEATURE_REFRACTION = 4,     /**< the scene behind the surface, bent by the normal */
        FEATURE_SCENE_DEPTH = 8     /**< the depth is measured against the scene */
    };

    COgreNextFlowSurface( void );

    virtual ~COgreNextFlowSurface();

    /** Makes the surface of a datablock, with values that show something. Its textures are taken out */
    bool Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, EKind kind, CORE::CString& problem );

    void EnableFeature( EFeature feature, bool isOn );

    bool IsFeatureEnabled( EFeature feature ) const;

    bool SetTexture( ETexture texture, Ogre::TextureGpu* gpuTexture );

    /** The places along the flow that make a streak, 3 to 9: more give cleaner streaks and take more time */
    void SetStreakQuality( UInt32 places );

    /** The seconds after which a pattern is replaced, the width of a streak in metres, its length for each metre per second and its contrast */
    void SetPattern( Float32 cycleSeconds, Float32 width, Float32 lengthPerSpeed, Float32 contrast );

    /** The speed below which the surface is smooth and the one from which on the streaks are white, in metres per second */
    void SetSpeeds( Float32 smooth, Float32 white );

    /** The speed on steep places in metres per second */
    void SetFallSpeed( Float32 speed );

    /** The linear colours and opacities of shallow and of deep places */
    void SetLiquidColours( const Float32 shallow[ 3 ], Float32 shallowOpacity, const Float32 deep[ 3 ], Float32 deepOpacity );

    /** The depth in metres that the value 1 of a vertex stands for, and the depth up to which a place looks shallow */
    void SetDepth( Float32 range, Float32 shallowLimit );

    /** The colour and strength of foam and white streaks, and the width of the foam as a share of the range of the distances */
    void SetFoam( const Float32 colour[ 3 ], Float32 strength, Float32 width );

    void SetRipples( Float32 size, Float32 strength );

    /** The linear colour and roughness of the crust, the size of a plate in metres */
    void SetCrust( const Float32 colour[ 3 ], Float32 roughness, Float32 plateSize );

    /** The linear light of what is below the crust, and the share that is open between the plates */
    void SetGlow( const Float32 light[ 3 ], Float32 open );

    /** The roughness of a liquid, the specular value (0.5 reflects 4 percent) and the index of refraction */
    void SetReflection( Float32 roughness, Float32 specular, Float32 refraction );

    virtual UInt32 GetUserValueIndex( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetUserTexturePiece( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void AddProperties( COgreNextMaterialExtension& extension ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextFlowSurface( const COgreNextFlowSurface& src );              /**< not implemented */
    COgreNextFlowSurface& operator=( const COgreNextFlowSurface& src );   /**< not implemented */

    EKind m_kind;
    UInt32 m_features;
    UInt32 m_streakPlaces;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H ? */

/*
 *  pluginglueOGRE: The sub render state that makes the camera facing ribbon of a hair strand on the GPU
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMaterial.h"
#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  Draws the strands of a groom as ribbons that face the camera: every strand point is two vertices at the same position and the
 *  vertex program moves each of them by the half width along the unit vector perpendicular to the tangent of the strand and to the
 *  vector to the camera (GucefHairRibbon.glsl), before the transform of the render state. The camera is the camera of the viewport
 *  that draws, so a shadow caster (EnsureShadowCaster()) is drawn facing the camera of the light.
 *
 *  The vertex layout (the one COgreHairRibbonGeometry writes): position (3 floats, the point of the strand), normal (3 floats, the
 *  unit tangent of the strand from the root to the tip), texture coordinate set 0 (2 floats: 0 or 1 across the ribbon, 0 at the root and
 *  1 at the tip along the strand), set 1 (2 floats: the root texture coordinates of the strand), set 2 (4 floats: the side -1 or +1, the half
 *  width of the point, 0, 0) and set 3 (4 floats: the colour of the point, alpha 1). This state reads the position, the normal and the
 *  set 2; GucefHairLighting reads the normal and the set 3.
 *
 *  Script (in rtshader_system): gucef_hair_ribbon on, or gucef_hair_ribbon caster for the state of a shadow caster material.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHairRibbonSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The texture coordinate sets of the vertex layout */
    enum ETexCoordSet
    {
        TEXCOORD_ACROSS_ALONG = 0,      /**< float2: across the ribbon (0 or 1), along the strand (0 to 1) */
        TEXCOORD_ROOT_UV = 1,           /**< float2: the root texture coordinates of the strand */
        TEXCOORD_STRAND = 2,            /**< float4: side (-1 or +1), half width, 0, 0 */
        TEXCOORD_COLOUR = 3             /**< float4: the colour of the point, 1 */
    };

    /** The type name of the state and of its factory: "GucefHairRibbon" */
    static const Ogre::String& GetTypeName( void );

    /** The suffix of the name of the shadow caster material of a hair material: "/haircaster" */
    static const Ogre::String& GetShadowCasterSuffix( void );

    /**
     *  The index of the custom parameter of a renderable that holds the shadow density of its group in the x component (the
     *  renderable sets it, the shaders of this module read it as the auto constant ACT_CUSTOM). The density is the strength of
     *  the shadows of the group: 1 shades like a solid strand, 0 casts and shows no shadow. The shadow caster of a material
     *  (the state with SetShadowCaster()) keeps a fraction of its texels equal to the density, picked by the ordered dither of
     *  a 4 by 4 matrix in the coordinates of the shadow map, so the filtered shadow is as strong as the density (in steps of 1/16); the
     *  lighting state (GucefHairLighting) blends the shadow factor of the lights with 1: lerp( 1, factor, density ).
     */
    static UInt32 GetShadowDensityCustomIndex( void );

    /**
     *  Makes the shadow caster material of a hair material if it is not there yet: the ambient light as its colour, the alpha rejection, culling and first
     *  texture of its first pass, the ribbon on the position. The generated technique of the material is invalidated so it takes
     *  the caster. Call it outside the validation of the shader generator. Returns the caster, null (and 'problem') when the shader
     *  generator is not running or cannot make the technique.
     */
    static Ogre::MaterialPtr EnsureShadowCaster( Ogre::Material& material, CORE::CString& problem );

    CHairRibbonSubRenderState( void );

    virtual ~CHairRibbonSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** After the transform state; the code goes into the stage before the transform of the position */
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the state draws the shadow caster of a hair material: the pixel program drops texels by the shadow density (default false) */
    void SetShadowCaster( bool isCaster );
    bool IsShadowCaster( void ) const;

    private:

    bool m_isShadowCaster;

    CHairRibbonSubRenderState( const CHairRibbonSubRenderState& src );
    CHairRibbonSubRenderState& operator=( const CHairRibbonSubRenderState& src );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

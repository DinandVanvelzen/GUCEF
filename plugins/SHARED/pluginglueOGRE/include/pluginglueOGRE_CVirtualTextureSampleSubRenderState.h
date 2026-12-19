/*
 *  pluginglueOGRE: The sub render state that samples a runtime virtual texture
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Samples the runtime virtual texture of a volume (CRuntimeVirtualTexture, found by name when the pass is made) at the
 *  world position of the pixel, as Unreal's RuntimeVirtualTextureSample node: the surface clipmap (base colour, coverage,
 *  world normal, roughness, metallic) when the volume has one, the world height when it has a height texture. The values
 *  are locals of the fragment program for the states after it (GetBaseColourName() and the others, from the stage
 *  FFP_PS_PRE_PROCESS + 2 on). GucefVirtualTexture.glsl is the shader library.
 *
 *  Parameters (setParameter, script "gucef_rvt_sample volume <name> [<parameter> <value>]..."): "volume" (the name),
 *  "apply_base_colour" (default true: the colour of the pass times the base colour where the texture covers it, in the
 *  texturing stage), "apply_normal" (default false: the world normal becomes the normal of the per pixel lighting where the
 *  texture covers it), "use_pbr" (default false: the roughness and metallic become the parameters of the Cook Torrance
 *  lighting of the same render state; its base colour is the colour of the pass after the texturing stage, so
 *  "apply_base_colour" reaches it too).
 *  "apply_normal" needs per pixel or Cook Torrance lighting and "use_pbr" the Cook Torrance lighting in the render state;
 *  without it they do nothing. A pass whose volume does not exist, or has neither a clipmap nor a height texture, is made without the state (error log).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CVirtualTextureSampleSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefVirtualTextureSample" */
    static const Ogre::String& GetTypeName( void );

    /** The names of the locals of the fragment program: "gucefVtBaseColour" (vec4: rgb, coverage), "gucefVtWorldNormal" (vec3),
     *  "gucefVtRoughnessMetallic" (vec2), "gucefVtWorldHeight" (float) */
    static const Ogre::String& GetBaseColourName( void );
    static const Ogre::String& GetWorldNormalName( void );
    static const Ogre::String& GetRoughnessMetallicName( void );
    static const Ogre::String& GetWorldHeightName( void );

    CVirtualTextureSampleSubRenderState( void );

    virtual ~CVirtualTextureSampleSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetVolumeName( void ) const;
    bool IsApplyingBaseColour( void ) const;
    bool IsApplyingNormal( void ) const;
    bool IsUsingPbr( void ) const;

    /** Whether the pass samples the surface clipmap / the world height; false before the state is added to a pass */
    bool HasSurface( void ) const;
    bool HasWorldHeight( void ) const;

    private:

    CORE::CString m_volume;
    bool m_applyBaseColour;
    bool m_applyNormal;
    bool m_pbr;
    bool m_surface;
    bool m_height;
    bool m_cookTorrance;            /**< the render state has the Cook Torrance lighting */
    bool m_perPixelLighting;        /**< the render state lights per pixel (per pixel or Cook Torrance lighting) */
    UInt32 m_levelCount;
    Int32 m_firstUnit;
    Ogre::RTShader::UniformParameterPtr m_worldToVolume;
    Ogre::RTShader::UniformParameterPtr m_rectangles;
    Ogre::RTShader::UniformParameterPtr m_atlas;
    Ogre::RTShader::UniformParameterPtr m_params;
    Ogre::RTShader::UniformParameterPtr m_heightTransform;
    Ogre::RTShader::UniformParameterPtr m_volumeToWorldY;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H ? */

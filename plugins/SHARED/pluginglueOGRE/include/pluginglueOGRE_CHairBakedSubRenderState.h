/*
 *  pluginglueOGRE: The sub render state that shows the baked texture of a groom on the head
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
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
 *  Shows the baked texture of a groom (the texture that holds the shaded hair, drawn instead of the strands from a far level) on the
 *  head: the pixel colour of the pass, after the lights of whatever lighting the pass has (the fixed function lighting, a PBR
 *  lighting, a material graph) and before the fog, is replaced by the texel of the texture where its alpha is 1 and blended with it
 *  by the alpha: colour = lerp( colour, texel.rgb, texel.a ). The texture is read with the first texture coordinate set of the
 *  mesh. Because the state comes after the lighting of the pass it is independent of how the pass is lit.
 *
 *  Script (in rtshader_system): gucef_hair_baked [texture name].
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHairBakedSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefHairBaked" */
    static const Ogre::String& GetTypeName( void );

    CHairBakedSubRenderState( void );

    virtual ~CHairBakedSubRenderState();

    /** The name of the texture (of the resource group of the material of the pass) */
    void SetTexture( const Ogre::String& name );
    const Ogre::String& GetTexture( void ) const;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** After the lighting and the texturing states */
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the texture unit of the texture to the generated pass */
    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CHairBakedSubRenderState( const CHairBakedSubRenderState& src );
    CHairBakedSubRenderState& operator=( const CHairBakedSubRenderState& src );

    private:

    Ogre::String m_texture;
    int m_samplerIndex;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H ? */

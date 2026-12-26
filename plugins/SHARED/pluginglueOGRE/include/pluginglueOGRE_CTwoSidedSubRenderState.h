/*
 *  pluginglueOGRE: The sub render state that lights the back of a surface from its own side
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"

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
 *  Turns the normal of back faces to the side that is seen, after a normal map and before the metal roughness lighting reads it: the back of
 *  a surface that is drawn from both sides ('cull_hardware none') is lit as the front is, by the normal on its side. Baked light, the light
 *  of the sky and reflections of a pass with that lighting read the same normal. The state belongs in a pass with 'lighting_stage metal_roughness';
 *  'lighting_stage per_pixel' has the option two_sided for this, and a material graph has its own. Shader library: GucefTwoSided.glsl
 *
 *  Script (in rtshader_system): gucef_two_sided on
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTwoSidedSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefTwoSided" */
    static const Ogre::String& GetTypeName( void );

    CTwoSidedSubRenderState( void );
    virtual ~CTwoSidedSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTwoSidedSubRenderState( const CTwoSidedSubRenderState& src );
    CTwoSidedSubRenderState& operator=( const CTwoSidedSubRenderState& src );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H ? */

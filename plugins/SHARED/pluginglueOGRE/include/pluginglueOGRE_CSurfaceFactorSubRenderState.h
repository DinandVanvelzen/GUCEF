/*
 *  pluginglueOGRE: The sub render state that multiplies the surface with the diffuse colour of the pass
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"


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
 *  Multiplies the colour and the opacity of the surface with the diffuse colour of the pass, after the texture units and before the alpha
 *  test. Without lighting the shader generator does not read the colours of a pass; this state makes the factor of an unlit
 *  surface a value that can change while the shader stays (a constant of a texture unit is part of the shader). The colour is linear,
 *  so the state belongs in a pass that works with linear colours ('colour_stage ffp linear').
 *
 *  In a pass with 'lighting_stage metal_roughness' the state multiplies the texels of a unit with the emissive colour of the pass instead,
 *  which can be above 1. The unit adds them to the lit colour: it has 'colour_op add' and the pass 'texturing_stage late_add_blend'.
 *
 *  Script (in rtshader_system): gucef_surface_factor on
 *                               gucef_surface_factor emissive <name of the texture unit>
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSurfaceFactorSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefSurfaceFactor" */
    static const Ogre::String& GetTypeName( void );

    CSurfaceFactorSubRenderState( void );
    virtual ~CSurfaceFactorSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture unit whose texels the emissive colour of the pass multiplies; empty: the diffuse colour multiplies the surface */
    void SetEmissiveUnit( const Ogre::String& unitName );
    const Ogre::String& GetEmissiveUnit( void ) const;

    private:

    CSurfaceFactorSubRenderState( const CSurfaceFactorSubRenderState& src );
    CSurfaceFactorSubRenderState& operator=( const CSurfaceFactorSubRenderState& src );

    private:

    Ogre::String m_emissiveUnit;
    UInt32 m_emissiveUnitIndex;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H ? */

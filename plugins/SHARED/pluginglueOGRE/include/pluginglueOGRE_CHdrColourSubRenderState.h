/*
 *  pluginglueOGRE: The sub render state that decodes the high dynamic range colour of a particle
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H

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
 *  Decodes the high dynamic range colour of a billboard, ribbon or trail particle. The colour affector GucefColourCurve with
 *  hdr_scale K stores the colour in the 8 bit particle colour as pow( rgb / K, 1 / 2.2 ); the vertex program of this state
 *  turns it back into the authored colour (pow( stored, 2.2 ) x K) and, for a target of 8 bits per channel (CHdrRenderPath), folds
 *  the colour: the brightest channel becomes 1 and the alpha is multiplied with it. A target with a floating point format gets the
 *  colour unfolded. With a linear target (USE_LINEAR_COLOURS) the colour is then raised to the power 2.2 like every vertex colour.
 *
 *  Script (in rtshader_system): gucef_hdr_colour K, K the scale of the affector.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHdrColourSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefHdrColour" */
    static const Ogre::String& GetTypeName( void );

    CHdrColourSubRenderState( void );
    virtual ~CHdrColourSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    /** The scale K of the affector (default 1) */
    void SetScale( float scale );
    float GetScale( void ) const;

    private:

    CHdrColourSubRenderState( const CHdrColourSubRenderState& src );
    CHdrColourSubRenderState& operator=( const CHdrColourSubRenderState& src );

    float m_scale;
    Ogre::RTShader::UniformParameterPtr m_scaleParam;
    Ogre::RTShader::UniformParameterPtr m_outputParam;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H ? */

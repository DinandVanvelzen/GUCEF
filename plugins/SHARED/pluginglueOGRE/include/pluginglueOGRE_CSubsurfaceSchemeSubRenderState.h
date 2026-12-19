/*
 *  pluginglueOGRE: the run time shader system sub render state of the material scheme of the screen space subsurface pass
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H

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
 *  The sub render state "GucefSubsurfaceScheme" marks a material scheme of the run time shader system as the scheme in
 *  which the subsurface pass (CSubsurfaceCompositor) draws the objects that scatter light below their surface: the scheme
 *  holds this state in its list of sub render states (COgreShaderTechniqueResolver::SetSchemeSubRenderStates()).
 *
 *  - IsSubsurfaceScheme() tells whether a scheme is such a scheme. CPbrLightingSubRenderState writes the diffuse and the
 *    specular light apart (the script option split on of the model subsurfaceProfile) in these schemes only; in every
 *    other scheme the same pass draws the sum.
 *  - A pass of such a scheme whose material has no lighting state with the model subsurfaceProfile and the option split
 *    on draws nothing: the pass takes no colour output and fails every depth test. The subsurface pass draws on the depth
 *    of the scene, so the objects that do not scatter only hide the ones behind them; they cost no pixel shader run.
 *
 *  The state generates no program code and has no parameters.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSubsurfaceSchemeSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefSubsurfaceScheme" */
    static const Ogre::String& GetTypeName( void );

    /** Whether the material scheme 'schemeName' has the state in the sub render states that COgreShaderTechniqueResolver gave it */
    static bool IsSubsurfaceScheme( const Ogre::String& schemeName );

    /** The name of the material that stands for a material the subsurface scheme cannot make shaders of: it draws nothing */
    static const Ogre::String& HiddenMaterialName( void );

    /** Makes a pass draw nothing (no colour, no depth: the depth test always fails), as the passes of the subsurface scheme that do not scatter */
    static void HidePass( Ogre::Pass& pass );

    CSubsurfaceSchemeSubRenderState( void );

    virtual ~CSubsurfaceSchemeSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

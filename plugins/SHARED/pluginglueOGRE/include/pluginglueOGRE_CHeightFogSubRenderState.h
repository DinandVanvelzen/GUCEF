/*
 *  pluginglueOGRE: the run time shader system sub render state for height fog, aerial perspective and cloud shadow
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H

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
 *  The sub render state "GucefHeightFog" of the run time shader system: replaces the fixed function fog stage of the
 *  look scheme. Per pixel it integrates analytically up to two exponential height fog layers with inscattering luminance,
 *  the directional inscattering towards the sun, the start distance, the cutoff and the maximum opacity; the linear, exp
 *  and exp2 fog of Unity and the mean free path fog of the Unity HDRP are parameter sets of the same state. When the look
 *  has an atmosphere the aerial perspective atlas (inscatter and transmittance by view distance) is applied too, and the
 *  cloud shadow texture lowers the sun term. All parameters live in the shared parameter set "GucefSceneLook". The
 *  execution order is FFP_PS_FOG, before the exposure state. The shader library is "GucefHeightFog.glsl" in the data of
 *  the module.
 *
 *  STUB: filled in by the sub work package WS21d. Until then the state adds no shader code, so a pass that has it renders
 *  without fog.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHeightFogSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefHeightFog" */
    static const Ogre::String& GetTypeName( void );

    CHeightFogSubRenderState( void );

    virtual ~CHeightFogSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

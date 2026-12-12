/*
 *  pluginglueOGRE: the run time shader system sub render state that applies the exposure to the final colour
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H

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
 *  The sub render state "GucefExposure" of the run time shader system: multiplies the final colour (rgb, not alpha) by the
 *  float 'gucefExposure' of the shared parameter set "GucefSceneLook". Lighting is linear in every light and emissive term,
 *  so the multiply of the output equals the exposure of every term; it happens in 32 bit float before the 16 bit target
 *  so a sun of 100,000 lux does not overflow. The execution order is after the fog stage and after the height fog sub
 *  render state: FFP_PS_POST_PROCESS + 10. The state has no parameters and no per pass data. The shader library is
 *  "GucefExposure.glsl" in the data of the module.
 *
 *  STUB: filled in by the sub work package WS21c. Until then the state adds no shader code, so a pass that has it renders
 *  unexposed.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CExposureSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefExposure" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the shared parameter set that holds 'gucefExposure': "GucefSceneLook" */
    static const Ogre::String& GetSharedParameterSetName( void );

    CExposureSubRenderState( void );

    virtual ~CExposureSubRenderState();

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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

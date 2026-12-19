/*
 *  pluginglueOGRE: the factory of the sub render state of the material scheme of the subsurface pass of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H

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
 *  Makes CSubsurfaceSchemeSubRenderState instances for the run time shader system. COgreShaderExtensions registers it
 *  with Ogre::RTShader::ShaderGenerator::addSubRenderStateFactory().
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSubsurfaceSchemeSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    CSubsurfaceSchemeSubRenderStateFactory( void );

    virtual ~CSubsurfaceSchemeSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual Ogre::RTShader::SubRenderState* createInstanceImpl( void ) GUCEF_VIRTUAL_OVERRIDE;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H ? */

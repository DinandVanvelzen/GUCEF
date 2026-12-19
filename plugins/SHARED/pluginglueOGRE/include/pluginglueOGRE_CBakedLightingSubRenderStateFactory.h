/*
 *  pluginglueOGRE: the factory of the baked lighting sub render state of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H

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
 *  Makes CBakedLightingSubRenderState instances for the run time shader system. Register it with
 *  Ogre::RTShader::ShaderGenerator::addSubRenderStateFactory() and remove it again before the shader generator goes away
 *  (COgreShaderExtensions does both for the file static factory of the module).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CBakedLightingSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    CBakedLightingSubRenderStateFactory( void );

    virtual ~CBakedLightingSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The script form inside "rtshader_system" of a pass: "gucef_baked_lighting" followed by pairs of a parameter name and
     *  its value as CBakedLightingSubRenderState::setParameter() takes them, for example
     *  "gucef_baked_lighting lightmap linear uv 1 lightmap_texture page0.dds"
     */
    virtual Ogre::RTShader::SubRenderState* createInstance( Ogre::ScriptCompiler* compiler                  ,
                                                            Ogre::PropertyAbstractNode* prop                ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  ) GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H ? */

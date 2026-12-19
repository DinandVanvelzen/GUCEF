/*
 *  pluginglueOGRE: the factory of the physically based lighting sub render state of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H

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
 *  Makes CPbrLightingSubRenderState instances for the run time shader system and reads and writes their material script
 *  form gucef_lighting <model> [normal_scale <s>] (model: defaultLit, unlit, subsurface, twoSidedFoliage or cloth). Register it with Ogre::RTShader::ShaderGenerator::addSubRenderStateFactory() and
 *  remove it again before the shader generator goes away (COgreShaderExtensions does both for the file static factory of
 *  the module).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CPbrLightingSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    /** The keyword of the material script: "gucef_lighting" */
    static const Ogre::String& GetScriptKeyword( void );

    /**
     *  Whether an option of the script is one of the material format that the state does not have, and why: true for
     *  "profile" (the subsurface profile with its dual specular lobes)
     */
    static bool IsUnavailableOption( const Ogre::String& option, Ogre::String& reason );

    CPbrLightingSubRenderStateFactory( void );

    virtual ~CPbrLightingSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  gucef_lighting with the shading model and optionally normal_scale <number>; NULL (and a logged error that names it)
     *  for an unknown or unavailable model, an unavailable option (IsUnavailableOption) or another option
     */
    virtual Ogre::RTShader::SubRenderState* createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void writeInstance( Ogre::MaterialSerializer* serializer              ,
                                Ogre::RTShader::SubRenderState* subRenderState    ,
                                Ogre::Pass* srcPass                               ,
                                Ogre::Pass* dstPass                               ) GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

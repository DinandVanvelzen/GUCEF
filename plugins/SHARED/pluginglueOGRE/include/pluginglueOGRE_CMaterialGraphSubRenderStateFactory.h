/*
 *  pluginglueOGRE: the factory of the material graph sub render state of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H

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
 *  Makes CMaterialGraphSubRenderState instances for the run time shader system and reads and writes their material script form.
 *  Register it with Ogre::RTShader::ShaderGenerator::addSubRenderStateFactory() and remove it again before the shader
 *  generator goes away (COgreShaderExtensions does both for the file static factory of the module).
 *
 *  The script form is three properties that feed one state: gucef_material_graph "<graph resource>",
 *  gucef_material_param <name> <v0> [v1 v2 v3] (any number) and gucef_material_view <output>.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialGraphSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    /** The keywords of the material script: "gucef_material_graph", "gucef_material_param", "gucef_material_view" */
    static const Ogre::String& GetScriptKeyword( void );
    static const Ogre::String& GetParamKeyword( void );
    static const Ogre::String& GetViewKeyword( void );

    CMaterialGraphSubRenderStateFactory( void );

    virtual ~CMaterialGraphSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The script form inside "rtshader_system" of a pass: one of the three keywords (see the class description), for
     *  example gucef_material_graph "trees/bark.gupmatgraph.json" and gucef_material_param Tint 1 0.5 0.5.
     *  NULL (and a logged error) for an odd number of values or a parameter the state refuses.
     */
    virtual Ogre::RTShader::SubRenderState* createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the script form with the parameters that differ from the defaults */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H ? */

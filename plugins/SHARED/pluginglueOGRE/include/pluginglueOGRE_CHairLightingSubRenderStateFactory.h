/*
 *  pluginglueOGRE: The factory of the hair lighting sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H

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

/** The factory of CHairLightingSubRenderState */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHairLightingSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    /** The keyword of the material script: "gucef_hair_lighting" */
    static const Ogre::String& GetScriptKeyword( void );

    CHairLightingSubRenderStateFactory( void );

    virtual ~CHairLightingSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The script form inside "rtshader_system" of a pass: "gucef_hair_lighting" followed by pairs of a parameter name and its value as
     *  CHairLightingSubRenderState::setParameter() takes them, for example "gucef_hair_lighting model marschner roughness 0.2".
     *  NULL (and a logged error) for an odd number of values or a parameter that the state refuses.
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

/*
 *  pluginglueOGRE: The factory of the sub render state that draws an impostor from its atlas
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H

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

/** The factory of CImpostorSubRenderState */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CImpostorSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    /** The keyword of the material script: "gucef_impostor" */
    static const Ogre::String& GetScriptKeyword( void );

    CImpostorSubRenderStateFactory( void );

    virtual ~CImpostorSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The script form inside "rtshader_system" of a pass: "gucef_impostor" followed by pairs of a parameter name and its
     *  value as CImpostorSubRenderState::setParameter() takes them, for example "gucef_impostor frames 8 radius 2.5
     *  centre \"0 2 0\" albedo tree_albedo.png normal tree_normal.png cutoff 0.5" or "gucef_impostor definition
     *  tree.gupimpostor.json". NULL (and a logged error) for an odd number of values, a parameter the state refuses or
     *  refuses by name (depth_offset), or values that are not valid together (SFX::CImpostorDefinition::IsValid).
     */
    virtual Ogre::RTShader::SubRenderState* createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the script form: the definition resource when the state was read from one, else every value */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H ? */

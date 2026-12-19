/*
 *  pluginglueOGRE: The factory of the sub render state that skins a mesh with up to 16 influences per vertex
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H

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

/** The factory of CGucefSkinningSubRenderState */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGucefSkinningSubRenderStateFactory : public Ogre::RTShader::SubRenderStateFactory
{
    public:

    /** The keyword of the material script: "gucef_skinning" */
    static const Ogre::String& GetScriptKeyword( void );

    /**
     *  Ogre removes the blend indices and weights from the vertex data of an entity with a skeleton (they are redundant once the
     *  skinning is done in software or by a program that reads other buffers) and unbinds their buffer. GUCEF_Skinning reads them
     *  on the GPU, from the buffers of the mesh: this sets Root::setBlendIndicesGpuRedundant( false ) and
     *  setBlendWeightsGpuRedundant( false ) when a Root exists.
     */
    static void KeepBlendDataOnGpu( void );

    CGucefSkinningSubRenderStateFactory( void );

    virtual ~CGucefSkinningSubRenderStateFactory();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The script form inside "rtshader_system" of a pass: "gucef_skinning" followed by pairs of a parameter name and its
     *  value as CGucefSkinningSubRenderState::setParameter() takes them, for example "gucef_skinning influences 8 sets
     *  \"2 3\" tangents true". NULL (and a logged error) for an odd number of values, a parameter the state refuses, or
     *  values that are not valid together (CGucefSkinningSubRenderState::IsValid(): the sets of the influences).
     */
    virtual Ogre::RTShader::SubRenderState* createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the script form: every value */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreScriptCompiler.h"
#include "OgreScriptTranslator.h"
#include "OgreShaderScriptTranslator.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CBakedLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakedLightingSubRenderStateFactory::CBakedLightingSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingSubRenderStateFactory::~CBakedLightingSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CBakedLightingSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CBakedLightingSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CBakedLightingSubRenderState();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CBakedLightingSubRenderStateFactory::createInstance( Ogre::ScriptCompiler* compiler                  ,
                                                     Ogre::PropertyAbstractNode* prop                ,
                                                     Ogre::Pass* pass                                ,
                                                     Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( GUCEF_NULL == prop || prop->name != "gucef_baked_lighting" )
        return GUCEF_NULL;
    if ( 0 != prop->values.size() % 2 )
    {
        compiler->addError( Ogre::ScriptCompiler::CE_INVALIDPARAMETERS, prop->file, prop->line, "gucef_baked_lighting takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    Ogre::AbstractNodeList::const_iterator i = prop->values.begin();
    while ( i != prop->values.end() )
    {
        const Ogre::AbstractNodePtr& nameNode = *i;
        ++i;
        const Ogre::AbstractNodePtr& valueNode = *i;
        const bool isRead = Ogre::ANT_ATOM == nameNode->type && Ogre::ANT_ATOM == valueNode->type;
        const Ogre::String name = isRead ? static_cast< const Ogre::AtomAbstractNode* >( nameNode.get() )->value : Ogre::String();
        const Ogre::String value = isRead ? static_cast< const Ogre::AtomAbstractNode* >( valueNode.get() )->value : Ogre::String();
        if ( !isRead || !state->setParameter( name, value ) )
            compiler->addError( Ogre::ScriptCompiler::CE_INVALIDPARAMETERS, prop->file, prop->line, "gucef_baked_lighting: invalid parameter " + name );
        ++i;
    }
    return state;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  pluginglueOGRE: The factory of the hair baked texture sub render state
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
#include "OgreMaterialSerializer.h"
#include "OgreShaderScriptTranslator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairBakedSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairBakedSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H ? */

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

const Ogre::String&
CHairBakedSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_hair_baked";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CHairBakedSubRenderStateFactory::CHairBakedSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairBakedSubRenderStateFactory::~CHairBakedSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairBakedSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CHairBakedSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairBakedSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                  Ogre::Pass* /*pass*/                            ,
                                                  Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 1 != prop.values.size() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHairBakedSubRenderStateFactory: gucef_hair_baked takes the one value, the name of the texture" );
        return GUCEF_NULL;
    }
    CHairBakedSubRenderState* state = static_cast< CHairBakedSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetTexture( prop.values[ 0 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CHairBakedSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                 Ogre::RTShader::SubRenderState* subRenderState    ,
                                                 Ogre::Pass* /*srcPass*/                           ,
                                                 Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( static_cast< CHairBakedSubRenderState* >( subRenderState )->GetTexture() );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairBakedSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CHairBakedSubRenderState();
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

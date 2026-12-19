/*
 *  pluginglueOGRE: The factory of the hair ribbon sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairRibbonSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H ? */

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
CHairRibbonSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_hair_ribbon";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CHairRibbonSubRenderStateFactory::CHairRibbonSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairRibbonSubRenderStateFactory::~CHairRibbonSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairRibbonSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CHairRibbonSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairRibbonSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                  Ogre::Pass* /*pass*/                            ,
                                                  Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 1 != prop.values.size() || ( "on" != prop.values[ 0 ] && "caster" != prop.values[ 0 ] ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHairRibbonSubRenderStateFactory: gucef_hair_ribbon takes the one value \"on\" or \"caster\"" );
        return GUCEF_NULL;
    }
    CHairRibbonSubRenderState* state = static_cast< CHairRibbonSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetShadowCaster( "caster" == prop.values[ 0 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CHairRibbonSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                 Ogre::RTShader::SubRenderState* subRenderState    ,
                                                 Ogre::Pass* /*srcPass*/                           ,
                                                 Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( static_cast< CHairRibbonSubRenderState* >( subRenderState )->IsShadowCaster() ? "caster" : "on" );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairRibbonSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CHairRibbonSubRenderState();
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

/*
 *  pluginglueOGRE: The factory of the HDR particle colour sub render state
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
#include "OgreShaderGenerator.h"
#include "OgreMaterialSerializer.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CHdrColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHdrColourSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H ? */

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
CHdrColourSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_hdr_colour";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CHdrColourSubRenderStateFactory::CHdrColourSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHdrColourSubRenderStateFactory::~CHdrColourSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHdrColourSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CHdrColourSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHdrColourSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                       Ogre::Pass* /*pass*/                            ,
                       Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;

    float scale = 0.0f;
    if ( 1 != prop.values.size() || !Ogre::StringConverter::parse( prop.values[ 0 ], scale ) || !( scale > 0.0f ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHdrColourSubRenderStateFactory: gucef_hdr_colour takes the one value K above 0" );
        return GUCEF_NULL;
    }
    CHdrColourSubRenderState* state = static_cast< CHdrColourSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetScale( scale );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CHdrColourSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                      Ogre::RTShader::SubRenderState* subRenderState    ,
                      Ogre::Pass* /*srcPass*/                           ,
                      Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    CHdrColourSubRenderState* state = static_cast< CHdrColourSubRenderState* >( subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( Ogre::StringConverter::toString( state->GetScale() ) );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHdrColourSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CHdrColourSubRenderState();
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

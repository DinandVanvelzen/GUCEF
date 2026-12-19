/*
 *  pluginglueOGRE: The factory of the vertex colour sub render state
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CVertexColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CVertexColourSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H ? */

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
CVertexColourSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_vertex_colour";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CVertexColourSubRenderStateFactory::CVertexColourSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVertexColourSubRenderStateFactory::~CVertexColourSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVertexColourSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CVertexColourSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CVertexColourSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                       Ogre::Pass* /*pass*/                            ,
                       Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;

    if ( 1 != prop.values.size() || ( prop.values[ 0 ] != "on" && prop.values[ 0 ] != "alpha" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVertexColourSubRenderStateFactory: gucef_vertex_colour takes on or alpha" );
        return GUCEF_NULL;
    }
    CVertexColourSubRenderState* state = static_cast< CVertexColourSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetAlphaOnly( prop.values[ 0 ] == "alpha" );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CVertexColourSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                      Ogre::RTShader::SubRenderState* subRenderState    ,
                      Ogre::Pass* /*srcPass*/                           ,
                      Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    CVertexColourSubRenderState* state = static_cast< CVertexColourSubRenderState* >( subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( state->IsAlphaOnly() ? "alpha" : "on" );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CVertexColourSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CVertexColourSubRenderState();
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

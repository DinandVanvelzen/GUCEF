/*
 *  pluginglueOGRE: The factory of the two sided sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#include "pluginglueOGRE_CTwoSidedSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CTwoSidedSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H ? */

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
CTwoSidedSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_two_sided";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CTwoSidedSubRenderStateFactory::CTwoSidedSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTwoSidedSubRenderStateFactory::~CTwoSidedSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTwoSidedSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CTwoSidedSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CTwoSidedSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                       Ogre::Pass* /*pass*/                            ,
                       Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;

    if ( 1 != prop.values.size() || prop.values[ 0 ] != "on" )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTwoSidedSubRenderStateFactory: gucef_two_sided takes on" );
        return GUCEF_NULL;
    }
    return createOrRetrieveInstance( translator );
}

/*-------------------------------------------------------------------------*/

void
CTwoSidedSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                      Ogre::RTShader::SubRenderState* subRenderState    ,
                      Ogre::Pass* /*srcPass*/                           ,
                      Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( "on" );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CTwoSidedSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CTwoSidedSubRenderState();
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

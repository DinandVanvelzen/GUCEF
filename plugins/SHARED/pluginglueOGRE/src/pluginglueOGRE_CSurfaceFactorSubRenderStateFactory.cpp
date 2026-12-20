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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#include "pluginglueOGRE_CSurfaceFactorSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CSurfaceFactorSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H ? */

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
CSurfaceFactorSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_surface_factor";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CSurfaceFactorSubRenderStateFactory::CSurfaceFactorSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceFactorSubRenderStateFactory::~CSurfaceFactorSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSurfaceFactorSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CSurfaceFactorSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CSurfaceFactorSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                       Ogre::Pass* /*pass*/                            ,
                       Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;

    const bool isEmissive = 2 == prop.values.size() && prop.values[ 0 ] == "emissive" && !prop.values[ 1 ].empty();
    if ( !isEmissive && ( 1 != prop.values.size() || prop.values[ 0 ] != "on" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSurfaceFactorSubRenderStateFactory: gucef_surface_factor takes on, or emissive and the name of a texture unit" );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    static_cast< CSurfaceFactorSubRenderState* >( state )->SetEmissiveUnit( isEmissive ? prop.values[ 1 ] : Ogre::String() );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceFactorSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                      Ogre::RTShader::SubRenderState* subRenderState    ,
                      Ogre::Pass* /*srcPass*/                           ,
                      Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    serializer->writeAttribute( 4, GetScriptKeyword() );
    const Ogre::String& unit = static_cast< const CSurfaceFactorSubRenderState* >( subRenderState )->GetEmissiveUnit();
    serializer->writeValue( unit.empty() ? "on" : "emissive" );
    if ( !unit.empty() )
        serializer->writeValue( unit );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CSurfaceFactorSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CSurfaceFactorSubRenderState();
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

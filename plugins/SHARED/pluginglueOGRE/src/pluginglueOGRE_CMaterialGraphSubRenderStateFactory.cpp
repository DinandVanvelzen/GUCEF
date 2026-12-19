/*
 *  pluginglueOGRE: the factory of the material graph sub render state of the run time shader system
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
#include "OgreStringConverter.h"
#include "OgreShaderScriptTranslator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CMaterialGraphSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H ? */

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
CMaterialGraphSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_material_graph";
    return keyword;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderStateFactory::GetParamKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_material_param";
    return keyword;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderStateFactory::GetViewKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_material_view";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CMaterialGraphSubRenderStateFactory::CMaterialGraphSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphSubRenderStateFactory::~CMaterialGraphSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CMaterialGraphSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CMaterialGraphSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CMaterialGraphSubRenderState();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CMaterialGraphSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                     Ogre::Pass* pass                                ,
                                                     Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    Ogre::String name, value;
    if ( prop.name == GetScriptKeyword() && 1 == prop.values.size() )
    {
        name = "graph";
        value = prop.values[ 0 ];
    }
    else
    if ( prop.name == GetParamKeyword() && prop.values.size() >= 2 && prop.values.size() <= 5 )
    {
        name = "param";
        value = prop.values[ 0 ] + "=";
        for ( size_t i=1; i<prop.values.size(); ++i )
            value += ( i > 1 ? " " : "" ) + prop.values[ i ];
    }
    else
    if ( prop.name == GetViewKeyword() && 1 == prop.values.size() )
    {
        name = "view";
        value = prop.values[ 0 ];
    }
    else
    {
        if ( prop.name == GetScriptKeyword() || prop.name == GetParamKeyword() || prop.name == GetViewKeyword() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderStateFactory: " << prop.name << " has the wrong number of values" );
        return GUCEF_NULL;
    }
    // checked on a state of its own first, so a refused value leaves the state of the pass as it was
    CMaterialGraphSubRenderState check;
    if ( !check.setParameter( name, value ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderStateFactory: " << prop.name << ": invalid value " << value );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    state->setParameter( name, value );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                    Ogre::RTShader::SubRenderState* subRenderState    ,
                                                    Ogre::Pass* srcPass                               ,
                                                    Ogre::Pass* dstPass                               )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CMaterialGraphSubRenderState& state = static_cast< const CMaterialGraphSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( "\"" + state.GetGraph() + "\"" );
    const CMaterialGraphSubRenderState::TGraphParameterMap& parameters = state.GetGraphParameters();
    for ( CMaterialGraphSubRenderState::TGraphParameterMap::const_iterator i = parameters.begin(); i != parameters.end(); ++i )
    {
        serializer->writeAttribute( 4, GetParamKeyword() );
        serializer->writeValue( (*i).first );
        for ( size_t k=0; k<(*i).second.size(); ++k )
            serializer->writeValue( Ogre::StringConverter::toString( (*i).second[ k ] ) );
    }
    if ( !state.GetView().empty() )
    {
        serializer->writeAttribute( 4, GetViewKeyword() );
        serializer->writeValue( state.GetView() );
    }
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

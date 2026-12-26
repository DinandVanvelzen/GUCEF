/*
 *  pluginglueOGRE: the factory of the transform sub render state of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CTransformSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H ? */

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
CTransformSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_transform";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CTransformSubRenderStateFactory::CTransformSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransformSubRenderStateFactory::~CTransformSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CTransformSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CTransformSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CTransformSubRenderState();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CTransformSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                 Ogre::Pass* pass                                ,
                                                 Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 0 != prop.values.size() % 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderStateFactory: gucef_transform takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    // the values are checked on a state of its own first, so a refused script leaves the state of the pass as it was
    CTransformSubRenderState check;
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
    {
        if ( !check.setParameter( prop.values[ i ], prop.values[ i + 1 ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderStateFactory: gucef_transform: invalid parameter "
                << prop.values[ i ] << " " << prop.values[ i + 1 ] );
            return GUCEF_NULL;
        }
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
        state->setParameter( prop.values[ i ], prop.values[ i + 1 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                Ogre::RTShader::SubRenderState* subRenderState    ,
                                                Ogre::Pass* srcPass                               ,
                                                Ogre::Pass* dstPass                               )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CTransformSubRenderState& state = static_cast< const CTransformSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    if ( state.IsInstanced() )
    {
        serializer->writeValue( "instanced" );
        serializer->writeValue( Ogre::StringConverter::toString( state.GetInstanceTexCoord() ) );
    }
    if ( 0 < state.GetInstanceDataTexCoord() )
    {
        serializer->writeValue( "instance_data" );
        serializer->writeValue( Ogre::StringConverter::toString( state.GetInstanceDataTexCoord() ) );
    }
    if ( !state.GetGraph().empty() )
    {
        serializer->writeValue( "graph" );
        serializer->writeValue( "\"" + state.GetGraph() + "\"" );
    }
    const CTransformSubRenderState::TGraphParameterMap& parameters = state.GetGraphParameters();
    for ( CTransformSubRenderState::TGraphParameterMap::const_iterator i = parameters.begin(); i != parameters.end(); ++i )
    {
        Ogre::String text = (*i).first + "=";
        for ( size_t k=0; k<(*i).second.size(); ++k )
            text += ( k > 0 ? " " : "" ) + Ogre::StringConverter::toString( (*i).second[ k ] );
        serializer->writeValue( "graph_param" );
        serializer->writeValue( "\"" + text + "\"" );
    }
    if ( state.GetWindDisableDistance() > 0.0f )
    {
        serializer->writeValue( "wind_disable" );
        serializer->writeValue( Ogre::StringConverter::toString( state.GetWindDisableDistance() ) );
    }
    if ( state.IsSwaying() )
    {
        serializer->writeValue( "sway" );
        serializer->writeValue( "true" );
    }
    // the script grammar reads a word without values as no property: lod_dither is always written
    serializer->writeValue( "lod_dither" );
    serializer->writeValue( state.IsLodDithered() ? "true" : "false" );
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

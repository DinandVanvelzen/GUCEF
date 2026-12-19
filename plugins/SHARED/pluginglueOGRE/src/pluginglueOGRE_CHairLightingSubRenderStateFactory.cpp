/*
 *  pluginglueOGRE: The factory of the hair lighting sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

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
CHairLightingSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_hair_lighting";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderStateFactory::CHairLightingSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderStateFactory::~CHairLightingSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairLightingSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CHairLightingSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairLightingSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                  Ogre::Pass* /*pass*/                            ,
                                                  Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 0 != prop.values.size() % 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHairLightingSubRenderStateFactory: gucef_hair_lighting takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    // the values are checked on a state of its own first, so a refused script leaves the state of the pass as it was
    CHairLightingSubRenderState check;
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
    {
        if ( !check.setParameter( prop.values[ i ], prop.values[ i + 1 ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHairLightingSubRenderStateFactory: gucef_hair_lighting: invalid parameter " << prop.values[ i ] << " " << prop.values[ i + 1 ] );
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
CHairLightingSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                 Ogre::RTShader::SubRenderState* subRenderState    ,
                                                 Ogre::Pass* /*srcPass*/                           ,
                                                 Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CHairLightingSubRenderState& state = static_cast< const CHairLightingSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( "model" );
    serializer->writeValue( CHairLightingSubRenderState::GetModelName( state.GetModel() ) );
    serializer->writeValue( "roughness" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetRoughness() ) );
    serializer->writeValue( "specular" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetSpecular() ) );
    serializer->writeValue( "scatter" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetScatter() ) );
    serializer->writeValue( "backlit" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetBacklit() ) );
    serializer->writeValue( "shift" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetShift() ) );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CHairLightingSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CHairLightingSubRenderState();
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

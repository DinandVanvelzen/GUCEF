/*
 *  pluginglueOGRE: The factory of the sub render state that draws an impostor from its atlas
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H
#include "pluginglueOGRE_CImpostorSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CImpostorSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H ? */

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
CImpostorSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_impostor";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CImpostorSubRenderStateFactory::CImpostorSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorSubRenderStateFactory::~CImpostorSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CImpostorSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CImpostorSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CImpostorSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 0 != prop.values.size() % 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderStateFactory: gucef_impostor takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    // the values are checked on a state of its own first, so a refused script leaves the state of the pass as it was
    CImpostorSubRenderState check;
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
    {
        if ( !check.setParameter( prop.values[ i ], prop.values[ i + 1 ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderStateFactory: gucef_impostor: invalid parameter "
                << prop.values[ i ] << " " << prop.values[ i + 1 ] );
            return GUCEF_NULL;
        }
    }
    CORE::CString problem;
    if ( !check.GetDefinition().IsValid( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderStateFactory: gucef_impostor: " << problem );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
        state->setParameter( prop.values[ i ], prop.values[ i + 1 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CImpostorSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                           Ogre::RTShader::SubRenderState* subRenderState    ,
                                                           Ogre::Pass* /*srcPass*/                           ,
                                                           Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CImpostorSubRenderState& state = static_cast< const CImpostorSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    if ( !state.GetDefinitionResource().IsNULLOrEmpty() )
    {
        serializer->writeValue( "definition" );
        serializer->writeValue( "\"" + state.GetDefinitionResource() + "\"" );
        return;
    }
    const SFX::CImpostorDefinition& definition = state.GetDefinition();
    const SFX::CImpostorMath::TVector3& centre = definition.GetCentre();
    serializer->writeValue( "frames" );
    serializer->writeValue( Ogre::StringConverter::toString( definition.GetFramesPerSide() ) );
    serializer->writeValue( "mapping" );
    serializer->writeValue( SFX::CImpostorMath::GetMappingName( definition.GetMapping() ) );
    serializer->writeValue( "centre" );
    serializer->writeValue( "\"" + Ogre::StringConverter::toString( Ogre::Vector3( centre.x, centre.y, centre.z ) ) + "\"" );
    serializer->writeValue( "radius" );
    serializer->writeValue( Ogre::StringConverter::toString( definition.GetRadius() ) );
    serializer->writeValue( "albedo" );
    serializer->writeValue( "\"" + definition.GetAlbedoAlphaTexture() + "\"" );
    if ( !definition.GetNormalDepthTexture().IsNULLOrEmpty() )
    {
        serializer->writeValue( "normal" );
        serializer->writeValue( "\"" + definition.GetNormalDepthTexture() + "\"" );
    }
    if ( definition.GetAlphaCutoff() > 0.0f )
    {
        serializer->writeValue( "cutoff" );
        serializer->writeValue( Ogre::StringConverter::toString( definition.GetAlphaCutoff() ) );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CImpostorSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CImpostorSubRenderState();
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

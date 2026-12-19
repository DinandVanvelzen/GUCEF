/*
 *  pluginglueOGRE: The factory of the mesh particle instance sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#include "pluginglueOGRE_CParticleInstanceSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CParticleInstanceSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H ? */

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
CParticleInstanceSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_particle_instance";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CParticleInstanceSubRenderStateFactory::CParticleInstanceSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CParticleInstanceSubRenderStateFactory::~CParticleInstanceSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CParticleInstanceSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CParticleInstanceSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CParticleInstanceSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                       Ogre::Pass* /*pass*/                            ,
                       Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;

    UInt32 firstSet = 0;
    bool blend = false;
    float scale = 0.0f;
    bool isValid = !prop.values.empty() && Ogre::StringConverter::parse( prop.values[ 0 ], firstSet );
    for ( size_t i=1; isValid && i<prop.values.size(); ++i )
    {
        if ( "blend" == prop.values[ i ] )
        {
            blend = true;
        }
        else
        if ( "hdr" == prop.values[ i ] && i + 1 < prop.values.size() && Ogre::StringConverter::parse( prop.values[ i + 1 ], scale ) && scale > 0.0f )
        {
            ++i;
        }
        else
        {
            isValid = false;
        }
    }
    if ( !isValid || firstSet < 1 || CParticleInstanceSubRenderState::GetLastTexCoordSet( firstSet, blend ) > CParticleInstanceSubRenderState::GetHighestTexCoordSet() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CParticleInstanceSubRenderStateFactory: gucef_particle_instance takes the first texture coordinate set t (1 or more, with t + 4, t + 5 with blend, at most 7) and optionally blend and hdr K with K above 0" );
        return GUCEF_NULL;
    }
    CParticleInstanceSubRenderState* state = static_cast< CParticleInstanceSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetFirstTexCoordSet( firstSet );
    state->SetBlend( blend );
    state->SetHdrScale( scale );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CParticleInstanceSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                      Ogre::RTShader::SubRenderState* subRenderState    ,
                      Ogre::Pass* /*srcPass*/                           ,
                      Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    CParticleInstanceSubRenderState* state = static_cast< CParticleInstanceSubRenderState* >( subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( Ogre::StringConverter::toString( state->GetFirstTexCoordSet() ) );
    if ( state->IsBlend() )
        serializer->writeValue( "blend" );
    if ( state->GetHdrScale() > 0.0f )
    {
        serializer->writeValue( "hdr" );
        serializer->writeValue( Ogre::StringConverter::toString( state->GetHdrScale() ) );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CParticleInstanceSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CParticleInstanceSubRenderState();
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

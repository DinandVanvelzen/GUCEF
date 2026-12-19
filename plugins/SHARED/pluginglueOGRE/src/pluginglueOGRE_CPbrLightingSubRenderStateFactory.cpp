/*
 *  pluginglueOGRE: the factory of the physically based lighting sub render state of the run time shader system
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
#include "OgreStringConverter.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CPbrLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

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
CPbrLightingSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_lighting";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderStateFactory::CPbrLightingSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderStateFactory::~CPbrLightingSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CPbrLightingSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CPbrLightingSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CPbrLightingSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CPbrLightingSubRenderState();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CPbrLightingSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                   Ogre::Pass* pass                                ,
                                                   Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    CPbrLightingSubRenderState::EShadingModel model = CPbrLightingSubRenderState::SHADING_MODEL_DEFAULT_LIT;
    if ( prop.values.empty() || !CPbrLightingSubRenderState::ParseShadingModel( prop.values[ 0 ], model ) )
    {
        Ogre::String reason;
        if ( !prop.values.empty() && CPbrLightingSubRenderState::IsUnavailableShadingModel( prop.values[ 0 ], reason ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the shading model " << prop.values[ 0 ]
                << " is not available: " << reason );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: " << prop.name
                << " takes one shading model: defaultLit, unlit, subsurface, twoSidedFoliage, cloth, clearCoat, subsurfaceProfile or hair, then optionally normal_scale <s>, profile <resource>, split on|off, hair_model marschner|kajiyaKay or hair_shift <radians>" );
        }
        return GUCEF_NULL;
    }

    // the options after the model: name value pairs
    Float32 normalScale = 1.0f;
    Ogre::String profile;
    bool split = false;
    CHairLightingSubRenderState::EHairModel hairModel = CHairLightingSubRenderState::HAIR_MODEL_MARSCHNER;
    Float32 hairShift = 0.035f;
    for ( size_t i=1; i<prop.values.size(); i+=2 )
    {
        const Ogre::String& option = prop.values[ i ];
        Ogre::Real value = 0.0f;
        if ( i + 1 >= prop.values.size() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option " << option << " of " << prop.name << " has no value" );
            return GUCEF_NULL;
        }
        const Ogre::String& text = prop.values[ i + 1 ];
        if ( "normal_scale" == option && Ogre::StringConverter::parse( text, value ) )
            normalScale = (Float32) value;
        else
        if ( "profile" == option || "split" == option )
        {
            if ( CPbrLightingSubRenderState::SHADING_MODEL_SUBSURFACE_PROFILE != model )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option " << option << " belongs to the shading model subsurfaceProfile, not to "
                    << CPbrLightingSubRenderState::GetShadingModelName( model ) );
                return GUCEF_NULL;
            }
            if ( "profile" == option )
                profile = text;
            else
            if ( "on" == text || "off" == text )
                split = "on" == text;
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option split of " << prop.name << " takes on or off, not " << text );
                return GUCEF_NULL;
            }
        }
        else
        if ( "hair_model" == option || "hair_shift" == option )
        {
            if ( CPbrLightingSubRenderState::SHADING_MODEL_HAIR != model )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option " << option << " belongs to the shading model hair, not to "
                    << CPbrLightingSubRenderState::GetShadingModelName( model ) );
                return GUCEF_NULL;
            }
            Ogre::Real shift = 0.0f;
            if ( "hair_model" == option )
            {
                if ( !CHairLightingSubRenderState::ParseModel( text, hairModel ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option hair_model of " << prop.name << " takes marschner or kajiyaKay, not " << text );
                    return GUCEF_NULL;
                }
            }
            else
            if ( !Ogre::StringConverter::parse( text, shift ) || !( shift >= -0.5f && shift <= 0.5f ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: the option hair_shift of " << prop.name << " takes a number of -0.5 to 0.5, not " << text );
                return GUCEF_NULL;
            }
            else
                hairShift = (Float32) shift;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderStateFactory: " << prop.name
                << " takes after the shading model only normal_scale <number>, profile <resource>, split on|off, hair_model marschner|kajiyaKay or hair_shift <number>, not " << option );
            return GUCEF_NULL;
        }
    }
    CPbrLightingSubRenderState* state = static_cast< CPbrLightingSubRenderState* >( createOrRetrieveInstance( translator ) );
    state->SetShadingModel( model );
    state->SetNormalScale( normalScale );
    state->SetProfile( profile );
    state->SetSplitOutput( split );
    state->SetHairModel( hairModel );
    state->SetHairShift( hairShift );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                  Ogre::RTShader::SubRenderState* subRenderState    ,
                                                  Ogre::Pass* srcPass                               ,
                                                  Ogre::Pass* dstPass                               )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CPbrLightingSubRenderState& state = static_cast< const CPbrLightingSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( CPbrLightingSubRenderState::GetShadingModelName( state.GetShadingModel() ) );
    if ( 1.0f != state.GetNormalScale() )
    {
        serializer->writeValue( "normal_scale" );
        serializer->writeValue( Ogre::StringConverter::toString( state.GetNormalScale() ) );
    }
    if ( !state.GetProfile().empty() )
    {
        serializer->writeValue( "profile" );
        serializer->writeValue( state.GetProfile() );
    }
    if ( state.IsSplitOutput() )
    {
        serializer->writeValue( "split" );
        serializer->writeValue( "on" );
    }
    if ( CPbrLightingSubRenderState::SHADING_MODEL_HAIR == state.GetShadingModel() )
    {
        serializer->writeValue( "hair_model" );
        serializer->writeValue( CHairLightingSubRenderState::GetModelName( state.GetHairModel() ) );
        serializer->writeValue( "hair_shift" );
        serializer->writeValue( Ogre::StringConverter::toString( state.GetHairShift() ) );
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

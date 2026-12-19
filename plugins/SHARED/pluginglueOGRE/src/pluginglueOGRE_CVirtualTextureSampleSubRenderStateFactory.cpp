/*
 *  pluginglueOGRE: The factory of the sub render state that samples a runtime virtual texture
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H
#include "pluginglueOGRE_CVirtualTextureSampleSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CVirtualTextureSampleSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H ? */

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
CVirtualTextureSampleSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_rvt_sample";
    return keyword;
}

/*-------------------------------------------------------------------------*/

CVirtualTextureSampleSubRenderStateFactory::CVirtualTextureSampleSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVirtualTextureSampleSubRenderStateFactory::~CVirtualTextureSampleSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CVirtualTextureSampleSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CVirtualTextureSampleSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 0 != prop.values.size() % 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVirtualTextureSampleSubRenderStateFactory: gucef_rvt_sample takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    // the values are checked on a state of its own first, so a refused script leaves the state of the pass as it was
    CVirtualTextureSampleSubRenderState check;
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
    {
        if ( !check.setParameter( prop.values[ i ], prop.values[ i + 1 ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVirtualTextureSampleSubRenderStateFactory: gucef_rvt_sample: invalid parameter "
                << prop.values[ i ] << " " << prop.values[ i + 1 ] );
            return GUCEF_NULL;
        }
    }
    if ( check.GetVolumeName().IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVirtualTextureSampleSubRenderStateFactory: gucef_rvt_sample needs a volume" );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
        state->setParameter( prop.values[ i ], prop.values[ i + 1 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CVirtualTextureSampleSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                           Ogre::RTShader::SubRenderState* subRenderState    ,
                                                           Ogre::Pass* /*srcPass*/                           ,
                                                           Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CVirtualTextureSampleSubRenderState& state = static_cast< const CVirtualTextureSampleSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( "volume" );
    serializer->writeValue( "\"" + state.GetVolumeName() + "\"" );
    if ( !state.IsApplyingBaseColour() )
    {
        serializer->writeValue( "apply_base_colour" );
        serializer->writeValue( "false" );
    }
    if ( state.IsApplyingNormal() )
    {
        serializer->writeValue( "apply_normal" );
        serializer->writeValue( "true" );
    }
    if ( state.IsUsingPbr() )
    {
        serializer->writeValue( "use_pbr" );
        serializer->writeValue( "true" );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CVirtualTextureSampleSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CVirtualTextureSampleSubRenderState();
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

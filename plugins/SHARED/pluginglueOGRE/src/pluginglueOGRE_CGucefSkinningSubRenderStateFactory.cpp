/*
 *  pluginglueOGRE: The factory of the sub render state that skins a mesh with up to 16 influences per vertex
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

#include "OgreRoot.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CGucefSkinningSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H ? */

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
CGucefSkinningSubRenderStateFactory::GetScriptKeyword( void )
{GUCEF_TRACE;

    static const Ogre::String keyword = "gucef_skinning";
    return keyword;
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderStateFactory::KeepBlendDataOnGpu( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root )
        return;
    root->setBlendIndicesGpuRedundant( false );
    root->setBlendWeightsGpuRedundant( false );
}

/*-------------------------------------------------------------------------*/

CGucefSkinningSubRenderStateFactory::CGucefSkinningSubRenderStateFactory( void )
    : Ogre::RTShader::SubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucefSkinningSubRenderStateFactory::~CGucefSkinningSubRenderStateFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGucefSkinningSubRenderStateFactory::getType( void ) const
{GUCEF_TRACE;

    return CGucefSkinningSubRenderState::GetTypeName();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CGucefSkinningSubRenderStateFactory::createInstance( const Ogre::ScriptProperty& prop               ,
                                                            Ogre::Pass* pass                                ,
                                                            Ogre::RTShader::SGScriptTranslator* translator  )
{GUCEF_TRACE;

    if ( prop.name != GetScriptKeyword() )
        return GUCEF_NULL;
    if ( 0 != prop.values.size() % 2 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderStateFactory: gucef_skinning takes pairs of a name and a value" );
        return GUCEF_NULL;
    }
    // the values are checked on a state of its own first, so a refused script leaves the state of the pass as it was
    CGucefSkinningSubRenderState check;
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
    {
        if ( !check.setParameter( prop.values[ i ], prop.values[ i + 1 ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderStateFactory: gucef_skinning: invalid parameter "
                << prop.values[ i ] << " " << prop.values[ i + 1 ] );
            return GUCEF_NULL;
        }
    }
    CORE::CString problem;
    if ( !check.IsValid( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderStateFactory: gucef_skinning: " << problem );
        return GUCEF_NULL;
    }
    Ogre::RTShader::SubRenderState* state = createOrRetrieveInstance( translator );
    for ( size_t i=0; i+1<prop.values.size(); i+=2 )
        state->setParameter( prop.values[ i ], prop.values[ i + 1 ] );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderStateFactory::writeInstance( Ogre::MaterialSerializer* serializer              ,
                                                           Ogre::RTShader::SubRenderState* subRenderState    ,
                                                           Ogre::Pass* /*srcPass*/                           ,
                                                           Ogre::Pass* /*dstPass*/                           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serializer || GUCEF_NULL == subRenderState )
        return;
    const CGucefSkinningSubRenderState& state = static_cast< const CGucefSkinningSubRenderState& >( *subRenderState );
    serializer->writeAttribute( 4, GetScriptKeyword() );
    serializer->writeValue( "influences" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetInfluences() ) );
    if ( !state.GetSets().empty() )
    {
        serializer->writeValue( "sets" );
        serializer->writeValue( "\"" + CSkinningLayout::ToString( state.GetSets() ) + "\"" );
    }
    serializer->writeValue( "normals" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetSkinNormals() ) );
    serializer->writeValue( "tangents" );
    serializer->writeValue( Ogre::StringConverter::toString( state.GetSkinTangents() ) );
    serializer->writeValue( "palette" );
    serializer->writeValue( "\"" + state.GetPaletteName() + "\"" );
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CGucefSkinningSubRenderStateFactory::createInstanceImpl( void )
{GUCEF_TRACE;

    return OGRE_NEW CGucefSkinningSubRenderState();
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

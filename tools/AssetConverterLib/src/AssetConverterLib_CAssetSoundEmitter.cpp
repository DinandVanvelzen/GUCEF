/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#include "AssetConverterLib_CAssetSoundEmitter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetAudioEffect::CAssetAudioEffect( void )
    : name()
    , definition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAudioEffect::CAssetAudioEffect( const CAssetAudioEffect& src )
    : name( src.name )
    , definition( src.definition )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAudioEffect::~CAssetAudioEffect()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAudioEffect&
CAssetAudioEffect::operator=( const CAssetAudioEffect& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        name = src.name;
        definition = src.definition;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAudioEffect::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    CORE::CDataNode* definitionNode = node.AddChild( "definition" );
    const CORE::CDataNodeSerializableSettings settings;
    return GUCEF_NULL != definitionNode && definition.Serialize( *definitionNode, settings );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAudioEffect::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetAudioEffect e;
    e.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    const CORE::CDataNode* definitionNode = node.FindChild( "definition" );
    const CORE::CDataNodeSerializableSettings settings;
    if ( GUCEF_NULL == definitionNode || !e.definition.Deserialize( *definitionNode, settings ) )
        return false;
    *this = e;
    return true;
}

/*-------------------------------------------------------------------------*/

CAssetSoundEmitter::CAssetSoundEmitter( void )
    : name()
    , node( -1 )
    , audioEffect( 0 )
    , startTime( 0.0f )
    , volume( 1.0f )
    , pitch( 1.0f )
    , follow( true )
    , perParticle( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetSoundEmitter::Serialize( CORE::CDataNode& out ) const
{GUCEF_TRACE;

    out.SetAttribute( "name", name );
    out.SetAttribute( "node", node );
    out.SetAttribute( "audioEffect", audioEffect );
    out.SetAttribute( "startTime", startTime );
    out.SetAttribute( "volume", volume );
    out.SetAttribute( "pitch", pitch );
    out.SetAttribute( "follow", follow );
    out.SetAttribute( "perParticle", perParticle );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSoundEmitter::Deserialize( const CORE::CDataNode& in )
{GUCEF_TRACE;

    CAssetSoundEmitter e;
    e.name = in.GetAttributeValueOrChildValueByName( "name" ).AsString();
    e.node = in.GetAttributeValueOrChildValueByName( "node" ).AsInt32( e.node );
    e.audioEffect = in.GetAttributeValueOrChildValueByName( "audioEffect" ).AsUInt32( e.audioEffect );
    e.startTime = in.GetAttributeValueOrChildValueByName( "startTime" ).AsFloat32( e.startTime );
    e.volume = in.GetAttributeValueOrChildValueByName( "volume" ).AsFloat32( e.volume );
    e.pitch = in.GetAttributeValueOrChildValueByName( "pitch" ).AsFloat32( e.pitch );
    e.follow = in.GetAttributeValueOrChildValueByName( "follow" ).AsBool( e.follow );
    e.perParticle = in.GetAttributeValueOrChildValueByName( "perParticle" ).AsBool( e.perParticle );
    *this = e;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

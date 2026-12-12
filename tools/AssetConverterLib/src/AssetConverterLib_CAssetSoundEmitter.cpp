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
    , source()
    , definition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAudioEffect::CAssetAudioEffect( const CAssetAudioEffect& src )
    : name( src.name )
    , source( src.source )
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
        source = src.source;
        definition = src.definition;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAudioEffect::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    if ( !source.IsNULLOrEmpty() )
        node.SetAttribute( "source", source );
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
    e.source = node.GetAttributeValueOrChildValueByName( "source" ).AsString();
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
    , particleSystem( -1 )
    , audioEffect( 0 )
    , trigger( SOUNDEMITTERTRIGGER_START )
    , startTime( 0.0f )
    , clipStart( 0.0f )
    , maxPlaysPerUpdate( 0 )
    , volume( 1.0f )
    , pitch( 1.0f )
    , follow( true )
    , volumeOverAge()
    , pitchOverAge()
    , volumeOverTime()
    , pitchOverTime()
    , volumeAfterStop()
    , overrideAttenuation( false )
    , attenuation()
    , overrideConcurrency( false )
    , maxInstances( 0 )
    , resolution( AUDIO::AUDIOFXRESOLUTION_STOP_OLDEST )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CAssetSoundEmitter::TriggerToString( TSoundEmitterTrigger value )
{GUCEF_TRACE;

    switch ( value )
    {
        case SOUNDEMITTERTRIGGER_PER_PARTICLE: return "perParticle";
        case SOUNDEMITTERTRIGGER_PERSISTENT: return "persistent";
        default: return "start";
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetSoundEmitter::StringToTrigger( const CORE::CString& str, TSoundEmitterTrigger& value )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    if ( lower == "start" )
        value = SOUNDEMITTERTRIGGER_START;
    else
    if ( lower == "perparticle" )
        value = SOUNDEMITTERTRIGGER_PER_PARTICLE;
    else
    if ( lower == "persistent" )
        value = SOUNDEMITTERTRIGGER_PERSISTENT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSoundEmitter::Serialize( CORE::CDataNode& out ) const
{GUCEF_TRACE;

    out.SetAttribute( "name", name );
    out.SetAttribute( "node", node );
    out.SetAttribute( "particleSystem", particleSystem );
    out.SetAttribute( "audioEffect", audioEffect );
    out.SetAttribute( "trigger", CORE::CString( TriggerToString( trigger ) ) );
    out.SetAttribute( "startTime", startTime );
    out.SetAttribute( "clipStart", clipStart );
    out.SetAttribute( "maxPlaysPerUpdate", maxPlaysPerUpdate );
    out.SetAttribute( "volume", volume );
    out.SetAttribute( "pitch", pitch );
    out.SetAttribute( "follow", follow );
    if ( !AUDIO::CAudioFxDefinition::WriteCurveNode( out, "volumeOverAge", volumeOverAge ) ||
         !AUDIO::CAudioFxDefinition::WriteCurveNode( out, "pitchOverAge", pitchOverAge ) ||
         !AUDIO::CAudioFxDefinition::WriteCurveNode( out, "volumeOverTime", volumeOverTime ) ||
         !AUDIO::CAudioFxDefinition::WriteCurveNode( out, "pitchOverTime", pitchOverTime ) ||
         !AUDIO::CAudioFxDefinition::WriteCurveNode( out, "volumeAfterStop", volumeAfterStop ) )
        return false;
    out.SetAttribute( "overrideAttenuation", overrideAttenuation );
    if ( overrideAttenuation )
    {
        CORE::CDataNode* attenuationNode = out.AddChild( "attenuation", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == attenuationNode || !attenuation.Serialize( *attenuationNode ) )
            return false;
    }
    out.SetAttribute( "overrideConcurrency", overrideConcurrency );
    if ( overrideConcurrency )
    {
        out.SetAttribute( "maxInstances", maxInstances );
        out.SetAttribute( "resolution", CORE::CString( AUDIO::CAudioFxDefinition::ResolutionToString( resolution ) ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSoundEmitter::Deserialize( const CORE::CDataNode& in )
{GUCEF_TRACE;

    CAssetSoundEmitter e;
    e.name = in.GetAttributeValueOrChildValueByName( "name" ).AsString();
    e.node = in.GetAttributeValueOrChildValueByName( "node" ).AsInt32( e.node );
    e.particleSystem = in.GetAttributeValueOrChildValueByName( "particleSystem" ).AsInt32( e.particleSystem );
    e.audioEffect = in.GetAttributeValueOrChildValueByName( "audioEffect" ).AsUInt32( e.audioEffect );
    const CORE::CString triggerName = in.GetAttributeValueOrChildValueByName( "trigger" ).AsString();
    if ( !triggerName.IsNULLOrEmpty() )
    {
        if ( !StringToTrigger( triggerName, e.trigger ) )
            return false;
    }
    else
    if ( in.GetAttributeValueOrChildValueByName( "perParticle" ).AsBool( false ) )
        e.trigger = SOUNDEMITTERTRIGGER_PER_PARTICLE;
    e.startTime = in.GetAttributeValueOrChildValueByName( "startTime" ).AsFloat32( e.startTime );
    e.clipStart = in.GetAttributeValueOrChildValueByName( "clipStart" ).AsFloat32( e.clipStart );
    e.maxPlaysPerUpdate = in.GetAttributeValueOrChildValueByName( "maxPlaysPerUpdate" ).AsUInt32( e.maxPlaysPerUpdate );
    e.volume = in.GetAttributeValueOrChildValueByName( "volume" ).AsFloat32( e.volume );
    e.pitch = in.GetAttributeValueOrChildValueByName( "pitch" ).AsFloat32( e.pitch );
    e.follow = in.GetAttributeValueOrChildValueByName( "follow" ).AsBool( e.follow );
    if ( !AUDIO::CAudioFxDefinition::ReadCurveNode( in, "volumeOverAge", e.volumeOverAge ) ||
         !AUDIO::CAudioFxDefinition::ReadCurveNode( in, "pitchOverAge", e.pitchOverAge ) ||
         !AUDIO::CAudioFxDefinition::ReadCurveNode( in, "volumeOverTime", e.volumeOverTime ) ||
         !AUDIO::CAudioFxDefinition::ReadCurveNode( in, "pitchOverTime", e.pitchOverTime ) ||
         !AUDIO::CAudioFxDefinition::ReadCurveNode( in, "volumeAfterStop", e.volumeAfterStop ) )
        return false;
    e.overrideAttenuation = in.GetAttributeValueOrChildValueByName( "overrideAttenuation" ).AsBool( false );
    if ( e.overrideAttenuation )
    {
        const CORE::CDataNode* attenuationNode = in.FindChild( "attenuation" );
        if ( GUCEF_NULL == attenuationNode || !e.attenuation.Deserialize( *attenuationNode ) )
            return false;
    }
    e.overrideConcurrency = in.GetAttributeValueOrChildValueByName( "overrideConcurrency" ).AsBool( false );
    if ( e.overrideConcurrency )
    {
        e.maxInstances = in.GetAttributeValueOrChildValueByName( "maxInstances" ).AsUInt32( e.maxInstances );
        const CORE::CString resolutionName = in.GetAttributeValueOrChildValueByName( "resolution" ).AsString();
        if ( !resolutionName.IsNULLOrEmpty() && !AUDIO::CAudioFxDefinition::StringToResolution( resolutionName, e.resolution ) )
            return false;
    }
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

/*
 *  gucefAUDIO: GUCEF module providing audio playback and processing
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#include "gucefAUDIO_CAudioFxDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAudioFxDefinition::FormatName = "gupafx";
const UInt32 CAudioFxDefinition::FormatVersion;
const char* const CAudioFxDefinition::FileExtension = "gupafx";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt64 VariationStream = 0x61756678ULL;       // the random stream of the variation pick
const UInt64 VolumePitchStream = 0x61757670ULL;     // the random stream of the volume and pitch pick

/*-------------------------------------------------------------------------*/

bool
IsFiniteNumber( Float32 value )
{GUCEF_TRACE;

    return value == value && ( value - value ) == 0.0f;
}

/*-------------------------------------------------------------------------*/

/** 0 .. 1, excluding 1 */
Float32
NextUnit( MATH::CPcg32& generator )
{GUCEF_TRACE;

    return (Float32) ( generator.NextUInt32() >> 8 ) * 5.9604644775390625e-8f;
}

/*-------------------------------------------------------------------------*/

CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( CString( name ) ).AsString( CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

Float32
ReadFloat( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

Int32
ReadInt32( const CORE::CDataNode& node, const char* name, Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
CheckFormat( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CString actual = ReadString( node, "format" );
    const UInt32 version = ReadUInt32( node, "version", 0 );
    if ( actual == CString( CAudioFxDefinition::FormatName ) && version >= 1 && version <= CAudioFxDefinition::FormatVersion )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: Not a document of format \"" << CAudioFxDefinition::FormatName << "\" up to version "
                                            << CAudioFxDefinition::FormatVersion << ": format \"" << actual << "\" version " << version );
    return false;
}

/*-------------------------------------------------------------------------*/

CString
VariationWhere( const CAudioFxDefinition& definition, size_t index )
{GUCEF_TRACE;

    return CString( "audio effect \"" ) + definition.id + "\" variation " + CORE::UInt32ToString( (UInt32) index );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxVariation                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxVariation::SAudioFxVariation( void )
    : clip()
    , weight( 1.0f )
    , volume( 1.0f )
    , pitch( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxDefinition                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioFxDefinition::CAudioFxDefinition( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , playMode( AUDIOFXPLAYMODE_RANDOM )
    , variations()
    , volumeMin( 1.0f )
    , volumeMax( 1.0f )
    , pitchMin( 1.0f )
    , pitchMax( 1.0f )
    , delay( 0.0f )
    , loopCount( 1 )
    , maxInstances( 0 )
    , stealOldest( true )
    , spatial( false )
    , attenuation()
    , priority( 0 )
    , category( "sfx" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxDefinition::CAudioFxDefinition( const CAudioFxDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , playMode( src.playMode )
    , variations( src.variations )
    , volumeMin( src.volumeMin )
    , volumeMax( src.volumeMax )
    , pitchMin( src.pitchMin )
    , pitchMax( src.pitchMax )
    , delay( src.delay )
    , loopCount( src.loopCount )
    , maxInstances( src.maxInstances )
    , stealOldest( src.stealOldest )
    , spatial( src.spatial )
    , attenuation( src.attenuation )
    , priority( src.priority )
    , category( src.category )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxDefinition::~CAudioFxDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxDefinition&
CAudioFxDefinition::operator=( const CAudioFxDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        playMode = src.playMode;
        variations = src.variations;
        volumeMin = src.volumeMin;
        volumeMax = src.volumeMax;
        pitchMin = src.pitchMin;
        pitchMax = src.pitchMax;
        delay = src.delay;
        loopCount = src.loopCount;
        maxInstances = src.maxInstances;
        stealOldest = src.stealOldest;
        spatial = src.spatial;
        attenuation = src.attenuation;
        priority = src.priority;
        category = src.category;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    if ( id.IsNULLOrEmpty() )
    {
        problem = "an audio effect without an id";
        return false;
    }
    if ( (UInt32) playMode >= (UInt32) AUDIOFXPLAYMODE_COUNT )
    {
        problem = CString( "audio effect \"" ) + id + "\": an unknown play mode";
        return false;
    }
    if ( variations.empty() )
    {
        problem = CString( "audio effect \"" ) + id + "\": no variations";
        return false;
    }
    if ( !IsFiniteNumber( volumeMin ) || !IsFiniteNumber( volumeMax ) || !IsFiniteNumber( pitchMin ) || !IsFiniteNumber( pitchMax ) || !IsFiniteNumber( delay ) )
    {
        problem = CString( "audio effect \"" ) + id + "\": a volume, pitch or delay is not a finite number";
        return false;
    }
    if ( volumeMin < 0.0f || volumeMin > volumeMax )
    {
        problem = CString( "audio effect \"" ) + id + "\": the volume range is negative or has its minimum above its maximum";
        return false;
    }
    if ( pitchMin <= 0.0f || pitchMin > pitchMax )
    {
        problem = CString( "audio effect \"" ) + id + "\": the pitch range is not positive or has its minimum above its maximum";
        return false;
    }
    if ( delay < 0.0f )
    {
        problem = CString( "audio effect \"" ) + id + "\": a negative delay";
        return false;
    }
    if ( attenuation.GetMinDistance() > attenuation.GetMaxDistance() )
    {
        problem = CString( "audio effect \"" ) + id + "\": the attenuation has its minimum distance above its maximum distance";
        return false;
    }

    for ( size_t i=0; i<variations.size(); ++i )
    {
        const SAudioFxVariation& variation = variations[ i ];
        if ( variation.clip.IsNULLOrEmpty() )
        {
            problem = VariationWhere( *this, i ) + ": no clip";
            return false;
        }
        if ( !IsFiniteNumber( variation.weight ) || !IsFiniteNumber( variation.volume ) || !IsFiniteNumber( variation.pitch ) )
        {
            problem = VariationWhere( *this, i ) + ": a number is not finite";
            return false;
        }
        if ( variation.weight <= 0.0f )
        {
            problem = VariationWhere( *this, i ) + ": a weight that is not above 0";
            return false;
        }
        if ( variation.volume < 0.0f || variation.pitch <= 0.0f )
        {
            problem = VariationWhere( *this, i ) + ": a negative volume or a pitch that is not above 0";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxDefinition::PickVariation( UInt32 seed ) const
{GUCEF_TRACE;

    if ( variations.empty() )
        return -1;

    Float32 total = 0.0f;
    for ( size_t i=0; i<variations.size(); ++i )
        total += variations[ i ].weight > 0.0f ? variations[ i ].weight : 0.0f;
    if ( total <= 0.0f )
        return 0;

    MATH::CPcg32 generator( seed, VariationStream );
    const Float32 target = NextUnit( generator ) * total;
    Float32 accumulated = 0.0f;
    for ( size_t i=0; i<variations.size(); ++i )
    {
        accumulated += variations[ i ].weight > 0.0f ? variations[ i ].weight : 0.0f;
        if ( target < accumulated )
            return (Int32) i;
    }
    return (Int32) ( variations.size() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::PickVolumeAndPitch( UInt32 seed, Float32& volume, Float32& pitch ) const
{GUCEF_TRACE;

    MATH::CPcg32 generator( seed, VolumePitchStream );
    const Float32 volumeUnit = NextUnit( generator );
    const Float32 pitchUnit = NextUnit( generator );
    volume = volumeMin + ( volumeMax - volumeMin ) * volumeUnit;
    pitch = pitchMin + ( pitchMax - pitchMin ) * pitchUnit;
    if ( volume > volumeMax )
        volume = volumeMax;
    if ( pitch > pitchMax )
        pitch = pitchMax;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::ScaleDistances( Float32 factor )
{GUCEF_TRACE;

    attenuation.SetMinDistance( attenuation.GetMinDistance() * factor );
    attenuation.SetMaxDistance( attenuation.GetMaxDistance() * factor );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                               const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: Cannot write an invalid " << problem );
        return false;
    }

    if ( !domRootNode.SetAttribute( "format", CString( FormatName ) )                  ||
         !domRootNode.SetAttribute( "version", FormatVersion )                         ||
         !domRootNode.SetAttribute( "id", id )                                         ||
         !domRootNode.SetAttribute( "playMode", CString( PlayModeToString( playMode ) ) ) )
        return false;

    const CAudioFxDefinition defaults;
    if ( volumeMin != defaults.volumeMin && !domRootNode.SetAttribute( "volumeMin", volumeMin ) )
        return false;
    if ( volumeMax != defaults.volumeMax && !domRootNode.SetAttribute( "volumeMax", volumeMax ) )
        return false;
    if ( pitchMin != defaults.pitchMin && !domRootNode.SetAttribute( "pitchMin", pitchMin ) )
        return false;
    if ( pitchMax != defaults.pitchMax && !domRootNode.SetAttribute( "pitchMax", pitchMax ) )
        return false;
    if ( delay != defaults.delay && !domRootNode.SetAttribute( "delay", delay ) )
        return false;
    if ( loopCount != defaults.loopCount && !domRootNode.SetAttribute( "loopCount", loopCount ) )
        return false;
    if ( maxInstances != defaults.maxInstances && !domRootNode.SetAttribute( "maxInstances", maxInstances ) )
        return false;
    if ( stealOldest != defaults.stealOldest && !domRootNode.SetAttribute( "stealOldest", stealOldest ) )
        return false;
    if ( spatial != defaults.spatial && !domRootNode.SetAttribute( "spatial", spatial ) )
        return false;
    if ( priority != defaults.priority && !domRootNode.SetAttribute( "priority", priority ) )
        return false;
    if ( category != defaults.category && !domRootNode.SetAttribute( "category", category ) )
        return false;

    if ( attenuation != defaults.attenuation )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "attenuation", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;
        if ( !node->SetAttribute( "model", CString( CAudioAttenuation::ModelToString( attenuation.GetModel() ) ) ) ||
             !node->SetAttribute( "minDistance", attenuation.GetMinDistance() )                                    ||
             !node->SetAttribute( "maxDistance", attenuation.GetMaxDistance() )                                    ||
             !node->SetAttribute( "rolloff", attenuation.GetRolloff() )                                            )
            return false;
        if ( attenuation.GetCurvePointCount() > 0 )
        {
            CORE::CDataNode* curveNode = node->AddChild( "curve", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == curveNode )
                return false;
            for ( UInt32 p=0; p<attenuation.GetCurvePointCount(); ++p )
            {
                CORE::CDataNode* point = curveNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == point )
                    return false;
                if ( !point->SetAttribute( "distance", attenuation.GetCurvePointDistance( p ) ) ||
                     !point->SetAttribute( "gainDb", attenuation.GetCurvePointGainInDecibels( p ) ) )
                    return false;
            }
        }
    }

    CORE::CDataNode* variationsNode = domRootNode.AddChild( "variations", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == variationsNode )
        return false;
    const SAudioFxVariation variationDefaults;
    for ( size_t i=0; i<variations.size(); ++i )
    {
        const SAudioFxVariation& variation = variations[ i ];
        CORE::CDataNode* node = variationsNode->AddChild( "variation", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "clip", variation.clip ) )
            return false;
        if ( variation.weight != variationDefaults.weight && !node->SetAttribute( "weight", variation.weight ) )
            return false;
        if ( variation.volume != variationDefaults.volume && !node->SetAttribute( "volume", variation.volume ) )
            return false;
        if ( variation.pitch != variationDefaults.pitch && !node->SetAttribute( "pitch", variation.pitch ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                 const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckFormat( domRootNode ) )
        return false;

    CAudioFxDefinition parsed;
    parsed.id = ReadString( domRootNode, "id" );

    const CString playMode = ReadString( domRootNode, "playMode" );
    if ( !playMode.IsNULLOrEmpty() && !StringToPlayMode( playMode, parsed.playMode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the play mode \"" << playMode << "\" is not known" );
        return false;
    }
    parsed.volumeMin = ReadFloat( domRootNode, "volumeMin", parsed.volumeMin );
    parsed.volumeMax = ReadFloat( domRootNode, "volumeMax", parsed.volumeMax );
    parsed.pitchMin = ReadFloat( domRootNode, "pitchMin", parsed.pitchMin );
    parsed.pitchMax = ReadFloat( domRootNode, "pitchMax", parsed.pitchMax );
    parsed.delay = ReadFloat( domRootNode, "delay", parsed.delay );
    parsed.loopCount = ReadUInt32( domRootNode, "loopCount", parsed.loopCount );
    parsed.maxInstances = ReadUInt32( domRootNode, "maxInstances", parsed.maxInstances );
    parsed.stealOldest = ReadBool( domRootNode, "stealOldest", parsed.stealOldest );
    parsed.spatial = ReadBool( domRootNode, "spatial", parsed.spatial );
    parsed.priority = ReadInt32( domRootNode, "priority", parsed.priority );
    const CString category = ReadString( domRootNode, "category" );
    if ( !category.IsNULLOrEmpty() )
        parsed.category = category;

    const CORE::CDataNode* attenuationNode = domRootNode.FindChild( "attenuation" );
    if ( GUCEF_NULL != attenuationNode )
    {
        const CString model = ReadString( *attenuationNode, "model" );
        if ( !model.IsNULLOrEmpty() )
        {
            CAudioAttenuation::TDistanceModel distanceModel = parsed.attenuation.GetModel();
            if ( !CAudioAttenuation::StringToModel( model, distanceModel ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the attenuation model \"" << model << "\" is not known" );
                return false;
            }
            parsed.attenuation.SetModel( distanceModel );
        }
        parsed.attenuation.SetMinDistance( ReadFloat( *attenuationNode, "minDistance", parsed.attenuation.GetMinDistance() ) );
        parsed.attenuation.SetMaxDistance( ReadFloat( *attenuationNode, "maxDistance", parsed.attenuation.GetMaxDistance() ) );
        parsed.attenuation.SetRolloff( ReadFloat( *attenuationNode, "rolloff", parsed.attenuation.GetRolloff() ) );

        const CORE::CDataNode* curveNode = attenuationNode->FindChild( "curve" );
        if ( GUCEF_NULL != curveNode )
        {
            parsed.attenuation.ClearCurve();
            CORE::CDataNode::const_iterator i = curveNode->ConstBegin();
            while ( i != curveNode->ConstEnd() )
            {
                const CORE::CDataNode& point = *(*i);
                if ( !parsed.attenuation.AddCurvePoint( ReadFloat( point, "distance", 0.0f ), ReadFloat( point, "gainDb", 0.0f ) ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the attenuation curve has a point that is not valid or too many points" );
                    return false;
                }
                ++i;
            }
        }
    }

    const CORE::CDataNode* variationsNode = domRootNode.FindChild( "variations" );
    if ( GUCEF_NULL != variationsNode )
    {
        CORE::CDataNode::const_iterator i = variationsNode->ConstBegin();
        while ( i != variationsNode->ConstEnd() )
        {
            const CORE::CDataNode& node = *(*i);
            SAudioFxVariation variation;
            variation.clip = ReadString( node, "clip" );
            variation.weight = ReadFloat( node, "weight", variation.weight );
            variation.volume = ReadFloat( node, "volume", variation.volume );
            variation.pitch = ReadFloat( node, "pitch", variation.pitch );
            parsed.variations.push_back( variation );
            ++i;
        }
    }

    CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: Invalid " << problem );
        return false;
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAudioFxDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAudioFxDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CString&
CAudioFxDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName( "GUCEF::AUDIO::CAudioFxDefinition" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::PlayModeToString( TAudioFxPlayMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case AUDIOFXPLAYMODE_RANDOM:    return "random";
        case AUDIOFXPLAYMODE_SEQUENCE:  return "sequence";
        case AUDIOFXPLAYMODE_ALL:       return "all";
        default:                        return "random";
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToPlayMode( const CString& str, TAudioFxPlayMode& mode )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) AUDIOFXPLAYMODE_COUNT; ++i )
    {
        if ( str.Lowercase() == CString( PlayModeToString( (TAudioFxPlayMode) i ) ) )
        {
            mode = (TAudioFxPlayMode) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

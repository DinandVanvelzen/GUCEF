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

#include <math.h>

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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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
const UInt32 CAudioFxDefinition::MaxNodes;
const UInt32 CAudioFxDefinition::MaxDepth;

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
    return value.IsNULLOrEmpty() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

Int32
ReadInt32( const CORE::CDataNode& node, const char* name, Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

/** Sets the attribute when the value differs from its default */
bool
WriteFloat( CORE::CDataNode& node, const char* name, Float32 value, Float32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

bool
WriteBool( CORE::CDataNode& node, const char* name, bool value, bool defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

bool
WriteUInt32( CORE::CDataNode& node, const char* name, UInt32 value, UInt32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

bool
WriteString( CORE::CDataNode& node, const char* name, const CString& value )
{GUCEF_TRACE;

    return value.IsNULLOrEmpty() || node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

bool
WriteFloatArray( CORE::CDataNode& node, const char* name, const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.AddChild( CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( size_t i=0; i<values.size(); ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WriteIndexArray( CORE::CDataNode& node, const char* name, const GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.AddChild( CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( size_t i=0; i<values.size(); ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CString::Empty, GUCEF_DATATYPE_UINT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadFloatArray( const CORE::CDataNode& node, const char* name, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* arrayNode = node.FindChild( CString( name ) );
    if ( GUCEF_NULL == arrayNode )
        return;
    for ( CORE::CDataNode::const_iterator i = arrayNode->ConstBegin(); i != arrayNode->ConstEnd(); ++i )
        values.push_back( (*i)->GetValue().AsFloat32( 1.0f, true ) );
}

/*-------------------------------------------------------------------------*/

bool
ReadIndexArray( const CORE::CDataNode& node, const char* name, GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* arrayNode = node.FindChild( CString( name ) );
    if ( GUCEF_NULL == arrayNode )
        return true;
    for ( CORE::CDataNode::const_iterator i = arrayNode->ConstBegin(); i != arrayNode->ConstEnd(); ++i )
    {
        const Int64 value = (*i)->GetValue().AsInt64( -1, true );
        if ( value < 0 || value >= (Int64) CAudioFxDefinition::MaxNodes )
            return false;
        values.push_back( (UInt32) value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A curve as an object with the wrap modes and an array "keys" of {time, value, in, out, mode} */
bool
WriteCurve( CORE::CDataNode& node, const char* name, const TAudioFxCurve& curve )
{GUCEF_TRACE;

    if ( 0 == curve.GetKeyCount() )
        return true;
    CORE::CDataNode* curveNode = node.AddChild( CString( name ), GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == curveNode )
        return false;
    if ( !WriteUInt32( *curveNode, "preWrap", (UInt32) curve.GetPreWrapMode(), (UInt32) MATH::CURVEWRAP_CLAMP ) ||
         !WriteUInt32( *curveNode, "postWrap", (UInt32) curve.GetPostWrapMode(), (UInt32) MATH::CURVEWRAP_CLAMP ) )
        return false;
    CORE::CDataNode* keysNode = curveNode->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == keysNode )
        return false;
    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
    {
        const TAudioFxCurve::SKey key = curve.GetKey( k );
        CORE::CDataNode* keyNode = keysNode->AddChild( "key", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == keyNode )
            return false;
        if ( !keyNode->SetAttribute( "time", key.time ) || !keyNode->SetAttribute( "value", key.value ) ||
             !WriteFloat( *keyNode, "in", key.inTangent, 0.0f ) || !WriteFloat( *keyNode, "out", key.outTangent, 0.0f ) ||
             !keyNode->SetAttribute( "mode", (UInt32) key.mode ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadCurve( const CORE::CDataNode& node, const char* name, TAudioFxCurve& curve )
{GUCEF_TRACE;

    curve = TAudioFxCurve();
    const CORE::CDataNode* curveNode = node.FindChild( CString( name ) );
    if ( GUCEF_NULL == curveNode )
        return true;
    const UInt32 preWrap = ReadUInt32( *curveNode, "preWrap", (UInt32) MATH::CURVEWRAP_CLAMP );
    const UInt32 postWrap = ReadUInt32( *curveNode, "postWrap", (UInt32) MATH::CURVEWRAP_CLAMP );
    if ( preWrap > (UInt32) MATH::CURVEWRAP_OFFSET_LOOP || postWrap > (UInt32) MATH::CURVEWRAP_OFFSET_LOOP )
        return false;
    curve.SetPreWrapMode( (MATH::TCurveWrapMode) preWrap );
    curve.SetPostWrapMode( (MATH::TCurveWrapMode) postWrap );
    const CORE::CDataNode* keysNode = curveNode->FindChild( "keys" );
    if ( GUCEF_NULL == keysNode )
        return true;
    for ( CORE::CDataNode::const_iterator i = keysNode->ConstBegin(); i != keysNode->ConstEnd(); ++i )
    {
        const CORE::CDataNode& keyNode = *(*i);
        const UInt32 mode = ReadUInt32( keyNode, "mode", (UInt32) MATH::CURVETANGENT_FREE );
        if ( mode > (UInt32) MATH::CURVETANGENT_CLAMPED_AUTO )
            return false;
        const UInt32 index = curve.AddKey( ReadFloat( keyNode, "time", 0.0f ), ReadFloat( keyNode, "value", 0.0f ),
                                           ReadFloat( keyNode, "in", 0.0f ), ReadFloat( keyNode, "out", 0.0f ) );
        if ( TAudioFxCurve::INVALID_INDEX == index )
            return false;
        if ( (UInt32) MATH::CURVETANGENT_FREE != mode )
            curve.SetTangentMode( index, (MATH::TCurveTangentMode) mode );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CurvesEqual( const TAudioFxCurve& a, const TAudioFxCurve& b )
{GUCEF_TRACE;

    if ( a.GetKeyCount() != b.GetKeyCount() || a.GetPreWrapMode() != b.GetPreWrapMode() || a.GetPostWrapMode() != b.GetPostWrapMode() )
        return false;
    for ( UInt32 k=0; k<a.GetKeyCount(); ++k )
    {
        const TAudioFxCurve::SKey ka = a.GetKey( k );
        const TAudioFxCurve::SKey kb = b.GetKey( k );
        if ( ka.time != kb.time || ka.value != kb.value || ka.inTangent != kb.inTangent || ka.outTangent != kb.outTangent || ka.mode != kb.mode )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CheckFormat( const CORE::CDataNode& node, UInt32& version )
{GUCEF_TRACE;

    const CString actual = ReadString( node, "format" );
    version = ReadUInt32( node, "version", 0 );
    if ( actual == CString( CAudioFxDefinition::FormatName ) && version >= 1 && version <= CAudioFxDefinition::FormatVersion )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: Not a document of format \"" << CAudioFxDefinition::FormatName << "\" up to version "
                                            << CAudioFxDefinition::FormatVersion << ": format \"" << actual << "\" version " << version );
    return false;
}

/*-------------------------------------------------------------------------*/

CString
Where( const CAudioFxDefinition& definition )
{GUCEF_TRACE;

    return CString( "audio effect \"" ) + definition.id + "\"";
}

/*-------------------------------------------------------------------------*/

CString
NodeWhere( const CAudioFxDefinition& definition, size_t index )
{GUCEF_TRACE;

    return Where( definition ) + " node " + CORE::UInt32ToString( (UInt32) index );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** A range in min .. max with min <= max, finite */
bool
IsRange( Float32 minValue, Float32 maxValue )
{GUCEF_TRACE;

    return IsFiniteNumber( minValue ) && IsFiniteNumber( maxValue ) && minValue <= maxValue;
}

/*-------------------------------------------------------------------------*/

/** The lowest format version that holds the definition */
UInt32
RequiredVersion( const CAudioFxDefinition& definition )
{GUCEF_TRACE;

    if ( !definition.concurrencyGroups.empty() )
        return 4;
    for ( size_t i = 0; i < definition.nodes.size(); ++i )
        if ( AUDIOFXNODE_LIMITER == definition.nodes[ i ].kind )
            return 3;
    return 2;
}

/*-------------------------------------------------------------------------*/

/** The node can have at most one child */
bool
IsSingleChildKind( TAudioFxNodeKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case AUDIOFXNODE_MODULATOR:
        case AUDIOFXNODE_CONTINUOUS_MODULATOR:
        case AUDIOFXNODE_LOOPING:
        case AUDIOFXNODE_DELAY:
        case AUDIOFXNODE_ENVELOPER:
        case AUDIOFXNODE_OSCILLATOR:
        case AUDIOFXNODE_ATTENUATION:
        case AUDIOFXNODE_DOPPLER:
        case AUDIOFXNODE_LIMITER:
            return true;
        default:
            return false;
    }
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
//      SAudioFxParameter                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxParameter::SAudioFxParameter( void )
    : name()
    , type( AUDIOFXPARAMETER_FLOAT )
    , hasDefault( true )
    , defaultValue( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxConcurrencyGroup                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxConcurrencyGroup::SAudioFxConcurrencyGroup( void )
    : id()
    , maxInstances( 0 )
    , resolution( AUDIOFXRESOLUTION_STOP_OLDEST )
    , volumeScale( 1.0f )
    , retriggerTime( 0.0f )
    , perOwner( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
SAudioFxConcurrencyGroup::operator==( const SAudioFxConcurrencyGroup& other ) const
{GUCEF_TRACE;

    return id == other.id && maxInstances == other.maxInstances && resolution == other.resolution && volumeScale == other.volumeScale &&
           retriggerTime == other.retriggerTime && perOwner == other.perOwner;
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxConcurrencyGroup::operator!=( const SAudioFxConcurrencyGroup& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxConcurrencyGroup::IsValid( void ) const
{GUCEF_TRACE;

    return (UInt32) resolution < (UInt32) AUDIOFXRESOLUTION_COUNT && IsFiniteNumber( volumeScale ) && volumeScale >= 0.0f &&
           IsFiniteNumber( retriggerTime ) && retriggerTime >= 0.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxParamMap                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxParamMap::SAudioFxParamMap( void )
    : parameter()
    , defaultValue( 1.0f )
    , inputMin( 0.0f )
    , inputMax( 1.0f )
    , outputMin( 0.0f )
    , outputMax( 1.0f )
    , mode( AUDIOFXPARAMMAP_NORMAL )
    , semitones( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SAudioFxParamMap::Map( Float32 value ) const
{GUCEF_TRACE;

    const Float32 mapped = MapValue( value );
    return semitones ? powf( 2.0f, mapped / 12.0f ) : mapped;
}

/*-------------------------------------------------------------------------*/

Float32
SAudioFxParamMap::MapValue( Float32 value ) const
{GUCEF_TRACE;

    if ( AUDIOFXPARAMMAP_DIRECT == mode )
        return value;
    if ( AUDIOFXPARAMMAP_ABSOLUTE == mode && value < 0.0f )
        value = -value;
    const Float32 low = inputMin < inputMax ? inputMin : inputMax;
    const Float32 high = inputMin < inputMax ? inputMax : inputMin;
    if ( value < low )
        value = low;
    if ( value > high )
        value = high;
    if ( inputMax == inputMin )
        return outputMin;
    const Float32 t = ( value - inputMin ) / ( inputMax - inputMin );
    return outputMin + ( outputMax - outputMin ) * t;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxCrossFade                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxCrossFade::SAudioFxCrossFade( void )
    : fadeInStart( 0.0f )
    , fadeInEnd( 0.0f )
    , fadeOutStart( 0.0f )
    , fadeOutEnd( 0.0f )
    , volume( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SAudioFxCrossFade::Gain( Float32 value ) const
{GUCEF_TRACE;

    if ( value >= fadeInStart && value <= fadeInEnd )
    {
        const Float32 span = fadeInEnd - fadeInStart;
        return span > 0.0f ? volume * ( value - fadeInStart ) / span : volume;
    }
    if ( value > fadeInEnd && value < fadeOutStart )
        return volume;
    if ( value >= fadeOutStart && value <= fadeOutEnd )
    {
        const Float32 span = fadeOutEnd - fadeOutStart;
        return span > 0.0f ? volume * ( 1.0f - ( value - fadeOutStart ) / span ) : volume;
    }
    return 0.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxEnvelope                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxEnvelope::SAudioFxEnvelope( void )
    : volume()
    , pitch()
    , loop( false )
    , loopForever( false )
    , loopCount( 1 )
    , loopStart( 0.0f )
    , loopEnd( 0.0f )
    , durationAfterLoop( 0.0f )
    , volumeMin( 1.0f )
    , volumeMax( 1.0f )
    , pitchMin( 1.0f )
    , pitchMax( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SAudioFxEnvelope::CurveTime( Float32 seconds ) const
{GUCEF_TRACE;

    if ( !loop || seconds < loopEnd )
        return seconds;
    const Float32 loopLength = loopEnd - loopStart;
    if ( loopLength <= 0.0f )
        return seconds;
    const Float32 pastEnd = seconds - loopEnd;
    if ( loopForever || pastEnd < (Float32) loopCount * loopLength )
        return loopStart + (Float32) fmod( (Float64) pastEnd, (Float64) loopLength );
    const Float32 after = pastEnd - (Float32) loopCount * loopLength;
    return loopEnd + ( after < durationAfterLoop ? after : durationAfterLoop );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxOscillator                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxOscillator::SAudioFxOscillator( void )
    : modulateVolume( false )
    , modulatePitch( false )
    , amplitudeMin( 0.0f ), amplitudeMax( 0.0f )
    , centerMin( 1.0f ), centerMax( 1.0f )
    , frequencyMin( 0.0f ), frequencyMax( 0.0f )
    , offsetMin( 0.0f ), offsetMax( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxLimiter                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxLimiter::SAudioFxLimiter( void )
    : inputGainDb( 0.0f )
    , thresholdDb( 0.0f )
    , attackTime( 0.0f )
    , releaseTime( 0.1f )
    , lookAheadTime( 0.0f )
    , kneeWidthDb( 0.0f )
    , outputGainDb( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
SAudioFxLimiter::operator==( const SAudioFxLimiter& other ) const
{GUCEF_TRACE;

    return inputGainDb == other.inputGainDb && thresholdDb == other.thresholdDb && attackTime == other.attackTime &&
           releaseTime == other.releaseTime && lookAheadTime == other.lookAheadTime && kneeWidthDb == other.kneeWidthDb &&
           outputGainDb == other.outputGainDb;
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxLimiter::operator!=( const SAudioFxLimiter& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxAttenuation                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxAttenuation::SAudioFxAttenuation( void )
    : attenuate( true )
    , distance()
    , shape( AUDIOFXSHAPE_SPHERE )
    , extents( 0.0f, 0.0f, 0.0f )
    , coneOffset( 0.0f )
    , spatialize( true )
    , nonSpatializedRadius( 0.0f )
    , nonSpatializedRadiusEnd( 0.0f )
    , stereoSpread( 0.0f )
    , spreadRadius( 0.0f )
    , lowPass( false )
    , lowPassRadiusMin( 0.0f )
    , lowPassRadiusMax( 0.0f )
    , lowPassCutoffAtMin( 20000.0f )
    , lowPassCutoffAtMax( 20000.0f )
    , lowPassLogScale( false )
    , focus( false )
    , focusAzimuth( 30.0f )
    , nonFocusAzimuth( 60.0f )
    , focusDistanceScale( 1.0f )
    , nonFocusDistanceScale( 1.0f )
    , focusVolume( 1.0f )
    , nonFocusVolume( 1.0f )
    , focusPriorityScale( 1.0f )
    , nonFocusPriorityScale( 1.0f )
    , occlusion( false )
    , occlusionCutoff( 20000.0f )
    , occlusionVolume( 1.0f )
    , occlusionInterpolationTime( 0.1f )
    , reverbSend( false )
    , reverbWetMin( 0.3f )
    , reverbWetMax( 0.95f )
    , reverbDistanceMin( 0.0f )
    , reverbDistanceMax( 0.0f )
    , priorityAttenuation( false )
    , priorityMin( 1.0f )
    , priorityMax( 1.0f )
    , priorityDistanceMin( 0.0f )
    , priorityDistanceMax( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
SAudioFxAttenuation::operator==( const SAudioFxAttenuation& o ) const
{GUCEF_TRACE;

    return attenuate == o.attenuate && distance == o.distance && shape == o.shape && extents == o.extents && coneOffset == o.coneOffset &&
           spatialize == o.spatialize && nonSpatializedRadius == o.nonSpatializedRadius && nonSpatializedRadiusEnd == o.nonSpatializedRadiusEnd &&
           stereoSpread == o.stereoSpread && spreadRadius == o.spreadRadius &&
           lowPass == o.lowPass && lowPassRadiusMin == o.lowPassRadiusMin && lowPassRadiusMax == o.lowPassRadiusMax &&
           lowPassCutoffAtMin == o.lowPassCutoffAtMin && lowPassCutoffAtMax == o.lowPassCutoffAtMax && lowPassLogScale == o.lowPassLogScale &&
           focus == o.focus && focusAzimuth == o.focusAzimuth && nonFocusAzimuth == o.nonFocusAzimuth &&
           focusDistanceScale == o.focusDistanceScale && nonFocusDistanceScale == o.nonFocusDistanceScale &&
           focusVolume == o.focusVolume && nonFocusVolume == o.nonFocusVolume &&
           focusPriorityScale == o.focusPriorityScale && nonFocusPriorityScale == o.nonFocusPriorityScale &&
           occlusion == o.occlusion && occlusionCutoff == o.occlusionCutoff && occlusionVolume == o.occlusionVolume &&
           occlusionInterpolationTime == o.occlusionInterpolationTime &&
           reverbSend == o.reverbSend && reverbWetMin == o.reverbWetMin && reverbWetMax == o.reverbWetMax &&
           reverbDistanceMin == o.reverbDistanceMin && reverbDistanceMax == o.reverbDistanceMax &&
           priorityAttenuation == o.priorityAttenuation && priorityMin == o.priorityMin && priorityMax == o.priorityMax &&
           priorityDistanceMin == o.priorityDistanceMin && priorityDistanceMax == o.priorityDistanceMax;
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxAttenuation::operator!=( const SAudioFxAttenuation& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
SAudioFxAttenuation::ScaleDistances( Float32 factor )
{GUCEF_TRACE;

    distance.SetMinDistance( distance.GetMinDistance() * factor );
    distance.SetMaxDistance( distance.GetMaxDistance() * factor );
    switch ( shape )
    {
        case AUDIOFXSHAPE_BOX:      extents = TVector3( extents.x * factor, extents.y * factor, extents.z * factor ); break;
        case AUDIOFXSHAPE_CAPSULE:  extents = TVector3( extents.x * factor, extents.y * factor, extents.z ); break;
        case AUDIOFXSHAPE_CONE:     extents = TVector3( extents.x * factor, extents.y, extents.z ); break;    // y and z are angles
        default:                    break;
    }
    coneOffset *= factor;
    nonSpatializedRadius *= factor;
    nonSpatializedRadiusEnd *= factor;
    stereoSpread *= factor;
    spreadRadius *= factor;
    lowPassRadiusMin *= factor;
    lowPassRadiusMax *= factor;
    reverbDistanceMin *= factor;
    reverbDistanceMax *= factor;
    priorityDistanceMin *= factor;
    priorityDistanceMax *= factor;
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxAttenuation::Validate( CString& problem ) const
{GUCEF_TRACE;

    if ( distance.GetMinDistance() > distance.GetMaxDistance() )
    {
        problem = "the attenuation has its minimum distance above its maximum distance";
        return false;
    }
    if ( (UInt32) shape >= (UInt32) AUDIOFXSHAPE_COUNT )
    {
        problem = "the attenuation has an unknown shape";
        return false;
    }
    const Float32 numbers[] = { extents.x, extents.y, extents.z, coneOffset, nonSpatializedRadius, nonSpatializedRadiusEnd, stereoSpread, spreadRadius,
                                lowPassRadiusMin, lowPassRadiusMax, lowPassCutoffAtMin, lowPassCutoffAtMax, focusAzimuth, nonFocusAzimuth,
                                focusDistanceScale, nonFocusDistanceScale, focusVolume, nonFocusVolume, focusPriorityScale, nonFocusPriorityScale,
                                occlusionCutoff, occlusionVolume, occlusionInterpolationTime, reverbWetMin, reverbWetMax, reverbDistanceMin,
                                reverbDistanceMax, priorityMin, priorityMax, priorityDistanceMin, priorityDistanceMax };
    for ( size_t i=0; i<sizeof( numbers ) / sizeof( numbers[ 0 ] ); ++i )
    {
        if ( !IsFiniteNumber( numbers[ i ] ) || numbers[ i ] < 0.0f )
        {
            problem = "the attenuation has a setting that is negative or not a finite number";
            return false;
        }
    }
    if ( lowPassCutoffAtMin <= 0.0f || lowPassCutoffAtMax <= 0.0f || occlusionCutoff <= 0.0f )
    {
        problem = "the attenuation has a low pass cutoff that is not above 0";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxAttenuation::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const SAudioFxAttenuation d;
    if ( !node.SetAttribute( "model", CString( CAudioAttenuation::ModelToString( distance.GetModel() ) ) ) ||
         !node.SetAttribute( "minDistance", distance.GetMinDistance() )                                    ||
         !node.SetAttribute( "maxDistance", distance.GetMaxDistance() )                                    ||
         !node.SetAttribute( "rolloff", distance.GetRolloff() )                                            )
        return false;
    if ( distance.GetCurvePointCount() > 0 )
    {
        CORE::CDataNode* curveNode = node.AddChild( "curve", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == curveNode )
            return false;
        for ( UInt32 p=0; p<distance.GetCurvePointCount(); ++p )
        {
            CORE::CDataNode* point = curveNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == point )
                return false;
            if ( !point->SetAttribute( "distance", distance.GetCurvePointDistance( p ) ) ||
                 !point->SetAttribute( "gainDb", distance.GetCurvePointGainInDecibels( p ) ) )
                return false;
        }
    }
    if ( shape != d.shape && !node.SetAttribute( "shape", CString( CAudioFxDefinition::ShapeToString( shape ) ) ) )
        return false;
    return WriteBool( node, "attenuate", attenuate, d.attenuate ) &&
           WriteFloat( node, "extentX", extents.x, d.extents.x ) && WriteFloat( node, "extentY", extents.y, d.extents.y ) &&
           WriteFloat( node, "extentZ", extents.z, d.extents.z ) && WriteFloat( node, "coneOffset", coneOffset, d.coneOffset ) &&
           WriteBool( node, "spatialize", spatialize, d.spatialize ) &&
           WriteFloat( node, "nonSpatializedRadius", nonSpatializedRadius, d.nonSpatializedRadius ) &&
           WriteFloat( node, "nonSpatializedRadiusEnd", nonSpatializedRadiusEnd, d.nonSpatializedRadiusEnd ) &&
           WriteFloat( node, "stereoSpread", stereoSpread, d.stereoSpread ) && WriteFloat( node, "spreadRadius", spreadRadius, d.spreadRadius ) &&
           WriteBool( node, "lowPass", lowPass, d.lowPass ) &&
           WriteFloat( node, "lowPassRadiusMin", lowPassRadiusMin, d.lowPassRadiusMin ) && WriteFloat( node, "lowPassRadiusMax", lowPassRadiusMax, d.lowPassRadiusMax ) &&
           WriteFloat( node, "lowPassCutoffAtMin", lowPassCutoffAtMin, d.lowPassCutoffAtMin ) && WriteFloat( node, "lowPassCutoffAtMax", lowPassCutoffAtMax, d.lowPassCutoffAtMax ) &&
           WriteBool( node, "lowPassLogScale", lowPassLogScale, d.lowPassLogScale ) &&
           WriteBool( node, "focus", focus, d.focus ) &&
           WriteFloat( node, "focusAzimuth", focusAzimuth, d.focusAzimuth ) && WriteFloat( node, "nonFocusAzimuth", nonFocusAzimuth, d.nonFocusAzimuth ) &&
           WriteFloat( node, "focusDistanceScale", focusDistanceScale, d.focusDistanceScale ) &&
           WriteFloat( node, "nonFocusDistanceScale", nonFocusDistanceScale, d.nonFocusDistanceScale ) &&
           WriteFloat( node, "focusVolume", focusVolume, d.focusVolume ) && WriteFloat( node, "nonFocusVolume", nonFocusVolume, d.nonFocusVolume ) &&
           WriteFloat( node, "focusPriorityScale", focusPriorityScale, d.focusPriorityScale ) &&
           WriteFloat( node, "nonFocusPriorityScale", nonFocusPriorityScale, d.nonFocusPriorityScale ) &&
           WriteBool( node, "occlusion", occlusion, d.occlusion ) &&
           WriteFloat( node, "occlusionCutoff", occlusionCutoff, d.occlusionCutoff ) && WriteFloat( node, "occlusionVolume", occlusionVolume, d.occlusionVolume ) &&
           WriteFloat( node, "occlusionInterpolationTime", occlusionInterpolationTime, d.occlusionInterpolationTime ) &&
           WriteBool( node, "reverbSend", reverbSend, d.reverbSend ) &&
           WriteFloat( node, "reverbWetMin", reverbWetMin, d.reverbWetMin ) && WriteFloat( node, "reverbWetMax", reverbWetMax, d.reverbWetMax ) &&
           WriteFloat( node, "reverbDistanceMin", reverbDistanceMin, d.reverbDistanceMin ) && WriteFloat( node, "reverbDistanceMax", reverbDistanceMax, d.reverbDistanceMax ) &&
           WriteBool( node, "priorityAttenuation", priorityAttenuation, d.priorityAttenuation ) &&
           WriteFloat( node, "priorityMin", priorityMin, d.priorityMin ) && WriteFloat( node, "priorityMax", priorityMax, d.priorityMax ) &&
           WriteFloat( node, "priorityDistanceMin", priorityDistanceMin, d.priorityDistanceMin ) &&
           WriteFloat( node, "priorityDistanceMax", priorityDistanceMax, d.priorityDistanceMax );
}

/*-------------------------------------------------------------------------*/

bool
SAudioFxAttenuation::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    SAudioFxAttenuation parsed;
    const CString model = ReadString( node, "model" );
    if ( !model.IsNULLOrEmpty() )
    {
        CAudioAttenuation::TDistanceModel distanceModel = parsed.distance.GetModel();
        if ( !CAudioAttenuation::StringToModel( model, distanceModel ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: The attenuation model \"" << model << "\" is not known" );
            return false;
        }
        parsed.distance.SetModel( distanceModel );
    }
    parsed.distance.SetMinDistance( ReadFloat( node, "minDistance", parsed.distance.GetMinDistance() ) );
    parsed.distance.SetMaxDistance( ReadFloat( node, "maxDistance", parsed.distance.GetMaxDistance() ) );
    parsed.distance.SetRolloff( ReadFloat( node, "rolloff", parsed.distance.GetRolloff() ) );
    const CORE::CDataNode* curveNode = node.FindChild( "curve" );
    if ( GUCEF_NULL != curveNode )
    {
        parsed.distance.ClearCurve();
        for ( CORE::CDataNode::const_iterator i = curveNode->ConstBegin(); i != curveNode->ConstEnd(); ++i )
        {
            if ( !parsed.distance.AddCurvePoint( ReadFloat( *(*i), "distance", 0.0f ), ReadFloat( *(*i), "gainDb", 0.0f ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: The attenuation curve has a point that is not valid or too many points" );
                return false;
            }
        }
    }
    const CString shapeName = ReadString( node, "shape" );
    if ( !shapeName.IsNULLOrEmpty() && !CAudioFxDefinition::StringToShape( shapeName, parsed.shape ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: The attenuation shape \"" << shapeName << "\" is not known" );
        return false;
    }
    parsed.attenuate = ReadBool( node, "attenuate", parsed.attenuate );
    parsed.extents = TVector3( ReadFloat( node, "extentX", 0.0f ), ReadFloat( node, "extentY", 0.0f ), ReadFloat( node, "extentZ", 0.0f ) );
    parsed.coneOffset = ReadFloat( node, "coneOffset", parsed.coneOffset );
    parsed.spatialize = ReadBool( node, "spatialize", parsed.spatialize );
    parsed.nonSpatializedRadius = ReadFloat( node, "nonSpatializedRadius", parsed.nonSpatializedRadius );
    parsed.nonSpatializedRadiusEnd = ReadFloat( node, "nonSpatializedRadiusEnd", parsed.nonSpatializedRadiusEnd );
    parsed.stereoSpread = ReadFloat( node, "stereoSpread", parsed.stereoSpread );
    parsed.spreadRadius = ReadFloat( node, "spreadRadius", parsed.spreadRadius );
    parsed.lowPass = ReadBool( node, "lowPass", parsed.lowPass );
    parsed.lowPassRadiusMin = ReadFloat( node, "lowPassRadiusMin", parsed.lowPassRadiusMin );
    parsed.lowPassRadiusMax = ReadFloat( node, "lowPassRadiusMax", parsed.lowPassRadiusMax );
    parsed.lowPassCutoffAtMin = ReadFloat( node, "lowPassCutoffAtMin", parsed.lowPassCutoffAtMin );
    parsed.lowPassCutoffAtMax = ReadFloat( node, "lowPassCutoffAtMax", parsed.lowPassCutoffAtMax );
    parsed.lowPassLogScale = ReadBool( node, "lowPassLogScale", parsed.lowPassLogScale );
    parsed.focus = ReadBool( node, "focus", parsed.focus );
    parsed.focusAzimuth = ReadFloat( node, "focusAzimuth", parsed.focusAzimuth );
    parsed.nonFocusAzimuth = ReadFloat( node, "nonFocusAzimuth", parsed.nonFocusAzimuth );
    parsed.focusDistanceScale = ReadFloat( node, "focusDistanceScale", parsed.focusDistanceScale );
    parsed.nonFocusDistanceScale = ReadFloat( node, "nonFocusDistanceScale", parsed.nonFocusDistanceScale );
    parsed.focusVolume = ReadFloat( node, "focusVolume", parsed.focusVolume );
    parsed.nonFocusVolume = ReadFloat( node, "nonFocusVolume", parsed.nonFocusVolume );
    parsed.focusPriorityScale = ReadFloat( node, "focusPriorityScale", parsed.focusPriorityScale );
    parsed.nonFocusPriorityScale = ReadFloat( node, "nonFocusPriorityScale", parsed.nonFocusPriorityScale );
    parsed.occlusion = ReadBool( node, "occlusion", parsed.occlusion );
    parsed.occlusionCutoff = ReadFloat( node, "occlusionCutoff", parsed.occlusionCutoff );
    parsed.occlusionVolume = ReadFloat( node, "occlusionVolume", parsed.occlusionVolume );
    parsed.occlusionInterpolationTime = ReadFloat( node, "occlusionInterpolationTime", parsed.occlusionInterpolationTime );
    parsed.reverbSend = ReadBool( node, "reverbSend", parsed.reverbSend );
    parsed.reverbWetMin = ReadFloat( node, "reverbWetMin", parsed.reverbWetMin );
    parsed.reverbWetMax = ReadFloat( node, "reverbWetMax", parsed.reverbWetMax );
    parsed.reverbDistanceMin = ReadFloat( node, "reverbDistanceMin", parsed.reverbDistanceMin );
    parsed.reverbDistanceMax = ReadFloat( node, "reverbDistanceMax", parsed.reverbDistanceMax );
    parsed.priorityAttenuation = ReadBool( node, "priorityAttenuation", parsed.priorityAttenuation );
    parsed.priorityMin = ReadFloat( node, "priorityMin", parsed.priorityMin );
    parsed.priorityMax = ReadFloat( node, "priorityMax", parsed.priorityMax );
    parsed.priorityDistanceMin = ReadFloat( node, "priorityDistanceMin", parsed.priorityDistanceMin );
    parsed.priorityDistanceMax = ReadFloat( node, "priorityDistanceMax", parsed.priorityDistanceMax );
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAudioFxNode                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioFxNode::SAudioFxNode( void )
    : kind( AUDIOFXNODE_CLIP )
    , name()
    , children()
    , childWeights()
    , clip()
    , volume( 1.0f )
    , pitch( 1.0f )
    , loopCount( 1 )
    , channel( -1 )
    , withoutReplacement( false )
    , volumeMin( 1.0f ), volumeMax( 1.0f )
    , pitchMin( 1.0f ), pitchMax( 1.0f )
    , volumeParam()
    , pitchParam()
    , delayMin( 0.0f ), delayMax( 0.0f )
    , envelope()
    , oscillator()
    , parameter()
    , crossFades()
    , attenuation()
    , spatial( true )
    , dopplerFactor( 1.0f )
    , limiter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SAudioFxNode::ChildWeight( size_t index ) const
{GUCEF_TRACE;

    return index < childWeights.size() ? childWeights[ index ] : 1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxDefinition                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
SerializeParamMap( CORE::CDataNode& parent, const char* name, const SAudioFxParamMap& map )
{GUCEF_TRACE;

    if ( map.parameter.IsNULLOrEmpty() )
        return true;
    CORE::CDataNode* node = parent.AddChild( CString( name ), GUCEF_DATATYPE_OBJECT );
    const SAudioFxParamMap d;
    return GUCEF_NULL != node && node->SetAttribute( "parameter", map.parameter ) &&
           WriteFloat( *node, "default", map.defaultValue, d.defaultValue ) &&
           WriteFloat( *node, "inputMin", map.inputMin, d.inputMin ) && WriteFloat( *node, "inputMax", map.inputMax, d.inputMax ) &&
           WriteFloat( *node, "outputMin", map.outputMin, d.outputMin ) && WriteFloat( *node, "outputMax", map.outputMax, d.outputMax ) &&
           ( map.mode == d.mode || node->SetAttribute( "mode", CString( CAudioFxDefinition::ParamMapModeToString( map.mode ) ) ) ) &&
           WriteBool( *node, "semitones", map.semitones, d.semitones );
}

/*-------------------------------------------------------------------------*/

bool
DeserializeParamMap( const CORE::CDataNode& parent, const char* name, SAudioFxParamMap& map )
{GUCEF_TRACE;

    map = SAudioFxParamMap();
    const CORE::CDataNode* node = parent.FindChild( CString( name ) );
    if ( GUCEF_NULL == node )
        return true;
    map.parameter = ReadString( *node, "parameter" );
    map.defaultValue = ReadFloat( *node, "default", map.defaultValue );
    map.inputMin = ReadFloat( *node, "inputMin", map.inputMin );
    map.inputMax = ReadFloat( *node, "inputMax", map.inputMax );
    map.outputMin = ReadFloat( *node, "outputMin", map.outputMin );
    map.outputMax = ReadFloat( *node, "outputMax", map.outputMax );
    map.semitones = ReadBool( *node, "semitones", map.semitones );
    const CString mode = ReadString( *node, "mode" );
    return mode.IsNULLOrEmpty() || CAudioFxDefinition::StringToParamMapMode( mode, map.mode );
}

/*-------------------------------------------------------------------------*/

bool
SerializeNode( CORE::CDataNode& node, const SAudioFxNode& n )
{GUCEF_TRACE;

    const SAudioFxNode d;
    if ( !node.SetAttribute( "kind", CString( CAudioFxDefinition::NodeKindToString( n.kind ) ) ) || !WriteString( node, "name", n.name ) )
        return false;
    if ( !n.children.empty() && !WriteIndexArray( node, "children", n.children ) )
        return false;
    if ( !n.childWeights.empty() && !WriteFloatArray( node, "childWeights", n.childWeights ) )
        return false;

    switch ( n.kind )
    {
        case AUDIOFXNODE_CLIP:
            return node.SetAttribute( "clip", n.clip ) && WriteFloat( node, "volume", n.volume, d.volume ) &&
                   WriteFloat( node, "pitch", n.pitch, d.pitch ) && WriteUInt32( node, "loopCount", n.loopCount, d.loopCount ) &&
                   ( n.channel == d.channel || node.SetAttribute( "channel", n.channel ) );
        case AUDIOFXNODE_RANDOM:
            return WriteBool( node, "withoutReplacement", n.withoutReplacement, d.withoutReplacement );
        case AUDIOFXNODE_MODULATOR:
            return WriteFloat( node, "volumeMin", n.volumeMin, d.volumeMin ) && WriteFloat( node, "volumeMax", n.volumeMax, d.volumeMax ) &&
                   WriteFloat( node, "pitchMin", n.pitchMin, d.pitchMin ) && WriteFloat( node, "pitchMax", n.pitchMax, d.pitchMax );
        case AUDIOFXNODE_CONTINUOUS_MODULATOR:
            return SerializeParamMap( node, "volumeParam", n.volumeParam ) && SerializeParamMap( node, "pitchParam", n.pitchParam );
        case AUDIOFXNODE_LOOPING:
            return node.SetAttribute( "loopCount", n.loopCount );
        case AUDIOFXNODE_DELAY:
            return WriteFloat( node, "delayMin", n.delayMin, d.delayMin ) && WriteFloat( node, "delayMax", n.delayMax, d.delayMax );
        case AUDIOFXNODE_ENVELOPER:
        {
            const SAudioFxEnvelope& e = n.envelope;
            const SAudioFxEnvelope de;
            return WriteCurve( node, "volumeCurve", e.volume ) && WriteCurve( node, "pitchCurve", e.pitch ) &&
                   WriteBool( node, "loop", e.loop, de.loop ) && WriteBool( node, "loopForever", e.loopForever, de.loopForever ) &&
                   WriteUInt32( node, "loopCount", e.loopCount, de.loopCount ) &&
                   WriteFloat( node, "loopStart", e.loopStart, de.loopStart ) && WriteFloat( node, "loopEnd", e.loopEnd, de.loopEnd ) &&
                   WriteFloat( node, "durationAfterLoop", e.durationAfterLoop, de.durationAfterLoop ) &&
                   WriteFloat( node, "volumeMin", e.volumeMin, de.volumeMin ) && WriteFloat( node, "volumeMax", e.volumeMax, de.volumeMax ) &&
                   WriteFloat( node, "pitchMin", e.pitchMin, de.pitchMin ) && WriteFloat( node, "pitchMax", e.pitchMax, de.pitchMax );
        }
        case AUDIOFXNODE_OSCILLATOR:
        {
            const SAudioFxOscillator& o = n.oscillator;
            const SAudioFxOscillator od;
            return WriteBool( node, "modulateVolume", o.modulateVolume, od.modulateVolume ) && WriteBool( node, "modulatePitch", o.modulatePitch, od.modulatePitch ) &&
                   WriteFloat( node, "amplitudeMin", o.amplitudeMin, od.amplitudeMin ) && WriteFloat( node, "amplitudeMax", o.amplitudeMax, od.amplitudeMax ) &&
                   WriteFloat( node, "centerMin", o.centerMin, od.centerMin ) && WriteFloat( node, "centerMax", o.centerMax, od.centerMax ) &&
                   WriteFloat( node, "frequencyMin", o.frequencyMin, od.frequencyMin ) && WriteFloat( node, "frequencyMax", o.frequencyMax, od.frequencyMax ) &&
                   WriteFloat( node, "offsetMin", o.offsetMin, od.offsetMin ) && WriteFloat( node, "offsetMax", o.offsetMax, od.offsetMax );
        }
        case AUDIOFXNODE_BRANCH:
        case AUDIOFXNODE_SWITCH:
            return node.SetAttribute( "parameter", n.parameter );
        case AUDIOFXNODE_PARAM_CROSSFADE:
        case AUDIOFXNODE_DISTANCE_CROSSFADE:
        {
            if ( AUDIOFXNODE_PARAM_CROSSFADE == n.kind && !node.SetAttribute( "parameter", n.parameter ) )
                return false;
            CORE::CDataNode* fades = node.AddChild( "crossFades", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == fades )
                return false;
            for ( size_t f=0; f<n.crossFades.size(); ++f )
            {
                const SAudioFxCrossFade& c = n.crossFades[ f ];
                CORE::CDataNode* fade = fades->AddChild( "crossFade", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == fade || !fade->SetAttribute( "fadeInStart", c.fadeInStart ) || !fade->SetAttribute( "fadeInEnd", c.fadeInEnd ) ||
                     !fade->SetAttribute( "fadeOutStart", c.fadeOutStart ) || !fade->SetAttribute( "fadeOutEnd", c.fadeOutEnd ) ||
                     !WriteFloat( *fade, "volume", c.volume, 1.0f ) )
                    return false;
            }
            return true;
        }
        case AUDIOFXNODE_ATTENUATION:
        {
            CORE::CDataNode* attenuation = node.AddChild( "attenuation", GUCEF_DATATYPE_OBJECT );
            return GUCEF_NULL != attenuation && n.attenuation.Serialize( *attenuation ) && WriteBool( node, "spatial", n.spatial, d.spatial );
        }
        case AUDIOFXNODE_DOPPLER:
            return node.SetAttribute( "dopplerFactor", n.dopplerFactor );
        case AUDIOFXNODE_LIMITER:
        {
            const SAudioFxLimiter& l = n.limiter;
            const SAudioFxLimiter ld;
            return WriteFloat( node, "inputGainDb", l.inputGainDb, ld.inputGainDb ) &&
                   WriteFloat( node, "thresholdDb", l.thresholdDb, ld.thresholdDb ) &&
                   WriteFloat( node, "attackTime", l.attackTime, ld.attackTime )     &&
                   WriteFloat( node, "releaseTime", l.releaseTime, ld.releaseTime )  &&
                   WriteFloat( node, "lookAheadTime", l.lookAheadTime, ld.lookAheadTime ) &&
                   WriteFloat( node, "kneeWidthDb", l.kneeWidthDb, ld.kneeWidthDb )  &&
                   WriteFloat( node, "outputGainDb", l.outputGainDb, ld.outputGainDb );
        }
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
DeserializeNode( const CORE::CDataNode& node, SAudioFxNode& n )
{GUCEF_TRACE;

    n = SAudioFxNode();
    const CString kind = ReadString( node, "kind" );
    if ( !CAudioFxDefinition::StringToNodeKind( kind, n.kind ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: The node kind \"" << kind << "\" is not known" );
        return false;
    }
    n.name = ReadString( node, "name" );
    if ( !ReadIndexArray( node, "children", n.children ) )
        return false;
    ReadFloatArray( node, "childWeights", n.childWeights );

    switch ( n.kind )
    {
        case AUDIOFXNODE_CLIP:
            n.clip = ReadString( node, "clip" );
            n.volume = ReadFloat( node, "volume", n.volume );
            n.pitch = ReadFloat( node, "pitch", n.pitch );
            n.loopCount = ReadUInt32( node, "loopCount", n.loopCount );
            n.channel = ReadInt32( node, "channel", n.channel );
            if ( n.channel < -1 )
                n.channel = -1;
            return true;
        case AUDIOFXNODE_RANDOM:
            n.withoutReplacement = ReadBool( node, "withoutReplacement", n.withoutReplacement );
            return true;
        case AUDIOFXNODE_MODULATOR:
            n.volumeMin = ReadFloat( node, "volumeMin", n.volumeMin );
            n.volumeMax = ReadFloat( node, "volumeMax", n.volumeMax );
            n.pitchMin = ReadFloat( node, "pitchMin", n.pitchMin );
            n.pitchMax = ReadFloat( node, "pitchMax", n.pitchMax );
            return true;
        case AUDIOFXNODE_CONTINUOUS_MODULATOR:
            return DeserializeParamMap( node, "volumeParam", n.volumeParam ) && DeserializeParamMap( node, "pitchParam", n.pitchParam );
        case AUDIOFXNODE_LOOPING:
            n.loopCount = ReadUInt32( node, "loopCount", 0 );
            return true;
        case AUDIOFXNODE_DELAY:
            n.delayMin = ReadFloat( node, "delayMin", n.delayMin );
            n.delayMax = ReadFloat( node, "delayMax", n.delayMax );
            return true;
        case AUDIOFXNODE_ENVELOPER:
        {
            SAudioFxEnvelope& e = n.envelope;
            if ( !ReadCurve( node, "volumeCurve", e.volume ) || !ReadCurve( node, "pitchCurve", e.pitch ) )
                return false;
            e.loop = ReadBool( node, "loop", e.loop );
            e.loopForever = ReadBool( node, "loopForever", e.loopForever );
            e.loopCount = ReadUInt32( node, "loopCount", e.loopCount );
            e.loopStart = ReadFloat( node, "loopStart", e.loopStart );
            e.loopEnd = ReadFloat( node, "loopEnd", e.loopEnd );
            e.durationAfterLoop = ReadFloat( node, "durationAfterLoop", e.durationAfterLoop );
            e.volumeMin = ReadFloat( node, "volumeMin", e.volumeMin );
            e.volumeMax = ReadFloat( node, "volumeMax", e.volumeMax );
            e.pitchMin = ReadFloat( node, "pitchMin", e.pitchMin );
            e.pitchMax = ReadFloat( node, "pitchMax", e.pitchMax );
            return true;
        }
        case AUDIOFXNODE_OSCILLATOR:
        {
            SAudioFxOscillator& o = n.oscillator;
            o.modulateVolume = ReadBool( node, "modulateVolume", o.modulateVolume );
            o.modulatePitch = ReadBool( node, "modulatePitch", o.modulatePitch );
            o.amplitudeMin = ReadFloat( node, "amplitudeMin", o.amplitudeMin );
            o.amplitudeMax = ReadFloat( node, "amplitudeMax", o.amplitudeMax );
            o.centerMin = ReadFloat( node, "centerMin", o.centerMin );
            o.centerMax = ReadFloat( node, "centerMax", o.centerMax );
            o.frequencyMin = ReadFloat( node, "frequencyMin", o.frequencyMin );
            o.frequencyMax = ReadFloat( node, "frequencyMax", o.frequencyMax );
            o.offsetMin = ReadFloat( node, "offsetMin", o.offsetMin );
            o.offsetMax = ReadFloat( node, "offsetMax", o.offsetMax );
            return true;
        }
        case AUDIOFXNODE_BRANCH:
        case AUDIOFXNODE_SWITCH:
            n.parameter = ReadString( node, "parameter" );
            return true;
        case AUDIOFXNODE_PARAM_CROSSFADE:
        case AUDIOFXNODE_DISTANCE_CROSSFADE:
        {
            n.parameter = ReadString( node, "parameter" );
            const CORE::CDataNode* fades = node.FindChild( "crossFades" );
            if ( GUCEF_NULL != fades )
            {
                for ( CORE::CDataNode::const_iterator i = fades->ConstBegin(); i != fades->ConstEnd(); ++i )
                {
                    SAudioFxCrossFade c;
                    c.fadeInStart = ReadFloat( *(*i), "fadeInStart", c.fadeInStart );
                    c.fadeInEnd = ReadFloat( *(*i), "fadeInEnd", c.fadeInEnd );
                    c.fadeOutStart = ReadFloat( *(*i), "fadeOutStart", c.fadeOutStart );
                    c.fadeOutEnd = ReadFloat( *(*i), "fadeOutEnd", c.fadeOutEnd );
                    c.volume = ReadFloat( *(*i), "volume", c.volume );
                    n.crossFades.push_back( c );
                }
            }
            return true;
        }
        case AUDIOFXNODE_ATTENUATION:
        {
            n.spatial = ReadBool( node, "spatial", n.spatial );
            const CORE::CDataNode* attenuation = node.FindChild( "attenuation" );
            return GUCEF_NULL == attenuation || n.attenuation.Deserialize( *attenuation );
        }
        case AUDIOFXNODE_DOPPLER:
            n.dopplerFactor = ReadFloat( node, "dopplerFactor", n.dopplerFactor );
            return true;
        case AUDIOFXNODE_LIMITER:
            n.limiter.inputGainDb = ReadFloat( node, "inputGainDb", n.limiter.inputGainDb );
            n.limiter.thresholdDb = ReadFloat( node, "thresholdDb", n.limiter.thresholdDb );
            n.limiter.attackTime = ReadFloat( node, "attackTime", n.limiter.attackTime );
            n.limiter.releaseTime = ReadFloat( node, "releaseTime", n.limiter.releaseTime );
            n.limiter.lookAheadTime = ReadFloat( node, "lookAheadTime", n.limiter.lookAheadTime );
            n.limiter.kneeWidthDb = ReadFloat( node, "kneeWidthDb", n.limiter.kneeWidthDb );
            n.limiter.outputGainDb = ReadFloat( node, "outputGainDb", n.limiter.outputGainDb );
            return true;
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

/** Depth first over the graph from 'index': no index out of range, no cycle, not deeper than MaxDepth */
bool
CheckReachable( const CAudioFxDefinition& definition, UInt32 index, UInt32 depth, GUCEF::vector< UInt8 >& onPath, CString& problem )
{GUCEF_TRACE;

    if ( depth > CAudioFxDefinition::MaxDepth )
    {
        problem = Where( definition ) + ": the graph is deeper than " + CORE::UInt32ToString( CAudioFxDefinition::MaxDepth ) + " nodes";
        return false;
    }
    if ( 0 != onPath[ index ] )
    {
        problem = NodeWhere( definition, index ) + ": the node is its own ancestor";
        return false;
    }
    onPath[ index ] = 1;
    const SAudioFxNode& node = definition.nodes[ index ];
    for ( size_t c=0; c<node.children.size(); ++c )
    {
        if ( node.children[ c ] >= definition.nodes.size() )
        {
            problem = NodeWhere( definition, index ) + ": a child index past the end of the nodes";
            return false;
        }
        if ( !CheckReachable( definition, node.children[ c ], depth + 1, onPath, problem ) )
            return false;
    }
    onPath[ index ] = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ValidateNode( const CAudioFxDefinition& definition, size_t index, CString& problem )
{GUCEF_TRACE;

    const SAudioFxNode& n = definition.nodes[ index ];
    const CString where = NodeWhere( definition, index );
    if ( (UInt32) n.kind >= (UInt32) AUDIOFXNODE_COUNT )
    {
        problem = where + ": an unknown kind";
        return false;
    }
    if ( AUDIOFXNODE_CLIP == n.kind && ( n.clip.IsNULLOrEmpty() || !n.children.empty() ) )
    {
        problem = where + ": a clip node without a clip or with children";
        return false;
    }
    if ( IsSingleChildKind( n.kind ) && n.children.size() > 1 )
    {
        problem = where + ": a node of kind " + CAudioFxDefinition::NodeKindToString( n.kind ) + " with more than one child";
        return false;
    }
    if ( AUDIOFXNODE_BRANCH == n.kind && n.children.size() > 3 )
    {
        problem = where + ": a branch with more than three children";
        return false;
    }
    for ( size_t w=0; w<n.childWeights.size(); ++w )
    {
        if ( !IsFiniteNumber( n.childWeights[ w ] ) || n.childWeights[ w ] < 0.0f )
        {
            problem = where + ": a child weight that is negative or not a finite number";
            return false;
        }
    }
    if ( !IsFiniteNumber( n.volume ) || n.volume < 0.0f || !IsFiniteNumber( n.pitch ) || n.pitch <= 0.0f )
    {
        problem = where + ": a negative volume or a pitch that is not above 0";
        return false;
    }
    if ( !IsRange( n.volumeMin, n.volumeMax ) || n.volumeMin < 0.0f || !IsRange( n.pitchMin, n.pitchMax ) || n.pitchMin <= 0.0f )
    {
        problem = where + ": a volume or pitch range that is not valid";
        return false;
    }
    if ( !IsRange( n.delayMin, n.delayMax ) || n.delayMin < 0.0f )
    {
        problem = where + ": a delay range that is not valid";
        return false;
    }
    const SAudioFxEnvelope& e = n.envelope;
    if ( !IsRange( e.volumeMin, e.volumeMax ) || !IsRange( e.pitchMin, e.pitchMax ) || !IsFiniteNumber( e.loopStart ) || !IsFiniteNumber( e.loopEnd ) ||
         !IsFiniteNumber( e.durationAfterLoop ) || ( e.loop && e.loopEnd < e.loopStart ) )
    {
        problem = where + ": the envelope has a range or loop that is not valid";
        return false;
    }
    const SAudioFxOscillator& o = n.oscillator;
    if ( !IsRange( o.amplitudeMin, o.amplitudeMax ) || !IsRange( o.centerMin, o.centerMax ) || !IsRange( o.frequencyMin, o.frequencyMax ) || !IsRange( o.offsetMin, o.offsetMax ) )
    {
        problem = where + ": the oscillator has a range that is not valid";
        return false;
    }
    if ( ( AUDIOFXNODE_PARAM_CROSSFADE == n.kind || AUDIOFXNODE_DISTANCE_CROSSFADE == n.kind ) && n.crossFades.size() != n.children.size() )
    {
        problem = where + ": a crossfade needs one fade per child";
        return false;
    }
    if ( !IsFiniteNumber( n.dopplerFactor ) || n.dopplerFactor < 0.0f )
    {
        problem = where + ": a doppler factor that is negative or not a finite number";
        return false;
    }
    if ( AUDIOFXNODE_LIMITER == n.kind )
    {
        const SAudioFxLimiter& l = n.limiter;
        if ( !IsFiniteNumber( l.inputGainDb ) || !IsFiniteNumber( l.thresholdDb ) || !IsFiniteNumber( l.outputGainDb ) ||
             !IsFiniteNumber( l.attackTime ) || !IsFiniteNumber( l.releaseTime ) || !IsFiniteNumber( l.lookAheadTime ) ||
             !IsFiniteNumber( l.kneeWidthDb ) || l.attackTime < 0.0f || l.releaseTime < 0.0f || l.lookAheadTime < 0.0f ||
             l.kneeWidthDb < 0.0f )
        {
            problem = where + ": the limiter has a time or knee that is negative or not a finite number";
            return false;
        }
    }
    CString attenuationProblem;
    if ( AUDIOFXNODE_ATTENUATION == n.kind && !n.attenuation.Validate( attenuationProblem ) )
    {
        problem = where + ": " + attenuationProblem;
        return false;
    }

    // the parameters a node reads are declared
    const CString* parameters[ 3 ] = { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL };
    if ( AUDIOFXNODE_BRANCH == n.kind || AUDIOFXNODE_SWITCH == n.kind || AUDIOFXNODE_PARAM_CROSSFADE == n.kind )
        parameters[ 0 ] = &n.parameter;
    if ( AUDIOFXNODE_CONTINUOUS_MODULATOR == n.kind )
    {
        parameters[ 1 ] = &n.volumeParam.parameter;
        parameters[ 2 ] = &n.pitchParam.parameter;
    }
    for ( UInt32 p=0; p<3; ++p )
    {
        if ( GUCEF_NULL == parameters[ p ] )
            continue;
        if ( 0 == p && parameters[ p ]->IsNULLOrEmpty() )
        {
            problem = where + ": a node of kind " + CAudioFxDefinition::NodeKindToString( n.kind ) + " without a parameter";
            return false;
        }
        if ( !parameters[ p ]->IsNULLOrEmpty() && GUCEF_NULL == definition.FindParameter( *parameters[ p ] ) )
        {
            problem = where + ": the parameter \"" + *parameters[ p ] + "\" is not declared";
            return false;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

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
    , nodes()
    , parameters()
    , volume( 1.0f )
    , pitch( 1.0f )
    , maxInstances( 0 )
    , resolution( AUDIOFXRESOLUTION_STOP_OLDEST )
    , concurrencyGroup()
    , concurrencyVolumeScale( 1.0f )
    , retriggerTime( 0.0f )
    , concurrencyGroups()
    , spatial( false )
    , attenuation()
    , dopplerFactor( 1.0f )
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
    , nodes( src.nodes )
    , parameters( src.parameters )
    , volume( src.volume )
    , pitch( src.pitch )
    , maxInstances( src.maxInstances )
    , resolution( src.resolution )
    , concurrencyGroup( src.concurrencyGroup )
    , concurrencyVolumeScale( src.concurrencyVolumeScale )
    , retriggerTime( src.retriggerTime )
    , concurrencyGroups( src.concurrencyGroups )
    , spatial( src.spatial )
    , attenuation( src.attenuation )
    , dopplerFactor( src.dopplerFactor )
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
        nodes = src.nodes;
        parameters = src.parameters;
        volume = src.volume;
        pitch = src.pitch;
        maxInstances = src.maxInstances;
        resolution = src.resolution;
        concurrencyGroup = src.concurrencyGroup;
        concurrencyVolumeScale = src.concurrencyVolumeScale;
        retriggerTime = src.retriggerTime;
        concurrencyGroups = src.concurrencyGroups;
        spatial = src.spatial;
        attenuation = src.attenuation;
        dopplerFactor = src.dopplerFactor;
        priority = src.priority;
        category = src.category;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::GetConcurrencyGroups( TConcurrencyGroupVector& groups ) const
{GUCEF_TRACE;

    groups.clear();
    if ( !concurrencyGroups.empty() )
    {
        groups = concurrencyGroups;
        return;
    }
    SAudioFxConcurrencyGroup single;
    single.id = concurrencyGroup;
    single.maxInstances = maxInstances;
    single.resolution = resolution;
    single.volumeScale = concurrencyVolumeScale;
    single.retriggerTime = retriggerTime;
    groups.push_back( single );
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::SetConcurrencyGroups( const TConcurrencyGroupVector& groups )
{GUCEF_TRACE;

    concurrencyGroups = groups;
    const CAudioFxDefinition defaults;
    const SAudioFxConcurrencyGroup first = groups.empty() ? SAudioFxConcurrencyGroup() : groups[ 0 ];
    maxInstances = groups.empty() ? defaults.maxInstances : first.maxInstances;
    resolution = groups.empty() ? defaults.resolution : first.resolution;
    concurrencyGroup = first.id;
    concurrencyVolumeScale = groups.empty() ? defaults.concurrencyVolumeScale : first.volumeScale;
    retriggerTime = groups.empty() ? defaults.retriggerTime : first.retriggerTime;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::HasGraph( void ) const
{GUCEF_TRACE;

    return !nodes.empty();
}

/*-------------------------------------------------------------------------*/

const SAudioFxParameter*
CAudioFxDefinition::FindParameter( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parameters.size(); ++i )
        if ( parameters[ i ].name == name )
            return &parameters[ i ];
    return GUCEF_NULL;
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
    if ( !IsFiniteNumber( volume ) || volume < 0.0f || !IsFiniteNumber( pitch ) || pitch <= 0.0f )
    {
        problem = Where( *this ) + ": a negative volume or a pitch that is not above 0";
        return false;
    }
    if ( (UInt32) resolution >= (UInt32) AUDIOFXRESOLUTION_COUNT || !IsFiniteNumber( concurrencyVolumeScale ) || concurrencyVolumeScale < 0.0f ||
         !IsFiniteNumber( retriggerTime ) || retriggerTime < 0.0f || !IsFiniteNumber( dopplerFactor ) || dopplerFactor < 0.0f )
    {
        problem = Where( *this ) + ": the concurrency settings are not valid";
        return false;
    }
    for ( size_t g=0; g<concurrencyGroups.size(); ++g )
    {
        if ( !concurrencyGroups[ g ].IsValid() )
        {
            problem = Where( *this ) + ": the concurrency group " + CORE::UInt32ToString( (UInt32) g ) + " is not valid";
            return false;
        }
    }
    CString attenuationProblem;
    if ( !attenuation.Validate( attenuationProblem ) )
    {
        problem = Where( *this ) + ": " + attenuationProblem;
        return false;
    }
    for ( size_t p=0; p<parameters.size(); ++p )
    {
        if ( parameters[ p ].name.IsNULLOrEmpty() || (UInt32) parameters[ p ].type >= (UInt32) AUDIOFXPARAMETER_COUNT || !IsFiniteNumber( parameters[ p ].defaultValue ) )
        {
            problem = Where( *this ) + ": a parameter without a name, of an unknown type or with a default that is not a finite number";
            return false;
        }
        for ( size_t q=0; q<p; ++q )
        {
            if ( parameters[ q ].name == parameters[ p ].name )
            {
                problem = Where( *this ) + ": the parameter \"" + parameters[ p ].name + "\" is declared twice";
                return false;
            }
        }
    }

    if ( HasGraph() )
    {
        if ( !variations.empty() )
        {
            problem = Where( *this ) + ": both variations and nodes";
            return false;
        }
        if ( nodes.size() > MaxNodes )
        {
            problem = Where( *this ) + ": more than " + CORE::UInt32ToString( MaxNodes ) + " nodes";
            return false;
        }
        for ( size_t i=0; i<nodes.size(); ++i )
            if ( !ValidateNode( *this, i, problem ) )
                return false;
        GUCEF::vector< UInt8 > onPath( nodes.size(), 0 );
        return CheckReachable( *this, 0, 0, onPath, problem );
    }

    if ( (UInt32) playMode >= (UInt32) AUDIOFXPLAYMODE_COUNT )
    {
        problem = Where( *this ) + ": an unknown play mode";
        return false;
    }
    if ( variations.empty() )
    {
        problem = Where( *this ) + ": no variations and no nodes";
        return false;
    }
    if ( !IsRange( volumeMin, volumeMax ) || !IsRange( pitchMin, pitchMax ) || !IsFiniteNumber( delay ) )
    {
        problem = Where( *this ) + ": a volume, pitch or delay is not a finite number, or a range has its minimum above its maximum";
        return false;
    }
    if ( volumeMin < 0.0f )
    {
        problem = Where( *this ) + ": the volume range is negative";
        return false;
    }
    if ( pitchMin <= 0.0f )
    {
        problem = Where( *this ) + ": the pitch range is not positive";
        return false;
    }
    if ( delay < 0.0f )
    {
        problem = Where( *this ) + ": a negative delay";
        return false;
    }
    for ( size_t i=0; i<variations.size(); ++i )
    {
        const SAudioFxVariation& variation = variations[ i ];
        const CString where = Where( *this ) + " variation " + CORE::UInt32ToString( (UInt32) i );
        if ( variation.clip.IsNULLOrEmpty() )
        {
            problem = where + ": no clip";
            return false;
        }
        if ( !IsFiniteNumber( variation.weight ) || !IsFiniteNumber( variation.volume ) || !IsFiniteNumber( variation.pitch ) )
        {
            problem = where + ": a number is not finite";
            return false;
        }
        if ( variation.weight <= 0.0f )
        {
            problem = where + ": a weight that is not above 0";
            return false;
        }
        if ( variation.volume < 0.0f || variation.pitch <= 0.0f )
        {
            problem = where + ": a negative volume or a pitch that is not above 0";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::ToGraph( TNodeVector& graph ) const
{GUCEF_TRACE;

    graph.clear();
    if ( HasGraph() )
    {
        graph = nodes;
        return;
    }
    if ( variations.empty() )
        return;

    // delay -> modulator -> (looping ->) body -> clips; each link only when it does something
    graph.push_back( SAudioFxNode() );
    UInt32 last = 0;
    bool haveRoot = false;
    if ( delay > 0.0f )
    {
        graph[ last ].kind = AUDIOFXNODE_DELAY;
        graph[ last ].delayMin = delay;
        graph[ last ].delayMax = delay;
        haveRoot = true;
    }
    if ( volumeMin != 1.0f || volumeMax != 1.0f || pitchMin != 1.0f || pitchMax != 1.0f )
    {
        if ( haveRoot )
        {
            graph[ last ].children.push_back( (UInt32) graph.size() );
            last = (UInt32) graph.size();
            graph.push_back( SAudioFxNode() );
        }
        graph[ last ].kind = AUDIOFXNODE_MODULATOR;
        graph[ last ].volumeMin = volumeMin;
        graph[ last ].volumeMax = volumeMax;
        graph[ last ].pitchMin = pitchMin;
        graph[ last ].pitchMax = pitchMax;
        haveRoot = true;
    }
    const bool loopSequence = AUDIOFXPLAYMODE_SEQUENCE == playMode && 1 != loopCount;
    if ( loopSequence )
    {
        if ( haveRoot )
        {
            graph[ last ].children.push_back( (UInt32) graph.size() );
            last = (UInt32) graph.size();
            graph.push_back( SAudioFxNode() );
        }
        graph[ last ].kind = AUDIOFXNODE_LOOPING;
        graph[ last ].loopCount = loopCount;
        haveRoot = true;
    }
    if ( haveRoot )
    {
        graph[ last ].children.push_back( (UInt32) graph.size() );
        last = (UInt32) graph.size();
        graph.push_back( SAudioFxNode() );
    }
    const UInt32 body = last;
    graph[ body ].kind = AUDIOFXPLAYMODE_SEQUENCE == playMode ? AUDIOFXNODE_SEQUENCE : ( AUDIOFXPLAYMODE_ALL == playMode ? AUDIOFXNODE_MIXER : AUDIOFXNODE_RANDOM );
    for ( size_t i=0; i<variations.size(); ++i )
    {
        SAudioFxNode clipNode;
        clipNode.kind = AUDIOFXNODE_CLIP;
        clipNode.clip = variations[ i ].clip;
        clipNode.volume = variations[ i ].volume;
        clipNode.pitch = variations[ i ].pitch;
        clipNode.loopCount = loopSequence || AUDIOFXPLAYMODE_SEQUENCE == playMode ? 1 : loopCount;
        graph[ body ].children.push_back( (UInt32) graph.size() );
        if ( AUDIOFXNODE_RANDOM == graph[ body ].kind )
            graph[ body ].childWeights.push_back( variations[ i ].weight );
        graph.push_back( clipNode );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::GetClips( GUCEF::vector< CString >& clips ) const
{GUCEF_TRACE;

    clips.clear();
    GUCEF::set< CString > seen;
    for ( size_t i=0; i<variations.size(); ++i )
        if ( seen.insert( variations[ i ].clip ).second )
            clips.push_back( variations[ i ].clip );
    for ( size_t i=0; i<nodes.size(); ++i )
        if ( AUDIOFXNODE_CLIP == nodes[ i ].kind && seen.insert( nodes[ i ].clip ).second )
            clips.push_back( nodes[ i ].clip );
}

/*-------------------------------------------------------------------------*/

UInt32
CAudioFxDefinition::ReplaceClip( const CString& from, const CString& to )
{GUCEF_TRACE;

    UInt32 replaced = 0;
    for ( size_t i=0; i<variations.size(); ++i )
    {
        if ( variations[ i ].clip == from )
        {
            variations[ i ].clip = to;
            ++replaced;
        }
    }
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        if ( AUDIOFXNODE_CLIP == nodes[ i ].kind && nodes[ i ].clip == from )
        {
            nodes[ i ].clip = to;
            ++replaced;
        }
    }
    return replaced;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::ResolveClips( const CString& folder )
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
        return;
    for ( size_t i=0; i<variations.size(); ++i )
        if ( !variations[ i ].clip.IsNULLOrEmpty() && !CORE::IsAbsolutePath( variations[ i ].clip ) )
            variations[ i ].clip = CORE::CombinePath( folder, variations[ i ].clip );
    for ( size_t i=0; i<nodes.size(); ++i )
        if ( AUDIOFXNODE_CLIP == nodes[ i ].kind && !nodes[ i ].clip.IsNULLOrEmpty() && !CORE::IsAbsolutePath( nodes[ i ].clip ) )
            nodes[ i ].clip = CORE::CombinePath( folder, nodes[ i ].clip );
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
CAudioFxDefinition::PickVolumeAndPitch( UInt32 seed, Float32& volumeOut, Float32& pitchOut ) const
{GUCEF_TRACE;

    MATH::CPcg32 generator( seed, VolumePitchStream );
    const Float32 volumeUnit = NextUnit( generator );
    const Float32 pitchUnit = NextUnit( generator );
    volumeOut = volumeMin + ( volumeMax - volumeMin ) * volumeUnit;
    pitchOut = pitchMin + ( pitchMax - pitchMin ) * pitchUnit;
    if ( volumeOut > volumeMax )
        volumeOut = volumeMax;
    if ( pitchOut > pitchMax )
        pitchOut = pitchMax;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxDefinition::ScaleDistances( Float32 factor )
{GUCEF_TRACE;

    attenuation.ScaleDistances( factor );
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        SAudioFxNode& node = nodes[ i ];
        if ( AUDIOFXNODE_ATTENUATION == node.kind )
            node.attenuation.ScaleDistances( factor );
        if ( AUDIOFXNODE_DISTANCE_CROSSFADE == node.kind )
        {
            for ( size_t f=0; f<node.crossFades.size(); ++f )
            {
                node.crossFades[ f ].fadeInStart *= factor;
                node.crossFades[ f ].fadeInEnd *= factor;
                node.crossFades[ f ].fadeOutStart *= factor;
                node.crossFades[ f ].fadeOutEnd *= factor;
            }
        }
    }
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

    const CAudioFxDefinition d;
    if ( !domRootNode.SetAttribute( "format", CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", RequiredVersion( *this ) ) ||
         !domRootNode.SetAttribute( "id", id )                        )
        return false;

    if ( !HasGraph() )
    {
        if ( !domRootNode.SetAttribute( "playMode", CString( PlayModeToString( playMode ) ) ) ||
             !WriteFloat( domRootNode, "volumeMin", volumeMin, d.volumeMin ) || !WriteFloat( domRootNode, "volumeMax", volumeMax, d.volumeMax ) ||
             !WriteFloat( domRootNode, "pitchMin", pitchMin, d.pitchMin ) || !WriteFloat( domRootNode, "pitchMax", pitchMax, d.pitchMax ) ||
             !WriteFloat( domRootNode, "delay", delay, d.delay ) || !WriteUInt32( domRootNode, "loopCount", loopCount, d.loopCount ) )
            return false;
    }

    // the single members are the first group when there is a list
    TConcurrencyGroupVector effectiveGroups;
    GetConcurrencyGroups( effectiveGroups );
    const SAudioFxConcurrencyGroup& first = effectiveGroups[ 0 ];
    if ( !WriteFloat( domRootNode, "volume", volume, d.volume ) || !WriteFloat( domRootNode, "pitch", pitch, d.pitch ) ||
         !WriteUInt32( domRootNode, "maxInstances", first.maxInstances, d.maxInstances ) ||
         ( first.resolution != d.resolution && !domRootNode.SetAttribute( "resolution", CString( ResolutionToString( first.resolution ) ) ) ) ||
         !WriteString( domRootNode, "concurrencyGroup", first.id ) ||
         !WriteFloat( domRootNode, "concurrencyVolumeScale", first.volumeScale, d.concurrencyVolumeScale ) ||
         !WriteFloat( domRootNode, "retriggerTime", first.retriggerTime, d.retriggerTime ) ||
         !WriteBool( domRootNode, "spatial", spatial, d.spatial ) ||
         !WriteFloat( domRootNode, "dopplerFactor", dopplerFactor, d.dopplerFactor ) ||
         ( priority != d.priority && !domRootNode.SetAttribute( "priority", priority ) ) ||
         ( category != d.category && !domRootNode.SetAttribute( "category", category ) ) )
        return false;

    if ( !concurrencyGroups.empty() )
    {
        CORE::CDataNode* groupsNode = domRootNode.AddChild( "concurrencyGroups", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == groupsNode )
            return false;
        const SAudioFxConcurrencyGroup groupDefaults;
        for ( size_t g=0; g<concurrencyGroups.size(); ++g )
        {
            const SAudioFxConcurrencyGroup& group = concurrencyGroups[ g ];
            CORE::CDataNode* node = groupsNode->AddChild( "group", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node || !WriteString( *node, "id", group.id ) || !WriteUInt32( *node, "maxInstances", group.maxInstances, groupDefaults.maxInstances ) ||
                 ( group.resolution != groupDefaults.resolution && !node->SetAttribute( "resolution", CString( ResolutionToString( group.resolution ) ) ) ) ||
                 !WriteFloat( *node, "volumeScale", group.volumeScale, groupDefaults.volumeScale ) ||
                 !WriteFloat( *node, "retriggerTime", group.retriggerTime, groupDefaults.retriggerTime ) || !WriteBool( *node, "perOwner", group.perOwner, groupDefaults.perOwner ) )
                return false;
        }
    }

    if ( attenuation != d.attenuation )
    {
        CORE::CDataNode* node = domRootNode.AddChild( "attenuation", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !attenuation.Serialize( *node ) )
            return false;
    }

    if ( !parameters.empty() )
    {
        CORE::CDataNode* parametersNode = domRootNode.AddChild( "parameters", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == parametersNode )
            return false;
        for ( size_t p=0; p<parameters.size(); ++p )
        {
            const SAudioFxParameter& parameter = parameters[ p ];
            CORE::CDataNode* node = parametersNode->AddChild( "parameter", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node || !node->SetAttribute( "name", parameter.name ) ||
                 !node->SetAttribute( "type", CString( ParameterTypeToString( parameter.type ) ) ) ||
                 ( parameter.hasDefault && !node->SetAttribute( "default", parameter.defaultValue ) ) )
                return false;
        }
    }

    if ( HasGraph() )
    {
        CORE::CDataNode* nodesNode = domRootNode.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == nodesNode )
            return false;
        for ( size_t i=0; i<nodes.size(); ++i )
        {
            CORE::CDataNode* node = nodesNode->AddChild( "node", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node || !SerializeNode( *node, nodes[ i ] ) )
                return false;
        }
        return true;
    }

    CORE::CDataNode* variationsNode = domRootNode.AddChild( "variations", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == variationsNode )
        return false;
    const SAudioFxVariation variationDefaults;
    for ( size_t i=0; i<variations.size(); ++i )
    {
        const SAudioFxVariation& variation = variations[ i ];
        CORE::CDataNode* node = variationsNode->AddChild( "variation", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "clip", variation.clip ) ||
             !WriteFloat( *node, "weight", variation.weight, variationDefaults.weight ) ||
             !WriteFloat( *node, "volume", variation.volume, variationDefaults.volume ) ||
             !WriteFloat( *node, "pitch", variation.pitch, variationDefaults.pitch ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                 const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    UInt32 version = 0;
    if ( !CheckFormat( domRootNode, version ) )
        return false;

    CAudioFxDefinition parsed;
    parsed.id = ReadString( domRootNode, "id" );

    const CString mode = ReadString( domRootNode, "playMode" );
    if ( !mode.IsNULLOrEmpty() && !StringToPlayMode( mode, parsed.playMode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the play mode \"" << mode << "\" is not known" );
        return false;
    }
    parsed.volumeMin = ReadFloat( domRootNode, "volumeMin", parsed.volumeMin );
    parsed.volumeMax = ReadFloat( domRootNode, "volumeMax", parsed.volumeMax );
    parsed.pitchMin = ReadFloat( domRootNode, "pitchMin", parsed.pitchMin );
    parsed.pitchMax = ReadFloat( domRootNode, "pitchMax", parsed.pitchMax );
    parsed.delay = ReadFloat( domRootNode, "delay", parsed.delay );
    parsed.loopCount = ReadUInt32( domRootNode, "loopCount", parsed.loopCount );
    parsed.volume = ReadFloat( domRootNode, "volume", parsed.volume );
    parsed.pitch = ReadFloat( domRootNode, "pitch", parsed.pitch );
    parsed.maxInstances = ReadUInt32( domRootNode, "maxInstances", parsed.maxInstances );
    if ( version < 2 )
        parsed.resolution = ReadBool( domRootNode, "stealOldest", true ) ? AUDIOFXRESOLUTION_STOP_OLDEST : AUDIOFXRESOLUTION_PREVENT_NEW;
    const CString resolutionName = ReadString( domRootNode, "resolution" );
    if ( !resolutionName.IsNULLOrEmpty() && !StringToResolution( resolutionName, parsed.resolution ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the resolution \"" << resolutionName << "\" is not known" );
        return false;
    }
    parsed.concurrencyGroup = ReadString( domRootNode, "concurrencyGroup" );
    parsed.concurrencyVolumeScale = ReadFloat( domRootNode, "concurrencyVolumeScale", parsed.concurrencyVolumeScale );
    parsed.retriggerTime = ReadFloat( domRootNode, "retriggerTime", parsed.retriggerTime );
    const CORE::CDataNode* groupsNode = domRootNode.FindChild( "concurrencyGroups" );
    if ( GUCEF_NULL != groupsNode )
    {
        const SAudioFxConcurrencyGroup groupDefaults;
        TConcurrencyGroupVector groups;
        for ( CORE::CDataNode::const_iterator i = groupsNode->ConstBegin(); i != groupsNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode& node = *(*i);
            SAudioFxConcurrencyGroup group;
            group.id = ReadString( node, "id" );
            group.maxInstances = ReadUInt32( node, "maxInstances", group.maxInstances );
            const CString groupResolution = ReadString( node, "resolution" );
            if ( !groupResolution.IsNULLOrEmpty() && !StringToResolution( groupResolution, group.resolution ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the resolution \"" << groupResolution << "\" of a concurrency group is not known" );
                return false;
            }
            group.volumeScale = ReadFloat( node, "volumeScale", groupDefaults.volumeScale );
            group.retriggerTime = ReadFloat( node, "retriggerTime", groupDefaults.retriggerTime );
            group.perOwner = ReadBool( node, "perOwner", groupDefaults.perOwner );
            groups.push_back( group );
        }
        parsed.SetConcurrencyGroups( groups );
    }
    parsed.spatial = ReadBool( domRootNode, "spatial", parsed.spatial );
    parsed.dopplerFactor = ReadFloat( domRootNode, "dopplerFactor", parsed.dopplerFactor );
    parsed.priority = ReadInt32( domRootNode, "priority", parsed.priority );
    const CString category = ReadString( domRootNode, "category" );
    if ( !category.IsNULLOrEmpty() )
        parsed.category = category;

    const CORE::CDataNode* attenuationNode = domRootNode.FindChild( "attenuation" );
    if ( GUCEF_NULL != attenuationNode && !parsed.attenuation.Deserialize( *attenuationNode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the attenuation cannot be read" );
        return false;
    }

    const CORE::CDataNode* parametersNode = domRootNode.FindChild( "parameters" );
    if ( GUCEF_NULL != parametersNode )
    {
        for ( CORE::CDataNode::const_iterator i = parametersNode->ConstBegin(); i != parametersNode->ConstEnd(); ++i )
        {
            SAudioFxParameter parameter;
            parameter.name = ReadString( *(*i), "name" );
            const CString type = ReadString( *(*i), "type" );
            if ( !type.IsNULLOrEmpty() && !StringToParameterType( type, parameter.type ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": the parameter type \"" << type << "\" is not known" );
                return false;
            }
            const CORE::CVariant& defaultValue = (*i)->GetAttributeValueOrChildValueByName( CString( "default" ) );
            parameter.hasDefault = !defaultValue.IsNULLOrEmpty();
            parameter.defaultValue = parameter.hasDefault ? defaultValue.AsFloat32( 0.0f, true ) : 0.0f;
            parsed.parameters.push_back( parameter );
        }
    }

    const CORE::CDataNode* nodesNode = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodesNode )
    {
        for ( CORE::CDataNode::const_iterator i = nodesNode->ConstBegin(); i != nodesNode->ConstEnd(); ++i )
        {
            if ( parsed.nodes.size() >= MaxNodes )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": more than " << MaxNodes << " nodes" );
                return false;
            }
            SAudioFxNode node;
            if ( !DeserializeNode( *(*i), node ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxDefinition: audio effect \"" << parsed.id << "\": node " << parsed.nodes.size() << " cannot be read" );
                return false;
            }
            parsed.nodes.push_back( node );
        }
    }

    const CORE::CDataNode* variationsNode = domRootNode.FindChild( "variations" );
    if ( GUCEF_NULL != variationsNode )
    {
        for ( CORE::CDataNode::const_iterator i = variationsNode->ConstBegin(); i != variationsNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode& node = *(*i);
            SAudioFxVariation variation;
            variation.clip = ReadString( node, "clip" );
            variation.weight = ReadFloat( node, "weight", variation.weight );
            variation.volume = ReadFloat( node, "volume", variation.volume );
            variation.pitch = ReadFloat( node, "pitch", variation.pitch );
            parsed.variations.push_back( variation );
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

namespace {

/** The index of 'str' in 'names' without regard for case, -1 when it is not there */
Int32
IndexOfName( const CString& str, const char* const* names, UInt32 count )
{GUCEF_TRACE;

    const CString lower = str.Lowercase();
    for ( UInt32 i=0; i<count; ++i )
        if ( lower == CString( names[ i ] ).Lowercase() )
            return (Int32) i;
    return -1;
}

const char* const PlayModeNames[] = { "random", "sequence", "all" };
const char* const NodeKindNames[] = { "clip", "random", "mixer", "sequence", "modulator", "continuousModulator", "looping", "delay",
                                      "enveloper", "oscillator", "branch", "switch", "paramCrossFade", "distanceCrossFade",
                                      "attenuation", "doppler", "qualityLevel", "limiter" };
const char* const ParameterTypeNames[] = { "float", "int", "bool" };
const char* const ParamMapModeNames[] = { "normal", "absolute", "direct" };
const char* const ShapeNames[] = { "sphere", "capsule", "box", "cone" };
const char* const ResolutionNames[] = { "preventNew", "stopOldest", "stopFarthestThenPreventNew", "stopFarthestThenOldest",
                                        "stopLowestPriority", "stopQuietest", "stopLowestPriorityThenPreventNew" };

}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::PlayModeToString( TAudioFxPlayMode mode )
{GUCEF_TRACE;

    return (UInt32) mode < (UInt32) AUDIOFXPLAYMODE_COUNT ? PlayModeNames[ mode ] : PlayModeNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToPlayMode( const CString& str, TAudioFxPlayMode& mode )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, PlayModeNames, (UInt32) AUDIOFXPLAYMODE_COUNT );
    if ( index < 0 )
        return false;
    mode = (TAudioFxPlayMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::NodeKindToString( TAudioFxNodeKind kind )
{GUCEF_TRACE;

    return (UInt32) kind < (UInt32) AUDIOFXNODE_COUNT ? NodeKindNames[ kind ] : "unknown";
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToNodeKind( const CString& str, TAudioFxNodeKind& kind )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, NodeKindNames, (UInt32) AUDIOFXNODE_COUNT );
    if ( index < 0 )
        return false;
    kind = (TAudioFxNodeKind) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::ParameterTypeToString( TAudioFxParameterType type )
{GUCEF_TRACE;

    return (UInt32) type < (UInt32) AUDIOFXPARAMETER_COUNT ? ParameterTypeNames[ type ] : ParameterTypeNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToParameterType( const CString& str, TAudioFxParameterType& type )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, ParameterTypeNames, (UInt32) AUDIOFXPARAMETER_COUNT );
    if ( index < 0 )
        return false;
    type = (TAudioFxParameterType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::ParamMapModeToString( TAudioFxParamMapMode mode )
{GUCEF_TRACE;

    return (UInt32) mode < (UInt32) AUDIOFXPARAMMAP_COUNT ? ParamMapModeNames[ mode ] : ParamMapModeNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToParamMapMode( const CString& str, TAudioFxParamMapMode& mode )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, ParamMapModeNames, (UInt32) AUDIOFXPARAMMAP_COUNT );
    if ( index < 0 )
        return false;
    mode = (TAudioFxParamMapMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::ShapeToString( TAudioFxAttenuationShape shape )
{GUCEF_TRACE;

    return (UInt32) shape < (UInt32) AUDIOFXSHAPE_COUNT ? ShapeNames[ shape ] : ShapeNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToShape( const CString& str, TAudioFxAttenuationShape& shape )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, ShapeNames, (UInt32) AUDIOFXSHAPE_COUNT );
    if ( index < 0 )
        return false;
    shape = (TAudioFxAttenuationShape) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CAudioFxDefinition::ResolutionToString( TAudioFxResolution resolution )
{GUCEF_TRACE;

    return (UInt32) resolution < (UInt32) AUDIOFXRESOLUTION_COUNT ? ResolutionNames[ resolution ] : ResolutionNames[ 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::StringToResolution( const CString& str, TAudioFxResolution& resolution )
{GUCEF_TRACE;

    const Int32 index = IndexOfName( str, ResolutionNames, (UInt32) AUDIOFXRESOLUTION_COUNT );
    if ( index < 0 )
        return false;
    resolution = (TAudioFxResolution) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::WriteCurveNode( CORE::CDataNode& node, const char* name, const TAudioFxCurve& curve )
{GUCEF_TRACE;

    return WriteCurve( node, name, curve );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::ReadCurveNode( const CORE::CDataNode& node, const char* name, TAudioFxCurve& curve )
{GUCEF_TRACE;

    return ReadCurve( node, name, curve );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxDefinition::CurvesAreEqual( const TAudioFxCurve& a, const TAudioFxCurve& b )
{GUCEF_TRACE;

    return CurvesEqual( a, b );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL: Reads the movie scene of a LevelSequence export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#include "assetpluginUNREAL_CUnrealMovieSceneReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H ? */

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The index (0 based) of the export that an object property refers to, -1 when it refers to nothing or to another package */
static Int32
ExportOfReference( const CORE::CDataNode* reference, const CUnrealPackage& package )
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return -1;
    const Int32 index = reference->GetValue().AsInt32();
    if ( index <= 0 || (size_t) index > package.GetExports().size() )
        return -1;
    return index - 1;
}

/*-------------------------------------------------------------------------*/

/** The child of a struct with this name and static array index */
static const CORE::CDataNode*
FindIndexed( const CORE::CDataNode& parent, const CORE::CString& name, Int32 index )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* child = parent.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetName() == name && index == child->GetAttributeValue( "index" ).AsInt32( 0, true ) )
            return child;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The index of the first table entry that the text contains, the default when none */
static UInt8
ParseEnumerator( const CORE::CString& text, const char* const* table, UInt32 count, UInt8 defaultValue )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( text.HasSubstr( table[ i ] ) >= 0 )
            return (UInt8) i;
    return defaultValue;
}

/*-------------------------------------------------------------------------*/

/**
 *  Reads one bound of a frame number range: the type (Exclusive, Inclusive, Open) and the value in ticks. A bound without type and
 *  without value is open.
 */
static void
ReadBound( const CUnrealObjectProperties& props, const CORE::CString& base, Int64& value, bool& open )
{GUCEF_TRACE;

    const CORE::CString type = props.GetString( base + "/Type" );
    const bool hasValue = props.Has( base + "/Value" );
    open = type.HasSubstr( "Open" ) >= 0 || type == "2" || ( type.IsNULLOrEmpty() && !hasValue );
    value = hasValue ? (Int64) props.GetInt32( base + "/Value", 0 ) : 0;
}

/*-------------------------------------------------------------------------*/

/** The range of a section: the frame number range of the engine releases with ticks, else the start and end time in seconds of older ones */
static void
ReadSectionRange( const CUnrealObjectProperties& section, Float64 ticksPerSecond, CUnrealMovieScene::SSection& out )
{GUCEF_TRACE;

    if ( section.Has( "SectionRange" ) )
    {
        ReadBound( section, "SectionRange/Value/LowerBound", out.rangeStart, out.rangeStartOpen );
        ReadBound( section, "SectionRange/Value/UpperBound", out.rangeEnd, out.rangeEndOpen );
        return;
    }
    if ( section.Has( "StartTime" ) )
    {
        out.rangeStart = (Int64) floor( section.GetDouble( "StartTime", 0.0 ) * ticksPerSecond + 0.5 );
        out.rangeStartOpen = false;
    }
    if ( section.Has( "EndTime" ) )
    {
        out.rangeEnd = (Int64) floor( section.GetDouble( "EndTime", 0.0 ) * ticksPerSecond + 0.5 );
        out.rangeEndOpen = false;
    }
}

/*-------------------------------------------------------------------------*/

/** A channel of the RichCurve form: Keys with time in seconds and tangents per second, taken as a channel in ticks */
static bool
ChannelFromRichCurve( const CORE::CDataNode& node, Int32 tickNumerator, Int32 tickDenominator, CUnrealMovieSceneChannel& out )
{GUCEF_TRACE;

    static const char* const extrapolations[] = { "RCCE_Cycle", "RCCE_CycleWithOffset", "RCCE_Oscillate", "RCCE_Linear", "RCCE_Constant", "RCCE_None" };

    CUnrealMovieSceneChannel channel;
    channel.tickNumerator = tickNumerator;
    channel.tickDenominator = tickDenominator;
    const Float64 perSecond = (Float64) tickNumerator / (Float64) tickDenominator;

    const CORE::CDataNode* keys = node.FindChild( "Keys" );
    for ( const CORE::CDataNode* key = GUCEF_NULL != keys ? keys->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != key; key = key->GetNext() )
    {
        CUnrealMovieSceneChannel::SKey value;
        const Float64 seconds = key->GetAttributeValue( "time" ).AsFloat64( 0.0, true );
        value.value = key->GetAttributeValue( "value" ).AsFloat64( 0.0, true );
        value.arriveTangent = (Float32) ( key->GetAttributeValue( "arriveTangent" ).AsFloat64( 0.0, true ) / perSecond );
        value.leaveTangent = (Float32) ( key->GetAttributeValue( "leaveTangent" ).AsFloat64( 0.0, true ) / perSecond );
        value.interpMode = (UInt8) key->GetAttributeValue( "interpMode" ).AsInt32( 0, true );
        value.tangentMode = (UInt8) key->GetAttributeValue( "tangentMode" ).AsInt32( 0, true );
        value.weightMode = (UInt8) key->GetAttributeValue( "tangentWeightMode" ).AsInt32( 0, true );
        channel.times.push_back( (Int32) floor( seconds * perSecond + 0.5 ) );
        channel.values.push_back( value );
    }
    const CORE::CDataNode* part = node.FindChild( "DefaultValue" );
    if ( GUCEF_NULL != part )
    {
        channel.defaultValue = part->GetValue().AsFloat64();
        channel.hasDefaultValue = true;
    }
    part = node.FindChild( "PreInfinityExtrap" );
    if ( GUCEF_NULL != part )
        channel.preExtrapolation = ParseEnumerator( part->GetValue().AsString(), extrapolations, 6, 4 );
    part = node.FindChild( "PostInfinityExtrap" );
    if ( GUCEF_NULL != part )
        channel.postExtrapolation = ParseEnumerator( part->GetValue().AsString(), extrapolations, 6, 4 );
    out = channel;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A channel of any of the forms: the binary form or the tagged form of the channel struct, or the RichCurve form */
static bool
ReadChannel( const CORE::CDataNode& node, Int32 tickNumerator, Int32 tickDenominator, CUnrealMovieSceneChannel& out )
{GUCEF_TRACE;

    const bool channelForm = GUCEF_NULL != node.GetAttribute( CORE::CString( "tickNumerator" ) ) || GUCEF_NULL != node.FindChild( "Times" ) ||
                             GUCEF_NULL != node.FindChild( "Values" ) || GUCEF_NULL != node.FindChild( "bHasDefaultValue" );
    if ( !channelForm )
        return ChannelFromRichCurve( node, tickNumerator, tickDenominator, out );
    return CUnrealMovieSceneChannel::FromNode( node, out );
}

/*-------------------------------------------------------------------------*/

/** The channels of a transform section */
static void
ReadTransformChannels( const CORE::CDataNode& props, Int32 tickNumerator, Int32 tickDenominator, CUnrealMovieScene::SSection& out )
{GUCEF_TRACE;

    static const char* const groups[ 3 ] = { "Translation", "Rotation", "Scale" };
    for ( UInt32 g=0; g<3; ++g )
    {
        for ( UInt32 a=0; a<3; ++a )
        {
            const CORE::CDataNode* node = FindIndexed( props, groups[ g ], (Int32) a );
            if ( GUCEF_NULL == node )
                continue;
            CUnrealMovieSceneChannel channel;
            if ( ReadChannel( *node, tickNumerator, tickDenominator, channel ) && ( !channel.times.empty() || channel.hasDefaultValue ) )
                out.channels[ CORE::CString( groups[ g ] ) + "." + CORE::UInt32ToString( a ) ] = channel;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The name of the property a property track drives */
static CORE::CString
PropertyNameOfTrack( const CUnrealObjectProperties& track )
{GUCEF_TRACE;

    CORE::CString name = track.GetString( "PropertyName" );
    if ( name.IsNULLOrEmpty() )
        name = track.GetString( "PropertyBinding/PropertyName" );
    return name;
}

/*-------------------------------------------------------------------------*/

/** The name of the object an object property refers to: the text behind the last dot or colon of an import path, the name of the export for a reference into this package */
static CORE::CString
ObjectNameOfProperty( const CUnrealObjectProperties& props, const CORE::CString& path, const CUnrealPackage& package )
{GUCEF_TRACE;

    const CORE::CDataNode* node = props.Find( path );
    if ( GUCEF_NULL == node )
        return CORE::CString();
    const CORE::CString text = props.GetString( path );
    const Int32 asIndex = node->GetValue().AsInt32( 0, true );
    if ( asIndex > 0 && (size_t) asIndex <= package.GetExports().size() && CORE::UInt32ToString( (UInt32) asIndex ) == text )
        return package.GetExports()[ (size_t) asIndex - 1 ].objectName;
    Int32 cut = -1;
    for ( UInt32 i=0; i<text.Length(); ++i )
        if ( '.' == text[ i ] || ':' == text[ i ] )
            cut = (Int32) i;
    return cut >= 0 ? text.SubstrFromRange( (UInt32) cut + 1, text.Length() ) : text;
}

/*-------------------------------------------------------------------------*/

/** The path text of an object property that refers to another package, empty for a reference into this package or an absent property */
static CORE::CString
ObjectPathOfProperty( const CUnrealObjectProperties& props, const CORE::CString& path )
{GUCEF_TRACE;

    if ( !props.Has( path ) )
        return CORE::CString();
    const CORE::CString text = props.GetString( path );
    return text == "None" ? CORE::CString() : text;
}

/*-------------------------------------------------------------------------*/

/** The ticks of a frame number property or of a time in seconds: the frame number when the property exists, else the seconds converted */
static Int64
ReadOffset( const CUnrealObjectProperties& props, const CORE::CString& frameProperty, const CORE::CString& secondsProperty, Float64 ticksPerSecond )
{GUCEF_TRACE;

    if ( props.Has( frameProperty ) )
        return (Int64) props.GetInt32( frameProperty, 0 );
    if ( props.Has( secondsProperty ) )
        return (Int64) floor( props.GetDouble( secondsProperty, 0.0 ) * ticksPerSecond + 0.5 );
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The keys of a bool channel (tagged form: Times, Values, DefaultValue) */
static void
ReadBoolChannel( const CUnrealObjectProperties& props, const CORE::CString& base, CUnrealMovieScene::SSection& out )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > times, values;
    props.GetInt32List( base + "/Times", times );
    props.GetInt32List( base + "/Values", values );
    for ( size_t k=0; k<times.size() && k<values.size(); ++k )
    {
        out.boolTimes.push_back( (Int64) times[ k ] );
        out.boolValues.push_back( 0 != values[ k ] ? 1 : 0 );
    }
    // a channel stores DefaultValue only when it is true; bHasDefaultValue says that the default holds
    if ( props.Has( base + "/DefaultValue" ) || props.GetBool( base + "/bHasDefaultValue", false ) )
    {
        out.boolDefault = props.GetBool( base + "/DefaultValue", false );
        out.hasBoolDefault = true;
    }
    out.boolExternallyInverted = props.GetBool( "bIsExternallyInverted", false );
}

/*-------------------------------------------------------------------------*/

/** Reads one section into the track by the class of the section */
static bool
ReadSection( CUnrealExportPropertyCache& cache, CUnrealPackage& package, Int32 sectionExport, const CORE::CString& propertyName, Int32 tickNumerator, Int32 tickDenominator, CUnrealMovieScene::SSection& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CORE::CDataNode* node = cache.Get( package, sectionExport );
    if ( GUCEF_NULL == node )
        return false;
    const CUnrealObjectProperties props( *node );
    const CORE::CString className = package.GetClassName( package.GetExports()[ (size_t) sectionExport ] );
    if ( props.Has( "bIsActive" ) && !props.GetBool( "bIsActive", true ) )
    {
        notes.push_back( "A section of class " + className + " is not active and is left out" );
        return false;
    }
    ReadSectionRange( props, (Float64) tickNumerator / (Float64) tickDenominator, out );

    if ( className.HasSubstr( "3DTransformSection" ) >= 0 )
        ReadTransformChannels( *node, tickNumerator, tickDenominator, out );
    else
    if ( className.HasSubstr( "FloatSection" ) >= 0 || className.HasSubstr( "DoubleSection" ) >= 0 || className.HasSubstr( "FadeSection" ) >= 0 )
    {
        if ( className.HasSubstr( "FadeSection" ) >= 0 )
        {
            out.hasFadeColour = props.Has( "FadeColor" );
            if ( out.hasFadeColour )
            {
                out.fadeColour[ 0 ] = props.GetComponent( "FadeColor", "r", 0.0 );
                out.fadeColour[ 1 ] = props.GetComponent( "FadeColor", "g", 0.0 );
                out.fadeColour[ 2 ] = props.GetComponent( "FadeColor", "b", 0.0 );
                out.fadeColour[ 3 ] = props.GetComponent( "FadeColor", "a", 1.0 );
            }
            out.fadeAudio = props.GetBool( "bFadeAudio", false );
        }
        const CORE::CDataNode* curve = props.Find( "FloatCurve" );
        if ( GUCEF_NULL == curve )
            curve = props.Find( "DoubleCurve" );
        CUnrealMovieSceneChannel channel;
        if ( GUCEF_NULL != curve && ReadChannel( *curve, tickNumerator, tickDenominator, channel ) )
            out.channels[ propertyName.IsNULLOrEmpty() ? CORE::CString( "Value" ) : propertyName ] = channel;
    }
    else
    if ( className.HasSubstr( "CameraCutSection" ) >= 0 )
    {
        out.cameraBindingGuid = props.GetString( "CameraBindingID/Guid" );
        if ( out.cameraBindingGuid.IsNULLOrEmpty() )
            out.cameraBindingGuid = props.GetString( "CameraGuid" );
    }
    else
    if ( className.HasSubstr( "AudioSection" ) >= 0 )
    {
        out.assetPath = props.GetString( "Sound" );
        const Float64 perSecond = (Float64) tickNumerator / (Float64) tickDenominator;
        out.startOffset = ReadOffset( props, "StartFrameOffset", "StartOffset", perSecond );
        static const char* const audioChannels[ 2 ] = { "SoundVolume", "PitchMultiplier" };
        for ( UInt32 c=0; c<2; ++c )
        {
            const CORE::CDataNode* channelNode = props.Find( audioChannels[ c ] );
            CUnrealMovieSceneChannel channel;
            if ( GUCEF_NULL != channelNode && ReadChannel( *channelNode, tickNumerator, tickDenominator, channel ) && ( !channel.times.empty() || channel.hasDefaultValue ) )
                out.channels[ audioChannels[ c ] ] = channel;
        }
    }
    else
    if ( className.HasSubstr( "SkeletalAnimationSection" ) >= 0 )
    {
        out.assetPath = props.GetString( "Params/Animation" );
        const Float64 perSecond = (Float64) tickNumerator / (Float64) tickDenominator;
        out.startOffset = ReadOffset( props, "Params/StartFrameOffset", "Params/StartOffset", perSecond );
        out.playRate = props.GetDouble( "Params/PlayRate", 1.0 );
        out.reverse = props.GetBool( "Params/bReverse", false );
    }
    else
    if ( className.HasSubstr( "BoolSection" ) >= 0 || className.HasSubstr( "SpawnSection" ) >= 0 || className.HasSubstr( "VisibilitySection" ) >= 0 )
    {
        ReadBoolChannel( props, props.Has( "BoolCurve" ) ? "BoolCurve" : "Curve", out );
        // a spawn section that stores no channel has the channel of the class default: spawned
        if ( className.HasSubstr( "SpawnSection" ) >= 0 && !props.Has( "BoolCurve" ) && !props.Has( "Curve" ) )
        {
            out.boolDefault = true;
            out.hasBoolDefault = true;
        }
    }
    else
    if ( className.HasSubstr( "SubSection" ) >= 0 || className.HasSubstr( "CinematicShotSection" ) >= 0 )
    {
        out.assetPath = ObjectPathOfProperty( props, "SubSequence" );
        const Float64 perSecond = (Float64) tickNumerator / (Float64) tickDenominator;
        out.startOffset = ReadOffset( props, "Parameters/StartFrameOffset", "Parameters/StartOffset", perSecond );
        if ( 0 == out.startOffset )
            out.startOffset = ReadOffset( props, "StartFrameOffset", "StartOffset", perSecond );
        out.playRate = props.Has( "Parameters/TimeScale" ) ? props.GetDouble( "Parameters/TimeScale", 1.0 ) : props.GetDouble( "TimeScale", 1.0 );
    }
    else
    if ( className.HasSubstr( "EventTriggerSection" ) >= 0 )
    {
        GUCEF::vector< Int32 > times;
        props.GetInt32List( "EventChannel/KeyTimes", times );
        const UInt32 values = props.GetCount( "EventChannel/KeyValues" );
        for ( size_t k=0; k<times.size(); ++k )
        {
            CUnrealMovieScene::SSection::SEventKey key;
            key.tick = (Int64) times[ k ];
            const CORE::CString base = "EventChannel/KeyValues/" + CORE::UInt32ToString( (UInt32) k );
            if ( k < values )
            {
                key.name = ObjectNameOfProperty( props, base + "/Ptrs/Function", package );
                if ( key.name.IsNULLOrEmpty() )
                    key.name = props.GetString( base + "/FunctionName" );
            }
            out.eventKeys.push_back( key );
        }
    }
    else
    if ( className.HasSubstr( "EventRepeaterSection" ) >= 0 )
    {
        out.eventRepeater = true;
        out.eventName = ObjectNameOfProperty( props, "Event/Ptrs/Function", package );
        if ( out.eventName.IsNULLOrEmpty() )
            out.eventName = props.GetString( "Event/FunctionName" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads a track with its sections */
static bool
ReadTrack( CUnrealExportPropertyCache& cache, CUnrealPackage& package, Int32 trackExport, Int32 tickNumerator, Int32 tickDenominator, CUnrealMovieScene::STrack& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CORE::CDataNode* node = cache.Get( package, trackExport );
    if ( GUCEF_NULL == node )
        return false;
    const CUnrealObjectProperties track( *node );
    out.className = package.GetClassName( package.GetExports()[ (size_t) trackExport ] );
    out.propertyName = PropertyNameOfTrack( track );
    out.fireEventsForwards = track.GetBool( "bFireEventsWhenForwards", true );
    out.fireEventsBackwards = track.GetBool( "bFireEventsWhenBackwards", false );
    // the sections are in the array Sections; the audio track keeps them in AudioSections and the skeletal animation track in AnimationSections
    for ( const CORE::CDataNode* property = node->GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
    {
        if ( !property->GetName().EndsWith( "Sections" ) )
            continue;
        const CORE::CString listName = property->GetName();
        const UInt32 count = track.GetCount( listName );
        for ( UInt32 s=0; s<count; ++s )
        {
            const Int32 sectionExport = ExportOfReference( track.Find( listName + "/" + CORE::UInt32ToString( s ) ), package );
            if ( sectionExport < 0 )
                continue;
            CUnrealMovieScene::SSection section;
            if ( ReadSection( cache, package, sectionExport, out.propertyName, tickNumerator, tickDenominator, section, notes ) )
                out.sections.push_back( section );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The camera cuts of a camera cut track */
static void
ReadCameraCuts( const CUnrealMovieScene::STrack& track, Int64 playbackStart, CUnrealMovieScene& out )
{GUCEF_TRACE;

    for ( size_t s=0; s<track.sections.size(); ++s )
    {
        const CUnrealMovieScene::SSection& section = track.sections[ s ];
        CUnrealMovieScene::SCameraCut cut;
        cut.tick = section.rangeStartOpen ? playbackStart : section.rangeStart;
        cut.bindingGuid = section.cameraBindingGuid;
        out.cameraCuts.push_back( cut );
    }
}

/*-------------------------------------------------------------------------*/

/** The position of the binding with this guid, -1 when there is none */
static Int32
FindBinding( const CUnrealMovieScene& scene, const CORE::CString& guid )
{GUCEF_TRACE;

    for ( size_t b=0; b<scene.bindings.size(); ++b )
        if ( scene.bindings[ b ].guid == guid )
            return (Int32) b;
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMovieSceneReader::CUnrealMovieSceneReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneReader::Read( CUnrealPackage& package, UInt32 levelSequenceExport, CUnrealMovieScene& out )
{GUCEF_TRACE;

    out = CUnrealMovieScene();
    m_notes.clear();
    m_error = CORE::CString();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( levelSequenceExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( levelSequenceExport ) + " of the level sequence does not exist";
        return false;
    }
    out.name = exports[ levelSequenceExport ].objectName;

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* sequenceNode = cache.Get( package, (Int32) levelSequenceExport );
    if ( GUCEF_NULL == sequenceNode )
    {
        m_error = "The properties of the level sequence cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties sequence( *sequenceNode );

    const Int32 sceneExport = ExportOfReference( sequence.Find( "MovieScene" ), package );
    const CORE::CDataNode* sceneNode = sceneExport >= 0 ? cache.Get( package, sceneExport ) : GUCEF_NULL;
    if ( GUCEF_NULL == sceneNode )
    {
        m_error = "The level sequence refers to no movie scene of this package";
        return false;
    }
    const CUnrealObjectProperties scene( *sceneNode );

    // the time base
    Int32 numerator = scene.GetInt32( "TickResolution/Numerator", 0 );
    Int32 denominator = scene.GetInt32( "TickResolution/Denominator", 1 );
    if ( numerator <= 0 || denominator <= 0 )
    {
        numerator = 24000;
        denominator = 1;
        m_notes.push_back( "The movie scene states no tick resolution, 24000 ticks per second are assumed" );
    }
    out.tickNumerator = numerator;
    out.tickDenominator = denominator;
    numerator = scene.GetInt32( "DisplayRate/Numerator", 0 );
    denominator = scene.GetInt32( "DisplayRate/Denominator", 1 );
    if ( numerator <= 0 || denominator <= 0 )
    {
        numerator = 30;
        denominator = 1;
        m_notes.push_back( "The movie scene states no display rate, 30 frames per second are assumed" );
    }
    out.displayNumerator = numerator;
    out.displayDenominator = denominator;
    bool startOpen = true, endOpen = true;
    ReadBound( scene, "PlaybackRange/Value/LowerBound", out.playbackStart, startOpen );
    ReadBound( scene, "PlaybackRange/Value/UpperBound", out.playbackEnd, endOpen );
    if ( startOpen || endOpen )
        m_notes.push_back( "The playback range of the movie scene is open on at least one side" );
    if ( out.playbackEnd < out.playbackStart )
        out.playbackEnd = out.playbackStart;

    // the bindings
    const UInt32 spawnables = scene.GetCount( "Spawnables" );
    for ( UInt32 i=0; i<spawnables; ++i )
    {
        const CORE::CString base = "Spawnables/" + CORE::UInt32ToString( i );
        CUnrealMovieScene::SBinding binding;
        binding.guid = scene.GetString( base + "/Guid" );
        binding.name = scene.GetString( base + "/Name" );
        binding.kind = CUnrealMovieScene::BINDING_SPAWNABLE;
        binding.templateExport = ExportOfReference( scene.Find( base + "/ObjectTemplate" ), package );
        out.bindings.push_back( binding );
    }
    const UInt32 possessables = scene.GetCount( "Possessables" );
    for ( UInt32 i=0; i<possessables; ++i )
    {
        const CORE::CString base = "Possessables/" + CORE::UInt32ToString( i );
        CUnrealMovieScene::SBinding binding;
        binding.guid = scene.GetString( base + "/Guid" );
        binding.name = scene.GetString( base + "/Name" );
        binding.kind = CUnrealMovieScene::BINDING_POSSESSABLE;
        binding.parentGuid = scene.GetString( base + "/ParentGuid" );
        if ( binding.parentGuid == "00000000000000000000000000000000" || binding.parentGuid == "00000000-0000-0000-0000-000000000000" )
            binding.parentGuid = CORE::CString();
        out.bindings.push_back( binding );
    }

    // the objects that possessables are bound to
    const UInt32 references = sequence.GetCount( "BindingReferences/BindingIdToReferences" );
    for ( UInt32 i=0; i<references; ++i )
    {
        const CORE::CString base = "BindingReferences/BindingIdToReferences/" + CORE::UInt32ToString( i );
        const Int32 index = FindBinding( out, sequence.GetString( base + "/key" ) );
        if ( index < 0 )
            continue;
        const UInt32 referenceCount = sequence.GetCount( base + "/value/References" );
        for ( UInt32 r=0; r<( referenceCount > 0 ? referenceCount : 1 ); ++r )
        {
            const CORE::CString first = base + "/value/References/" + CORE::UInt32ToString( r );
            CORE::CString path = sequence.GetString( first + "/ObjectPath" );
            if ( path.IsNULLOrEmpty() )
                path = sequence.GetString( first + "/ExternalObjectPath" );
            if ( path.IsNULLOrEmpty() )
                path = sequence.GetString( first + "/PackageName" );
            if ( path.IsNULLOrEmpty() )
                continue;
            if ( out.bindings[ (size_t) index ].possessedPath.IsNULLOrEmpty() )
                out.bindings[ (size_t) index ].possessedPath = path;
            out.bindings[ (size_t) index ].references.push_back( path );
        }
    }

    // the tracks of the bindings
    const UInt32 bound = scene.GetCount( "ObjectBindings" );
    for ( UInt32 i=0; i<bound; ++i )
    {
        const CORE::CString base = "ObjectBindings/" + CORE::UInt32ToString( i );
        const CORE::CString guid = scene.GetString( base + "/ObjectGuid" );
        Int32 index = FindBinding( out, guid );
        if ( index < 0 )
        {
            CUnrealMovieScene::SBinding binding;
            binding.guid = guid;
            binding.name = scene.GetString( base + "/BindingName" );
            binding.kind = CUnrealMovieScene::BINDING_POSSESSABLE;
            out.bindings.push_back( binding );
            index = (Int32) out.bindings.size() - 1;
        }
        CUnrealMovieScene::SBinding& binding = out.bindings[ (size_t) index ];
        if ( binding.name.IsNULLOrEmpty() )
            binding.name = scene.GetString( base + "/BindingName" );
        const UInt32 tracks = scene.GetCount( base + "/Tracks" );
        for ( UInt32 t=0; t<tracks; ++t )
        {
            const Int32 trackExport = ExportOfReference( scene.Find( base + "/Tracks/" + CORE::UInt32ToString( t ) ), package );
            CUnrealMovieScene::STrack track;
            if ( trackExport >= 0 && ReadTrack( cache, package, trackExport, out.tickNumerator, out.tickDenominator, track, m_notes ) )
                binding.tracks.push_back( track );
        }
    }
    for ( size_t b=0; b<out.bindings.size(); ++b )
        if ( out.bindings[ b ].name.IsNULLOrEmpty() )
            out.bindings[ b ].name = out.bindings[ b ].guid;

    // the tracks that belong to no binding
    GUCEF::vector< Int32 > visited;
    const Int32 cutExport = ExportOfReference( scene.Find( "CameraCutTrack" ), package );
    static const char* const trackLists[ 2 ] = { "MasterTracks", "Tracks" };
    for ( UInt32 l=0; l<3; ++l )
    {
        const UInt32 count = l < 2 ? scene.GetCount( trackLists[ l ] ) : ( cutExport >= 0 ? 1 : 0 );
        for ( UInt32 t=0; t<count; ++t )
        {
            const Int32 trackExport = l < 2 ? ExportOfReference( scene.Find( CORE::CString( trackLists[ l ] ) + "/" + CORE::UInt32ToString( t ) ), package ) : cutExport;
            if ( trackExport < 0 )
                continue;
            bool seen = false;
            for ( size_t v=0; v<visited.size(); ++v )
                seen = seen || visited[ v ] == trackExport;
            if ( seen )
                continue;
            visited.push_back( trackExport );
            CUnrealMovieScene::STrack track;
            if ( !ReadTrack( cache, package, trackExport, out.tickNumerator, out.tickDenominator, track, m_notes ) )
                continue;
            if ( track.className.HasSubstr( "CameraCutTrack" ) >= 0 )
                ReadCameraCuts( track, out.playbackStart, out );
            else
            {
                ++out.masterTrackCount;
                out.masterTracks.push_back( track );
            }
        }
    }
    // the cuts in time order
    for ( size_t a=1; a<out.cameraCuts.size(); ++a )
        for ( size_t b=a; b>0 && out.cameraCuts[ b ].tick < out.cameraCuts[ b - 1 ].tick; --b )
        {
            const CUnrealMovieScene::SCameraCut swap = out.cameraCuts[ b ];
            out.cameraCuts[ b ] = out.cameraCuts[ b - 1 ];
            out.cameraCuts[ b - 1 ] = swap;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealMovieSceneReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealMovieSceneReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

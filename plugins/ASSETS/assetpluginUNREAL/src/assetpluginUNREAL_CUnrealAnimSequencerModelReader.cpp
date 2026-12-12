/*
 *  assetpluginUNREAL: Reads the AnimationSequencerDataModel of an AnimSequence of UE 5.2 and later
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H
#include "assetpluginUNREAL_CUnrealAnimSequencerModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H ? */

#include <math.h>
#include <ctype.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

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

/** The channels of a transform control: translation x, y, z, rotation (the axes roll, pitch, yaw of the engine), scale x, y, z */
struct SControl
{
    CORE::CString name;
    CUnrealMovieSceneChannel channels[ 9 ];
    bool present[ 9 ];

    SControl( void ) : name() { for ( UInt32 i=0; i<9; ++i ) present[ i ] = false; }
};

typedef GUCEF::vector< SControl > TControlVector;

/*-------------------------------------------------------------------------*/

/** The export index an object property refers to, -1 when the property is absent or refers to another package or to nothing */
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

/** The child of a struct with this name and static array index; elements of a static array are children with the attribute index */
static const CORE::CDataNode*
FindIndexed( const CORE::CDataNode& parent, const CORE::CString& name, Int32 index )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* child = parent.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetName() == name && index == child->GetAttributeValue( "index" ).AsInt32( 0, true ) )
            return child;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Reads a transform control of a section: ParameterName and the nine channels */
static bool
ReadControl( const CORE::CDataNode& element, SControl& control )
{GUCEF_TRACE;

    static const char* const groups[ 3 ] = { "Translation", "Rotation", "Scale" };
    const CORE::CDataNode* name = element.FindChild( "ParameterName" );
    if ( GUCEF_NULL == name )
        return false;
    control.name = name->GetValue().AsString();
    for ( UInt32 g=0; g<3; ++g )
    {
        for ( UInt32 a=0; a<3; ++a )
        {
            const CORE::CDataNode* node = FindIndexed( element, groups[ g ], (Int32) a );
            if ( GUCEF_NULL == node )
                continue;
            CUnrealMovieSceneChannel& channel = control.channels[ g * 3 + a ];
            if ( CUnrealMovieSceneChannel::FromNode( *node, channel ) )
                control.present[ g * 3 + a ] = !channel.times.empty() || channel.hasDefaultValue;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The value of a channel of a control at the tick; a channel that is not present gives the default */
static Float64
ChannelValue( const SControl& control, UInt32 channel, Int64 tick, Float64 defaultValue )
{GUCEF_TRACE;

    if ( !control.present[ channel ] )
        return defaultValue;
    return control.channels[ channel ].Evaluate( tick );
}

/*-------------------------------------------------------------------------*/

/** The seconds of the first and last key of the channels, over every control */
static bool
KeyExtent( const TControlVector& controls, Float64& first, Float64& last )
{GUCEF_TRACE;

    bool any = false;
    for ( size_t c=0; c<controls.size(); ++c )
        for ( UInt32 i=0; i<9; ++i )
        {
            const CUnrealMovieSceneChannel& channel = controls[ c ].channels[ i ];
            if ( !controls[ c ].present[ i ] || channel.times.empty() )
                continue;
            const Float64 lo = channel.TickToSeconds( channel.times.front() );
            const Float64 hi = channel.TickToSeconds( channel.times.back() );
            if ( !any || lo < first )
                first = lo;
            if ( !any || hi > last )
                last = hi;
            any = true;
        }
    return any;
}

/*-------------------------------------------------------------------------*/

/** The tick resolution of the movie scene (ticks per second) from its TickResolution property, 0 when it states none */
static Float64
SceneTicksPerSecond( const CUnrealObjectProperties& scene )
{GUCEF_TRACE;

    const Int32 numerator = scene.GetInt32( "TickResolution/Numerator", 0 );
    const Int32 denominator = scene.GetInt32( "TickResolution/Denominator", 1 );
    if ( numerator <= 0 || denominator <= 0 )
        return 0.0;
    return (Float64) numerator / (Float64) denominator;
}

/*-------------------------------------------------------------------------*/

/** A scalar control of a section as a curve in seconds */
static void
AddScalarCurve( const CORE::CString& name, const CUnrealMovieSceneChannel& channel, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    CUnrealAnimSequence::SCurve curve;
    curve.name = name;
    for ( size_t k=0; k<channel.times.size() && k<channel.values.size(); ++k )
    {
        curve.times.push_back( (Float32) channel.TickToSeconds( channel.times[ k ] ) );
        curve.values.push_back( (Float32) channel.values[ k ].value );
    }
    if ( curve.times.empty() && channel.hasDefaultValue )
    {
        curve.times.push_back( 0.0f );
        curve.values.push_back( (Float32) channel.defaultValue );
    }
    out.curves.push_back( curve );
}

/*-------------------------------------------------------------------------*/

/** The float curves of the CurveData property of the model: name and keys with time and value */
static void
ReadModelCurves( const CUnrealObjectProperties& model, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    const UInt32 count = model.GetCount( "CurveData/FloatCurves" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = "CurveData/FloatCurves/" + CORE::UInt32ToString( i );
        CUnrealAnimSequence::SCurve curve;
        curve.name = model.GetString( base + "/Name/DisplayName" );
        if ( curve.name.IsNULLOrEmpty() )
            curve.name = model.GetString( base + "/Name" );
        const CORE::CDataNode* keys = model.Find( base + "/FloatCurve/Keys" );
        for ( const CORE::CDataNode* key = GUCEF_NULL != keys ? keys->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != key; key = key->GetNext() )
        {
            curve.times.push_back( key->GetAttributeValue( "time" ).AsFloat32( 0.0f, true ) );
            curve.values.push_back( key->GetAttributeValue( "value" ).AsFloat32( 0.0f, true ) );
        }
        out.curves.push_back( curve );
    }
}

/*-------------------------------------------------------------------------*/

/** The name of the bone of a control: the control name without the suffix _CONTROL (in any case) */
static CORE::CString
BoneOfControl( const CORE::CString& controlName )
{GUCEF_TRACE;

    const UInt32 suffixLength = 8;
    const UInt32 length = controlName.Length();
    if ( length > suffixLength )
    {
        const char* text = controlName.C_String();
        bool matches = true;
        for ( UInt32 i=0; i<suffixLength && matches; ++i )
            matches = toupper( (unsigned char) text[ length - suffixLength + i ] ) == (unsigned char) "_CONTROL"[ i ];
        if ( matches )
            return CORE::CString( text, length - suffixLength );
    }
    return controlName;
}

/*-------------------------------------------------------------------------*/

/**
 *  Takes the controls and scalar curves of one section. The execute mode of the section says whether its values are the local
 *  transforms of the bones (Direct): other modes make the animation unusable.
 */
static bool
ReadSection( const CORE::CDataNode& sectionProperties, TControlVector& controls, CUnrealAnimSequence& out, CORE::CString& error, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CUnrealObjectProperties section( sectionProperties );
    const CORE::CString mode = section.GetString( "FKRigExecuteMode" );
    if ( !mode.IsNULLOrEmpty() && mode.HasSubstr( "Direct" ) < 0 )
    {
        error = "The control rig of the animation uses the execute mode " + mode + ", only Direct is converted";
        return false;
    }
    if ( mode.IsNULLOrEmpty() )
        notes.push_back( "The control rig section states no execute mode, Direct is assumed" );

    static const char* const transformLists[ 2 ] = { "TransformParameterNamesAndCurves", "EulerTransformParameterNamesAndCurves" };
    for ( UInt32 l=0; l<2; ++l )
    {
        const UInt32 count = section.GetCount( transformLists[ l ] );
        for ( UInt32 i=0; i<count; ++i )
        {
            const CORE::CDataNode* element = section.Find( CORE::CString( transformLists[ l ] ) + "/" + CORE::UInt32ToString( i ) );
            SControl control;
            if ( GUCEF_NULL == element || !ReadControl( *element, control ) )
                continue;
            bool duplicate = false;
            for ( size_t c=0; c<controls.size(); ++c )
                if ( controls[ c ].name.Equals( control.name, false ) )
                    duplicate = true;
            if ( duplicate )
                notes.push_back( "The control " + control.name + " occurs more than once, the first one is used" );
            else
                controls.push_back( control );
        }
    }

    const UInt32 scalars = section.GetCount( "ScalarParameterNamesAndCurves" );
    for ( UInt32 i=0; i<scalars; ++i )
    {
        const CORE::CString base = "ScalarParameterNamesAndCurves/" + CORE::UInt32ToString( i );
        const CORE::CDataNode* curve = section.Find( base + "/ParameterCurve" );
        CUnrealMovieSceneChannel channel;
        if ( GUCEF_NULL != curve && CUnrealMovieSceneChannel::FromNode( *curve, channel ) )
            AddScalarCurve( section.GetString( base + "/ParameterName" ), channel, out );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealAnimSequencerModelReader::Read( CUnrealPackage& package, Int32 modelExport, CUnrealAnimSequence& out, CORE::CString& error, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( modelExport < 0 || (size_t) modelExport >= exports.size() )
    {
        error = "The export " + CORE::Int32ToString( modelExport ) + " of the animation data model does not exist";
        return false;
    }

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* modelNode = cache.Get( package, modelExport );
    if ( GUCEF_NULL == modelNode )
    {
        error = "The properties of the animation data model cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties model( *modelNode );
    ReadModelCurves( model, out );

    const Int32 sceneExport = ExportOfReference( model.Find( "MovieScene" ), package );
    const CORE::CDataNode* sceneNode = sceneExport >= 0 ? cache.Get( package, sceneExport ) : GUCEF_NULL;
    if ( GUCEF_NULL == sceneNode )
    {
        error = "The animation data model refers to no movie scene of this package";
        return false;
    }
    const CUnrealObjectProperties scene( *sceneNode );

    // the controls of the sections of every control rig track
    TControlVector controls;
    UInt32 sections = 0;
    static const char* const trackLists[ 2 ] = { "MasterTracks", "Tracks" };
    for ( UInt32 l=0; l<2; ++l )
    {
        const UInt32 trackCount = scene.GetCount( trackLists[ l ] );
        for ( UInt32 t=0; t<trackCount; ++t )
        {
            const Int32 trackExport = ExportOfReference( scene.Find( CORE::CString( trackLists[ l ] ) + "/" + CORE::UInt32ToString( t ) ), package );
            if ( trackExport < 0 || package.GetClassName( exports[ (size_t) trackExport ] ).HasSubstr( "ControlRigParameterTrack" ) < 0 )
                continue;
            const CORE::CDataNode* trackNode = cache.Get( package, trackExport );
            if ( GUCEF_NULL == trackNode )
                continue;
            const CUnrealObjectProperties track( *trackNode );
            const UInt32 sectionCount = track.GetCount( "Sections" );
            for ( UInt32 s=0; s<sectionCount; ++s )
            {
                const Int32 sectionExport = ExportOfReference( track.Find( "Sections/" + CORE::UInt32ToString( s ) ), package );
                const CORE::CDataNode* sectionNode = sectionExport >= 0 ? cache.Get( package, sectionExport ) : GUCEF_NULL;
                if ( GUCEF_NULL == sectionNode )
                    continue;
                ++sections;
                if ( !ReadSection( *sectionNode, controls, out, error, notes ) )
                    return false;
            }
        }
    }
    if ( 0 == sections )
    {
        error = "The movie scene of the animation data model holds no control rig section";
        return false;
    }

    // the sampling: the frame rate of the model or of the scene, the playback range of the scene or else the extent of the keys, both ends included
    Int32 rateNumerator = model.GetInt32( "FrameRate/Numerator", 0 );
    Int32 rateDenominator = model.GetInt32( "FrameRate/Denominator", 1 );
    if ( rateNumerator <= 0 || rateDenominator <= 0 )
    {
        rateNumerator = scene.GetInt32( "DisplayRate/Numerator", 0 );
        rateDenominator = scene.GetInt32( "DisplayRate/Denominator", 1 );
    }
    if ( rateNumerator <= 0 || rateDenominator <= 0 )
    {
        rateNumerator = 30;
        rateDenominator = 1;
        notes.push_back( "The animation data model states no frame rate, 30 frames per second are assumed" );
    }
    const Float64 framesPerSecond = (Float64) rateNumerator / (Float64) rateDenominator;

    Float64 startSeconds = 0.0;
    Float64 endSeconds = 0.0;
    const Float64 sceneTicks = SceneTicksPerSecond( scene );
    if ( sceneTicks > 0.0 && scene.Has( "PlaybackRange/Value/LowerBound/Value" ) && scene.Has( "PlaybackRange/Value/UpperBound/Value" ) )
    {
        startSeconds = (Float64) scene.GetInt32( "PlaybackRange/Value/LowerBound/Value", 0 ) / sceneTicks;
        endSeconds = (Float64) scene.GetInt32( "PlaybackRange/Value/UpperBound/Value", 0 ) / sceneTicks;
    }
    else
    if ( KeyExtent( controls, startSeconds, endSeconds ) )
        notes.push_back( "The playback range of the movie scene is not available, the range of the keys is sampled" );
    if ( endSeconds < startSeconds )
        endSeconds = startSeconds;

    const Float64 frameSpan = ( endSeconds - startSeconds ) * framesPerSecond;
    if ( frameSpan > 1.0e7 )
    {
        error = "The animation spans " + CORE::DoubleToString( frameSpan ) + " frames, which is not a valid animation";
        return false;
    }
    const UInt32 frames = (UInt32) floor( frameSpan + 0.5 ) + 1;

    out.frameRateNumerator = rateNumerator;
    out.frameRateDenominator = rateDenominator;
    out.keyCount = frames;
    out.duration = (Float64) ( frames - 1 ) / framesPerSecond;

    for ( size_t c=0; c<controls.size(); ++c )
    {
        const SControl& control = controls[ c ];
        bool translation = false, rotation = false, scale = false;
        for ( UInt32 a=0; a<3; ++a )
        {
            translation = translation || control.present[ a ];
            rotation = rotation || control.present[ 3 + a ];
            scale = scale || control.present[ 6 + a ];
        }
        if ( !translation && !rotation && !scale )
            continue;

        CUnrealAnimSequence::STrack track;
        track.boneName = BoneOfControl( control.name );
        track.boneTreeIndex = -1;
        for ( UInt32 f=0; f<frames; ++f )
        {
            const Float64 seconds = startSeconds + (Float64) f / framesPerSecond;
            // every channel evaluates in its own tick resolution
            Int64 ticks[ 9 ];
            for ( UInt32 i=0; i<9; ++i )
            {
                const CUnrealMovieSceneChannel& channel = control.channels[ i ];
                const Float64 perSecond = channel.tickDenominator > 0 ? (Float64) channel.tickNumerator / (Float64) channel.tickDenominator : 24000.0;
                ticks[ i ] = (Int64) floor( seconds * perSecond + 0.5 );
            }
            if ( translation )
                for ( UInt32 a=0; a<3; ++a )
                    track.positions.push_back( (Float32) ChannelValue( control, a, ticks[ a ], 0.0 ) );
            if ( rotation )
            {
                // the rotation channels are roll, pitch, yaw
                Float64 quat[ 4 ];
                CUnrealTransformMath::RotatorToQuat( ChannelValue( control, 4, ticks[ 4 ], 0.0 ), ChannelValue( control, 5, ticks[ 5 ], 0.0 ), ChannelValue( control, 3, ticks[ 3 ], 0.0 ), quat );
                for ( UInt32 q=0; q<4; ++q )
                    track.rotations.push_back( (Float32) quat[ q ] );
            }
            if ( scale )
                for ( UInt32 a=0; a<3; ++a )
                    track.scales.push_back( (Float32) ChannelValue( control, 6 + a, ticks[ 6 + a ], 1.0 ) );
        }
        out.tracks.push_back( track );
    }
    if ( out.tracks.empty() )
        notes.push_back( "The control rig of the animation holds no transform control with keys" );
    return true;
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

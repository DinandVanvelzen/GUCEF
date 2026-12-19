/*
 *  assetpluginUNREAL_TestApp: Tests of the sounds: attenuation settings, lossless audio files and the node graph of a sound cue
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundConcurrencyConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealSound.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b )
{
    return a - b < 0.0001f && b - a < 0.0001f;
}

/*-------------------------------------------------------------------------*/

static void
AddFloat( CORE::CDataNode& node, const char* name, Float32 value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddBool( CORE::CDataNode& node, const char* name, bool value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddText( CORE::CDataNode& node, const char* name, const char* value )
{
    node.AddChild( name )->SetValue( CORE::CVariant( CORE::CString( value ) ) );
}

/*-------------------------------------------------------------------------*/

/** An object reference as the property reader makes it: the package index as the value, the path as an attribute */
static void
AddObject( CORE::CDataNode& node, const char* name, Int32 index, const char* path )
{
    CORE::CDataNode* reference = node.AddChild( name );
    reference->SetValue( CORE::CVariant( index ) );
    if ( GUCEF_NULL != path )
        reference->SetAttribute( CORE::CString( "path" ), CORE::CVariant( CORE::CString( path ) ) );
}

/*-------------------------------------------------------------------------*/

static void
AddChildren( CORE::CDataNode& node, Int32 first, Int32 second = 0 )
{
    CORE::CDataNode* children = node.AddChild( "ChildNodes", GUCEF_DATATYPE_ARRAY );
    children->AddChild( "0" )->SetValue( CORE::CVariant( first ) );
    if ( 0 != second )
        children->AddChild( "1" )->SetValue( CORE::CVariant( second ) );
}

/*-------------------------------------------------------------------------*/

static void
AddFloats( CORE::CDataNode& node, const char* name, Float32 first, Float32 second )
{
    CORE::CDataNode* values = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    values->AddChild( "0" )->SetValue( CORE::CVariant( first ) );
    values->AddChild( "1" )->SetValue( CORE::CVariant( second ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode&
MakeNode( CUnrealSoundCueGraph::TNodeMap& nodes, Int32 id, const char* className )
{
    CORE::CDataNode& node = nodes[ id ];
    node = CORE::CDataNode( "root" );
    node.SetAttribute( CORE::CString( "class" ), CORE::CVariant( CORE::CString( className ) ) );
    return node;
}

/*-------------------------------------------------------------------------*/

static void
MakeWavePlayer( CUnrealSoundCueGraph::TNodeMap& nodes, Int32 id, const char* path, bool looping = false )
{
    CORE::CDataNode& node = MakeNode( nodes, id, "SoundNodeWavePlayer" );
    AddObject( node, "SoundWave", 1000 + id, path );
    if ( looping )
        AddBool( node, "bLooping", true );
}

/*-------------------------------------------------------------------------*/

static void
MakeCue( CORE::CDataNode& cue, Int32 firstNode )
{
    cue = CORE::CDataNode( "root" );
    AddObject( cue, "FirstNode", firstNode, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

/**
 *  The sounds and assets of the synthetic cues: waves "/Game/A.A" (volume 0.5) and "/Game/B.B" (looping), others
 *  fail; the attenuation "/Game/Far.Far" (natural sound, held), the sound class "/Game/Sfx.Sfx" (volume 0.5, pitch
 *  2) under "/Game/Master.Master" (volume 0.8), the concurrency "/Game/Limit.Limit" (3, prevent new) and the concurrency
 *  "/Game/Owner.Owner" (2, stop oldest, per owner, retrigger 0.25)
 */
class CTestCueServices : public CIUnrealSoundCueServices
{
    public:

    virtual bool GetWave( const CORE::CString& objectPath, SWave& wave ) GUCEF_VIRTUAL_OVERRIDE
    {
        wave = SWave();
        wave.clip = objectPath + ".flac";
        if ( "/Game/A.A" == objectPath )
            wave.volume = 0.5f;
        else
        if ( "/Game/B.B" == objectPath )
            wave.looping = true;
        else
            return false;
        return true;
    }

    virtual bool GetAsset( const CORE::CString& objectPath, const CORE::CString& className, CORE::CDataNode& properties ) GUCEF_VIRTUAL_OVERRIDE
    {
        properties = CORE::CDataNode( "root" );
        if ( "/Game/Far.Far" == objectPath && "SoundAttenuation" == className )
        {
            CORE::CDataNode* settings = properties.AddChild( "Attenuation" );
            AddText( *settings, "DistanceAlgorithm", "EAttenuationDistanceModel::NaturalSound" );
            AddText( *settings, "FalloffMode", "ENaturalSoundFalloffMode::Hold" );
            AddFloat( *settings, "FalloffDistance", 1000.0f );
            AddFloat( *settings, "dBAttenuationAtMax", -40.0f );
            return true;
        }
        if ( "/Game/Sfx.Sfx" == objectPath && "SoundClass" == className )
        {
            CORE::CDataNode* values = properties.AddChild( "Properties" );
            AddFloat( *values, "Volume", 0.5f );
            AddFloat( *values, "Pitch", 2.0f );
            AddObject( properties, "ParentClass", -5, "/Game/Master.Master" );
            return true;
        }
        if ( "/Game/Master.Master" == objectPath && "SoundClass" == className )
        {
            AddFloat( *properties.AddChild( "Properties" ), "Volume", 0.8f );
            return true;
        }
        if ( "/Game/Limit.Limit" == objectPath && "SoundConcurrency" == className )
        {
            CORE::CDataNode* settings = properties.AddChild( "Concurrency" );
            settings->AddChild( "MaxCount" )->SetValue( CORE::CVariant( (Int32) 3 ) );
            AddText( *settings, "ResolutionRule", "EMaxConcurrentResolutionRule::PreventNew" );
            AddFloat( *settings, "VolumeScale", 0.5f );
            return true;
        }
        if ( "/Game/Owner.Owner" == objectPath && "SoundConcurrency" == className )
        {
            CORE::CDataNode* settings = properties.AddChild( "Concurrency" );
            settings->AddChild( "MaxCount" )->SetValue( CORE::CVariant( (Int32) 2 ) );
            AddText( *settings, "ResolutionRule", "EMaxConcurrentResolutionRule::StopOldest" );
            AddBool( *settings, "bLimitToOwner", true );
            AddFloat( *settings, "RetriggerTime", 0.25f );
            return true;
        }
        return false;
    }
};

/*-------------------------------------------------------------------------*/

static bool
HasNote( const CORE::CString::StringVector& notes, const char* text )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The node of the graph at 'index', checked to be of 'kind' */
static const AUDIO::SAudioFxNode*
NodeOf( const AUDIO::CAudioFxDefinition& definition, size_t index, AUDIO::TAudioFxNodeKind kind )
{
    if ( index >= definition.nodes.size() || kind != definition.nodes[ index ].kind )
        return GUCEF_NULL;
    return &definition.nodes[ index ];
}

/*-------------------------------------------------------------------------*/

/** A rich curve key as the property reader makes it */
static void
AddKey( CORE::CDataNode& keys, UInt32 mode, Float32 time, Float32 value, Float32 arrive = 0.0f, Float32 leave = 0.0f )
{
    CORE::CDataNode* key = keys.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    key->SetAttribute( CORE::CString( "interpMode" ), CORE::CVariant( mode ) );
    key->SetAttribute( CORE::CString( "time" ), CORE::CVariant( time ) );
    key->SetAttribute( CORE::CString( "value" ), CORE::CVariant( value ) );
    key->SetAttribute( CORE::CString( "arriveTangent" ), CORE::CVariant( arrive ) );
    key->SetAttribute( CORE::CString( "leaveTangent" ), CORE::CVariant( leave ) );
}

/*-------------------------------------------------------------------------*/

/** A class of a MetaSound document: id, namespace, name and type */
static CORE::CDataNode&
AddMetaSoundClass( CORE::CDataNode& document, const char* id, const char* nameSpace, const char* name, const char* type )
{
    CORE::CDataNode* dependencies = document.FindChild( "Dependencies" );
    if ( GUCEF_NULL == dependencies )
        dependencies = document.AddChild( "Dependencies", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* entry = dependencies->AddChild( CORE::UInt32ToString( dependencies->GetNrOfChildNodes() ) );
    AddText( *entry, "ID", id );
    CORE::CDataNode* metadata = entry->AddChild( "Metadata" );
    CORE::CDataNode* className = metadata->AddChild( "ClassName" );
    AddText( *className, "Namespace", nameSpace );
    AddText( *className, "Name", name );
    AddText( *metadata, "Type", type );
    return *entry;
}

/*-------------------------------------------------------------------------*/

/** The vertex id of an input or output of a MetaSound node of the tests: "node/name" */
static CORE::CString
MetaSoundVertex( const char* node, const char* name )
{
    return CORE::CString( node ) + "/" + name;
}

/*-------------------------------------------------------------------------*/

/** A node of a MetaSound graph; 'inputs' and 'outputs' are name, type pairs ending with null */
static CORE::CDataNode&
AddMetaSoundNode( CORE::CDataNode& document, const char* id, const char* classId, const char* name, const char* const* inputs, const char* const* outputs )
{
    CORE::CDataNode* nodes = document.FindChild( "RootGraph" )->FindChild( "Graph" )->FindChild( "Nodes" );
    CORE::CDataNode* node = nodes->AddChild( CORE::UInt32ToString( nodes->GetNrOfChildNodes() ) );
    AddText( *node, "ID", id );
    AddText( *node, "ClassID", classId );
    AddText( *node, "Name", name );
    CORE::CDataNode* vertexSides = node->AddChild( "Interface" );
    const char* const* sides[] = { inputs, outputs };
    const char* sideNames[] = { "Inputs", "Outputs" };
    for ( UInt32 s=0; s<2; ++s )
    {
        CORE::CDataNode* vertices = vertexSides->AddChild( sideNames[ s ], GUCEF_DATATYPE_ARRAY );
        for ( UInt32 v=0; GUCEF_NULL != sides[ s ] && GUCEF_NULL != sides[ s ][ v ]; v += 2 )
        {
            CORE::CDataNode* vertex = vertices->AddChild( CORE::UInt32ToString( v / 2 ) );
            AddText( *vertex, "Name", sides[ s ][ v ] );
            AddText( *vertex, "TypeName", sides[ s ][ v + 1 ] );
            AddText( *vertex, "VertexID", MetaSoundVertex( id, sides[ s ][ v ] ).C_String() );
        }
    }
    node->AddChild( "InputLiterals", GUCEF_DATATYPE_ARRAY );
    return *node;
}

/*-------------------------------------------------------------------------*/

/** A literal of an input of a MetaSound node: 'kind' AsFloat, AsBoolean or AsUObject (then 'path' is the object path) */
static void
AddMetaSoundLiteral( CORE::CDataNode& node, const char* input, const char* kind, Float32 value, const char* path = GUCEF_NULL )
{
    CORE::CDataNode* literals = node.FindChild( "InputLiterals" );
    CORE::CDataNode* literal = literals->AddChild( CORE::UInt32ToString( literals->GetNrOfChildNodes() ) );
    const CORE::CString nodeId = node.FindChild( "ID" )->GetValue().AsString();
    AddText( *literal, "VertexID", MetaSoundVertex( nodeId.C_String(), input ).C_String() );
    CORE::CDataNode* values = literal->AddChild( "Value" )->AddChild( kind, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL != path )
        AddObject( *values, "0", -3, path );
    else
    if ( CORE::CString( "AsBoolean" ) == kind )
        AddBool( *values, "0", value != 0.0f );
    else
    if ( CORE::CString( "AsInteger" ) == kind )
        values->AddChild( "0" )->SetValue( CORE::CVariant( (Int32) value ) );
    else
        AddFloat( *values, "0", value );
}

/*-------------------------------------------------------------------------*/

static void
AddMetaSoundEdge( CORE::CDataNode& document, const char* from, const char* output, const char* to, const char* input )
{
    CORE::CDataNode* edges = document.FindChild( "RootGraph" )->FindChild( "Graph" )->FindChild( "Edges" );
    CORE::CDataNode* edge = edges->AddChild( CORE::UInt32ToString( edges->GetNrOfChildNodes() ) );
    AddText( *edge, "FromNodeID", from );
    AddText( *edge, "FromVertexID", MetaSoundVertex( from, output ).C_String() );
    AddText( *edge, "ToNodeID", to );
    AddText( *edge, "ToVertexID", MetaSoundVertex( to, input ).C_String() );
}

/*-------------------------------------------------------------------------*/

enum EMetaSoundVariant
{
    METASOUND_ENGINE = 0,       /**< the engine sound below */
    METASOUND_CONSTANT,         /**< the crossfade value a literal of 0.75, the limiter of a class without a counterpart */
    METASOUND_NO_OUTPUT,        /**< nothing connected to the output */
    METASOUND_STEREO,           /**< the idle loop alone, its left and right channel each through a limiter to the left and right output */
    METASOUND_UNRELATED,        /**< the left channel of the idle loop on the left output, the left channel of the drive loop on the right one */
    METASOUND_LIMIT_SUM,        /**< the crossfade output through a limiter to both outputs */
    METASOUND_LIMIT_PARAM       /**< the engine sound with the threshold of the limiter fed by the Speed graph input */
};

/**
 *  An engine sound as a MetaSound: "Speed" (default 0.25) crossfades from an idle loop (A, an octave up, through a
 *  limiter at -6 dB) to a drive loop (B, its pitch shift -12..0 semitones over Speed 0..1); the crossfade value is
 *  Speed 0..0.5 mapped to 0..1. The crossfade, which takes the left channel of the waves, feeds the left and the right
 *  output.
 */
static void
MakeMetaSound( CORE::CDataNode& source, EMetaSoundVariant variant )
{
    source = CORE::CDataNode( "root" );
    CORE::CDataNode* document = source.AddChild( "RootMetasoundDocument" );
    CORE::CDataNode* rootGraph = document->AddChild( "RootGraph" );
    CORE::CDataNode* graphInputs = rootGraph->AddChild( "Interface" )->AddChild( "Inputs", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* speed = graphInputs->AddChild( "0" );
    AddText( *speed, "Name", "Speed" );
    AddText( *speed, "TypeName", "Float" );
    AddFloat( *speed->AddChild( "DefaultLiteral" )->AddChild( "AsFloat", GUCEF_DATATYPE_ARRAY ), "0", 0.25f );
    CORE::CDataNode* graph = rootGraph->AddChild( "Graph" );
    graph->AddChild( "Nodes", GUCEF_DATATYPE_ARRAY );
    graph->AddChild( "Edges", GUCEF_DATATYPE_ARRAY );

    AddMetaSoundClass( *document, "c-play", "", "Trigger", "EMetasoundFrontendClassType::Input" );
    AddMetaSoundClass( *document, "c-float", "", "Float", "EMetasoundFrontendClassType::Input" );
    AddMetaSoundClass( *document, "c-out", "", "Audio", "EMetasoundFrontendClassType::Output" );
    AddMetaSoundClass( *document, "c-wave", "UE", "Wave Player", "EMetasoundFrontendClassType::External" );
    AddMetaSoundClass( *document, "c-fade", "Crossfade", "Crossfade (Audio, 2)", "EMetasoundFrontendClassType::External" );
    AddMetaSoundClass( *document, "c-limit", "UE", METASOUND_CONSTANT == variant ? "Compressor" : "Limiter", "EMetasoundFrontendClassType::External" );
    // a default of a class: In Range B of a MapRange is 1 unless the node sets it
    CORE::CDataNode& mapClass = AddMetaSoundClass( *document, "c-map", "MapRange", "MapRange", "EMetasoundFrontendClassType::External" );
    CORE::CDataNode* inRangeB = mapClass.AddChild( "Interface" )->AddChild( "Inputs", GUCEF_DATATYPE_ARRAY )->AddChild( "0" );
    AddText( *inRangeB, "Name", "In Range B" );
    AddFloat( *inRangeB->AddChild( "DefaultLiteral" )->AddChild( "AsFloat", GUCEF_DATATYPE_ARRAY ), "0", 1.0f );

    const char* playOut[] = { "UE.Source.OnPlay", "Trigger", GUCEF_NULL };
    AddMetaSoundNode( *document, "play", "c-play", "UE.Source.OnPlay", playOut, playOut );
    const char* speedOut[] = { "Speed", "Float", GUCEF_NULL };
    AddMetaSoundNode( *document, "speed", "c-float", "Speed", speedOut, speedOut );
    const char* out0[] = { "UE.OutputFormat.Stereo.Audio:0", "Audio", GUCEF_NULL };
    AddMetaSoundNode( *document, "out0", "c-out", out0[ 0 ], out0, out0 );
    const char* out1[] = { "UE.OutputFormat.Stereo.Audio:1", "Audio", GUCEF_NULL };
    AddMetaSoundNode( *document, "out1", "c-out", out1[ 0 ], out1, out1 );
    const char* waveIn[] = { "Play", "Trigger", "Wave Asset", "WaveAsset", "Loop", "Bool", "Pitch Shift", "Float", GUCEF_NULL };
    const char* waveOut[] = { "Out Left", "Audio", "Out Right", "Audio", GUCEF_NULL };
    CORE::CDataNode& idle = AddMetaSoundNode( *document, "idle", "c-wave", "Wave Player", waveIn, waveOut );
    AddMetaSoundLiteral( idle, "Wave Asset", "AsUObject", 0.0f, "/Game/A.A" );
    AddMetaSoundLiteral( idle, "Loop", "AsBoolean", 1.0f );
    AddMetaSoundLiteral( idle, "Pitch Shift", "AsFloat", 12.0f );
    CORE::CDataNode& drive = AddMetaSoundNode( *document, "drive", "c-wave", "Wave Player", waveIn, waveOut );
    AddMetaSoundLiteral( drive, "Wave Asset", "AsUObject", 0.0f, "/Game/B.B" );
    AddMetaSoundLiteral( drive, "Loop", "AsBoolean", 1.0f );
    const char* limitIn[] = { "Audio", "Audio", "Input Gain dB", "Float", "Threshold dB", "Float", "Release Time", "Time", "Knee", "Enum:KneeMode", GUCEF_NULL };
    const char* limitOut[] = { "Audio", "Audio", GUCEF_NULL };
    CORE::CDataNode& limit = AddMetaSoundNode( *document, "limit", "c-limit", "Limiter", limitIn, limitOut );
    AddMetaSoundLiteral( limit, "Input Gain dB", "AsFloat", -6.0f );
    if ( METASOUND_LIMIT_PARAM != variant )
        AddMetaSoundLiteral( limit, "Threshold dB", "AsFloat", -3.0f );
    AddMetaSoundLiteral( limit, "Release Time", "AsFloat", 0.25f );
    if ( METASOUND_STEREO == variant )
        AddMetaSoundLiteral( limit, "Knee", "AsInteger", 1.0f );
    const char* mapIn[] = { "In", "Float", "In Range A", "Float", "In Range B", "Float", "Out Range A", "Float", "Out Range B", "Float", GUCEF_NULL };
    const char* mapOut[] = { "Out Value", "Float", GUCEF_NULL };
    CORE::CDataNode& fadeMap = AddMetaSoundNode( *document, "fademap", "c-map", "MapRange", mapIn, mapOut );
    AddMetaSoundLiteral( fadeMap, "In Range B", "AsFloat", 0.5f );
    CORE::CDataNode& pitchMap = AddMetaSoundNode( *document, "pitchmap", "c-map", "MapRange", mapIn, mapOut );
    AddMetaSoundLiteral( pitchMap, "Out Range A", "AsFloat", -12.0f );
    AddMetaSoundLiteral( pitchMap, "Out Range B", "AsFloat", 0.0f );
    const char* fadeIn[] = { "Crossfade Value", "Float", "In 0", "Audio", "In 1", "Audio", GUCEF_NULL };
    const char* fadeOut[] = { "Out", "Audio", GUCEF_NULL };
    CORE::CDataNode& fade = AddMetaSoundNode( *document, "fade", "c-fade", "Crossfade (Audio, 2)", fadeIn, fadeOut );

    AddMetaSoundEdge( *document, "play", "UE.Source.OnPlay", "idle", "Play" );
    AddMetaSoundEdge( *document, "play", "UE.Source.OnPlay", "drive", "Play" );
    AddMetaSoundEdge( *document, "idle", "Out Left", "limit", "Audio" );
    AddMetaSoundEdge( *document, "limit", "Audio", "fade", "In 0" );
    AddMetaSoundEdge( *document, "drive", "Out Left", "fade", "In 1" );
    AddMetaSoundEdge( *document, "speed", "Speed", "fademap", "In" );
    AddMetaSoundEdge( *document, "speed", "Speed", "pitchmap", "In" );
    AddMetaSoundEdge( *document, "pitchmap", "Out Value", "drive", "Pitch Shift" );
    if ( METASOUND_CONSTANT == variant )
        AddMetaSoundLiteral( fade, "Crossfade Value", "AsFloat", 0.75f );
    else
        AddMetaSoundEdge( *document, "fademap", "Out Value", "fade", "Crossfade Value" );
    if ( METASOUND_LIMIT_PARAM == variant )
        AddMetaSoundEdge( *document, "speed", "Speed", "limit", "Threshold dB" );
    if ( METASOUND_ENGINE == variant || METASOUND_CONSTANT == variant || METASOUND_LIMIT_PARAM == variant )
    {
        AddMetaSoundEdge( *document, "fade", "Out", "out0", out0[ 0 ] );
        AddMetaSoundEdge( *document, "fade", "Out", "out1", out1[ 0 ] );
    }
    if ( METASOUND_STEREO == variant )
    {
        CORE::CDataNode& limitRight = AddMetaSoundNode( *document, "limitR", "c-limit", "Limiter", limitIn, limitOut );
        AddMetaSoundLiteral( limitRight, "Input Gain dB", "AsFloat", -6.0f );
        AddMetaSoundLiteral( limitRight, "Threshold dB", "AsFloat", -3.0f );
        AddMetaSoundLiteral( limitRight, "Release Time", "AsFloat", 0.25f );
        AddMetaSoundLiteral( limitRight, "Knee", "AsInteger", 1.0f );
        AddMetaSoundEdge( *document, "idle", "Out Right", "limitR", "Audio" );
        AddMetaSoundEdge( *document, "limit", "Audio", "out0", out0[ 0 ] );
        AddMetaSoundEdge( *document, "limitR", "Audio", "out1", out1[ 0 ] );
    }
    if ( METASOUND_LIMIT_SUM == variant )
    {
        CORE::CDataNode& limitSum = AddMetaSoundNode( *document, "limitS", "c-limit", "Limiter", limitIn, limitOut );
        AddMetaSoundLiteral( limitSum, "Input Gain dB", "AsFloat", -6.0f );
        AddMetaSoundEdge( *document, "fade", "Out", "limitS", "Audio" );
        AddMetaSoundEdge( *document, "limitS", "Audio", "out0", out0[ 0 ] );
        AddMetaSoundEdge( *document, "limitS", "Audio", "out1", out1[ 0 ] );
    }
    if ( METASOUND_UNRELATED == variant )
    {
        AddMetaSoundEdge( *document, "limit", "Audio", "out0", out0[ 0 ] );
        AddMetaSoundEdge( *document, "drive", "Out Left", "out1", out1[ 0 ] );
    }
    AddFloat( source, "Volume", 0.5f );
}

/*-------------------------------------------------------------------------*/

/** A mono 16 bit PCM WAV file of 'samples' samples of a triangle wave */
static void
MakeWav( UInt32 samples, CORE::CDynamicBuffer& out )
{
    GUCEF::vector< UInt8 > bytes;
    const UInt32 dataSize = samples * 2;
    const UInt32 rate = 8000;
    #define PUT32( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 16 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 24 ) & 0xFF ) )
    #define PUT16( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) )
    bytes.push_back( 'R' ); bytes.push_back( 'I' ); bytes.push_back( 'F' ); bytes.push_back( 'F' );
    PUT32( 36 + dataSize );
    bytes.push_back( 'W' ); bytes.push_back( 'A' ); bytes.push_back( 'V' ); bytes.push_back( 'E' );
    bytes.push_back( 'f' ); bytes.push_back( 'm' ); bytes.push_back( 't' ); bytes.push_back( ' ' );
    PUT32( 16 ); PUT16( 1 ); PUT16( 1 ); PUT32( rate ); PUT32( rate * 2 ); PUT16( 2 ); PUT16( 16 );
    bytes.push_back( 'd' ); bytes.push_back( 'a' ); bytes.push_back( 't' ); bytes.push_back( 'a' );
    PUT32( dataSize );
    for ( UInt32 i=0; i<samples; ++i )
    {
        const Int32 value = (Int32) ( i % 32 ) * 400 - 6000;
        PUT16( (UInt16) (Int16) value );
    }
    #undef PUT32
    #undef PUT16
    out.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSoundTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Sound" );

    GUCEF_TESTFW_TESTCASE( "Sound attenuation: the distance models (linear exactly, natural sound in decibels, the others as curves), the shapes in the axes of the play, and the filters, focus, occlusion, reverb and priority" )
    try
    {
        CORE::CString::StringVector notes;
        {
            // a struct that stores nothing keeps every default of the engine: attenuating, spatialised, linear, 400 + 3600, reverb send on
            CORE::CDataNode settings( "Attenuation" );
            AUDIO::SAudioFxAttenuation out;
            CUnrealSoundConverter::ReadAttenuation( settings, out, notes );
            ASSERT_TRUE( out.attenuate && out.spatialize && AUDIO::AUDIOFXSHAPE_SPHERE == out.shape );
            ASSERT_TRUE( MATH::DISTANCEMODEL_LINEAR_CLAMPED == out.distance.GetModel() );
            ASSERT_TRUE( Near( 400.0f, out.distance.GetMinDistance() ) && Near( 4000.0f, out.distance.GetMaxDistance() ) );
            ASSERT_TRUE( Near( 200.0f, out.stereoSpread ) && out.reverbSend && Near( 400.0f, out.reverbDistanceMin ) && Near( 4000.0f, out.reverbDistanceMax ) );
            ASSERT_TRUE( !out.lowPass && !out.focus && !out.occlusion && !out.priorityAttenuation && notes.empty() );
        }
        {
            // logarithmic: full up to e^-2 of the falloff, silent past it
            CORE::CDataNode settings( "Attenuation" );
            AddText( settings, "DistanceAlgorithm", "EAttenuationDistanceModel::Logarithmic" );
            settings.AddChild( "AttenuationShapeExtents" )->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float32) 100.0f ) );
            AddFloat( settings, "FalloffDistance", 1000.0f );
            AUDIO::SAudioFxAttenuation out;
            CUnrealSoundConverter::ReadAttenuation( settings, out, notes );
            ASSERT_TRUE( MATH::DISTANCEMODEL_CURVE == out.distance.GetModel() && Near( 100.0f, out.distance.GetMinDistance() ) );
            ASSERT_TRUE( out.distance.Evaluate( 150.0f ) > 0.99f );
            const Float32 half = out.distance.Evaluate( 600.0f );         // -0.5 ln( 0.5 ) = 0.347
            ASSERT_TRUE( half > 0.30f && half < 0.40f );
            ASSERT_TRUE( out.distance.Evaluate( 1200.0f ) < 0.001f );
        }
        {
            // natural sound held: linear in decibels to dBAttenuationAtMax, then held
            CORE::CDataNode settings( "Attenuation" );
            AddText( settings, "DistanceAlgorithm", "ATTENUATION_NaturalSound" );
            AddText( settings, "FalloffMode", "Hold" );
            AddFloat( settings, "FalloffDistance", 1000.0f );
            AddFloat( settings, "dBAttenuationAtMax", -40.0f );
            AUDIO::SAudioFxAttenuation out;
            CUnrealSoundConverter::ReadAttenuation( settings, out, notes );
            ASSERT_TRUE( out.distance.Evaluate( 900.0f ) > 0.098f && out.distance.Evaluate( 900.0f ) < 0.102f );   // -20 dB at half the falloff
            ASSERT_TRUE( out.distance.Evaluate( 5000.0f ) > 0.0099f && out.distance.Evaluate( 5000.0f ) < 0.0101f );
        }
        {
            // a box: the extents of the source (forward x, right y, up z) in the axes of the play (right, up, forward); the falloff from the box
            CORE::CDataNode settings( "Attenuation" );
            AddText( settings, "AttenuationShape", "EAttenuationShape::Box" );
            CORE::CDataNode* extents = settings.AddChild( "AttenuationShapeExtents" );
            extents->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float32) 10.0f ) );
            extents->SetAttribute( CORE::CString( "y" ), CORE::CVariant( (Float32) 20.0f ) );
            extents->SetAttribute( CORE::CString( "z" ), CORE::CVariant( (Float32) 30.0f ) );
            AddFloat( settings, "FalloffDistance", 500.0f );
            AddBool( settings, "bAttenuateWithLPF", true );
            AddFloat( settings, "LPFFrequencyAtMax", 2000.0f );
            AddBool( settings, "bEnableListenerFocus", true );
            AddFloat( settings, "NonFocusVolumeAttenuation", 0.25f );
            AddBool( settings, "bEnableOcclusion", true );
            AddFloat( settings, "OcclusionVolumeAttenuation", 0.5f );
            AddBool( settings, "bEnablePriorityAttenuation", true );
            AddFloat( settings, "PriorityAttenuationMin", 0.2f );
            AddBool( settings, "bSpatialize", false );
            AddBool( settings, "bAttenuateWithHPF", true );
            AUDIO::SAudioFxAttenuation out;
            notes.clear();
            CUnrealSoundConverter::ReadAttenuation( settings, out, notes );
            ASSERT_TRUE( AUDIO::AUDIOFXSHAPE_BOX == out.shape && Near( 20.0f, out.extents.x ) && Near( 30.0f, out.extents.y ) && Near( 10.0f, out.extents.z ) );
            ASSERT_TRUE( Near( 0.0f, out.distance.GetMinDistance() ) && Near( 500.0f, out.distance.GetMaxDistance() ) );
            ASSERT_TRUE( out.lowPass && Near( 2000.0f, out.lowPassCutoffAtMax ) && Near( 3000.0f, out.lowPassRadiusMin ) );
            ASSERT_TRUE( out.focus && Near( 0.25f, out.nonFocusVolume ) && Near( 30.0f, out.focusAzimuth ) );
            ASSERT_TRUE( out.occlusion && Near( 0.5f, out.occlusionVolume ) );
            ASSERT_TRUE( out.priorityAttenuation && Near( 0.2f, out.priorityMin ) && Near( 0.0f, out.priorityDistanceMin ) && Near( 500.0f, out.priorityDistanceMax ) );
            ASSERT_TRUE( !out.spatialize && HasNote( notes, "high pass" ) );
        }
        {
            CORE::CDataNode settings( "Attenuation" );
            AddBool( settings, "bAttenuate", false );
            AUDIO::SAudioFxAttenuation out;
            CUnrealSoundConverter::ReadAttenuation( settings, out, notes );
            ASSERT_FALSE( out.attenuate );
            CORE::CString problem;
            ASSERT_TRUE( out.Validate( problem ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound file: a WAV file is written losslessly into the intermediate folder (FLAC with the codec, else the WAV file as it is); other data is refused" )
    try
    {
        CORE::CDynamicBuffer wav;
        MakeWav( 256, wav );
        CORE::CString vfsPath, note, error;
        ASSERT_TRUE( CUnrealSoundConverter::WriteLosslessAudio( wav, WorkVfsPath( "sound" ), "tiny", vfsPath, note, error ) );
        ASSERT_TRUE( vfsPath == WorkVfsPath( "sound" ) + "/tiny.flac" || vfsPath == WorkVfsPath( "sound" ) + "/tiny.wav" );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) );
        // the WAV file stays as it is when there is no encoder, and then says why
        if ( vfsPath.EndsWith( ".wav" ) )
            ASSERT_TRUE( !note.IsNULLOrEmpty() );

        CORE::CDynamicBuffer text;
        text.CopyFrom( 16, "this is not a wav" );
        ASSERT_FALSE( CUnrealSoundConverter::WriteLosslessAudio( text, WorkVfsPath( "sound" ), "bad", vfsPath, note, error ) );
        ASSERT_TRUE( !error.IsNULLOrEmpty() && vfsPath.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: each node of the cue is a node of the graph (random, modulator, mixer, concatenator, looping, delay), clips with the looping of the player and the wave" )
    try
    {
        CTestCueServices services;
        CUnrealSoundCueGraph::TNodeMap nodes;
        CORE::CDataNode cue( "root" );
        MakeCue( cue, 1 );
        AddFloat( cue, "VolumeMultiplier", 0.5f );
        CORE::CDataNode& random = MakeNode( nodes, 1, "SoundNodeRandom" );
        AddChildren( random, 2, 3 );
        AddFloats( random, "Weights", 1.0f, 3.0f );
        AddBool( random, "bRandomizeWithoutReplacement", false );
        CORE::CDataNode& mixer = MakeNode( nodes, 2, "SoundNodeMixer" );
        AddChildren( mixer, 4, 5 );
        AddFloats( mixer, "InputVolume", 1.0f, 0.25f );
        CORE::CDataNode& modulator = MakeNode( nodes, 3, "SoundNodeModulator" );
        AddChildren( modulator, 6 );
        AddFloat( modulator, "PitchMin", 0.8f );
        AddFloat( modulator, "PitchMax", 1.2f );
        CORE::CDataNode& looping = MakeNode( nodes, 6, "SoundNodeLooping" );
        AddChildren( looping, 7 );
        AddBool( looping, "bLoopIndefinitely", false );
        looping.AddChild( "LoopCount" )->SetValue( CORE::CVariant( (Int32) 3 ) );
        CORE::CDataNode& concatenator = MakeNode( nodes, 7, "SoundNodeConcatenator" );
        AddChildren( concatenator, 8, 4 );
        CORE::CDataNode& delay = MakeNode( nodes, 8, "SoundNodeDelay" );
        AddChildren( delay, 4 );
        AddFloat( delay, "DelayMin", 1.0f );
        AddFloat( delay, "DelayMax", 3.0f );
        MakeWavePlayer( nodes, 4, "/Game/A.A" );
        MakeWavePlayer( nodes, 5, "/Game/B.B" );

        AUDIO::CAudioFxDefinition definition;
        CORE::CString::StringVector notes, problems;
        ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
        ASSERT_TRUE( problems.empty() && notes.empty() && definition.variations.empty() );
        CORE::CString problem;
        definition.id = "cue";
        ASSERT_TRUE( definition.Validate( problem ) );
        ASSERT_TRUE( Near( 0.5f, definition.volume ) && Near( 1.0f, definition.pitch ) && !definition.spatial );

        const AUDIO::SAudioFxNode* root = NodeOf( definition, 0, AUDIO::AUDIOFXNODE_RANDOM );
        ASSERT_TRUE( GUCEF_NULL != root && 2 == root->children.size() && !root->withoutReplacement );
        ASSERT_TRUE( Near( 1.0f, root->ChildWeight( 0 ) ) && Near( 3.0f, root->ChildWeight( 1 ) ) );
        const AUDIO::SAudioFxNode* mix = NodeOf( definition, root->children[ 0 ], AUDIO::AUDIOFXNODE_MIXER );
        ASSERT_TRUE( GUCEF_NULL != mix && 2 == mix->children.size() && Near( 0.25f, mix->ChildWeight( 1 ) ) );
        const AUDIO::SAudioFxNode* a = NodeOf( definition, mix->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP );
        const AUDIO::SAudioFxNode* b = NodeOf( definition, mix->children[ 1 ], AUDIO::AUDIOFXNODE_CLIP );
        ASSERT_TRUE( GUCEF_NULL != a && "/Game/A.A.flac" == a->clip && Near( 0.5f, a->volume ) && 1 == a->loopCount );
        ASSERT_TRUE( GUCEF_NULL != b && "/Game/B.B.flac" == b->clip && 0 == b->loopCount );     // the wave loops
        const AUDIO::SAudioFxNode* mod = NodeOf( definition, root->children[ 1 ], AUDIO::AUDIOFXNODE_MODULATOR );
        ASSERT_TRUE( GUCEF_NULL != mod && Near( 0.8f, mod->pitchMin ) && Near( 1.2f, mod->pitchMax ) && Near( 0.95f, mod->volumeMin ) );
        const AUDIO::SAudioFxNode* loop = NodeOf( definition, mod->children[ 0 ], AUDIO::AUDIOFXNODE_LOOPING );
        ASSERT_TRUE( GUCEF_NULL != loop && 3 == loop->loopCount );
        const AUDIO::SAudioFxNode* sequence = NodeOf( definition, loop->children[ 0 ], AUDIO::AUDIOFXNODE_SEQUENCE );
        ASSERT_TRUE( GUCEF_NULL != sequence && 2 == sequence->children.size() );
        const AUDIO::SAudioFxNode* wait = NodeOf( definition, sequence->children[ 0 ], AUDIO::AUDIOFXNODE_DELAY );
        ASSERT_TRUE( GUCEF_NULL != wait && Near( 1.0f, wait->delayMin ) && Near( 3.0f, wait->delayMax ) );
        // a node shared by two parents is a node at each place
        ASSERT_TRUE( GUCEF_NULL != NodeOf( definition, wait->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP ) && GUCEF_NULL != NodeOf( definition, sequence->children[ 1 ], AUDIO::AUDIOFXNODE_CLIP ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: parameters (branch, switch, continuous modulator, parameter crossfade), enveloper curves, the oscillator, distance crossfade, doppler and quality level" )
    try
    {
        CTestCueServices services;
        CUnrealSoundCueGraph::TNodeMap nodes;
        CORE::CDataNode cue( "root" );
        MakeCue( cue, 1 );
        CORE::CDataNode& quality = MakeNode( nodes, 1, "SoundNodeQualityLevel" );
        AddChildren( quality, 2, 3 );
        CORE::CDataNode& branch = MakeNode( nodes, 2, "SoundNodeBranch" );
        AddText( branch, "BoolParameterName", "Indoors" );
        CORE::CDataNode* pins = branch.AddChild( "ChildNodes", GUCEF_DATATYPE_ARRAY );
        pins->AddChild( "0" )->SetValue( CORE::CVariant( (Int32) 4 ) );
        pins->AddChild( "1" )->SetValue( CORE::CVariant( (Int32) 0 ) );
        pins->AddChild( "2" )->SetValue( CORE::CVariant( (Int32) 5 ) );
        CORE::CDataNode& sw = MakeNode( nodes, 3, "SoundNodeSwitch" );
        AddText( sw, "IntParameterName", "Surface" );
        AddChildren( sw, 6, 7 );

        CORE::CDataNode& continuous = MakeNode( nodes, 4, "SoundNodeModulatorContinuous" );
        AddChildren( continuous, 10 );
        CORE::CDataNode* pitchParams = continuous.AddChild( "PitchModulationParams" );
        AddText( *pitchParams, "ParameterName", "Rpm" );
        AddFloat( *pitchParams, "MaxInput", 8000.0f );
        AddFloat( *pitchParams, "MinOutput", 0.5f );
        AddFloat( *pitchParams, "MaxOutput", 2.0f );
        CORE::CDataNode* volumeParams = continuous.AddChild( "VolumeModulationParams" );
        AddFloat( *volumeParams, "Default", 0.5f );         // no name: the default, mapped

        CORE::CDataNode& envelope = MakeNode( nodes, 5, "SoundNodeEnveloper" );
        AddChildren( envelope, 10 );
        CORE::CDataNode* keys = envelope.AddChild( "VolumeCurve" )->AddChild( "EditorCurveData" )->AddChild( "Keys", GUCEF_DATATYPE_ARRAY );
        AddKey( *keys, 0, 0.0f, 0.0f );           // linear up ...
        AddKey( *keys, 1, 1.0f, 1.0f );           // ... a step held ...
        AddKey( *keys, 2, 2.0f, 0.5f, 0.0f, 0.0f );
        AddBool( envelope, "bLoop", true );
        AddFloat( envelope, "LoopEnd", 2.0f );

        CORE::CDataNode& fade = MakeNode( nodes, 6, "SoundNodeParamCrossFade" );
        AddText( fade, "ParamName", "Speed" );
        AddChildren( fade, 10, 11 );
        CORE::CDataNode* inputs = fade.AddChild( "CrossFadeInput", GUCEF_DATATYPE_ARRAY );
        AddFloat( *inputs->AddChild( "0" ), "FadeOutDistanceEnd", 10.0f );
        AddFloat( *inputs->AddChild( "1" ), "FadeInDistanceStart", 5.0f );

        CORE::CDataNode& distance = MakeNode( nodes, 7, "SoundNodeDistanceCrossFade" );
        AddChildren( distance, 8 );
        CORE::CDataNode& doppler = MakeNode( nodes, 8, "SoundNodeDoppler" );
        AddFloat( doppler, "DopplerIntensity", 2.0f );
        AddChildren( doppler, 9 );
        CORE::CDataNode& oscillator = MakeNode( nodes, 9, "SoundNodeOscillator" );
        AddChildren( oscillator, 10 );
        AddBool( oscillator, "bModulateVolume", true );
        AddFloat( oscillator, "FrequencyMin", 4.0f );
        AddFloat( oscillator, "FrequencyMax", 6.0f );
        MakeWavePlayer( nodes, 10, "/Game/A.A" );
        MakeWavePlayer( nodes, 11, "/Game/B.B" );

        AUDIO::CAudioFxDefinition definition;
        CORE::CString::StringVector notes, problems;
        ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
        ASSERT_TRUE( problems.empty() && notes.empty() );
        CORE::CString problem;
        definition.id = "cue";
        ASSERT_TRUE( definition.Validate( problem ) );

        // the parameters the nodes read, declared once each without a default
        ASSERT_TRUE( 4 == definition.parameters.size() );
        const AUDIO::SAudioFxParameter* indoors = definition.FindParameter( "Indoors" );
        ASSERT_TRUE( GUCEF_NULL != indoors && AUDIO::AUDIOFXPARAMETER_BOOL == indoors->type && !indoors->hasDefault );
        ASSERT_TRUE( GUCEF_NULL != definition.FindParameter( "Surface" ) && AUDIO::AUDIOFXPARAMETER_INT == definition.FindParameter( "Surface" )->type );
        ASSERT_TRUE( GUCEF_NULL != definition.FindParameter( "Rpm" ) && GUCEF_NULL != definition.FindParameter( "Speed" ) );

        const AUDIO::SAudioFxNode* root = NodeOf( definition, 0, AUDIO::AUDIOFXNODE_QUALITY_LEVEL );
        ASSERT_TRUE( GUCEF_NULL != root && 2 == root->children.size() );
        // the empty pin of the branch keeps its place as a silent node
        const AUDIO::SAudioFxNode* b = NodeOf( definition, root->children[ 0 ], AUDIO::AUDIOFXNODE_BRANCH );
        ASSERT_TRUE( GUCEF_NULL != b && "Indoors" == b->parameter && 3 == b->children.size() );
        const AUDIO::SAudioFxNode* silent = NodeOf( definition, b->children[ 1 ], AUDIO::AUDIOFXNODE_MIXER );
        ASSERT_TRUE( GUCEF_NULL != silent && silent->children.empty() );
        const AUDIO::SAudioFxNode* cm = NodeOf( definition, b->children[ 0 ], AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR );
        ASSERT_TRUE( GUCEF_NULL != cm && "Rpm" == cm->pitchParam.parameter && Near( 1.25f, cm->pitchParam.Map( 4000.0f ) ) );
        ASSERT_TRUE( cm->volumeParam.parameter.IsNULLOrEmpty() && Near( 0.5f, cm->volumeParam.Map( cm->volumeParam.defaultValue ) ) );
        const AUDIO::SAudioFxNode* env = NodeOf( definition, b->children[ 2 ], AUDIO::AUDIOFXNODE_ENVELOPER );
        ASSERT_TRUE( GUCEF_NULL != env && env->envelope.loop && Near( 2.0f, env->envelope.loopEnd ) && 3 == env->envelope.volume.GetKeyCount() );
        ASSERT_TRUE( Near( 0.5f, env->envelope.volume.Evaluate( 0.5f ) ) && Near( 1.0f, env->envelope.volume.Evaluate( 1.5f ) ) );

        const AUDIO::SAudioFxNode* s = NodeOf( definition, root->children[ 1 ], AUDIO::AUDIOFXNODE_SWITCH );
        ASSERT_TRUE( GUCEF_NULL != s && "Surface" == s->parameter && 2 == s->children.size() );
        const AUDIO::SAudioFxNode* pf = NodeOf( definition, s->children[ 0 ], AUDIO::AUDIOFXNODE_PARAM_CROSSFADE );
        ASSERT_TRUE( GUCEF_NULL != pf && "Speed" == pf->parameter && 2 == pf->crossFades.size() );
        ASSERT_TRUE( Near( 10.0f, pf->crossFades[ 0 ].fadeOutEnd ) && Near( 5.0f, pf->crossFades[ 1 ].fadeInStart ) && Near( 1.0f, pf->crossFades[ 1 ].volume ) );
        const AUDIO::SAudioFxNode* df = NodeOf( definition, s->children[ 1 ], AUDIO::AUDIOFXNODE_DISTANCE_CROSSFADE );
        ASSERT_TRUE( GUCEF_NULL != df && 1 == df->children.size() && 1 == df->crossFades.size() );
        const AUDIO::SAudioFxNode* d = NodeOf( definition, df->children[ 0 ], AUDIO::AUDIOFXNODE_DOPPLER );
        ASSERT_TRUE( GUCEF_NULL != d && Near( 2.0f, d->dopplerFactor ) );
        const AUDIO::SAudioFxNode* o = NodeOf( definition, d->children[ 0 ], AUDIO::AUDIOFXNODE_OSCILLATOR );
        // the source counts its frequency in half cycles per second
        ASSERT_TRUE( GUCEF_NULL != o && o->oscillator.modulateVolume && Near( 2.0f, o->oscillator.frequencyMin ) && Near( 3.0f, o->oscillator.frequencyMax ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: the settings of the cue (attenuation asset, sound class and its parent, concurrency, priority), an attenuation node, nodes without a counterpart and waves that cannot be converted" )
    try
    {
        CTestCueServices services;
        {
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            AddObject( cue, "AttenuationSettings", -1, "/Game/Far.Far" );
            AddObject( cue, "SoundClassObject", -2, "/Game/Sfx.Sfx" );
            AddObject( *cue.AddChild( "ConcurrencySet", GUCEF_DATATYPE_ARRAY ), "0", -3, "/Game/Limit.Limit" );
            AddFloat( cue, "Priority", 2.5f );
            CORE::CDataNode& attenuation = MakeNode( nodes, 1, "SoundNodeAttenuation" );
            AddChildren( attenuation, 2 );
            AddBool( attenuation, "bOverrideAttenuation", true );
            AddFloat( *attenuation.AddChild( "AttenuationOverrides" ), "FalloffDistance", 900.0f );
            CORE::CDataNode& random = MakeNode( nodes, 2, "SoundNodeRandom" );
            AddChildren( random, 5, 3 );
            CORE::CDataNode& mature = MakeNode( nodes, 5, "SoundNodeMature" );
            AddChildren( mature, 4, 3 );
            MakeWavePlayer( nodes, 3, "/Game/Missing.Missing" );
            MakeWavePlayer( nodes, 4, "/Game/A.A" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            // the cue: natural sound attenuation, volume 0.75 (the default multiplier) x 0.5 x 0.8, pitch 2, category, concurrency group
            ASSERT_TRUE( definition.spatial && MATH::DISTANCEMODEL_CURVE == definition.attenuation.distance.GetModel() );
            ASSERT_TRUE( Near( 0.3f, definition.volume ) && Near( 2.0f, definition.pitch ) && "Sfx" == definition.category );
            ASSERT_TRUE( 3 == definition.maxInstances && AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW == definition.resolution && "/Game/Limit.Limit" == definition.concurrencyGroup );
            ASSERT_TRUE( Near( 0.5f, definition.concurrencyVolumeScale ) && 250 == definition.priority );
            // the attenuation node; the node without a counterpart is its first child; the wave that fails is left out of the random node
            const AUDIO::SAudioFxNode* node = NodeOf( definition, 0, AUDIO::AUDIOFXNODE_ATTENUATION );
            ASSERT_TRUE( GUCEF_NULL != node && node->spatial && Near( 1300.0f, node->attenuation.distance.GetMaxDistance() ) );
            ASSERT_TRUE( HasNote( notes, "SoundNodeMature" ) && 1 == problems.size() );
            const AUDIO::SAudioFxNode* pick = NodeOf( definition, node->children[ 0 ], AUDIO::AUDIOFXNODE_RANDOM );
            ASSERT_TRUE( GUCEF_NULL != pick && 1 == pick->children.size() && GUCEF_NULL != NodeOf( definition, pick->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP ) );
        }
        {
            // no wave converts, no first node, a node that is not in the package: nothing to play
            CUnrealSoundCueGraph::TNodeMap nodes;
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            MakeWavePlayer( nodes, 1, "/Game/Missing.Missing" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
            MakeCue( cue, 9 );
            problems.clear();
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
            CORE::CDataNode noFirst( "root" );
            problems.clear();
            ASSERT_FALSE( CUnrealSoundCueGraph::Map( noFirst, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( !problems.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound cue graph: every entry of the ConcurrencySet is a group of the effect, bLimitToOwner makes it per owner, and a set that cannot be read is reported" )
    try
    {
        CTestCueServices services;
        CUnrealSoundCueGraph::TNodeMap nodes;
        MakeWavePlayer( nodes, 1, "/Game/A.A" );
        {
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode* set = cue.AddChild( "ConcurrencySet", GUCEF_DATATYPE_ARRAY );
            AddObject( *set, "0", -3, "/Game/Limit.Limit" );
            AddObject( *set, "1", -4, "/Game/Owner.Owner" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( 2 == definition.concurrencyGroups.size() && problems.empty() && !HasNote( notes, "first" ) && !HasNote( notes, "owner" ) );
            const AUDIO::SAudioFxConcurrencyGroup& first = definition.concurrencyGroups[ 0 ];
            const AUDIO::SAudioFxConcurrencyGroup& second = definition.concurrencyGroups[ 1 ];
            ASSERT_TRUE( "/Game/Limit.Limit" == first.id && 3 == first.maxInstances && AUDIO::AUDIOFXRESOLUTION_PREVENT_NEW == first.resolution && Near( 0.5f, first.volumeScale ) && !first.perOwner );
            ASSERT_TRUE( "/Game/Owner.Owner" == second.id && 2 == second.maxInstances && AUDIO::AUDIOFXRESOLUTION_STOP_OLDEST == second.resolution && Near( 0.25f, second.retriggerTime ) && second.perOwner );
            // the single members hold the first group
            ASSERT_TRUE( "/Game/Limit.Limit" == definition.concurrencyGroup && 3 == definition.maxInstances );
            CORE::CString problem;
            ASSERT_TRUE( definition.Validate( problem ) );
        }
        {
            // one entry that is per owner: a list of one; an entry that cannot be read is left out and reported
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            CORE::CDataNode* set = cue.AddChild( "ConcurrencySet", GUCEF_DATATYPE_ARRAY );
            AddObject( *set, "0", -4, "/Game/Owner.Owner" );
            AddObject( *set, "1", -5, "/Game/Missing.Missing" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( 1 == definition.concurrencyGroups.size() && definition.concurrencyGroups[ 0 ].perOwner && 1 == problems.size() );
        }
        {
            // one entry that is not per owner stays in the single members
            CORE::CDataNode cue( "root" );
            MakeCue( cue, 1 );
            AddObject( *cue.AddChild( "ConcurrencySet", GUCEF_DATATYPE_ARRAY ), "0", -3, "/Game/Limit.Limit" );
            AUDIO::CAudioFxDefinition definition;
            CORE::CString::StringVector notes, problems;
            ASSERT_TRUE( CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems ) );
            ASSERT_TRUE( definition.concurrencyGroups.empty() && 3 == definition.maxInstances && "/Game/Limit.Limit" == definition.concurrencyGroup );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sound concurrency: a SoundConcurrency package becomes a soundConcurrency data object with the group of its sounds, and the usage in the import is reported" )
    try
    {
        CTestPackageWriter writer( -9, 522, 1012 );
        writer.packageName = "/Game/Sound/SC_Limit";
        const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
        const Int32 concurrencyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SoundConcurrency" );
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen s = p.Begin( "Concurrency", CTestType( "StructProperty", CTestType( "SoundConcurrencySettings", CTestType( "/Script/Engine" ) ) ) );
        CTestPropertyWriter::SOpen o = p.Begin( "MaxCount", CTestType( "IntProperty" ) );
        body.I32( 4 );
        p.End( o );
        o = p.Begin( "bLimitToOwner", CTestType( "BoolProperty" ), true );
        p.End( o );
        o = p.Begin( "ResolutionRule", CTestType( "EnumProperty", CTestType( "EMaxConcurrentResolutionRule" ), CTestType( "ByteProperty" ) ) );
        writer.names.WriteName( body, "EMaxConcurrentResolutionRule::StopQuietest" );
        p.End( o );
        o = p.Begin( "RetriggerTime", CTestType( "FloatProperty" ) );
        body.F32( 0.5f );
        p.End( o );
        p.None();
        p.End( s );
        p.None();
        writer.AddExport( concurrencyClass, 0, "SC_Limit", body );
        GUCEF::vector< UInt8 > bytes;
        writer.Build( bytes );

        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "soundconcurrency" ) );
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( CUnrealSoundConcurrencyConverter::AddToScene( package, 0, "Content/Sound/SC_Limit.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() );
        const ASSETCONVERTER::CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "SC_Limit" == object.name && ASSETCONVERTER::CAssetDataObject::KindSoundConcurrency == object.kind && "SoundConcurrency" == object.className );
        ASSERT_TRUE( "/Game/Sound/SC_Limit.SC_Limit" == object.payload.GetAttributeValueOrChildValueByName( "id" ).AsString() );
        ASSERT_TRUE( 4 == object.payload.GetAttributeValueOrChildValueByName( "maxInstances" ).AsUInt32( 0, true ) );
        ASSERT_TRUE( CORE::CString( AUDIO::CAudioFxDefinition::ResolutionToString( AUDIO::AUDIOFXRESOLUTION_STOP_QUIETEST ) ) == object.payload.GetAttributeValueOrChildValueByName( "resolution" ).AsString() );
        ASSERT_TRUE( object.payload.GetAttributeValueOrChildValueByName( "perOwner" ).AsBool( false, true ) );
        ASSERT_TRUE( Near( 0.5f, object.payload.GetAttributeValueOrChildValueByName( "retriggerTime" ).AsFloat32( 0.0f, true ) ) );

        // two sounds of the import name it
        ASSETCONVERTER::CAssetAudioEffect first;
        first.name = "A";
        first.definition.id = "A";
        first.definition.concurrencyGroup = "/Game/Sound/SC_Limit.SC_Limit";
        ASSETCONVERTER::CAssetAudioEffect other;
        other.name = "B";
        other.definition.id = "B";
        scene.audioEffects.push_back( first );
        scene.audioEffects.push_back( other );
        CUnrealSoundConcurrencyConverter::ReportUsage( scene, report );
        bool found = false;
        const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
        for ( size_t e=0; e<entries.size(); ++e )
            for ( size_t i=0; i<entries[ e ].items.size(); ++i )
                if ( entries[ e ].items[ i ].message.HasSubstr( "used by 1 sound(s)" ) >= 0 )
                    found = true;
        ASSERT_TRUE( found );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MetaSound: the graph from the audio output back (wave players, crossfade over a mapped parameter, limiter), the graph inputs as parameters and the notes of what is not carried" )
    try
    {
        CTestCueServices services;
        CORE::CDataNode source( "root" );
        MakeMetaSound( source, METASOUND_ENGINE );
        AUDIO::CAudioFxDefinition definition;
        CORE::CString::StringVector notes, problems;
        const bool mapped = CUnrealSoundCueGraph::MapMetaSound( source, services, definition, notes, problems );
        for ( size_t p=0; p<problems.size(); ++p )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MetaSound problem: " + problems[ p ] );
        ASSERT_TRUE( mapped && problems.empty() );
        if ( !mapped )
            throw 1;        // the nodes below are not there
        ASSERT_TRUE( Near( definition.volume, 0.5f ) );
        ASSERT_TRUE( 1 == definition.parameters.size() && "Speed" == definition.parameters[ 0 ].name );
        ASSERT_TRUE( definition.parameters[ 0 ].hasDefault && Near( definition.parameters[ 0 ].defaultValue, 0.25f ) );
        ASSERT_TRUE( AUDIO::AUDIOFXPARAMETER_FLOAT == definition.parameters[ 0 ].type );

        // the crossfade: idle at full volume up to Speed 0, gone at 0.5; drive the other way round
        const AUDIO::SAudioFxNode* fade = NodeOf( definition, 0, AUDIO::AUDIOFXNODE_PARAM_CROSSFADE );
        ASSERT_TRUE( GUCEF_NULL != fade && "Speed" == fade->parameter && 2 == fade->children.size() && 2 == fade->crossFades.size() );
        ASSERT_TRUE( Near( fade->crossFades[ 0 ].Gain( -1.0f ), 1.0f ) && Near( fade->crossFades[ 0 ].Gain( 0.25f ), 0.5f ) && Near( fade->crossFades[ 0 ].Gain( 0.5f ), 0.0f ) );
        ASSERT_TRUE( Near( fade->crossFades[ 1 ].Gain( 0.0f ), 0.0f ) && Near( fade->crossFades[ 1 ].Gain( 0.25f ), 0.5f ) && Near( fade->crossFades[ 1 ].Gain( 5.0f ), 1.0f ) );

        // the idle loop under the limiter, its pitch shift of an octave
        const AUDIO::SAudioFxNode* gain = NodeOf( definition, fade->children[ 0 ], AUDIO::AUDIOFXNODE_LIMITER );
        ASSERT_TRUE( GUCEF_NULL != gain && 1 == gain->children.size() );
        ASSERT_TRUE( Near( gain->limiter.inputGainDb, -6.0f ) && Near( gain->limiter.thresholdDb, -3.0f ) && Near( gain->limiter.releaseTime, 0.25f ) );
        ASSERT_TRUE( Near( gain->limiter.kneeWidthDb, 0.0f ) && Near( gain->limiter.attackTime, 0.0f ) && Near( gain->limiter.lookAheadTime, 0.01f ) && Near( gain->limiter.outputGainDb, 0.0f ) );
        const AUDIO::SAudioFxNode* idle = NodeOf( definition, gain->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP );
        ASSERT_TRUE( GUCEF_NULL != idle && "/Game/A.A.flac" == idle->clip && 0 == idle->loopCount && Near( idle->pitch, 2.0f ) );
        ASSERT_TRUE( 0 == idle->channel );      // the left channel of the wave, on both outputs

        // the drive loop: its pitch follows Speed in semitones
        const AUDIO::SAudioFxNode* shift = NodeOf( definition, fade->children[ 1 ], AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR );
        ASSERT_TRUE( GUCEF_NULL != shift && "Speed" == shift->pitchParam.parameter && shift->pitchParam.semitones );
        ASSERT_TRUE( shift->volumeParam.parameter.IsNULLOrEmpty() && Near( shift->volumeParam.Map( shift->volumeParam.defaultValue ), 1.0f ) );
        ASSERT_TRUE( Near( shift->pitchParam.Map( 0.0f ), 0.5f ) && Near( shift->pitchParam.Map( 1.0f ), 1.0f ) );
        ASSERT_TRUE( Near( shift->pitchParam.Map( shift->pitchParam.defaultValue ), powf( 2.0f, -9.0f / 12.0f ) ) );
        const AUDIO::SAudioFxNode* drive = NodeOf( definition, shift->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP );
        ASSERT_TRUE( GUCEF_NULL != drive && "/Game/B.B.flac" == drive->clip && 0 == drive->loopCount && 0 == drive->channel );

        CORE::CString problem;
        ASSERT_TRUE( definition.Validate( problem ) );
        ASSERT_FALSE( HasNote( notes, "limiting" ) || HasNote( notes, "linear" ) || HasNote( notes, "limiter" ) );
        ASSERT_FALSE( HasNote( notes, "channel" ) );

        // the left and right channel of a wave through twin limiters to the left and right output: the wave in stereo
        {
            CORE::CDataNode stereo( "root" );
            MakeMetaSound( stereo, METASOUND_STEREO );
            AUDIO::CAudioFxDefinition paired;
            CORE::CString::StringVector pairedNotes, pairedProblems;
            ASSERT_TRUE( CUnrealSoundCueGraph::MapMetaSound( stereo, services, paired, pairedNotes, pairedProblems ) );
            const AUDIO::SAudioFxNode* limiter = NodeOf( paired, 0, AUDIO::AUDIOFXNODE_LIMITER );
            ASSERT_TRUE( GUCEF_NULL != limiter && 1 == limiter->children.size() && Near( limiter->limiter.kneeWidthDb, 10.0f ) );
            const AUDIO::SAudioFxNode* wave = NodeOf( paired, limiter->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP );
            ASSERT_TRUE( GUCEF_NULL != wave && "/Game/A.A.flac" == wave->clip && -1 == wave->channel );
            ASSERT_FALSE( HasNote( pairedNotes, "channels" ) );
            ASSERT_TRUE( 2 == paired.nodes.size() );
        }

        // unrelated signals on the left and right output: the left one plays, as one channel, and that is noted
        {
            CORE::CDataNode unrelated( "root" );
            MakeMetaSound( unrelated, METASOUND_UNRELATED );
            AUDIO::CAudioFxDefinition left;
            CORE::CString::StringVector leftNotes, leftProblems;
            ASSERT_TRUE( CUnrealSoundCueGraph::MapMetaSound( unrelated, services, left, leftNotes, leftProblems ) );
            const AUDIO::SAudioFxNode* limiter = NodeOf( left, 0, AUDIO::AUDIOFXNODE_LIMITER );
            ASSERT_TRUE( GUCEF_NULL != limiter && 1 == limiter->children.size() );
            const AUDIO::SAudioFxNode* wave = NodeOf( left, limiter->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP );
            ASSERT_TRUE( GUCEF_NULL != wave && "/Game/A.A.flac" == wave->clip && 0 == wave->channel );
            ASSERT_TRUE( HasNote( leftNotes, "unrelated" ) );
        }

        // a limiter over the sum of two waves limits each of them on its own, and says so
        {
            CORE::CDataNode summed( "root" );
            MakeMetaSound( summed, METASOUND_LIMIT_SUM );
            AUDIO::CAudioFxDefinition sum;
            CORE::CString::StringVector sumNotes, sumProblems;
            ASSERT_TRUE( CUnrealSoundCueGraph::MapMetaSound( summed, services, sum, sumNotes, sumProblems ) );
            ASSERT_TRUE( GUCEF_NULL != NodeOf( sum, 0, AUDIO::AUDIOFXNODE_LIMITER ) );
            ASSERT_TRUE( HasNote( sumNotes, "on its own" ) );
        }

        // a threshold that follows a parameter takes its default, and says so
        {
            CORE::CDataNode followed( "root" );
            MakeMetaSound( followed, METASOUND_LIMIT_PARAM );
            AUDIO::CAudioFxDefinition param;
            CORE::CString::StringVector paramNotes, paramProblems;
            ASSERT_TRUE( CUnrealSoundCueGraph::MapMetaSound( followed, services, param, paramNotes, paramProblems ) );
            ASSERT_TRUE( HasNote( paramNotes, "follows a parameter" ) );
        }

        // a constant crossfade value is a mixer; a node without a counterpart passes its audio on
        {
            CORE::CDataNode constant( "root" );
            MakeMetaSound( constant, METASOUND_CONSTANT );
            AUDIO::CAudioFxDefinition mixed;
            CORE::CString::StringVector mixedNotes, mixedProblems;
            ASSERT_TRUE( CUnrealSoundCueGraph::MapMetaSound( constant, services, mixed, mixedNotes, mixedProblems ) );
            const AUDIO::SAudioFxNode* mixer = NodeOf( mixed, 0, AUDIO::AUDIOFXNODE_MIXER );
            ASSERT_TRUE( GUCEF_NULL != mixer && 2 == mixer->childWeights.size() );
            ASSERT_TRUE( Near( mixer->childWeights[ 0 ], 0.25f ) && Near( mixer->childWeights[ 1 ], 0.75f ) );
            ASSERT_TRUE( GUCEF_NULL != NodeOf( mixed, mixer->children[ 0 ], AUDIO::AUDIOFXNODE_CLIP ) );
            ASSERT_TRUE( HasNote( mixedNotes, "UE.Compressor has no counterpart" ) );
        }

        // no document, nothing on the output: nothing plays
        {
            AUDIO::CAudioFxDefinition none;
            CORE::CString::StringVector noneNotes, noneProblems;
            CORE::CDataNode empty( "root" );
            ASSERT_FALSE( CUnrealSoundCueGraph::MapMetaSound( empty, services, none, noneNotes, noneProblems ) );
            ASSERT_TRUE( !noneProblems.empty() );
            CORE::CDataNode silent( "root" );
            MakeMetaSound( silent, METASOUND_NO_OUTPUT );
            noneProblems.clear();
            ASSERT_FALSE( CUnrealSoundCueGraph::MapMetaSound( silent, services, none, noneNotes, noneProblems ) );
            ASSERT_TRUE( !noneProblems.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL: SoundWave, SoundCue, MetaSoundSource and SoundAttenuation to audio effects and lossless audio files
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

#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "CDynamicBufferAccess.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefAUDIO_CAudioGlobal.h"
#include "gucefAUDIO_CAudioCodecRegistry.h"
#include "gucefAUDIO_CIAudioCodec.h"
#include "gucefAUDIO_CAudioClip.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetConverterLib_CAssetReference.h"
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"

#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"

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

namespace {

static const char* const SourceName = "unreal";
static const UInt32 MaxCueDepth = 24;           /**< nodes inside nodes, deeper is a loop */

/* The settings the Limiter node of a MetaSound source does not expose (MetasoundLimiterNode and FDynamicsProcessor of UE 5) */
static const Float32 UnrealLimiterSoftKneeDb = 10.0f;   /**< knee width of the Soft knee mode */
static const Float32 UnrealLimiterLookAhead = 0.010f;   /**< seconds of lookahead of the dynamics processor */
static const Float32 UnrealLimiterAttack = 0.0f;        /**< seconds: the limiter follows a rising peak at once */

/** The object path an object or soft object reference property holds; empty for a reference to nothing */
static CORE::CString
ReferencePathOf( const CORE::CDataNode* node )
{
    if ( GUCEF_NULL == node )
        return CORE::CString::Empty;
    const CORE::CDataNode::TKeyValuePair* resolved = node->GetAttribute( "path" );
    if ( GUCEF_NULL != resolved )
        return resolved->second.AsString( CORE::CString::Empty );
    const CORE::CString value = node->GetValue().AsString( CORE::CString::Empty, true );
    return value.HasChar( '/' ) >= 0 ? value : CORE::CString::Empty;
}

/** The name of an object path: the text after the last dot, else after the last slash */
static CORE::CString
ObjectNameOf( const CORE::CString& objectPath )
{
    Int32 cut = objectPath.HasChar( '.', false );
    if ( cut < 0 )
        cut = objectPath.HasChar( '/', false );
    return cut < 0 ? objectPath : objectPath.SubstrFromRange( (UInt32) cut + 1, objectPath.Length() );
}

/** The export of a package that is a SoundWave or SoundCue (by class) and has the name of the object path; else the first of the class */
static Int32
FindSoundExport( const CUnrealPackage& package, const CORE::CString& objectPath, const char* const* classes )
{
    const CORE::CString name = ObjectNameOf( objectPath );
    Int32 first = -1;
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        const CUnrealObjectExport& object = package.GetExports()[ e ];
        if ( !object.outerIndex.IsNull() )
            continue;
        const CORE::CString className = package.GetClassName( object );
        bool wanted = false;
        for ( UInt32 c=0; GUCEF_NULL != classes[ c ]; ++c )
            wanted = wanted || className == classes[ c ];
        if ( !wanted )
            continue;
        if ( object.objectName == name )
            return (Int32) e;
        if ( first < 0 )
            first = (Int32) e;
    }
    return first;
}

static const char* const WaveClasses[] = { "SoundWave", GUCEF_NULL };
static const char* const SoundClasses[] = { "SoundWave", "SoundCue", "MetaSoundSource", GUCEF_NULL };

/** The services of a sound of a package: the waves and the assets through the resolver, cached by object path */
class CPackageCueServices : public CIUnrealSoundCueServices
{
    public:

    CPackageCueServices( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CConversionReport* report )
        : m_resolver( resolver ), m_provider( provider ), m_folder( folder ), m_report( report ), m_waves(), m_failed(), m_assets()
    {
    }

    virtual bool GetWave( const CORE::CString& objectPath, SWave& wave ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TWaveMap::const_iterator found = m_waves.find( objectPath );
        if ( found != m_waves.end() )
        {
            wave = (*found).second;
            return true;
        }
        if ( m_failed.find( objectPath ) != m_failed.end() )
            return false;
        m_failed.insert( objectPath );
        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesSound, vfsPath ) )
        {
            Warn( objectPath, "The sound is not in the pack (engine or plugin content, or another pack)" );
            return false;
        }
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            Warn( objectPath, "The package of the sound cannot be read: " + package.GetError() );
            return false;
        }
        const Int32 index = FindSoundExport( package, objectPath, WaveClasses );
        if ( index < 0 )
        {
            Warn( objectPath, "The package holds no SoundWave" );
            return false;
        }
        CUnrealSoundWaveReader reader;
        CUnrealSoundWaveReader::SSoundSource source;
        CORE::CDynamicBuffer file;
        bool providerMissing = false;
        CORE::CString clip, note, error;
        if ( !reader.Read( package, (UInt32) index, source ) || !reader.ReadAudioFile( package, m_provider, source, file, providerMissing ) )
        {
            if ( GUCEF_NULL != m_report )
                m_report->AddSkipped( SourceName, objectPath, "The sound is not converted: " + reader.GetError() );
            return false;
        }
        if ( !CUnrealSoundConverter::WriteLosslessAudio( file, m_folder, source.name, clip, note, error ) )
        {
            Warn( objectPath, "The sound cannot be converted: " + error );
            return false;
        }
        if ( !note.IsNULLOrEmpty() && GUCEF_NULL != m_report )
            m_report->AddApproximation( SourceName, objectPath, note );
        if ( GUCEF_NULL != m_report )
            m_report->AddOutputFile( clip, CORE::CString::StringVector() );
        wave = SWave();
        wave.clip = clip;
        wave.volume = source.volume;
        wave.pitch = source.pitch;
        wave.looping = source.looping;
        m_failed.erase( objectPath );
        m_waves[ objectPath ] = wave;
        return true;
    }

    virtual bool GetAsset( const CORE::CString& objectPath, const CORE::CString& className, CORE::CDataNode& properties ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TAssetMap::const_iterator found = m_assets.find( objectPath );
        if ( found != m_assets.end() )
        {
            properties = (*found).second;
            return true;
        }
        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
            return false;
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
            return false;
        const char* const classes[] = { className.C_String(), GUCEF_NULL };
        const Int32 index = FindSoundExport( package, objectPath, classes );
        if ( index < 0 )
            return false;
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader propertyReader( package );
        if ( !package.OpenExportRange( (UInt32) index, reader ) || !propertyReader.ReadExport( reader, root, className ) )
            return false;
        m_assets[ objectPath ] = root;
        properties = root;
        return true;
    }

    private:

    void Warn( const CORE::CString& subject, const CORE::CString& message )
    {
        if ( GUCEF_NULL != m_report )
            m_report->AddWarning( SourceName, subject, message );
    }

    typedef GUCEF::map< CORE::CString, SWave > TWaveMap;
    typedef GUCEF::map< CORE::CString, CORE::CDataNode > TAssetMap;

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    CORE::CString m_folder;
    ASSETCONVERTER::CConversionReport* m_report;
    TWaveMap m_waves;
    CORE::CString::StringSet m_failed;
    TAssetMap m_assets;
};

/*-------------------------------------------------------------------------*/

/** The name of an FName property; empty for none */
CORE::CString
NameOf( const CUnrealObjectProperties& values, const char* path )
{GUCEF_TRACE;

    const CORE::CString name = values.GetString( path );
    return "None" == name ? CORE::CString::Empty : name;
}

/*-------------------------------------------------------------------------*/

/** The value of an enum property without its scope ("EAttenuationShape::Box" and "Box" give "Box") */
CORE::CString
EnumValueOf( const CUnrealObjectProperties& values, const char* path, const char* defaultValue )
{GUCEF_TRACE;

    CORE::CString value = values.GetString( path, defaultValue );
    const Int32 scope = value.HasSubstr( "::", false );
    if ( scope >= 0 )
        value = value.CutChars( (UInt32) scope + 2, true );
    return value;
}

/*-------------------------------------------------------------------------*/

/** The decibels of a linear gain, -120 for silence */
Float32
ToDecibels( Float32 gain )
{
    return gain > 1e-6f ? 20.0f * log10f( gain ) : -120.0f;
}

/*-------------------------------------------------------------------------*/

/** The graph of a cue, built node by node from FirstNode down */
class CCueGraphBuilder
{
    public:

    CCueGraphBuilder( const CUnrealSoundCueGraph::TNodeMap& nodes, CIUnrealSoundCueServices& services, AUDIO::CAudioFxDefinition& out,
                      CORE::CString::StringVector& notes, CORE::CString::StringVector& problems )
        : m_nodes( nodes ), m_services( services ), m_out( out ), m_notes( notes ), m_problems( problems ), m_clips( 0 ), m_noted()
    {
    }

    UInt32 GetClipCount( void ) const { return m_clips; }

    /** Adds the node 'id' and its subtree; its index, -1 when nothing of it could be taken */
    Int32 Build( Int32 id, UInt32 depth )
    {GUCEF_TRACE;

        if ( 0 == id )
            return -1;
        if ( depth > MaxCueDepth )
        {
            m_problems.push_back( "The nodes of the cue nest deeper than " + CORE::UInt32ToString( MaxCueDepth ) + " levels" );
            return -1;
        }
        if ( m_out.nodes.size() >= AUDIO::CAudioFxDefinition::MaxNodes )
        {
            m_problems.push_back( "The cue has more than " + CORE::UInt32ToString( AUDIO::CAudioFxDefinition::MaxNodes ) + " nodes once shared nodes are counted at each place" );
            return -1;
        }
        CUnrealSoundCueGraph::TNodeMap::const_iterator found = m_nodes.find( id );
        if ( found == m_nodes.end() )
        {
            m_problems.push_back( "The cue refers to a node (" + CORE::Int32ToString( id ) + ") that is not in its package" );
            return -1;
        }
        const CORE::CDataNode& node = (*found).second;
        const CORE::CString className = node.GetAttributeValue( "class" ).AsString();
        const CUnrealObjectProperties values( node );

        // the children, in order; empty pins are 0
        GUCEF::vector< Int32 > children;
        const CORE::CDataNode* childNodes = node.FindChild( "ChildNodes" );
        for ( const CORE::CDataNode* child = GUCEF_NULL != childNodes ? childNodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != child; child = child->GetNext() )
            children.push_back( child->GetValue().AsInt32( 0, true ) );

        AUDIO::SAudioFxNode graphNode;
        graphNode.name = node.GetAttributeValue( "name" ).AsString( className, true );
        bool keepPins = false;          // children keep their position (branch, switch, quality level): an empty pin is an empty mixer
        bool weighted = false;          // the children carry a weight or an input volume from 'weightsName'
        const char* weightsName = GUCEF_NULL;
        bool fading = false;            // a crossfade per child, from 'crossFades' when it has one
        const CORE::CDataNode* crossFades = GUCEF_NULL;

        if ( "SoundNodeWavePlayer" == className )
        {
            CORE::CString wavePath = ReferencePathOf( node.FindChild( "SoundWave" ) );
            if ( wavePath.IsNULLOrEmpty() )
                wavePath = ReferencePathOf( node.FindChild( "SoundWaveAssetPtr" ) );
            if ( wavePath.IsNULLOrEmpty() )
            {
                m_problems.push_back( "A sound wave player of the cue plays no sound" );
                return -1;
            }
            CIUnrealSoundCueServices::SWave wave;
            if ( !m_services.GetWave( wavePath, wave ) )
            {
                m_problems.push_back( "The sound " + wavePath + " cannot be converted" );
                return -1;
            }
            graphNode.kind = AUDIO::AUDIOFXNODE_CLIP;
            graphNode.clip = wave.clip;
            graphNode.volume = wave.volume;
            graphNode.pitch = wave.pitch;
            graphNode.loopCount = ( values.GetBool( "bLooping", false ) || wave.looping ) ? 0 : 1;
            ++m_clips;
            return Add( graphNode );
        }
        if ( "SoundNodeRandom" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_RANDOM;
            graphNode.withoutReplacement = values.GetBool( "bRandomizeWithoutReplacement", true );
            if ( values.GetInt32( "PreselectAtLevelLoad", 0 ) > 0 )
                Note( "PreselectAtLevelLoad", "the random node preselects " + CORE::Int32ToString( values.GetInt32( "PreselectAtLevelLoad", 0 ) ) + " children when a level loads in the source: every child can play" );
            weighted = true;
            weightsName = "Weights";
        }
        else
        if ( "SoundNodeMixer" == className || "SoundNodeConcatenator" == className )
        {
            graphNode.kind = "SoundNodeMixer" == className ? AUDIO::AUDIOFXNODE_MIXER : AUDIO::AUDIOFXNODE_SEQUENCE;
            weighted = true;
            weightsName = "InputVolume";
        }
        else
        if ( "SoundNodeModulator" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_MODULATOR;
            graphNode.pitchMin = (Float32) values.GetDouble( "PitchMin", 0.95 );
            graphNode.pitchMax = (Float32) values.GetDouble( "PitchMax", 1.05 );
            graphNode.volumeMin = (Float32) values.GetDouble( "VolumeMin", 0.95 );
            graphNode.volumeMax = (Float32) values.GetDouble( "VolumeMax", 1.05 );
        }
        else
        if ( "SoundNodeModulatorContinuous" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR;
            ReadParamMap( values, "VolumeModulationParams", graphNode.volumeParam );
            ReadParamMap( values, "PitchModulationParams", graphNode.pitchParam );
        }
        else
        if ( "SoundNodeLooping" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_LOOPING;
            graphNode.loopCount = values.GetBool( "bLoopIndefinitely", true ) ? 0 : (UInt32) std::max( 1, values.GetInt32( "LoopCount", 1 ) );
        }
        else
        if ( "SoundNodeDelay" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_DELAY;
            graphNode.delayMin = (Float32) values.GetDouble( "DelayMin", 0.0 );
            graphNode.delayMax = (Float32) values.GetDouble( "DelayMax", 0.0 );
            if ( graphNode.delayMax < graphNode.delayMin )
                graphNode.delayMax = graphNode.delayMin;
        }
        else
        if ( "SoundNodeEnveloper" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_ENVELOPER;
            AUDIO::SAudioFxEnvelope& envelope = graphNode.envelope;
            CUnrealSoundConverter::ReadRichCurve( FindCurve( node, "VolumeCurve" ), envelope.volume );
            CUnrealSoundConverter::ReadRichCurve( FindCurve( node, "PitchCurve" ), envelope.pitch );
            if ( GUCEF_NULL != node.FindChild( "VolumeInterpCurve" ) || GUCEF_NULL != node.FindChild( "PitchInterpCurve" ) )
                Note( "InterpCurve", "the enveloper has curves of the distribution form of old engines: they are not read, the factor is 1" );
            envelope.loop = values.GetBool( "bLoop", false );
            envelope.loopForever = values.GetBool( "bLoopIndefinitely", false );
            envelope.loopCount = (UInt32) std::max( 0, values.GetInt32( "LoopCount", 0 ) );
            envelope.loopStart = (Float32) values.GetDouble( "LoopStart", 0.0 );
            envelope.loopEnd = (Float32) values.GetDouble( "LoopEnd", 0.0 );
            envelope.durationAfterLoop = (Float32) values.GetDouble( "DurationAfterLoop", 0.0 );
            envelope.volumeMin = (Float32) values.GetDouble( "VolumeMin", 1.0 );
            envelope.volumeMax = (Float32) values.GetDouble( "VolumeMax", 1.0 );
            envelope.pitchMin = (Float32) values.GetDouble( "PitchMin", 1.0 );
            envelope.pitchMax = (Float32) values.GetDouble( "PitchMax", 1.0 );
        }
        else
        if ( "SoundNodeOscillator" == className )
        {
            // the source evaluates sin( offset + frequency * t * pi ): its frequency is twice the one in Hz
            graphNode.kind = AUDIO::AUDIOFXNODE_OSCILLATOR;
            AUDIO::SAudioFxOscillator& oscillator = graphNode.oscillator;
            oscillator.modulateVolume = values.GetBool( "bModulateVolume", false );
            oscillator.modulatePitch = values.GetBool( "bModulatePitch", false );
            oscillator.amplitudeMin = (Float32) values.GetDouble( "AmplitudeMin", 0.0 );
            oscillator.amplitudeMax = (Float32) values.GetDouble( "AmplitudeMax", 0.0 );
            oscillator.centerMin = (Float32) values.GetDouble( "CenterMin", 0.0 );
            oscillator.centerMax = (Float32) values.GetDouble( "CenterMax", 0.0 );
            oscillator.frequencyMin = 0.5f * (Float32) values.GetDouble( "FrequencyMin", 0.0 );
            oscillator.frequencyMax = 0.5f * (Float32) values.GetDouble( "FrequencyMax", 0.0 );
            oscillator.offsetMin = (Float32) values.GetDouble( "OffsetMin", 0.0 );
            oscillator.offsetMax = (Float32) values.GetDouble( "OffsetMax", 0.0 );
        }
        else
        if ( "SoundNodeBranch" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_BRANCH;
            graphNode.parameter = NameOf( values, "BoolParameterName" );
            Declare( graphNode.parameter, AUDIO::AUDIOFXPARAMETER_BOOL );
            keepPins = true;
        }
        else
        if ( "SoundNodeSwitch" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_SWITCH;
            graphNode.parameter = NameOf( values, "IntParameterName" );
            Declare( graphNode.parameter, AUDIO::AUDIOFXPARAMETER_INT );
            keepPins = true;
        }
        else
        if ( "SoundNodeParamCrossFade" == className || "SoundNodeDistanceCrossFade" == className )
        {
            const bool byParameter = "SoundNodeParamCrossFade" == className;
            graphNode.kind = byParameter ? AUDIO::AUDIOFXNODE_PARAM_CROSSFADE : AUDIO::AUDIOFXNODE_DISTANCE_CROSSFADE;
            if ( byParameter )
            {
                graphNode.parameter = NameOf( values, "ParamName" );
                Declare( graphNode.parameter, AUDIO::AUDIOFXPARAMETER_FLOAT );
            }
            crossFades = node.FindChild( "CrossFadeInput" );
            fading = true;
            keepPins = true;
        }
        else
        if ( "SoundNodeAttenuation" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_ATTENUATION;
            graphNode.spatial = AttenuationOf( values, m_services, graphNode.attenuation, m_notes, m_problems );
        }
        else
        if ( "SoundNodeDoppler" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_DOPPLER;
            graphNode.dopplerFactor = (Float32) values.GetDouble( "DopplerIntensity", 1.0 );
            if ( values.GetBool( "bUseSmoothing", false ) )
                Note( "DopplerSmoothing", "the doppler node smooths the pitch shift in the source: the shift follows the speed at once" );
        }
        else
        if ( "SoundNodeQualityLevel" == className )
        {
            graphNode.kind = AUDIO::AUDIOFXNODE_QUALITY_LEVEL;
            keepPins = true;
        }
        else
        {
            // a node without a counterpart: its first connected child plays
            Note( className, "the sound node " + className + " has no counterpart: its first child plays" );
            for ( size_t c=0; c<children.size(); ++c )
                if ( 0 != children[ c ] )
                    return Build( children[ c ], depth + 1 );
            return -1;
        }

        // the node first, its children after it (the root stays at index 0)
        const Int32 index = Add( graphNode );
        AUDIO::SAudioFxNode::TIndexVector childIndices;
        AUDIO::SAudioFxNode::TFloatVector childWeights;
        AUDIO::SAudioFxNode::TCrossFadeVector childCrossFades;
        const CORE::CDataNode* weights = GUCEF_NULL != weightsName ? node.FindChild( weightsName ) : GUCEF_NULL;
        for ( size_t c=0; c<children.size(); ++c )
        {
            Int32 child = Build( children[ c ], depth + 1 );
            if ( child < 0 )
            {
                if ( !keepPins )
                    continue;
                // a silent stand-in keeps the positions of the children that follow
                AUDIO::SAudioFxNode silence;
                silence.kind = AUDIO::AUDIOFXNODE_MIXER;
                silence.name = "silence";
                child = Add( silence );
            }
            childIndices.push_back( (UInt32) child );
            if ( weighted )
            {
                const CORE::CDataNode* weight = GUCEF_NULL != weights ? weights->GetChildAtIndex( (UInt32) c ) : GUCEF_NULL;
                childWeights.push_back( GUCEF_NULL != weight ? weight->GetValue().AsFloat32( 1.0f, true ) : 1.0f );
            }
            if ( fading )
            {
                const CORE::CDataNode* datum = GUCEF_NULL != crossFades ? crossFades->GetChildAtIndex( (UInt32) c ) : GUCEF_NULL;
                AUDIO::SAudioFxCrossFade fade;
                if ( GUCEF_NULL != datum )
                {
                    const CUnrealObjectProperties fadeValues( *datum );
                    fade.fadeInStart = (Float32) fadeValues.GetDouble( "FadeInDistanceStart", 0.0 );
                    fade.fadeInEnd = (Float32) fadeValues.GetDouble( "FadeInDistanceEnd", 0.0 );
                    fade.fadeOutStart = (Float32) fadeValues.GetDouble( "FadeOutDistanceStart", 0.0 );
                    fade.fadeOutEnd = (Float32) fadeValues.GetDouble( "FadeOutDistanceEnd", 0.0 );
                    fade.volume = (Float32) fadeValues.GetDouble( "Volume", 1.0 );
                }
                childCrossFades.push_back( fade );
            }
        }
        if ( childIndices.empty() && AUDIO::AUDIOFXNODE_MIXER != graphNode.kind )
        {
            // nothing under the node plays: it becomes silent
            m_out.nodes[ (size_t) index ].kind = AUDIO::AUDIOFXNODE_MIXER;
        }
        m_out.nodes[ (size_t) index ].children = childIndices;
        m_out.nodes[ (size_t) index ].childWeights = childWeights;
        m_out.nodes[ (size_t) index ].crossFades = childCrossFades;
        return index;
    }

    /** The attenuation settings of a node or a sound: the override, else the asset; true when it has either */
    static bool AttenuationOf( const CUnrealObjectProperties& values, CIUnrealSoundCueServices& services, AUDIO::SAudioFxAttenuation& out,
                                                     CORE::CString::StringVector& notes, CORE::CString::StringVector& problems )
    {GUCEF_TRACE;

        if ( values.GetBool( "bOverrideAttenuation", false ) )
        {
            const CORE::CDataNode* settings = values.Find( "AttenuationOverrides" );
            CORE::CDataNode empty( "AttenuationOverrides" );
            CUnrealSoundConverter::ReadAttenuation( GUCEF_NULL != settings ? *settings : empty, out, notes );
            return true;
        }
        const CORE::CString asset = ReferencePathOf( values.Find( "AttenuationSettings" ) );
        if ( asset.IsNULLOrEmpty() )
            return false;
        CORE::CDataNode properties( "root" );
        if ( !services.GetAsset( asset, "SoundAttenuation", properties ) )
        {
            problems.push_back( "The sound attenuation " + asset + " cannot be read: the sound plays without it" );
            return false;
        }
        const CORE::CDataNode* settings = properties.FindChild( "Attenuation" );
        CORE::CDataNode empty( "Attenuation" );
        CUnrealSoundConverter::ReadAttenuation( GUCEF_NULL != settings ? *settings : empty, out, notes );
        return true;
    }

    private:

    Int32 Add( const AUDIO::SAudioFxNode& node )
    {
        m_out.nodes.push_back( node );
        return (Int32) m_out.nodes.size() - 1;
    }

    /** A note once per kind */
    void Note( const CORE::CString& key, const CORE::CString& text )
    {
        if ( m_noted.find( key ) != m_noted.end() )
            return;
        m_noted.insert( key );
        m_notes.push_back( text );
    }

    /** The FRichCurve of an FRuntimeFloatCurve property */
    static const CORE::CDataNode* FindCurve( const CORE::CDataNode& node, const char* name )
    {
        const CORE::CDataNode* runtime = node.FindChild( name );
        if ( GUCEF_NULL == runtime )
            return GUCEF_NULL;
        const CORE::CDataNode* editor = runtime->FindChild( "EditorCurveData" );
        return GUCEF_NULL != editor ? editor : runtime;
    }

    /** A parameter the graph reads, declared once without a default (the nodes have their own) */
    void Declare( const CORE::CString& name, AUDIO::TAudioFxParameterType type )
    {
        if ( name.IsNULLOrEmpty() )
            return;
        for ( size_t p=0; p<m_out.parameters.size(); ++p )
        {
            if ( m_out.parameters[ p ].name != name )
                continue;
            if ( m_out.parameters[ p ].type != type )
                Note( "type:" + name, "the parameter " + name + " is read as more than one type in the source: it is a " +
                      CORE::CString( AUDIO::AUDIOFXPARAMETER_BOOL == m_out.parameters[ p ].type ? "bool" : ( AUDIO::AUDIOFXPARAMETER_INT == m_out.parameters[ p ].type ? "int" : "float" ) ) );
            return;
        }
        AUDIO::SAudioFxParameter parameter;
        parameter.name = name;
        parameter.type = type;
        parameter.hasDefault = false;
        m_out.parameters.push_back( parameter );
    }

    /** FModulatorContinuousParams onto a parameter map */
    void ReadParamMap( const CUnrealObjectProperties& values, const CORE::CString& name, AUDIO::SAudioFxParamMap& out )
    {
        out.parameter = NameOf( values, ( name + "/ParameterName" ).C_String() );
        out.defaultValue = (Float32) values.GetDouble( name + "/Default", 1.0 );
        out.inputMin = (Float32) values.GetDouble( name + "/MinInput", 0.0 );
        out.inputMax = (Float32) values.GetDouble( name + "/MaxInput", 1.0 );
        out.outputMin = (Float32) values.GetDouble( name + "/MinOutput", 0.0 );
        out.outputMax = (Float32) values.GetDouble( name + "/MaxOutput", 1.0 );
        const CORE::CString mode = EnumValueOf( values, ( name + "/ParamMode" ).C_String(), "MPM_Normal" );
        out.mode = mode.HasSubstr( "Abs" ) >= 0 ? AUDIO::AUDIOFXPARAMMAP_ABSOLUTE : ( mode.HasSubstr( "Direct" ) >= 0 ? AUDIO::AUDIOFXPARAMMAP_DIRECT : AUDIO::AUDIOFXPARAMMAP_NORMAL );
        // without a name the source maps the default, as the map does without a parameter
        if ( !out.parameter.IsNULLOrEmpty() )
            Declare( out.parameter, AUDIO::AUDIOFXPARAMETER_FLOAT );
    }

    const CUnrealSoundCueGraph::TNodeMap& m_nodes;
    CIUnrealSoundCueServices& m_services;
    AUDIO::CAudioFxDefinition& m_out;
    CORE::CString::StringVector& m_notes;
    CORE::CString::StringVector& m_problems;
    UInt32 m_clips;
    CORE::CString::StringSet m_noted;
};

/*-------------------------------------------------------------------------*/

/**
 *  The graph of a MetaSound frontend document onto the graph form, from the audio output back: the audio a node puts
 *  out is a node of the graph, the float inputs that steer it are a constant or a parameter through a linear map.
 */
class CMetaSoundGraphBuilder
{
    public:

    CMetaSoundGraphBuilder( CIUnrealSoundCueServices& services, AUDIO::CAudioFxDefinition& out,
                            CORE::CString::StringVector& notes, CORE::CString::StringVector& problems )
        : m_services( services )
        , m_out( out )
        , m_notes( notes )
        , m_problems( problems )
        , m_clips( 0 )
        , m_graphInputs( GUCEF_NULL )
    {GUCEF_TRACE;

    }

    UInt32 GetClipCount( void ) const
    {
        return m_clips;
    }

    /** Reads the document and builds the graph from its first audio output: the index of the root node, -1 when nothing plays */
    Int32 Build( const CORE::CDataNode& document )
    {GUCEF_TRACE;

        // the classes the document uses, by class id
        const CORE::CDataNode* dependencies = document.FindChild( "Dependencies" );
        for ( const CORE::CDataNode* d = GUCEF_NULL != dependencies ? dependencies->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != d; d = d->GetNext() )
        {
            SClass& info = m_classes[ ValueOf( d, "ID" ) ];
            const CORE::CDataNode* metadata = d->FindChild( "Metadata" );
            const CORE::CDataNode* className = GUCEF_NULL != metadata ? metadata->FindChild( "ClassName" ) : GUCEF_NULL;
            info.nameSpace = ValueOf( className, "Namespace" );
            info.name = ValueOf( className, "Name" );
            info.variant = ValueOf( className, "Variant" );
            info.type = ValueOf( metadata, "Type" );
            const CORE::CDataNode* inputs = FindPath( d, "Interface", "Inputs" );
            for ( const CORE::CDataNode* i = GUCEF_NULL != inputs ? inputs->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != i; i = i->GetNext() )
                info.defaults[ ValueOf( i, "Name" ) ] = i->FindChild( "DefaultLiteral" );
        }

        // the nodes, their vertices and literals, and the edges by the input they end at
        const CORE::CDataNode* graph = FindPath( &document, "RootGraph", "Graph" );
        m_graphInputs = FindPath( &document, "RootGraph", "Interface" );
        if ( GUCEF_NULL != m_graphInputs )
            m_graphInputs = m_graphInputs->FindChild( "Inputs" );
        const CORE::CDataNode* nodes = GUCEF_NULL != graph ? graph->FindChild( "Nodes" ) : GUCEF_NULL;
        for ( const CORE::CDataNode* n = GUCEF_NULL != nodes ? nodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != n; n = n->GetNext() )
        {
            SNode& node = m_nodes[ ValueOf( n, "ID" ) ];
            node.name = ValueOf( n, "Name" );
            node.classId = ValueOf( n, "ClassID" );
            const char* const sides[] = { "Inputs", "Outputs" };
            for ( UInt32 s=0; s<2; ++s )
            {
                const CORE::CDataNode* vertices = FindPath( n, "Interface", sides[ s ] );
                for ( const CORE::CDataNode* v = GUCEF_NULL != vertices ? vertices->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != v; v = v->GetNext() )
                {
                    node.vertices[ ValueOf( v, "VertexID" ) ] = ValueOf( v, "Name" );
                    if ( 0 == s )
                        node.inputTypes[ ValueOf( v, "Name" ) ] = ValueOf( v, "TypeName" );
                    else
                        node.outputTypes[ ValueOf( v, "Name" ) ] = ValueOf( v, "TypeName" );
                }
            }
            const CORE::CDataNode* literals = n->FindChild( "InputLiterals" );
            for ( const CORE::CDataNode* l = GUCEF_NULL != literals ? literals->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != l; l = l->GetNext() )
                node.literals[ node.vertices[ ValueOf( l, "VertexID" ) ] ] = l->FindChild( "Value" );
        }
        const CORE::CDataNode* edges = GUCEF_NULL != graph ? graph->FindChild( "Edges" ) : GUCEF_NULL;
        for ( const CORE::CDataNode* e = GUCEF_NULL != edges ? edges->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != e; e = e->GetNext() )
        {
            const CORE::CString from = ValueOf( e, "FromNodeID" );
            const CORE::CString to = ValueOf( e, "ToNodeID" );
            if ( m_nodes.find( from ) == m_nodes.end() || m_nodes.find( to ) == m_nodes.end() )
                continue;
            SNode& target = m_nodes[ to ];
            SEnd source;
            source.node = from;
            source.output = m_nodes[ from ].vertices[ ValueOf( e, "FromVertexID" ) ];
            target.edges[ target.vertices[ ValueOf( e, "ToVertexID" ) ] ] = source;
        }

        // the audio outputs of the source by channel ("...Audio:0" is the left or only one, "...Audio:1" the right one)
        GUCEF::map< Int32, SEnd > channels;
        for ( TNodeMap::const_iterator i=m_nodes.begin(); i!=m_nodes.end(); ++i )
        {
            const SNode& node = (*i).second;
            const SClass* info = ClassOf( node );
            if ( GUCEF_NULL == info || info->type.HasSubstr( "Output" ) < 0 || node.edges.empty() )
                continue;
            TTypeMap::const_iterator type = node.inputTypes.find( node.name );
            if ( type == node.inputTypes.end() || "Audio" != (*type).second )
                continue;
            const char* colon = strrchr( node.name.C_String(), ':' );
            const Int32 channel = GUCEF_NULL != colon ? (Int32) atoi( colon + 1 ) : 0;
            if ( channels.find( channel ) == channels.end() )
                channels[ channel ] = (*node.edges.begin()).second;
        }
        if ( channels.empty() )
        {
            m_problems.push_back( "The MetaSound has no connected audio output" );
            return -1;
        }

        // one signal on every output plays as one channel; a left and right signal of one stereo source as that source
        GUCEF::map< Int32, SEnd >::const_iterator i = channels.begin();
        const SEnd left = (*i).second;
        ++i;
        const SEnd right = i != channels.end() ? (*i).second : left;
        if ( channels.size() > 2 )
            Note( "outputs", "the MetaSound has " + CORE::UInt32ToString( (UInt32) channels.size() ) + " output channels: the first two play as left and right" );
        return BuildAudio( left, right, 0 );
    }

    private:

    static const Float32 Unbounded;            /**< a fade limit no parameter value reaches */

    typedef GUCEF::map< CORE::CString, CORE::CString > TTypeMap;
    typedef GUCEF::map< CORE::CString, const CORE::CDataNode* > TLiteralMap;

    struct SClass
    {
        CORE::CString nameSpace;
        CORE::CString name;
        CORE::CString variant;
        CORE::CString type;
        TLiteralMap defaults;       /**< DefaultLiteral of each input, by input name */
    };

    struct SEnd
    {
        CORE::CString node;         /**< node id */
        CORE::CString output;       /**< output name */
    };

    struct SNode
    {
        CORE::CString name;
        CORE::CString classId;
        TTypeMap vertices;          /**< vertex id to name */
        TTypeMap inputTypes;        /**< input name to type name */
        TTypeMap outputTypes;       /**< output name to type name */
        TLiteralMap literals;       /**< input name to literal value */
        GUCEF::map< CORE::CString, SEnd > edges;    /**< input name to the output that feeds it */
    };

    typedef GUCEF::map< CORE::CString, SNode > TNodeMap;
    typedef GUCEF::map< CORE::CString, SClass > TClassMap;

    /** A float input: a constant, or a parameter through 'map' (DIRECT when the parameter is the value itself) */
    struct SFloat
    {
        bool constant;
        Float32 value;
        AUDIO::SAudioFxParamMap map;

        SFloat( void ) : constant( true ), value( 0.0f ), map() {}
    };

    static CORE::CString ValueOf( const CORE::CDataNode* node, const char* child )
    {
        const CORE::CDataNode* found = GUCEF_NULL != node ? node->FindChild( child ) : GUCEF_NULL;
        return GUCEF_NULL != found ? found->GetValue().AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
    }

    static const CORE::CDataNode* FindPath( const CORE::CDataNode* node, const char* a, const char* b )
    {
        const CORE::CDataNode* found = GUCEF_NULL != node ? node->FindChild( a ) : GUCEF_NULL;
        return GUCEF_NULL != found ? found->FindChild( b ) : GUCEF_NULL;
    }

    /** Whether a pin name is the left one of a pair ("Out Left", "In 0 L") */
    static bool IsLeft( const CORE::CString& pin )
    {
        return pin.EndsWith( " L" ) || pin.EndsWith( "Left" );
    }

    /** Whether a pin name is the right one of a pair ("Out Right", "In 0 R") */
    static bool IsRight( const CORE::CString& pin )
    {
        return pin.EndsWith( " R" ) || pin.EndsWith( "Right" );
    }

    /** The other pin of a left and right pair: "Out Left" and "Out Right", "In 0 L" and "In 0 R" */
    static CORE::CString Mirror( const CORE::CString& pin )
    {
        const UInt32 length = pin.Length();
        if ( pin.EndsWith( " L" ) )
            return pin.SubstrFromRange( 0, length - 1 ) + "R";
        if ( pin.EndsWith( " R" ) )
            return pin.SubstrFromRange( 0, length - 1 ) + "L";
        if ( pin.EndsWith( "Left" ) )
            return pin.SubstrFromRange( 0, length - 4 ) + "Right";
        if ( pin.EndsWith( "Right" ) )
            return pin.SubstrFromRange( 0, length - 5 ) + "Left";
        return pin;
    }

    static bool Same( const SEnd& a, const SEnd& b )
    {
        return a.node == b.node && a.output == b.output;
    }

    /** The output that feeds the audio input 'base' of 'node' for the signal that leaves it at 'end': the input, or the pin of the side of 'end' */
    static const SEnd* InputOf( const SNode& node, const CORE::CString& base, const SEnd& end )
    {
        GUCEF::map< CORE::CString, SEnd >::const_iterator edge = node.edges.find( base );
        if ( edge == node.edges.end() )
            edge = node.edges.find( base + ( IsRight( end.output ) ? " R" : " L" ) );
        return edge != node.edges.end() ? &(*edge).second : GUCEF_NULL;
    }

    /** Whether two literal values are equal */
    static bool SameValue( const CORE::CDataNode* a, const CORE::CDataNode* b )
    {
        if ( a == b )
            return true;
        if ( GUCEF_NULL == a || GUCEF_NULL == b || a->GetName() != b->GetName() ||
             a->GetValue().AsString( CORE::CString::Empty, true ) != b->GetValue().AsString( CORE::CString::Empty, true ) )
            return false;
        const CORE::CDataNode* x = a->GetFirstChild();
        const CORE::CDataNode* y = b->GetFirstChild();
        for ( ; GUCEF_NULL != x && GUCEF_NULL != y; x = x->GetNext(), y = y->GetNext() )
            if ( !SameValue( x, y ) )
                return false;
        return GUCEF_NULL == x && GUCEF_NULL == y;
    }

    /**
     *  Whether 'left' and 'right' are the two sides of one stereo signal at this node: the left and right output of one
     *  node, or the same output of two nodes of one class with the same literals and the same inputs other than audio.
     *  The audio inputs are paired as the graph is built.
     */
    bool IsMirror( const SEnd& left, const SEnd& right ) const
    {
        const bool paired = IsLeft( left.output ) && right.output == Mirror( left.output );
        if ( left.node == right.node )
            return paired;
        if ( !paired && ( left.output != right.output || IsLeft( left.output ) || IsRight( left.output ) ) )
            return false;
        TNodeMap::const_iterator l = m_nodes.find( left.node );
        TNodeMap::const_iterator r = m_nodes.find( right.node );
        if ( l == m_nodes.end() || r == m_nodes.end() )
            return false;
        const SNode& a = (*l).second;
        const SNode& b = (*r).second;
        if ( a.classId != b.classId || a.literals.size() != b.literals.size() || a.edges.size() != b.edges.size() )
            return false;
        for ( TLiteralMap::const_iterator x=a.literals.begin(); x!=a.literals.end(); ++x )
        {
            TLiteralMap::const_iterator y = b.literals.find( (*x).first );
            if ( y == b.literals.end() || !SameValue( (*x).second, (*y).second ) )
                return false;
        }
        for ( GUCEF::map< CORE::CString, SEnd >::const_iterator x=a.edges.begin(); x!=a.edges.end(); ++x )
        {
            GUCEF::map< CORE::CString, SEnd >::const_iterator y = b.edges.find( (*x).first );
            if ( y == b.edges.end() )
                return false;
            TTypeMap::const_iterator type = a.inputTypes.find( (*x).first );
            if ( ( type == a.inputTypes.end() || "Audio" != (*type).second ) && !Same( (*x).second, (*y).second ) )
                return false;
        }
        return true;
    }

    /** Whether 'node' has the audio input 'base', as one pin or as a left and right pair */
    static bool HasInput( const SNode& node, const CORE::CString& base )
    {
        return node.inputTypes.find( base ) != node.inputTypes.end() || node.inputTypes.find( base + " L" ) != node.inputTypes.end();
    }

    /** The first entry of the array 'name' of a literal value (AsFloat, AsBoolean, AsInteger, AsUObject) */
    static const CORE::CDataNode* LiteralEntry( const CORE::CDataNode* value, const char* name )
    {
        const CORE::CDataNode* values = GUCEF_NULL != value ? value->FindChild( name ) : GUCEF_NULL;
        return GUCEF_NULL != values ? values->GetFirstChild() : GUCEF_NULL;
    }

    const SClass* ClassOf( const SNode& node ) const
    {
        TClassMap::const_iterator found = m_classes.find( node.classId );
        return found != m_classes.end() ? &(*found).second : GUCEF_NULL;
    }

    /** The literal of an input: that of the node, else the default of its class */
    const CORE::CDataNode* LiteralOf( const SNode& node, const CORE::CString& input ) const
    {
        TLiteralMap::const_iterator own = node.literals.find( input );
        if ( own != node.literals.end() && GUCEF_NULL != (*own).second )
            return (*own).second;
        const SClass* info = ClassOf( node );
        if ( GUCEF_NULL == info )
            return GUCEF_NULL;
        TLiteralMap::const_iterator fallback = info->defaults.find( input );
        return fallback != info->defaults.end() ? (*fallback).second : GUCEF_NULL;
    }

    /** A number literal of an input (float, integer or bool), else 'fallback' */
    Float32 NumberOf( const SNode& node, const CORE::CString& input, Float32 fallback ) const
    {
        return NumberOfLiteral( LiteralOf( node, input ), fallback );
    }

    static Float32 NumberOfLiteral( const CORE::CDataNode* value, Float32 fallback )
    {
        const CORE::CDataNode* entry = LiteralEntry( value, "AsFloat" );
        if ( GUCEF_NULL != entry )
            return entry->GetValue().AsFloat32( fallback, true );
        entry = LiteralEntry( value, "AsInteger" );
        if ( GUCEF_NULL != entry )
            return (Float32) entry->GetValue().AsInt32( (Int32) fallback, true );
        entry = LiteralEntry( value, "AsBoolean" );
        if ( GUCEF_NULL != entry )
            return entry->GetValue().AsBool( fallback != 0.0f, true ) ? 1.0f : 0.0f;
        return fallback;
    }

    /** The value of a float input: its literal, a graph input as a parameter, or a MapRange of one */
    SFloat FloatOf( const SNode& node, const CORE::CString& input, Float32 fallback, UInt32 depth )
    {
        SFloat result;
        GUCEF::map< CORE::CString, SEnd >::const_iterator edge = node.edges.find( input );
        if ( edge == node.edges.end() || depth > MaxCueDepth )
        {
            result.value = NumberOf( node, input, fallback );
            return result;
        }
        const SNode& source = m_nodes[ (*edge).second.node ];
        const SClass* info = ClassOf( source );
        if ( GUCEF_NULL != info && info->type.HasSubstr( "Input" ) >= 0 )
        {
            // a graph input: a parameter of the effect, with the default of the graph
            result.constant = false;
            result.map.parameter = source.name;
            result.map.mode = AUDIO::AUDIOFXPARAMMAP_DIRECT;
            result.map.defaultValue = DeclareInput( source.name );
            return result;
        }
        if ( GUCEF_NULL != info && "MapRange" == info->nameSpace )
        {
            const SFloat in = FloatOf( source, "In", 0.0f, depth + 1 );
            const Float32 inA = NumberOf( source, "In Range A", 0.0f );
            const Float32 inB = NumberOf( source, "In Range B", 1.0f );
            const Float32 outA = NumberOf( source, "Out Range A", 0.0f );
            const Float32 outB = NumberOf( source, "Out Range B", 1.0f );
            const bool clamped = NumberOf( source, "Clamped", 1.0f ) != 0.0f;
            AUDIO::SAudioFxParamMap map;
            map.inputMin = inA;
            map.inputMax = inB;
            map.outputMin = outA;
            map.outputMax = outB;
            if ( in.constant )
            {
                result.value = map.Map( in.value );
                if ( !clamped && inA != inB )
                    result.value = outA + ( outB - outA ) * ( in.value - inA ) / ( inB - inA );
                return result;
            }
            if ( !clamped )
                Note( "unclamped", "a MapRange of the MetaSound does not clamp: the value is clamped to its range" );
            if ( AUDIO::AUDIOFXPARAMMAP_DIRECT != in.map.mode )
                Note( "nested", "a MapRange of the MetaSound maps the result of another MapRange: the inner one is taken" );
            if ( AUDIO::AUDIOFXPARAMMAP_DIRECT != in.map.mode )
                return in;
            map.parameter = in.map.parameter;
            map.defaultValue = in.map.defaultValue;
            result.constant = false;
            result.map = map;
            return result;
        }
        Note( "float:" + ( GUCEF_NULL != info ? info->nameSpace + "." + info->name : source.name ),
              "the MetaSound node " + ( GUCEF_NULL != info ? info->nameSpace + "." + info->name : source.name ) +
              " that computes a value has no counterpart: its consumer takes the value of its own literal" );
        result.value = NumberOf( node, input, fallback );
        return result;
    }

    /** A graph input as a parameter of the effect, declared once with its default; returns the default */
    Float32 DeclareInput( const CORE::CString& name )
    {
        CORE::CString typeName;
        Float32 value = 0.0f;
        for ( const CORE::CDataNode* i = GUCEF_NULL != m_graphInputs ? m_graphInputs->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != i; i = i->GetNext() )
        {
            if ( ValueOf( i, "Name" ) != name )
                continue;
            typeName = ValueOf( i, "TypeName" );
            value = NumberOfLiteral( i->FindChild( "DefaultLiteral" ), 0.0f );
            break;
        }
        for ( size_t p=0; p<m_out.parameters.size(); ++p )
            if ( m_out.parameters[ p ].name == name )
                return value;
        AUDIO::SAudioFxParameter parameter;
        parameter.name = name;
        parameter.type = "Bool" == typeName ? AUDIO::AUDIOFXPARAMETER_BOOL : ( "Int32" == typeName ? AUDIO::AUDIOFXPARAMETER_INT : AUDIO::AUDIOFXPARAMETER_FLOAT );
        parameter.hasDefault = true;
        parameter.defaultValue = value;
        m_out.parameters.push_back( parameter );
        return value;
    }

    /**
     *  The audio that leaves the graph at the left output 'end' and the right output 'right' as a node of the graph: its
     *  index, -1 when nothing plays. The same output on both sides is one channel, played on both; two sides of one
     *  stereo signal play as that signal. Inputs of the nodes are paired the same way.
     */
    Int32 BuildAudio( const SEnd& end, const SEnd& right, UInt32 depth )
    {
        if ( depth > MaxCueDepth )
        {
            m_problems.push_back( "The MetaSound graph is deeper than " + CORE::UInt32ToString( MaxCueDepth ) + " nodes" );
            return -1;
        }
        if ( m_out.nodes.size() >= AUDIO::CAudioFxDefinition::MaxNodes )
        {
            m_problems.push_back( "The MetaSound has more than " + CORE::UInt32ToString( AUDIO::CAudioFxDefinition::MaxNodes ) + " nodes" );
            return -1;
        }
        TNodeMap::const_iterator found = m_nodes.find( end.node );
        if ( found == m_nodes.end() )
            return -1;
        const SNode& node = (*found).second;
        const SClass* info = ClassOf( node );
        const CORE::CString nameSpace = GUCEF_NULL != info ? info->nameSpace : CORE::CString::Empty;
        const CORE::CString className = GUCEF_NULL != info ? info->name : node.name;
        const bool stereo = !Same( end, right );
        if ( stereo && !IsMirror( end, right ) )
        {
            Note( "outputs", "the left and right channels of the MetaSound carry unrelated signals at " + node.name + ": the left one plays on both channels" );
            return BuildAudio( end, end, depth );
        }
        const SNode& rightNode = stereo ? m_nodes[ right.node ] : node;

        if ( "Wave Player" == className )
            return BuildWavePlayer( node, end, depth, stereo );

        if ( "Crossfade" == nameSpace )
        {
            // In 0 .. In n-1: the value v plays In k at full volume at k, fading linearly to 0 at k-1 and k+1 (the gains of the
            // Crossfade node of Unreal are linear); the node before its inputs
            const Int32 index = Add( AUDIO::SAudioFxNode() );
            GUCEF::vector< Int32 > children;
            for ( UInt32 k=0; ; ++k )
            {
                const CORE::CString input = "In " + CORE::UInt32ToString( k );
                if ( !HasInput( node, input ) )
                    break;
                children.push_back( BuildInput( node, rightNode, input, end, right, depth ) );
            }
            const SFloat value = FloatOf( node, "Crossfade Value", 0.0f, depth + 1 );
            AUDIO::SAudioFxNode crossFade;
            crossFade.name = node.name;
            AUDIO::SAudioFxNode::TCrossFadeVector fades;
            for ( size_t k=0; k<children.size(); ++k )
            {
                AUDIO::SAudioFxCrossFade fade;
                const Float32 at = (Float32) k;
                if ( value.constant )
                {
                    const Float32 distance = fabsf( value.value - at );
                    const bool beyond = ( 0 == k && value.value < at ) || ( k + 1 == children.size() && value.value > at );
                    fade.volume = beyond ? 1.0f : ( distance >= 1.0f ? 0.0f : 1.0f - distance );
                    fade.fadeInStart = fade.fadeInEnd = -Unbounded;
                    fade.fadeOutStart = fade.fadeOutEnd = Unbounded;
                }
                else
                {
                    fade.fadeInStart = 0 == k ? -Unbounded : ParameterAt( value.map, at - 1.0f );
                    fade.fadeInEnd = 0 == k ? -Unbounded : ParameterAt( value.map, at );
                    fade.fadeOutStart = k + 1 == children.size() ? Unbounded : ParameterAt( value.map, at );
                    fade.fadeOutEnd = k + 1 == children.size() ? Unbounded : ParameterAt( value.map, at + 1.0f );
                    if ( fade.fadeInStart > fade.fadeOutEnd )
                    {
                        // a falling map: the fades swap sides
                        std::swap( fade.fadeInStart, fade.fadeOutEnd );
                        std::swap( fade.fadeInEnd, fade.fadeOutStart );
                    }
                    if ( AUDIO::AUDIOFXPARAMMAP_DIRECT != value.map.mode )
                    {
                        // past the input range of the map the value holds: a fade that ends out there stops part way
                        const Float32 low = std::min( value.map.inputMin, value.map.inputMax );
                        const Float32 high = std::max( value.map.inputMin, value.map.inputMax );
                        const Float32 limits[] = { fade.fadeInStart, fade.fadeInEnd, fade.fadeOutStart, fade.fadeOutEnd };
                        for ( UInt32 l=0; l<4; ++l )
                            if ( limits[ l ] > -Unbounded && limits[ l ] < Unbounded && ( limits[ l ] < low - 1e-4f || limits[ l ] > high + 1e-4f ) )
                                Note( "crossfadeRange", "the crossfade value of the MetaSound does not reach every input: the fades are taken over the parameter as if it did" );
                    }
                }
                fades.push_back( fade );
            }
            crossFade.kind = value.constant ? AUDIO::AUDIOFXNODE_MIXER : AUDIO::AUDIOFXNODE_PARAM_CROSSFADE;
            crossFade.parameter = value.constant ? CORE::CString::Empty : value.map.parameter;
            m_out.nodes[ (size_t) index ] = crossFade;
            for ( size_t k=0; k<children.size(); ++k )
            {
                if ( children[ k ] < 0 )
                    continue;
                m_out.nodes[ (size_t) index ].children.push_back( (UInt32) children[ k ] );
                if ( value.constant )
                    m_out.nodes[ (size_t) index ].childWeights.push_back( fades[ k ].volume );
                else
                    m_out.nodes[ (size_t) index ].crossFades.push_back( fades[ k ] );
            }
            if ( m_out.nodes[ (size_t) index ].children.empty() )
                m_out.nodes[ (size_t) index ].kind = AUDIO::AUDIOFXNODE_MIXER;
            return index;
        }

        if ( "AudioMixer" == nameSpace )
        {
            // In k (In k L, In k R for stereo) with Gain k
            AUDIO::SAudioFxNode mixer;
            mixer.kind = AUDIO::AUDIOFXNODE_MIXER;
            mixer.name = node.name;
            const Int32 index = Add( mixer );
            for ( UInt32 k=0; ; ++k )
            {
                const CORE::CString input = "In " + CORE::UInt32ToString( k );
                if ( !HasInput( node, input ) )
                    break;
                const Int32 child = BuildInput( node, rightNode, input, end, right, depth );
                if ( child < 0 )
                    continue;
                m_out.nodes[ (size_t) index ].children.push_back( (UInt32) child );
                m_out.nodes[ (size_t) index ].childWeights.push_back( Gain( node, "Gain " + CORE::UInt32ToString( k ), depth ) );
            }
            return index;
        }

        if ( "UE" == nameSpace && "Limiter" == className )
        {
            AUDIO::SAudioFxNode limiter;
            limiter.kind = AUDIO::AUDIOFXNODE_LIMITER;
            limiter.name = node.name;
            limiter.limiter.inputGainDb = LimiterInput( node, "Input Gain dB", 0.0f, depth );
            limiter.limiter.thresholdDb = LimiterInput( node, "Threshold dB", 0.0f, depth );
            limiter.limiter.releaseTime = LimiterInput( node, "Release Time", 0.1f, depth );
            limiter.limiter.kneeWidthDb = 1 == (Int32) NumberOf( node, "Knee", 0.0f ) ? UnrealLimiterSoftKneeDb : 0.0f;
            limiter.limiter.attackTime = UnrealLimiterAttack;
            limiter.limiter.lookAheadTime = UnrealLimiterLookAhead;
            const Int32 index = Wrap( limiter, node, rightNode, "Audio", end, right, depth );
            const UInt32 waves = ConcurrentClips( index );
            if ( waves > 1 )
                Note( "limiterSum:" + node.name, "the limiter " + node.name + " of the MetaSound limits each of the " +
                      CORE::UInt32ToString( waves ) + " waves below it on its own, not their sum" );
            return index;
        }

        // a node without a counterpart: its first connected audio input plays
        Note( nameSpace + "." + className, "the MetaSound node " + nameSpace + "." + className + " has no counterpart: its first audio input plays" );
        for ( GUCEF::map< CORE::CString, SEnd >::const_iterator e=node.edges.begin(); e!=node.edges.end(); ++e )
        {
            TTypeMap::const_iterator type = node.inputTypes.find( (*e).first );
            if ( type != node.inputTypes.end() && "Audio" == (*type).second )
                return BuildAudio( (*e).second, (*e).second, depth + 1 );
        }
        return -1;
    }

    /**
     *  A Wave Player: a clip, under a continuous modulator when a parameter drives its pitch shift. Its channel output
     *  ("Out Left", "Out Right") selects that channel of the clip, unless it plays as the left one of a stereo pair.
     */
    Int32 BuildWavePlayer( const SNode& node, const SEnd& end, UInt32 depth, bool stereo )
    {
        const CORE::CString wavePath = ReferencePathOf( LiteralEntry( LiteralOf( node, "Wave Asset" ), "AsUObject" ) );
        if ( wavePath.IsNULLOrEmpty() )
        {
            m_problems.push_back( "The wave player " + node.name + " of the MetaSound plays no sound" );
            return -1;
        }
        CIUnrealSoundCueServices::SWave wave;
        if ( !m_services.GetWave( wavePath, wave ) )
        {
            m_problems.push_back( "The sound " + wavePath + " cannot be converted" );
            return -1;
        }
        const bool loop = NumberOf( node, "Loop", 0.0f ) != 0.0f;
        if ( NumberOf( node, "Start Time", 0.0f ) > 0.0f )
            Note( "start:" + wavePath, "the wave player starts " + wavePath + " " + CORE::FloatToString( NumberOf( node, "Start Time", 0.0f ) ) + " s into it: the clip plays from its start" );
        if ( loop && ( NumberOf( node, "Loop Start", 0.0f ) > 0.0f || NumberOf( node, "Loop Duration", -1.0f ) > 0.0f ) )
            Note( "loop:" + wavePath, "the wave player loops part of " + wavePath + ": the whole clip loops" );
        GUCEF::map< CORE::CString, SEnd >::const_iterator play = node.edges.find( "Play" );
        if ( play == node.edges.end() || m_nodes[ (*play).second.node ].name.HasSubstr( "OnPlay" ) < 0 )
            Note( "play:" + wavePath, "the wave player of " + wavePath + " is not started by the play of the MetaSound: it plays when the effect starts" );

        AUDIO::SAudioFxNode clip;
        clip.kind = AUDIO::AUDIOFXNODE_CLIP;
        clip.name = node.name;
        clip.clip = wave.clip;
        clip.loopCount = loop ? 0 : 1;
        if ( !stereo && IsLeft( end.output ) )
            clip.channel = 0;
        else
        if ( !stereo && IsRight( end.output ) )
            clip.channel = 1;
        ++m_clips;
        const SFloat shift = FloatOf( node, "Pitch Shift", 0.0f, depth + 1 );
        if ( shift.constant )
        {
            clip.pitch = powf( 2.0f, shift.value / 12.0f );
            return Add( clip );
        }
        AUDIO::SAudioFxNode modulator;
        modulator.kind = AUDIO::AUDIOFXNODE_CONTINUOUS_MODULATOR;
        modulator.name = node.name + " pitch";
        modulator.pitchParam = shift.map;
        modulator.pitchParam.semitones = true;
        const Int32 index = Add( modulator );
        const Int32 child = Add( clip );
        m_out.nodes[ (size_t) index ].children.push_back( (UInt32) child );
        return index;
    }

    /** A node over the audio of one input of 'node': silent when nothing feeds it */
    Int32 Wrap( const AUDIO::SAudioFxNode& wrapper, const SNode& node, const SNode& rightNode, const CORE::CString& input,
                const SEnd& end, const SEnd& right, UInt32 depth )
    {
        const Int32 index = Add( wrapper );
        const Int32 child = BuildInput( node, rightNode, input, end, right, depth );
        if ( child < 0 )
            m_out.nodes[ (size_t) index ].kind = AUDIO::AUDIOFXNODE_MIXER;
        else
            m_out.nodes[ (size_t) index ].children.push_back( (UInt32) child );
        return index;
    }

    /**
     *  The audio input 'input' of the left side 'node' (output 'end') and the right side 'rightNode' (output 'right'):
     *  -1 when nothing feeds it
     */
    Int32 BuildInput( const SNode& node, const SNode& rightNode, const CORE::CString& input, const SEnd& end, const SEnd& right, UInt32 depth )
    {
        const SEnd* left = InputOf( node, input, end );
        if ( GUCEF_NULL == left )
            return -1;
        const SEnd* other = InputOf( rightNode, input, right );
        return BuildAudio( *left, GUCEF_NULL != other ? *other : *left, depth + 1 );
    }

    /** A value input of the limiter: its literal; a parameter is noted and the limiter takes the default of the parameter */
    Float32 LimiterInput( const SNode& node, const CORE::CString& input, Float32 fallback, UInt32 depth )
    {
        const SFloat value = FloatOf( node, input, fallback, depth + 1 );
        if ( value.constant )
            return value.value;
        Note( "limiterParam:" + input, "the " + input + " of the MetaSound limiter " + node.name +
              " follows a parameter: the limiter takes the value of its default" );
        return value.map.Map( value.map.defaultValue );
    }

    /** The number of clips that can sound at once in the subtree of node 'index' of the output */
    UInt32 ConcurrentClips( Int32 index ) const
    {
        if ( index < 0 || (size_t) index >= m_out.nodes.size() )
            return 0;
        const AUDIO::SAudioFxNode& node = m_out.nodes[ (size_t) index ];
        UInt32 total = 0;
        switch ( node.kind )
        {
            case AUDIO::AUDIOFXNODE_CLIP:
                return 1;
            case AUDIO::AUDIOFXNODE_MIXER:
            case AUDIO::AUDIOFXNODE_PARAM_CROSSFADE:
            case AUDIO::AUDIOFXNODE_DISTANCE_CROSSFADE:
            {
                for ( size_t c=0; c<node.children.size(); ++c )
                    total += ConcurrentClips( (Int32) node.children[ c ] );
                return total;
            }
            case AUDIO::AUDIOFXNODE_RANDOM:
            case AUDIO::AUDIOFXNODE_SEQUENCE:
            case AUDIO::AUDIOFXNODE_BRANCH:
            case AUDIO::AUDIOFXNODE_SWITCH:
            case AUDIO::AUDIOFXNODE_QUALITY_LEVEL:
            {
                for ( size_t c=0; c<node.children.size(); ++c )
                {
                    const UInt32 clips = ConcurrentClips( (Int32) node.children[ c ] );
                    if ( clips > total )
                        total = clips;
                }
                return total;
            }
            default:
                return node.children.empty() ? 0 : ConcurrentClips( (Int32) node.children[ 0 ] );
        }
    }

    /** A gain input in linear form */
    Float32 Gain( const SNode& node, const CORE::CString& input, UInt32 depth )
    {
        const SFloat gain = FloatOf( node, input, 1.0f, depth + 1 );
        if ( !gain.constant )
            Note( "gain:" + input, "a gain of the MetaSound mixer follows a parameter: the mixer takes its default" );
        return gain.constant ? gain.value : gain.map.Map( gain.map.defaultValue );
    }

    /** The parameter value at which a linear map gives 'value' (the ends of the input range outside the output range) */
    static Float32 ParameterAt( const AUDIO::SAudioFxParamMap& map, Float32 value )
    {
        if ( AUDIO::AUDIOFXPARAMMAP_DIRECT == map.mode || map.outputMax == map.outputMin )
            return AUDIO::AUDIOFXPARAMMAP_DIRECT == map.mode ? value : map.inputMin;
        return map.inputMin + ( value - map.outputMin ) * ( map.inputMax - map.inputMin ) / ( map.outputMax - map.outputMin );
    }

    Int32 Add( const AUDIO::SAudioFxNode& node )
    {
        m_out.nodes.push_back( node );
        return (Int32) m_out.nodes.size() - 1;
    }

    void Note( const CORE::CString& key, const CORE::CString& text )
    {
        if ( m_noted.find( key ) != m_noted.end() )
            return;
        m_noted.insert( key );
        m_notes.push_back( text );
    }

    CIUnrealSoundCueServices& m_services;
    AUDIO::CAudioFxDefinition& m_out;
    CORE::CString::StringVector& m_notes;
    CORE::CString::StringVector& m_problems;
    UInt32 m_clips;
    const CORE::CDataNode* m_graphInputs;
    TNodeMap m_nodes;
    TClassMap m_classes;
    CORE::CString::StringSet m_noted;
};

const Float32 CMetaSoundGraphBuilder::Unbounded = 1.0e30f;

/** A key of a curve as the engine stores it */
class SRichCurveKey
{
    public:
    Float32 time;
    Float32 value;
    Float32 arrive;
    Float32 leave;
    UInt32 mode;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIUnrealSoundCueServices::SWave::SWave( void )
    : clip()
    , volume( 1.0f )
    , pitch( 1.0f )
    , looping( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::WriteLosslessAudio( const CORE::CDynamicBuffer& wavFile ,
                                           const CORE::CString& folder         ,
                                           const CORE::CString& name           ,
                                           CORE::CString& vfsPath              ,
                                           CORE::CString& note                 ,
                                           CORE::CString& error                )
{GUCEF_TRACE;

    vfsPath.Clear();
    note.Clear();
    error.Clear();
    const UInt8* bytes = static_cast< const UInt8* >( wavFile.GetConstBufferPtr() );
    if ( wavFile.GetDataSize() < 12 || 0 != memcmp( bytes, "RIFF", 4 ) || 0 != memcmp( bytes + 8, "WAVE", 4 ) )
    {
        error = "The imported sound file is not a WAV file";
        return false;
    }

    // FLAC when the codec is there and the WAV codec decodes the file; else the file as it is
    CORE::CDynamicBuffer encoded;
    AUDIO::TAudioCodecPtr flac;
    if ( !AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodec( "flac", flac ) || flac.IsNULL() || !flac->CanEncode() )
    {
        note = "no FLAC encoder is registered: the WAV file is kept as it is";
    }
    else
    {
        CORE::CDynamicBufferAccess input( wavFile );
        AUDIO::TAudioClipPtr clip;
        if ( !AUDIO::CAudioClip::Decode( "wav", input, clip ) || clip.IsNULL() )
        {
            note = "the WAV file is not in a form the WAV codec decodes: it is kept as it is";
        }
        else
        if ( clip->IsEmpty() )
        {
            note = "the sound holds no samples: the empty WAV file is kept as it is";
        }
        else
        {
            CORE::CDynamicBufferAccess output( encoded );
            if ( !flac->Encode( clip->GetBuffer(), output ) || 0 == encoded.GetDataSize() )
            {
                note = "the FLAC encoder failed on the audio: the WAV file is kept as it is";
                encoded.Clear();
            }
        }
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool asFlac = 0 != encoded.GetDataSize();
    vfsPath = ASSETCONVERTER::CVfsPaths::Join( folder, name + ( asFlac ? ".flac" : ".wav" ) );
    if ( !vfs.StoreAsFile( vfsPath, asFlac ? encoded : wavFile, 0, true ) )
    {
        error = "The audio file " + vfsPath + " cannot be written";
        vfsPath.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::ConvertSoundWave( const CUnrealObjectPathResolver* resolver   ,
                                         CUnrealPackage& package                     ,
                                         UInt32 exportIndex                          ,
                                         CIUnrealOodleProvider* provider             ,
                                         const CORE::CString& folder                 ,
                                         ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                         CORE::CString& error                        ,
                                         bool& unsupported                           ,
                                         bool& providerMissing                       ,
                                         ASSETCONVERTER::CConversionReport* report   )
{GUCEF_TRACE;

    error.Clear();
    unsupported = false;
    providerMissing = false;

    CUnrealSoundWaveReader reader;
    CUnrealSoundWaveReader::SSoundSource source;
    if ( !reader.Read( package, exportIndex, source ) )
    {
        error = reader.GetError();
        unsupported = true;
        return false;
    }
    CORE::CDynamicBuffer file;
    if ( !reader.ReadAudioFile( package, provider, source, file, providerMissing ) )
    {
        error = reader.GetError();
        unsupported = !providerMissing;
        return false;
    }
    CORE::CString vfsPath, note;
    if ( !WriteLosslessAudio( file, folder, source.name, vfsPath, note, error ) )
        return false;
    if ( !note.IsNULLOrEmpty() && GUCEF_NULL != report )
        report->AddApproximation( SourceName, source.name, note );
    if ( GUCEF_NULL != report )
        report->AddOutputFile( vfsPath, CORE::CString::StringVector() );

    effect = ASSETCONVERTER::CAssetAudioEffect();
    effect.name = source.name;
    AUDIO::CAudioFxDefinition& definition = effect.definition;
    definition.id = source.name;
    AUDIO::SAudioFxVariation variation;
    variation.clip = vfsPath;
    variation.volume = source.volume;
    variation.pitch = source.pitch;
    definition.variations.push_back( variation );
    definition.loopCount = source.looping ? 0 : 1;
    definition.spatial = false;

    // the settings of the sound: attenuation, class, concurrency, priority
    if ( GUCEF_NULL != resolver )
    {
        CUnrealArchiveReader exportReader;
        CORE::CDataNode properties( "root" );
        CUnrealPropertyReader propertyReader( package );
        if ( package.OpenExportRange( exportIndex, exportReader ) && propertyReader.ReadExport( exportReader, properties, "SoundWave" ) )
        {
            CPackageCueServices services( *resolver, provider, folder, report );
            CORE::CString::StringVector notes, problems;
            ReadSoundBase( properties, services, definition, notes, problems );
            for ( size_t n=0; GUCEF_NULL != report && n<notes.size(); ++n )
                report->AddApproximation( SourceName, source.name, notes[ n ] );
            for ( size_t p=0; GUCEF_NULL != report && p<problems.size(); ++p )
                report->AddWarning( SourceName, source.name, problems[ p ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::ConvertSoundCue( const CUnrealObjectPathResolver& resolver   ,
                                        CUnrealPackage& package                     ,
                                        UInt32 exportIndex                          ,
                                        CIUnrealOodleProvider* provider             ,
                                        const CORE::CString& folder                 ,
                                        ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                        ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return false;
    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;

    // the properties of the cue
    CORE::CDataNode cue( "root" );
    {
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, cue, "SoundCue" ) )
        {
            report.AddWarning( SourceName, name, "The properties of the sound cue cannot be read: " + reader.GetError() );
            return false;
        }
    }

    // the sound nodes of the package, by package index
    CUnrealSoundCueGraph::TNodeMap nodes;
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        const CORE::CString className = package.GetClassName( package.GetExports()[ e ] );
        if ( 0 != className.HasSubstr( "SoundNode" ) )
            continue;
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        CORE::CDataNode node( "root" );
        if ( !package.OpenExportRange( (UInt32) e, reader ) || !properties.ReadExport( reader, node, className ) )
        {
            report.AddWarning( SourceName, name, "The sound node " + package.GetExports()[ e ].objectName + " of the cue cannot be read" );
            continue;
        }
        node.SetAttribute( CORE::CString( "class" ), CORE::CVariant( className ) );
        node.SetAttribute( CORE::CString( "name" ), CORE::CVariant( package.GetExports()[ e ].objectName ) );
        nodes[ (Int32) e + 1 ] = node;
    }

    CPackageCueServices services( resolver, provider, folder, &report );
    AUDIO::CAudioFxDefinition definition;
    CORE::CString::StringVector notes, problems;
    const bool mapped = CUnrealSoundCueGraph::Map( cue, nodes, services, definition, notes, problems );
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( SourceName, name, notes[ n ] );
    for ( size_t p=0; p<problems.size(); ++p )
        report.AddWarning( SourceName, name, problems[ p ] );
    if ( !mapped )
        return false;
    effect = ASSETCONVERTER::CAssetAudioEffect();
    effect.name = name;
    effect.definition = definition;
    effect.definition.id = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::ConvertMetaSound( const CUnrealObjectPathResolver& resolver   ,
                                         CUnrealPackage& package                     ,
                                         UInt32 exportIndex                          ,
                                         CIUnrealOodleProvider* provider             ,
                                         const CORE::CString& folder                 ,
                                         ASSETCONVERTER::CAssetAudioEffect& effect   ,
                                         ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return false;
    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;
    const CORE::CString className = package.GetClassName( package.GetExports()[ exportIndex ] );

    CORE::CDataNode source( "root" );
    {
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, source, className ) )
        {
            report.AddWarning( SourceName, name, "The properties of the MetaSound cannot be read: " + reader.GetError() );
            return false;
        }
    }

    CPackageCueServices services( resolver, provider, folder, &report );
    AUDIO::CAudioFxDefinition definition;
    definition.id = name;
    CORE::CString::StringVector notes, problems;
    const bool mapped = CUnrealSoundCueGraph::MapMetaSound( source, services, definition, notes, problems );
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( SourceName, name, notes[ n ] );
    for ( size_t p=0; p<problems.size(); ++p )
        report.AddWarning( SourceName, name, problems[ p ] );
    if ( !mapped )
        return false;
    effect = ASSETCONVERTER::CAssetAudioEffect();
    effect.name = name;
    effect.definition = definition;
    effect.definition.id = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundCueGraph::Map( const CORE::CDataNode& cue                 ,
                           const TNodeMap& nodes                      ,
                           CIUnrealSoundCueServices& services         ,
                           AUDIO::CAudioFxDefinition& out             ,
                           CORE::CString::StringVector& notes         ,
                           CORE::CString::StringVector& problems      )
{GUCEF_TRACE;

    const CUnrealObjectProperties values( cue );
    const CORE::CDataNode* first = cue.FindChild( "FirstNode" );
    if ( GUCEF_NULL == first || 0 == first->GetValue().AsInt32( 0, true ) )
    {
        problems.push_back( "The sound cue has no first node" );
        return false;
    }

    AUDIO::CAudioFxDefinition definition;
    definition.id = out.id.IsNULLOrEmpty() ? CORE::CString( "cue" ) : out.id;
    CCueGraphBuilder builder( nodes, services, definition, notes, problems );
    if ( builder.Build( first->GetValue().AsInt32( 0, true ), 0 ) != 0 || 0 == builder.GetClipCount() )
        return false;

    // the whole effect: the multipliers of the cue, then the settings it shares with every sound
    definition.volume = (Float32) values.GetDouble( "VolumeMultiplier", 0.75 );
    definition.pitch = (Float32) values.GetDouble( "PitchMultiplier", 1.0 );
    CUnrealSoundConverter::ReadSoundBase( cue, services, definition, notes, problems );
    out = definition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundCueGraph::MapMetaSound( const CORE::CDataNode& source             ,
                                    CIUnrealSoundCueServices& services         ,
                                    AUDIO::CAudioFxDefinition& out             ,
                                    CORE::CString::StringVector& notes         ,
                                    CORE::CString::StringVector& problems      )
{GUCEF_TRACE;

    const CORE::CDataNode* document = source.FindChild( "RootMetasoundDocument" );
    if ( GUCEF_NULL == document )
    {
        problems.push_back( "The MetaSound has no document" );
        return false;
    }

    AUDIO::CAudioFxDefinition definition;
    definition.id = out.id.IsNULLOrEmpty() ? CORE::CString( "metasound" ) : out.id;
    CMetaSoundGraphBuilder builder( services, definition, notes, problems );
    if ( builder.Build( *document ) != 0 || 0 == builder.GetClipCount() )
        return false;

    // the whole effect: the volume and pitch of the sound, then the settings it shares with every sound
    const CUnrealObjectProperties values( source );
    definition.volume = (Float32) values.GetDouble( "Volume", 1.0 );
    definition.pitch = (Float32) values.GetDouble( "Pitch", 1.0 );
    CUnrealSoundConverter::ReadSoundBase( source, services, definition, notes, problems );
    out = definition;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::ReadRichCurve( const CORE::CDataNode* curve, AUDIO::TAudioFxCurve& out )
{GUCEF_TRACE;

    out = AUDIO::TAudioFxCurve();
    if ( GUCEF_NULL == curve )
        return;
    GUCEF::vector< SRichCurveKey > keys;
    const CORE::CDataNode* list = curve->FindChild( "Keys" );
    for ( const CORE::CDataNode* key = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != key; key = key->GetNext() )
    {
        SRichCurveKey k;
        k.time = key->GetAttributeValue( "time" ).AsFloat32( 0.0f, true );
        k.value = key->GetAttributeValue( "value" ).AsFloat32( 0.0f, true );
        k.arrive = key->GetAttributeValue( "arriveTangent" ).AsFloat32( 0.0f, true );
        k.leave = key->GetAttributeValue( "leaveTangent" ).AsFloat32( 0.0f, true );
        k.mode = key->GetAttributeValue( "interpMode" ).AsUInt32( 0, true );      // 0 linear, 1 constant, 2 cubic, 3 none
        keys.push_back( k );
    }
    if ( keys.empty() )
    {
        const CORE::CDataNode* defaultValue = curve->FindChild( "DefaultValue" );
        if ( GUCEF_NULL != defaultValue )
        {
            const Float32 value = defaultValue->GetValue().AsFloat32( 3.402823466e+38f, true );
            if ( value < 3.0e+38f )
                out.AddKey( 0.0f, value );
        }
        return;
    }
    for ( size_t i=0; i<keys.size(); ++i )
    {
        // the mode of a key decides the segment after it; the in tangent comes from the mode of the key before
        const SRichCurveKey& k = keys[ i ];
        Float32 in = k.arrive;
        Float32 outTangent = k.leave;
        if ( i > 0 && 0 == keys[ i - 1 ].mode )
        {
            const Float32 span = k.time - keys[ i - 1 ].time;
            in = span > 1e-8f ? ( k.value - keys[ i - 1 ].value ) / span : 0.0f;
        }
        if ( 0 == k.mode && i + 1 < keys.size() )
        {
            const Float32 span = keys[ i + 1 ].time - k.time;
            outTangent = span > 1e-8f ? ( keys[ i + 1 ].value - k.value ) / span : 0.0f;
        }
        const UInt32 index = out.AddKey( k.time, k.value, in, outTangent );
        if ( AUDIO::TAudioFxCurve::INVALID_INDEX == index )
            continue;
        out.SetTangentMode( index, ( 1 == k.mode || 3 == k.mode ) ? MATH::CURVETANGENT_CONSTANT : MATH::CURVETANGENT_FREE );
    }
}

/*-------------------------------------------------------------------------*/

/** The settings of FSoundAttenuationSettings past the distance model and the shape */
static void
ReadAttenuationEffects( const CUnrealObjectProperties& values, Float32 inner, Float32 falloff, AUDIO::SAudioFxAttenuation& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    // spatialisation
    Float32 omni = (Float32) values.GetDouble( "NonSpatializedRadiusStart", values.GetDouble( "OmniRadius", 0.0 ) );
    out.nonSpatializedRadius = std::max( 0.0f, omni );
    out.nonSpatializedRadiusEnd = std::max( out.nonSpatializedRadius, (Float32) values.GetDouble( "NonSpatializedRadiusEnd", 0.0 ) );
    if ( EnumValueOf( values, "NonSpatializedRadiusMode", "Slider" ).HasSubstr( "Disabled" ) >= 0 )
        out.nonSpatializedRadius = out.nonSpatializedRadiusEnd = 0.0f;
    out.stereoSpread = std::max( 0.0f, (Float32) values.GetDouble( "StereoSpread", 200.0 ) );

    // the filters over distance
    out.lowPass = values.GetBool( "bAttenuateWithLPF", false );
    out.lowPassRadiusMin = (Float32) values.GetDouble( "LPFRadiusMin", 3000.0 );
    out.lowPassRadiusMax = (Float32) values.GetDouble( "LPFRadiusMax", 6000.0 );
    out.lowPassCutoffAtMin = (Float32) values.GetDouble( "LPFFrequencyAtMin", 20000.0 );
    out.lowPassCutoffAtMax = (Float32) values.GetDouble( "LPFFrequencyAtMax", 20000.0 );
    out.lowPassLogScale = values.GetBool( "bEnableLogFrequencyScaling", false );
    if ( values.GetBool( "bAttenuateWithHPF", false ) )
        notes.push_back( "the sound has a high pass over distance in the source: there is none" );

    // listener focus
    out.focus = values.GetBool( "bEnableListenerFocus", false );
    out.focusAzimuth = (Float32) values.GetDouble( "FocusAzimuth", 30.0 );
    out.nonFocusAzimuth = (Float32) values.GetDouble( "NonFocusAzimuth", 60.0 );
    out.focusDistanceScale = (Float32) values.GetDouble( "FocusDistanceScale", 1.0 );
    out.nonFocusDistanceScale = (Float32) values.GetDouble( "NonFocusDistanceScale", 1.0 );
    out.focusVolume = (Float32) values.GetDouble( "FocusVolumeAttenuation", 1.0 );
    out.nonFocusVolume = (Float32) values.GetDouble( "NonFocusVolumeAttenuation", 1.0 );
    out.focusPriorityScale = (Float32) values.GetDouble( "FocusPriorityScale", 1.0 );
    out.nonFocusPriorityScale = (Float32) values.GetDouble( "NonFocusPriorityScale", 1.0 );
    if ( out.focus && values.GetBool( "bEnableFocusInterpolation", false ) )
        notes.push_back( "the listener focus is interpolated over time in the source: it changes at once" );

    // occlusion
    out.occlusion = values.GetBool( "bEnableOcclusion", false );
    out.occlusionCutoff = (Float32) values.GetDouble( "OcclusionLowPassFilterFrequency", 20000.0 );
    out.occlusionVolume = (Float32) values.GetDouble( "OcclusionVolumeAttenuation", 1.0 );
    out.occlusionInterpolationTime = (Float32) values.GetDouble( "OcclusionInterpolationTime", 0.1 );

    // the reverb send over distance
    out.reverbSend = values.GetBool( "bEnableReverbSend", true );
    out.reverbWetMin = (Float32) values.GetDouble( "ReverbWetLevelMin", 0.3 );
    out.reverbWetMax = (Float32) values.GetDouble( "ReverbWetLevelMax", 0.95 );
    out.reverbDistanceMin = (Float32) values.GetDouble( "ReverbDistanceMin", inner );
    out.reverbDistanceMax = (Float32) values.GetDouble( "ReverbDistanceMax", inner + falloff );
    if ( out.reverbSend && EnumValueOf( values, "ReverbSendMethod", "Linear" ).HasSubstr( "Linear" ) < 0 )
        notes.push_back( "the reverb send follows a " + EnumValueOf( values, "ReverbSendMethod", "Linear" ) + " method in the source: it is linear over the distance" );

    // priority over distance
    out.priorityAttenuation = values.GetBool( "bEnablePriorityAttenuation", false );
    out.priorityMin = (Float32) values.GetDouble( "PriorityAttenuationMin", 1.0 );
    out.priorityMax = (Float32) values.GetDouble( "PriorityAttenuationMax", 1.0 );
    out.priorityDistanceMin = (Float32) values.GetDouble( "PriorityAttenuationDistanceMin", inner );
    out.priorityDistanceMax = (Float32) values.GetDouble( "PriorityAttenuationDistanceMax", inner + falloff );
    if ( out.priorityAttenuation && EnumValueOf( values, "PriorityAttenuationMethod", "Linear" ).HasSubstr( "Linear" ) < 0 )
        notes.push_back( "the priority attenuation follows a " + EnumValueOf( values, "PriorityAttenuationMethod", "Linear" ) + " method in the source: it is linear over the distance" );

    // what has no counterpart
    if ( values.GetBool( "bEnableSubmixSends", false ) && values.GetCount( "SubmixSendSettings" ) > 0 )
        notes.push_back( "the sound sends to submixes over distance in the source: there are no submix sends" );
    if ( values.GetBool( "bEnableSourceDataOverride", false ) )
        notes.push_back( "the sound has a source data override plugin in the source: it is not carried" );
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::ReadAttenuation( const CORE::CDataNode& settings, AUDIO::SAudioFxAttenuation& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    // a property that is not there has the default of the engine: the struct stores only what differs
    const CUnrealObjectProperties values( settings );
    out = AUDIO::SAudioFxAttenuation();
    out.attenuate = values.GetBool( "bAttenuate", true );
    out.spatialize = values.GetBool( "bSpatialize", true );

    // the shape, with the axes of the play (right, up, forward) from those of the source (forward x, right y, up z)
    const CORE::CString shape = EnumValueOf( values, "AttenuationShape", "Sphere" );
    const Float32 ex = (Float32) values.GetComponent( "AttenuationShapeExtents", "x", 400.0 );
    const Float32 ey = (Float32) values.GetComponent( "AttenuationShapeExtents", "y", 0.0 );
    const Float32 ez = (Float32) values.GetComponent( "AttenuationShapeExtents", "z", 0.0 );
    const Float32 falloff = std::max( 0.0f, (Float32) values.GetDouble( "FalloffDistance", 3600.0 ) );
    Float32 inner = 0.0f;
    if ( shape.HasSubstr( "Capsule" ) >= 0 )
    {
        out.shape = AUDIO::AUDIOFXSHAPE_CAPSULE;
        out.extents = AUDIO::SAudioFxAttenuation::TVector3( ex, ey, 0.0f );
    }
    else
    if ( shape.HasSubstr( "Box" ) >= 0 )
    {
        out.shape = AUDIO::AUDIOFXSHAPE_BOX;
        out.extents = AUDIO::SAudioFxAttenuation::TVector3( ey, ez, ex );
    }
    else
    if ( shape.HasSubstr( "Cone" ) >= 0 )
    {
        out.shape = AUDIO::AUDIOFXSHAPE_CONE;
        out.extents = AUDIO::SAudioFxAttenuation::TVector3( ex, ey, ez );
        out.coneOffset = (Float32) values.GetDouble( "ConeOffset", 0.0 );
        if ( values.GetDouble( "ConeSphereRadius", 0.0 ) > 0.0 || values.GetDouble( "ConeSphereFalloffDistance", 0.0 ) > 0.0 )
            notes.push_back( "the cone attenuation has a sphere around its origin in the source: only the cone is carried" );
    }
    else
    {
        out.shape = AUDIO::AUDIOFXSHAPE_SPHERE;
        inner = std::max( 0.0f, ex );
    }

    // the distance model over the distance from the shape; the source culls the sound past the falloff
    const CORE::CString algorithm = EnumValueOf( values, "DistanceAlgorithm", "Linear" );
    AUDIO::CAudioAttenuation& model = out.distance;
    model.SetRolloff( 1.0f );
    model.SetMinDistance( inner );
    if ( algorithm.HasSubstr( "Linear" ) >= 0 || falloff <= 0.0f )
    {
        model.SetModel( MATH::DISTANCEMODEL_LINEAR_CLAMPED );
        model.SetMaxDistance( inner + falloff );
        return ReadAttenuationEffects( values, inner, falloff, out, notes );
    }
    // a curve of decibels over the distance normalised to the falloff; the last point past the falloff is silence
    static const Float32 Past = 1.001f;
    model.SetModel( MATH::DISTANCEMODEL_CURVE );
    model.ClearCurve();
    const Float32 atMax = (Float32) values.GetDouble( "dBAttenuationAtMax", -60.0 );
    if ( algorithm.HasSubstr( "NaturalSound" ) >= 0 )
    {
        const CORE::CString mode = EnumValueOf( values, "FalloffMode", "Continues" );
        if ( mode.HasSubstr( "Hold" ) >= 0 )
        {
            model.SetMaxDistance( inner + falloff );
            model.AddCurvePoint( 0.0f, 0.0f );
            model.AddCurvePoint( 1.0f, atMax );
        }
        else
        if ( mode.HasSubstr( "Silent" ) >= 0 || atMax >= -0.01f )
        {
            model.SetMaxDistance( inner + falloff * Past );
            model.AddCurvePoint( 0.0f, 0.0f );
            model.AddCurvePoint( 1.0f / Past, atMax );
            model.AddCurvePoint( 1.0f, -120.0f );
        }
        else
        {
            // the slope goes on past the falloff down to silence
            const Float32 stretch = std::max( 1.0f, -120.0f / atMax );
            model.SetMaxDistance( inner + falloff * stretch );
            model.AddCurvePoint( 0.0f, 0.0f );
            model.AddCurvePoint( 1.0f, atMax * stretch );
        }
        return ReadAttenuationEffects( values, inner, falloff, out, notes );
    }
    AUDIO::TAudioFxCurve custom;
    const bool isCustom = algorithm.HasSubstr( "Custom" ) >= 0;
    if ( isCustom )
    {
        const CORE::CDataNode* runtime = settings.FindChild( "CustomAttenuationCurve" );
        const CORE::CDataNode* editor = GUCEF_NULL != runtime ? runtime->FindChild( "EditorCurveData" ) : GUCEF_NULL;
        ReadRichCurve( GUCEF_NULL != editor ? editor : runtime, custom );
    }
    model.SetMaxDistance( inner + falloff * Past );
    for ( UInt32 s=0; s<CurveSamples; ++s )
    {
        const Float32 x = (Float32) s / (Float32) ( CurveSamples - 1 );
        Float32 gain = 1.0f;
        if ( isCustom )
            gain = custom.GetKeyCount() > 0 ? custom.Evaluate( x ) : 1.0f - x;
        else
        if ( algorithm.HasSubstr( "LogReverse" ) >= 0 )
            gain = x < 1.0f ? 1.0f + 0.5f * logf( 1.0f - x ) : 0.0f;
        else
        if ( algorithm.HasSubstr( "Logarithmic" ) >= 0 )
            gain = -0.5f * logf( std::max( x, 1e-8f ) );
        else
        if ( algorithm.HasSubstr( "Inverse" ) >= 0 )
            gain = 0.02f / std::max( x, 1e-8f );
        else
        {
            notes.push_back( "the distance algorithm " + algorithm + " is not known: it is linear" );
            model.ClearCurve();
            model.SetModel( MATH::DISTANCEMODEL_LINEAR_CLAMPED );
            model.SetMaxDistance( inner + falloff );
            return ReadAttenuationEffects( values, inner, falloff, out, notes );
        }
        gain = gain < 0.0f ? 0.0f : ( gain > 1.0f ? 1.0f : gain );
        model.AddCurvePoint( x / Past, ToDecibels( gain ) );
    }
    model.AddCurvePoint( 1.0f, -120.0f );
    ReadAttenuationEffects( values, inner, falloff, out, notes );
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::ReadConcurrencyGroup( const CORE::CDataNode& settings, AUDIO::SAudioFxConcurrencyGroup& group, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CUnrealObjectProperties values( settings );
    group.maxInstances = (UInt32) std::max( 1, values.GetInt32( "MaxCount", 16 ) );
    AUDIO::TAudioFxResolution resolution = AUDIO::AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_OLDEST;
    if ( AUDIO::CAudioFxDefinition::StringToResolution( EnumValueOf( values, "ResolutionRule", "StopFarthestThenOldest" ), resolution ) )
        group.resolution = resolution;
    group.volumeScale = (Float32) values.GetDouble( "VolumeScale", 1.0 );
    group.retriggerTime = std::max( 0.0f, (Float32) values.GetDouble( "RetriggerTime", 0.0 ) );
    group.perOwner = values.GetBool( "bLimitToOwner", false );
    if ( group.volumeScale < 1.0f && EnumValueOf( values, "VolumeScaleMode", "Default" ).HasSubstr( "Default" ) < 0 )
        notes.push_back( "the concurrency scales the volume of the " + EnumValueOf( values, "VolumeScaleMode", "Default" ) + " plays in the source: it scales the older ones" );
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::SetConcurrencyGroups( AUDIO::CAudioFxDefinition& out, const AUDIO::CAudioFxDefinition::TConcurrencyGroupVector& groups )
{GUCEF_TRACE;

    if ( 1 == groups.size() && !groups[ 0 ].perOwner )
    {
        out.concurrencyGroups.clear();
        out.maxInstances = groups[ 0 ].maxInstances;
        out.resolution = groups[ 0 ].resolution;
        out.concurrencyGroup = groups[ 0 ].id;
        out.concurrencyVolumeScale = groups[ 0 ].volumeScale;
        out.retriggerTime = groups[ 0 ].retriggerTime;
        return;
    }
    out.SetConcurrencyGroups( groups );
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::ReadConcurrency( const CORE::CDataNode& settings, AUDIO::CAudioFxDefinition& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    AUDIO::SAudioFxConcurrencyGroup group;
    group.id = out.concurrencyGroup;
    ReadConcurrencyGroup( settings, group, notes );
    AUDIO::CAudioFxDefinition::TConcurrencyGroupVector groups;
    groups.push_back( group );
    SetConcurrencyGroups( out, groups );
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConverter::ReadSoundBase( const CORE::CDataNode& sound                 ,
                                      CIUnrealSoundCueServices& services           ,
                                      AUDIO::CAudioFxDefinition& out               ,
                                      CORE::CString::StringVector& notes           ,
                                      CORE::CString::StringVector& problems        )
{GUCEF_TRACE;

    const CUnrealObjectProperties values( sound );

    // attenuation
    AUDIO::SAudioFxAttenuation attenuation;
    if ( CCueGraphBuilder::AttenuationOf( values, services, attenuation, notes, problems ) )
    {
        out.spatial = true;
        out.attenuation = attenuation;
    }

    // the sound class and its parents
    CORE::CString classPath = ReferencePathOf( values.Find( "SoundClassObject" ) );
    for ( UInt32 depth=0; !classPath.IsNULLOrEmpty() && depth<16; ++depth )
    {
        CORE::CDataNode properties( "root" );
        if ( !services.GetAsset( classPath, "SoundClass", properties ) )
        {
            if ( 0 == depth )
                out.category = ObjectNameOf( classPath );
            problems.push_back( "The sound class " + classPath + " cannot be read: its volume and pitch do not apply" );
            break;
        }
        if ( 0 == depth )
            out.category = ObjectNameOf( classPath );
        const CUnrealObjectProperties classValues( properties );
        out.volume *= (Float32) classValues.GetDouble( "Properties/Volume", 1.0 );
        out.pitch *= (Float32) classValues.GetDouble( "Properties/Pitch", 1.0 );
        classPath = ReferencePathOf( classValues.Find( "ParentClass" ) );
    }

    // concurrency
    if ( values.GetBool( "bOverrideConcurrency", false ) )
    {
        const CORE::CDataNode* settings = values.Find( "ConcurrencyOverrides" );
        CORE::CDataNode empty( "ConcurrencyOverrides" );
        ReadConcurrency( GUCEF_NULL != settings ? *settings : empty, out, notes );
    }
    else
    {
        CORE::CString::StringVector sets;
        const CORE::CDataNode* set = values.Find( "ConcurrencySet" );
        for ( const CORE::CDataNode* entry = GUCEF_NULL != set ? set->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CString path = ReferencePathOf( entry );
            if ( !path.IsNULLOrEmpty() )
                sets.push_back( path );
        }
        const CORE::CString single = ReferencePathOf( values.Find( "SoundConcurrencySettings" ) );
        if ( sets.empty() && !single.IsNULLOrEmpty() )
            sets.push_back( single );
        AUDIO::CAudioFxDefinition::TConcurrencyGroupVector groups;
        for ( size_t s=0; s<sets.size(); ++s )
        {
            CORE::CDataNode properties( "root" );
            if ( !services.GetAsset( sets[ s ], "SoundConcurrency", properties ) )
            {
                problems.push_back( "The sound concurrency " + sets[ s ] + " cannot be read: the sound is not limited by it" );
                continue;
            }
            const CORE::CDataNode* settings = properties.FindChild( "Concurrency" );
            CORE::CDataNode empty( "Concurrency" );
            AUDIO::SAudioFxConcurrencyGroup group;
            group.id = sets[ s ];
            ReadConcurrencyGroup( GUCEF_NULL != settings ? *settings : empty, group, notes );
            groups.push_back( group );
        }
        if ( !groups.empty() )
            SetConcurrencyGroups( out, groups );
    }

    // priority: a factor around 1 in the source
    out.priority = (Int32) floor( values.GetDouble( "Priority", 1.0 ) * 100.0 + 0.5 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::ReadAssetProperties( const CUnrealObjectPathResolver& resolver, const CORE::CString& objectPath, const CORE::CString& className, CORE::CDataNode& properties )
{GUCEF_TRACE;

    CPackageCueServices services( resolver, GUCEF_NULL, CORE::CString::Empty, GUCEF_NULL );
    return services.GetAsset( objectPath, className, properties );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::AddToScene( const CUnrealObjectPathResolver& resolver   ,
                                   const CORE::CString& soundObjectPath        ,
                                   CIUnrealOodleProvider* provider             ,
                                   const CORE::CString& folder                 ,
                                   ASSETCONVERTER::CAssetScene& scene          ,
                                   ASSETCONVERTER::CConversionReport& report   ,
                                   Int32& audioEffect                          )
{GUCEF_TRACE;

    audioEffect = -1;
    for ( size_t e=0; e<scene.m_audioEffects.size(); ++e )
        if ( scene.m_audioEffects[ e ].source == soundObjectPath )
        {
            audioEffect = (Int32) e;
            return true;
        }

    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( soundObjectPath, ASSETCONVERTER::CAssetReference::KindUsesSound, vfsPath ) )
    {
        report.AddWarning( SourceName, soundObjectPath, "The sound is not in the pack (engine or plugin content, or another pack): the effect plays without it" );
        return false;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( SourceName, soundObjectPath, "The package of the sound cannot be read: " + package.GetError() );
        return false;
    }
    const Int32 index = FindSoundExport( package, soundObjectPath, SoundClasses );
    if ( index < 0 )
    {
        report.AddWarning( SourceName, soundObjectPath, "The package holds no SoundWave, SoundCue or MetaSoundSource" );
        return false;
    }
    ASSETCONVERTER::CAssetAudioEffect effect;
    const CORE::CString soundClass = package.GetClassName( package.GetExports()[ (size_t) index ] );
    if ( "MetaSoundSource" == soundClass )
    {
        if ( !ConvertMetaSound( resolver, package, (UInt32) index, provider, folder, effect, report ) )
        {
            report.AddWarning( SourceName, soundObjectPath, "The MetaSound is not converted: none of its sounds could be converted" );
            return false;
        }
    }
    else
    if ( "SoundCue" == soundClass )
    {
        if ( !ConvertSoundCue( resolver, package, (UInt32) index, provider, folder, effect, report ) )
        {
            report.AddWarning( SourceName, soundObjectPath, "The sound cue is not converted: none of its sounds could be converted" );
            return false;
        }
    }
    else
    {
        CORE::CString error;
        bool unsupported = false;
        bool providerMissing = false;
        if ( !ConvertSoundWave( &resolver, package, (UInt32) index, provider, folder, effect, error, unsupported, providerMissing, &report ) )
        {
            if ( unsupported || providerMissing )
                report.AddSkipped( SourceName, soundObjectPath, "The sound is not converted: " + error );
            else
                report.AddWarning( SourceName, soundObjectPath, "The sound cannot be converted: " + error );
            return false;
        }
    }

    // one effect per object path; two sounds of the same name in different folders get a suffix
    const CORE::CString baseName = ObjectNameOf( soundObjectPath );
    CORE::CString name = baseName;
    for ( UInt32 suffix=2; ; ++suffix )
    {
        bool taken = false;
        for ( size_t e=0; e<scene.m_audioEffects.size() && !taken; ++e )
            taken = scene.m_audioEffects[ e ].name == name;
        if ( !taken )
            break;
        name = baseName + "_" + CORE::UInt32ToString( suffix );
    }
    effect.name = name;
    effect.source = soundObjectPath;
    effect.definition.id = name;
    scene.m_audioEffects.push_back( effect );
    audioEffect = (Int32) scene.m_audioEffects.size() - 1;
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

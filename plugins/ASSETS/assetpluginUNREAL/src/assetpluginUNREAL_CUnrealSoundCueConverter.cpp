/*
 *  assetpluginUNREAL: SoundWave, SoundCue and SoundAttenuation to audio effects and lossless audio files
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
static const char* const SoundClasses[] = { "SoundWave", "SoundCue", GUCEF_NULL };
static const char* const AttenuationClasses[] = { "SoundAttenuation", GUCEF_NULL };

/** The services of the walk of a cue of a package: the waves through the resolver, cached by object path */
class CPackageCueServices : public CIUnrealSoundCueServices
{
    public:

    CPackageCueServices( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CConversionReport& report )
        : m_resolver( resolver ), m_provider( provider ), m_folder( folder ), m_report( report ), m_waves(), m_failed(), m_attenuations()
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
            m_report.AddWarning( SourceName, objectPath, "The sound is not in the pack (engine or plugin content, or another pack)" );
            return false;
        }
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            m_report.AddWarning( SourceName, objectPath, "The package of the sound cannot be read: " + package.GetError() );
            return false;
        }
        const Int32 index = FindSoundExport( package, objectPath, WaveClasses );
        if ( index < 0 )
        {
            m_report.AddWarning( SourceName, objectPath, "The package holds no SoundWave" );
            return false;
        }
        ASSETCONVERTER::CAssetAudioEffect effect;
        CORE::CString error;
        bool unsupported = false;
        bool providerMissing = false;
        if ( !CUnrealSoundConverter::ConvertSoundWave( &m_resolver, package, (UInt32) index, m_provider, m_folder, effect, error, unsupported, providerMissing ) )
        {
            if ( unsupported || providerMissing )
                m_report.AddSkipped( SourceName, objectPath, "The sound is not converted: " + error );
            else
                m_report.AddWarning( SourceName, objectPath, "The sound cannot be converted: " + error );
            return false;
        }
        wave = SWave();
        const AUDIO::CAudioFxDefinition& definition = effect.definition;
        wave.clip = definition.variations.empty() ? CORE::CString::Empty : definition.variations[ 0 ].clip;
        wave.volume = definition.variations.empty() ? 1.0f : definition.variations[ 0 ].volume;
        wave.pitch = definition.variations.empty() ? 1.0f : definition.variations[ 0 ].pitch;
        wave.looping = 0 == definition.loopCount;
        wave.spatial = definition.spatial;
        wave.attenuation = definition.attenuation;
        m_failed.erase( objectPath );
        m_waves[ objectPath ] = wave;
        return true;
    }

    virtual bool GetAttenuation( const CORE::CString& objectPath, AUDIO::CAudioAttenuation& out, bool& attenuates ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TAttenuationMap::const_iterator found = m_attenuations.find( objectPath );
        if ( found != m_attenuations.end() )
        {
            out = (*found).second.first;
            attenuates = (*found).second.second;
            return true;
        }
        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
        {
            m_report.AddInfo( SourceName, objectPath, "The sound attenuation is not in the pack: the settings of the sound itself are used" );
            return false;
        }
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
            return false;
        const Int32 index = FindSoundExport( package, objectPath, AttenuationClasses );
        if ( index < 0 )
            return false;
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( (UInt32) index, reader ) || !properties.ReadExport( reader, root, "SoundAttenuation" ) )
            return false;
        const CORE::CDataNode* settings = root.FindChild( "Attenuation" );
        if ( GUCEF_NULL == settings )
        {
            // an asset that keeps the defaults of the engine
            CORE::CDataNode empty( "Attenuation" );
            attenuates = CUnrealSoundConverter::ReadAttenuation( empty, out, attenuates );
        }
        else
            CUnrealSoundConverter::ReadAttenuation( *settings, out, attenuates );
        m_attenuations[ objectPath ] = std::make_pair( out, attenuates );
        return true;
    }

    private:

    typedef GUCEF::map< CORE::CString, SWave > TWaveMap;
    typedef GUCEF::map< CORE::CString, std::pair< AUDIO::CAudioAttenuation, bool > > TAttenuationMap;

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    CORE::CString m_folder;
    ASSETCONVERTER::CConversionReport& m_report;
    TWaveMap m_waves;
    CORE::CString::StringSet m_failed;
    TAttenuationMap m_attenuations;
};

/** The state of the walk: what the nodes above a node make of it, and what the leaves found */
struct SCuePath
{
    Float32 volumeMin, volumeMax, pitchMin, pitchMax;   /**< the product of the modulators above */
    Float32 weight;                                     /**< the product of the random weights above */
    Float32 volume;                                     /**< the product of the mixer inputs above */
    Float32 delay;                                      /**< seconds, the sum of the delays above */
    UInt32 loops;                                       /**< 0: until stopped */
    bool haveAttenuation;
    bool attenuates;
    AUDIO::CAudioAttenuation attenuation;

    SCuePath( void )
        : volumeMin( 1.0f ), volumeMax( 1.0f ), pitchMin( 1.0f ), pitchMax( 1.0f ), weight( 1.0f ), volume( 1.0f ), delay( 0.0f ), loops( 1 )
        , haveAttenuation( false ), attenuates( false ), attenuation()
    {
    }
};

/** What the leaves of the graph, the sound players, add up to */
struct SCueResult
{
    AUDIO::CAudioFxDefinition::TVariationVector variations;
    bool haveRanges;
    Float32 volumeMin, volumeMax, pitchMin, pitchMax;
    bool rangesDiffer;
    Float32 delay;
    bool haveDelay;
    bool delaysDiffer;
    UInt32 loops;
    bool haveLoops;
    bool loopsDiffer;
    bool modeSet;
    AUDIO::TAudioFxPlayMode mode;
    bool haveAttenuation;
    bool attenuates;
    AUDIO::CAudioAttenuation attenuation;
    bool attenuationsDiffer;
    CORE::CString::StringSet passedThrough;

    SCueResult( void )
        : variations(), haveRanges( false ), volumeMin( 1.0f ), volumeMax( 1.0f ), pitchMin( 1.0f ), pitchMax( 1.0f ), rangesDiffer( false )
        , delay( 0.0f ), haveDelay( false ), delaysDiffer( false ), loops( 1 ), haveLoops( false ), loopsDiffer( false )
        , modeSet( false ), mode( AUDIO::AUDIOFXPLAYMODE_RANDOM ), haveAttenuation( false ), attenuates( false ), attenuation(), attenuationsDiffer( false ), passedThrough()
    {
    }
};

/** The walk of the nodes from the root down */
class CCueWalker
{
    public:

    CCueWalker( const CUnrealSoundCueGraph::TNodeMap& nodes, CIUnrealSoundCueServices& services, SCueResult& result, CORE::CString::StringVector& notes, CORE::CString::StringVector& problems )
        : m_nodes( nodes ), m_services( services ), m_result( result ), m_notes( notes ), m_problems( problems )
    {
    }

    static void AttenuationOf( const CUnrealObjectProperties& values, CIUnrealSoundCueServices& services, SCuePath& path, bool& found, CORE::CString::StringVector& problems )
    {GUCEF_TRACE;

        found = false;
        if ( values.GetBool( "bOverrideAttenuation", false ) )
        {
            const CORE::CDataNode* settings = values.Find( "AttenuationOverrides" );
            if ( GUCEF_NULL != settings )
            {
                path.haveAttenuation = true;
                path.attenuates = CUnrealSoundConverter::ReadAttenuation( *settings, path.attenuation, path.attenuates );
                found = true;
                return;
            }
        }
        const CORE::CString asset = ReferencePathOf( values.Find( "AttenuationSettings" ) );
        if ( !asset.IsNULLOrEmpty() )
        {
            AUDIO::CAudioAttenuation attenuation;
            bool attenuates = false;
            if ( services.GetAttenuation( asset, attenuation, attenuates ) )
            {
                path.haveAttenuation = true;
                path.attenuation = attenuation;
                path.attenuates = attenuates;
                found = true;
            }
            else
                problems.push_back( "The sound attenuation " + asset + " cannot be read" );
        }
    }

    void Walk( Int32 id, const SCuePath& path, UInt32 depth )
    {GUCEF_TRACE;

        if ( 0 == id )
            return;
        if ( depth > MaxCueDepth )
        {
            m_problems.push_back( "The nodes of the cue nest deeper than " + CORE::UInt32ToString( MaxCueDepth ) + " levels" );
            return;
        }
        CUnrealSoundCueGraph::TNodeMap::const_iterator found = m_nodes.find( id );
        if ( found == m_nodes.end() )
        {
            m_problems.push_back( "The cue refers to a node (" + CORE::Int32ToString( id ) + ") that is not in its package" );
            return;
        }
        const CORE::CDataNode& node = (*found).second;
        const CORE::CString className = node.GetAttributeValue( "class" ).AsString();
        const CUnrealObjectProperties values( node );

        // the children, in order; empty pins are 0
        GUCEF::vector< Int32 > children;
        const CORE::CDataNode* childNodes = node.FindChild( "ChildNodes" );
        for ( const CORE::CDataNode* child = GUCEF_NULL != childNodes ? childNodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != child; child = child->GetNext() )
            children.push_back( child->GetValue().AsInt32( 0, true ) );
        UInt32 connected = 0;
        for ( size_t c=0; c<children.size(); ++c )
            if ( 0 != children[ c ] )
                ++connected;

        SCuePath here = path;
        if ( "SoundNodeWavePlayer" == className )
        {
            CORE::CString wavePath = ReferencePathOf( node.FindChild( "SoundWave" ) );
            if ( wavePath.IsNULLOrEmpty() )
                wavePath = ReferencePathOf( node.FindChild( "SoundWaveAssetPtr" ) );
            if ( wavePath.IsNULLOrEmpty() )
            {
                m_problems.push_back( "A sound wave player of the cue plays no sound" );
                return;
            }
            CIUnrealSoundCueServices::SWave wave;
            if ( !m_services.GetWave( wavePath, wave ) )
            {
                m_problems.push_back( "The sound " + wavePath + " cannot be converted" );
                return;
            }
            if ( values.GetBool( "bLooping", false ) || wave.looping )
                here.loops = 0;
            AUDIO::SAudioFxVariation variation;
            variation.clip = wave.clip;
            variation.weight = here.weight > 0.0f ? here.weight : 1.0f;
            variation.volume = wave.volume * here.volume;
            variation.pitch = wave.pitch;
            m_result.variations.push_back( variation );
            AddLeaf( here, wave );
            return;
        }
        if ( "SoundNodeModulator" == className )
        {
            here.pitchMin *= (Float32) values.GetDouble( "PitchMin", 0.95 );
            here.pitchMax *= (Float32) values.GetDouble( "PitchMax", 1.05 );
            here.volumeMin *= (Float32) values.GetDouble( "VolumeMin", 0.95 );
            here.volumeMax *= (Float32) values.GetDouble( "VolumeMax", 1.05 );
        }
        else
        if ( "SoundNodeLooping" == className )
            here.loops = values.GetBool( "bLoopIndefinitely", true ) ? 0 : (UInt32) values.GetInt32( "LoopCount", 1 );
        else
        if ( "SoundNodeDelay" == className )
            here.delay += 0.5f * (Float32) ( values.GetDouble( "DelayMin", 0.0 ) + values.GetDouble( "DelayMax", 0.0 ) );
        else
        if ( "SoundNodeAttenuation" == className )
        {
            bool applied = false;
            AttenuationOf( values, m_services, here, applied, m_problems );
        }
        else
        if ( "SoundNodeRandom" != className && "SoundNodeMixer" != className && "SoundNodeConcatenator" != className )
        {
            // a node this reader does not know: its first child plays
            m_result.passedThrough.insert( className );
            for ( size_t c=0; c<children.size(); ++c )
                if ( 0 != children[ c ] )
                {
                    Walk( children[ c ], here, depth + 1 );
                    return;
                }
            return;
        }

        const bool container = "SoundNodeRandom" == className || "SoundNodeMixer" == className || "SoundNodeConcatenator" == className;
        if ( container && connected > 1 )
        {
            const AUDIO::TAudioFxPlayMode mode = "SoundNodeRandom" == className ? AUDIO::AUDIOFXPLAYMODE_RANDOM : ( "SoundNodeMixer" == className ? AUDIO::AUDIOFXPLAYMODE_ALL : AUDIO::AUDIOFXPLAYMODE_SEQUENCE );
            if ( !m_result.modeSet )
            {
                m_result.modeSet = true;
                m_result.mode = mode;
            }
            else
            if ( m_result.mode != mode )
                m_notes.push_back( "the node " + className + " inside a node that plays its children another way is played as " + CORE::CString( AUDIO::CAudioFxDefinition::PlayModeToString( m_result.mode ) ) );
        }
        const CORE::CDataNode* weights = node.FindChild( "Weights" );
        const CORE::CDataNode* inputVolumes = node.FindChild( "InputVolume" );
        for ( size_t c=0; c<children.size(); ++c )
        {
            if ( 0 == children[ c ] )
                continue;
            SCuePath branch = here;
            if ( "SoundNodeRandom" == className && GUCEF_NULL != weights )
            {
                const CORE::CDataNode* weight = weights->GetChildAtIndex( (UInt32) c );
                if ( GUCEF_NULL != weight )
                    branch.weight *= weight->GetValue().AsFloat32( 1.0f, true );
            }
            if ( ( "SoundNodeMixer" == className || "SoundNodeConcatenator" == className ) && GUCEF_NULL != inputVolumes )
            {
                const CORE::CDataNode* volume = inputVolumes->GetChildAtIndex( (UInt32) c );
                if ( GUCEF_NULL != volume )
                    branch.volume *= volume->GetValue().AsFloat32( 1.0f, true );
            }
            Walk( children[ c ], branch, depth + 1 );
        }
    }

    private:

    void AddLeaf( const SCuePath& path, const CIUnrealSoundCueServices::SWave& wave )
    {GUCEF_TRACE;

        if ( !m_result.haveRanges )
        {
            m_result.haveRanges = true;
            m_result.volumeMin = path.volumeMin; m_result.volumeMax = path.volumeMax;
            m_result.pitchMin = path.pitchMin; m_result.pitchMax = path.pitchMax;
        }
        else
        {
            if ( path.volumeMin != m_result.volumeMin || path.volumeMax != m_result.volumeMax || path.pitchMin != m_result.pitchMin || path.pitchMax != m_result.pitchMax )
                m_result.rangesDiffer = true;
            m_result.volumeMin = std::min( m_result.volumeMin, path.volumeMin ); m_result.volumeMax = std::max( m_result.volumeMax, path.volumeMax );
            m_result.pitchMin = std::min( m_result.pitchMin, path.pitchMin ); m_result.pitchMax = std::max( m_result.pitchMax, path.pitchMax );
        }
        if ( !m_result.haveDelay )
        {
            m_result.haveDelay = true;
            m_result.delay = path.delay;
        }
        else
        {
            if ( path.delay != m_result.delay )
                m_result.delaysDiffer = true;
            m_result.delay = std::max( m_result.delay, path.delay );
        }
        if ( !m_result.haveLoops )
        {
            m_result.haveLoops = true;
            m_result.loops = path.loops;
        }
        else
        {
            if ( path.loops != m_result.loops )
                m_result.loopsDiffer = true;
            m_result.loops = ( 0 == path.loops || 0 == m_result.loops ) ? 0 : std::max( path.loops, m_result.loops );
        }

        // the attenuation of the nodes above the leaf, else the one of the wave
        bool have = path.haveAttenuation;
        bool attenuates = path.attenuates;
        AUDIO::CAudioAttenuation attenuation = path.attenuation;
        if ( !have && wave.spatial )
        {
            have = true;
            attenuates = true;
            attenuation = wave.attenuation;
        }
        if ( have )
        {
            if ( !m_result.haveAttenuation )
            {
                m_result.haveAttenuation = true;
                m_result.attenuates = attenuates;
                m_result.attenuation = attenuation;
            }
            else
            if ( m_result.attenuates != attenuates || m_result.attenuation != attenuation )
                m_result.attenuationsDiffer = true;
        }
    }

    const CUnrealSoundCueGraph::TNodeMap& m_nodes;
    CIUnrealSoundCueServices& m_services;
    SCueResult& m_result;
    CORE::CString::StringVector& m_notes;
    CORE::CString::StringVector& m_problems;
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
    , spatial( false )
    , attenuation()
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
                                         bool& providerMissing                       )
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

    // the attenuation settings of the wave, when it names them and they are in the pack
    if ( GUCEF_NULL != resolver && !source.attenuation.IsNULLOrEmpty() )
    {
        CORE::CString attenuationPath;
        if ( resolver->ResolveReference( source.attenuation, ASSETCONVERTER::CAssetReference::KindDependsOn, attenuationPath, true ) )
        {
            CUnrealPackage attenuationPackage;
            if ( attenuationPackage.Open( attenuationPath ) )
            {
                for ( UInt32 i=0; i<attenuationPackage.GetExports().size(); ++i )
                {
                    if ( "SoundAttenuation" != attenuationPackage.GetClassName( attenuationPackage.GetExports()[ i ] ) )
                        continue;
                    CUnrealArchiveReader exportReader;
                    CORE::CDataNode root( "root" );
                    CUnrealPropertyReader properties( attenuationPackage );
                    if ( attenuationPackage.OpenExportRange( i, exportReader ) && properties.ReadExport( exportReader, root, "SoundAttenuation" ) )
                    {
                        const CORE::CDataNode* settings = root.FindChild( "Attenuation" );
                        bool attenuates = false;
                        if ( GUCEF_NULL != settings && ReadAttenuation( *settings, definition.attenuation, attenuates ) )
                            definition.spatial = attenuates;
                    }
                    break;
                }
            }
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
        nodes[ (Int32) e + 1 ] = node;
    }

    CPackageCueServices services( resolver, provider, folder, report );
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

    SCueResult result;
    CCueWalker walker( nodes, services, result, notes, problems );
    SCuePath path;
    // the attenuation the cue itself carries applies to every node under it, the one of a node wins
    bool cueAttenuation = false;
    CCueWalker::AttenuationOf( values, services, path, cueAttenuation, problems );
    walker.Walk( first->GetValue().AsInt32( 0, true ), path, 0 );
    if ( result.variations.empty() )
        return false;

    out.variations = result.variations;
    out.playMode = result.modeSet ? result.mode : AUDIO::AUDIOFXPLAYMODE_RANDOM;
    const Float32 volumeMultiplier = (Float32) values.GetDouble( "VolumeMultiplier", 0.75 );
    const Float32 pitchMultiplier = (Float32) values.GetDouble( "PitchMultiplier", 1.0 );
    out.volumeMin = result.volumeMin * volumeMultiplier;
    out.volumeMax = result.volumeMax * volumeMultiplier;
    out.pitchMin = result.pitchMin * pitchMultiplier;
    out.pitchMax = result.pitchMax * pitchMultiplier;
    out.delay = result.delay;
    out.loopCount = result.loops;
    if ( result.rangesDiffer )
        notes.push_back( "the volume and pitch ranges of the branches of the cue differ: the widest range is used for all of them" );
    if ( result.delaysDiffer )
        notes.push_back( "the delays of the branches of the cue differ: the longest is used for all of them" );
    if ( result.loopsDiffer )
        notes.push_back( "the branches of the cue loop differently: the effect loops when one of them does" );
    if ( result.attenuationsDiffer )
        notes.push_back( "the branches of the cue have different attenuation: the first is used for all of them" );
    for ( CORE::CString::StringSet::const_iterator p = result.passedThrough.begin(); p != result.passedThrough.end(); ++p )
        notes.push_back( "the sound node " + (*p) + " has no counterpart: its first child plays" );
    if ( result.haveAttenuation )
    {
        out.spatial = result.attenuates;
        if ( result.attenuates )
            out.attenuation = result.attenuation;
    }

    // the concurrency of the cue
    if ( values.GetBool( "bOverrideConcurrency", false ) )
    {
        out.maxInstances = (UInt32) values.GetInt32( "ConcurrencyOverrides/MaxCount", 16 );
        out.stealOldest = values.GetString( "ConcurrencyOverrides/ResolutionRule", "StopFarthestThenOldest" ).HasSubstr( "Oldest" ) >= 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundConverter::ReadAttenuation( const CORE::CDataNode& settings, AUDIO::CAudioAttenuation& out, bool& attenuates )
{GUCEF_TRACE;

    // a property that is not there has the default of the engine: the struct stores only what differs
    const CUnrealObjectProperties values( settings );
    attenuates = values.GetBool( "bAttenuate", true );
    if ( !attenuates )
        return false;

    const CORE::CString algorithm = values.GetString( "DistanceAlgorithm", "ATTENUATION_Linear" );
    MATH::TDistanceModel model = MATH::DISTANCEMODEL_LINEAR_CLAMPED;
    if ( algorithm.HasSubstr( "Logarithmic" ) >= 0 || algorithm.HasSubstr( "Inverse" ) >= 0 || algorithm.HasSubstr( "NaturalSound" ) >= 0 )
        model = MATH::DISTANCEMODEL_INVERSE_CLAMPED;

    // the inner radius is the extent of the shape, the outer radius is that and the falloff distance
    const Float32 inner = (Float32) values.GetComponent( "AttenuationShapeExtents", "x", 400.0 );
    const Float32 falloff = (Float32) values.GetDouble( "FalloffDistance", 3600.0 );
    out.SetModel( model );
    out.SetMinDistance( inner > 0.0f ? inner : 0.0f );
    out.SetMaxDistance( ( inner > 0.0f ? inner : 0.0f ) + ( falloff > 0.0f ? falloff : 0.0f ) );
    out.SetRolloff( 1.0f );
    return true;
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
    const CORE::CString name = ObjectNameOf( soundObjectPath );
    for ( size_t e=0; e<scene.audioEffects.size(); ++e )
        if ( scene.audioEffects[ e ].name == name )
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
        report.AddWarning( SourceName, soundObjectPath, "The package holds no SoundWave or SoundCue" );
        return false;
    }
    ASSETCONVERTER::CAssetAudioEffect effect;
    if ( "SoundCue" == package.GetClassName( package.GetExports()[ (size_t) index ] ) )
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
        if ( !ConvertSoundWave( &resolver, package, (UInt32) index, provider, folder, effect, error, unsupported, providerMissing ) )
        {
            if ( unsupported || providerMissing )
                report.AddSkipped( SourceName, soundObjectPath, "The sound is not converted: " + error );
            else
                report.AddWarning( SourceName, soundObjectPath, "The sound cannot be converted: " + error );
            return false;
        }
    }
    effect.name = name;
    effect.definition.id = name;
    scene.audioEffects.push_back( effect );
    audioEffect = (Int32) scene.audioEffects.size() - 1;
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

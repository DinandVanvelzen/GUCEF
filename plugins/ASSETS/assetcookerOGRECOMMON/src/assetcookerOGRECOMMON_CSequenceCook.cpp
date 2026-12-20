/*
 *  assetcookerOGRECOMMON: Cooks the level sequences of an asset of the intermediate into .gupseq files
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#include "assetcookerOGRECOMMON_CSequenceCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef SFX::CLevelSequenceDefinition TDefinition;

/*-------------------------------------------------------------------------*/

static void
CopyKeys( const ASSETCONVERTER::CAssetSequence::TKeyVector& source, TDefinition::TKeyVector& target )
{
    for ( size_t k=0; k<source.size(); ++k )
    {
        TDefinition::SKey key;
        key.time = source[ k ].time;
        key.value = source[ k ].value;
        key.inTangent = source[ k ].inTangent;
        key.outTangent = source[ k ].outTangent;
        key.interpolation = source[ k ].interpolation;
        target.push_back( key );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSequenceCook::CSequenceCook( const ASSETCONVERTER::CAssetScene& scene     ,
                              COutputNames& names                          ,
                              const CORE::CString& resourcePath            ,
                              ASSETCONVERTER::CConversionReport& report ,
                              const CORE::CString& sourceName        )
    : m_scene( scene )
    , m_names( names )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_files()
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_sidecarSequences()
    , m_nodeNames()
    , m_effectFiles()
    , m_materialNames()
    , m_collectionNames()
    , m_materialFactors()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    if ( !m_scene.sequences.empty() )
        return;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadSequences( sidecar, m_sidecarSequences ) )
        m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "a sequence of the sidecar cannot be read" );
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetAudioEffectFiles( const CORE::CString::StringVector& effectFiles )
{GUCEF_TRACE;

    m_effectFiles = effectFiles;
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetMaterials( const TMaterialNameMap& materialNames, const CORE::CString::StringMap& collectionNames )
{GUCEF_TRACE;

    m_materialNames = materialNames;
    m_collectionNames = collectionNames;
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetMaterialFactors( const CMaterialFactors& factors )
{GUCEF_TRACE;

    m_materialFactors = factors;
}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::CookMaterialTracks( const ASSETCONVERTER::CAssetSequence& source, const CORE::CString& subject, TDefinition& definition )
{GUCEF_TRACE;

    for ( size_t t=0; t<source.materials.size(); ++t )
    {
        const ASSETCONVERTER::CAssetSequence::SMaterialTrack& entry = source.materials[ t ];
        TDefinition::SMaterialTrack track;
        track.parameter = entry.parameter;
        track.component = entry.component;
        CopyKeys( entry.keys, track.keys );
        if ( track.parameter.IsNULLOrEmpty() || track.component > 3 )
        {
            m_report.AddWarning( m_sourceName, subject, "material track " + CORE::UInt32ToString( (UInt32) t ) + " needs a parameter and a component below 4: the track is left out" );
            continue;
        }
        if ( !entry.collection.IsNULLOrEmpty() )
        {
            const CORE::CString::StringMap::const_iterator collection = m_collectionNames.find( entry.collection );
            if ( collection == m_collectionNames.end() )
            {
                m_report.AddWarning( m_sourceName, subject, "the track of the parameter " + track.parameter + " names the parameter collection " + entry.collection + ", which no cooked material graph reads: the track is left out" );
                continue;
            }
            track.collection = (*collection).second;
            definition.materials.push_back( track );
            continue;
        }
        const TMaterialNameMap::const_iterator names = m_materialNames.find( entry.material );
        if ( names == m_materialNames.end() || (*names).second.empty() )
        {
            const CMaterialFactors::TTargetVector* targets = m_materialFactors.Find( entry.material, entry.parameter, entry.component );
            if ( GUCEF_NULL == targets )
            {
                m_report.AddWarning( m_sourceName, subject, "the track of the parameter " + track.parameter + " names a material without a cooked material graph, and it is not a factor that the cooked material keeps as a value: the track is left out" );
                continue;
            }
            const TDefinition::TKeyVector keys( track.keys );
            for ( size_t n=0; n<targets->size(); ++n )
            {
                const Float32 scale = (*targets)[ n ].GetScale();
                track.material = (*targets)[ n ].GetCookedMaterial();
                track.parameter = (*targets)[ n ].GetParameter();
                for ( size_t k=0; k<keys.size(); ++k )
                {
                    track.keys[ k ].value = keys[ k ].value * scale;
                    track.keys[ k ].inTangent = keys[ k ].inTangent * scale;
                    track.keys[ k ].outTangent = keys[ k ].outTangent * scale;
                }
                definition.materials.push_back( track );
            }
            continue;
        }
        for ( size_t n=0; n<(*names).second.size(); ++n )
        {
            track.material = (*names).second[ n ];
            definition.materials.push_back( track );
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSequenceCook::NameOf( Int32 node, bool& dropped ) const
{GUCEF_TRACE;

    dropped = false;
    if ( node < 0 )
        return CORE::CString::Empty;
    CIScenePropertySink::TNameMap::const_iterator found = m_nodeNames.find( (UInt32) node );
    if ( found == m_nodeNames.end() )
    {
        dropped = true;
        return CORE::CString::Empty;
    }
    return (*found).second;
}

/*-------------------------------------------------------------------------*/

bool
CSequenceCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    const ASSETCONVERTER::CAssetSequence::TSequenceVector& sequences = m_scene.sequences.empty() ? m_sidecarSequences : m_scene.sequences;
    if ( sequences.empty() )
        return true;

    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting +
                           " is not registered: " + CORE::UInt32ToString( (UInt32) sequences.size() ) + " sequence(s) not written" );
        return false;
    }

    // the names of the files first: sub sequences name each other's files
    CORE::CString::StringVector fileNames;
    for ( size_t q=0; q<sequences.size(); ++q )
    {
        const CORE::CString name = sequences[ q ].name.IsNULLOrEmpty() ? "sequence" + CORE::UInt32ToString( (UInt32) q ) : sequences[ q ].name;
        fileNames.push_back( m_names.MakeFileName( sceneStem + "." + name, CORE::CString( TDefinition::FileExtension ) + "." + m_codec, "sequence" ) );
    }

    // the transform channels of a sequence are written by the scene writer: the animation states carry the stem in their name
    for ( size_t q=0; q<sequences.size(); ++q )
        if ( sequences[ q ].animation >= 0 && (size_t) sequences[ q ].animation < m_scene.animations.size() )
            sceneSink.SetAnimationPrefix( (UInt32) sequences[ q ].animation, sceneStem );

    bool ok = true;
    GUCEF::map< UInt32, UInt32 > perNode;
    CORE::CString sceneList;
    for ( size_t q=0; q<sequences.size(); ++q )
    {
        const ASSETCONVERTER::CAssetSequence& source = sequences[ q ];
        const CORE::CString subject = sceneStem + "." + ( source.name.IsNULLOrEmpty() ? CORE::CString( "sequence" + CORE::UInt32ToString( (UInt32) q ) ) : source.name );

        TDefinition definition;
        definition.name = source.name;
        definition.start = source.start;
        definition.end = source.end;
        definition.frameRate = source.frameRate;
        definition.autoPlay = source.autoPlay;
        definition.loopCount = source.loopCount;
        definition.playRate = source.playRate;
        definition.startTime = source.startTime;
        definition.randomStartTime = source.randomStartTime;
        definition.restoreState = source.restoreState;
        definition.disableCameraCuts = source.disableCameraCuts;
        definition.pauseAtEnd = source.pauseAtEnd;
        CORE::CString::StringVector references;

        // the animation states of the transform channels: one per node the animation moves
        if ( source.animation >= 0 && (size_t) source.animation < m_scene.animations.size() )
        {
            const ASSETCONVERTER::CAssetAnimation& clip = m_scene.animations[ source.animation ];
            for ( CIScenePropertySink::TNameMap::const_iterator n = m_nodeNames.begin(); n != m_nodeNames.end(); ++n )
            {
                if ( (*n).first >= m_scene.nodes.size() || m_scene.IsJoint( (*n).first ) )
                    continue;
                ASSETCONVERTER::CNodeAnimationSampler sampler( m_scene, clip, (*n).first );
                if ( sampler.IsAnimated() )
                    definition.animations.push_back( sceneSink.GetAnimationName( (UInt32) source.animation, (*n).second ) );
            }
        }
        else
        if ( source.animation >= 0 )
        {
            m_report.AddWarning( m_sourceName, subject, "the animation of the sequence is not an animation of the scene: no transform channels" );
        }

        for ( size_t c=0; c<source.cameraCuts.size(); ++c )
        {
            bool dropped = false;
            TDefinition::SCameraCut cut;
            cut.time = source.cameraCuts[ c ].time;
            cut.camera = NameOf( source.cameraCuts[ c ].cameraNode, dropped );
            if ( dropped )
            {
                m_report.AddWarning( m_sourceName, subject, "a camera cut at " + CORE::FloatToString( cut.time ) + " s names a camera node that is not in the scene file: the cut is left out" );
                continue;
            }
            definition.cameraCuts.push_back( cut );
        }

        for ( size_t t=0; t<source.properties.size(); ++t )
        {
            bool dropped = false;
            TDefinition::SPropertyTrack track;
            track.node = NameOf( source.properties[ t ].node, dropped );
            track.property = source.properties[ t ].property;
            if ( dropped || track.node.IsNULLOrEmpty() )
            {
                m_report.AddWarning( m_sourceName, subject, "the property track " + track.property + " names a node that is not in the scene file: the track is left out" );
                continue;
            }
            CopyKeys( source.properties[ t ].keys, track.keys );
            definition.properties.push_back( track );
        }

        CookMaterialTracks( source, subject, definition );

        for ( size_t e=0; e<source.events.size(); ++e )
        {
            bool dropped = false;
            TDefinition::SEvent event;
            event.time = source.events[ e ].time;
            event.endTime = source.events[ e ].endTime;
            event.name = source.events[ e ].name;
            event.node = NameOf( source.events[ e ].node, dropped );
            event.forwards = source.events[ e ].forwards;
            event.backwards = source.events[ e ].backwards;
            event.payload = source.events[ e ].payload;
            if ( dropped )
                m_report.AddWarning( m_sourceName, subject, "the event " + event.name + " names a node that is not in the scene file: it fires without a node" );
            definition.events.push_back( event );
        }

        for ( size_t a=0; a<source.audio.size(); ++a )
        {
            bool dropped = false;
            TDefinition::SAudio section;
            section.start = source.audio[ a ].start;
            section.end = source.audio[ a ].end;
            section.offset = source.audio[ a ].offset;
            section.node = NameOf( source.audio[ a ].node, dropped );
            const Int32 effect = source.audio[ a ].audioEffect;
            if ( effect >= 0 && (size_t) effect < m_effectFiles.size() )
                section.effect = m_effectFiles[ effect ];
            if ( section.effect.IsNULLOrEmpty() )
            {
                m_report.AddWarning( m_sourceName, subject, "an audio section at " + CORE::FloatToString( section.start ) + " s has no cooked audio effect: the section is left out" );
                continue;
            }
            if ( dropped )
                m_report.AddWarning( m_sourceName, subject, "an audio section names a node that is not in the scene file: it plays without a position" );
            CopyKeys( source.audio[ a ].volume, section.volume );
            CopyKeys( source.audio[ a ].pitch, section.pitch );
            references.push_back( section.effect );
            definition.audio.push_back( section );
        }

        for ( size_t c=0; c<source.clips.size(); ++c )
        {
            bool dropped = false;
            TDefinition::SClip clip;
            clip.start = source.clips[ c ].start;
            clip.end = source.clips[ c ].end;
            clip.offset = source.clips[ c ].offset;
            clip.playRate = source.clips[ c ].playRate;
            clip.reverse = source.clips[ c ].reverse;
            clip.node = NameOf( source.clips[ c ].node, dropped );
            clip.clip = source.clips[ c ].clip;
            if ( dropped )
            {
                m_report.AddWarning( m_sourceName, subject, "the clip " + clip.clip + " names a node that is not in the scene file: the clip is left out" );
                continue;
            }
            definition.clips.push_back( clip );
        }

        for ( size_t u=0; u<source.subSequences.size(); ++u )
        {
            const ASSETCONVERTER::CAssetSequence::SSubSequence& sub = source.subSequences[ u ];
            if ( sub.sequence < 0 || (size_t) sub.sequence >= fileNames.size() )
            {
                m_report.AddSkipped( m_sourceName, subject, "a sub sequence at " + CORE::FloatToString( sub.start ) + " s is not a sequence of this scene (" + sub.source + "): left out" );
                continue;
            }
            TDefinition::SSubSequence entry;
            entry.start = sub.start;
            entry.end = sub.end;
            entry.offset = sub.offset;
            entry.timeScale = sub.timeScale;
            entry.file = fileNames[ sub.sequence ];
            references.push_back( entry.file );
            definition.subSequences.push_back( entry );
        }

        CORE::CDataNode tree( TDefinition::FormatName, GUCEF_DATATYPE_OBJECT );
        CORE::CDynamicBuffer bytes( 4096, true );
        if ( !definition.Serialize( tree, CORE::CDataNodeSerializableSettings() ) ||
             !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, fileNames[ q ], bytes ) )
        {
            m_report.AddError( m_sourceName, fileNames[ q ], "the sequence cannot be written with the codec \"" + m_codec + "\"" );
            ok = false;
            continue;
        }
        if ( !addFile( context, fileNames[ q ], bytes, references ) )
        {
            ok = false;
            continue;
        }
        m_files.push_back( fileNames[ q ] );
        sceneList += ( sceneList.IsNULLOrEmpty() ? "" : ";" ) + fileNames[ q ];

        if ( source.node >= 0 && (size_t) source.node < m_scene.nodes.size() )
        {
            UInt32& seen = perNode[ (UInt32) source.node ];
            sceneSink.SetNodeProperty( (UInt32) source.node, "str", seen > 0 ? "sequence_" + CORE::UInt32ToString( seen + 1 ) : CORE::CString( "sequence" ), fileNames[ q ] );
            ++seen;
        }
    }
    if ( !sceneList.IsNULLOrEmpty() )
        sceneSink.SetSceneProperty( "str", "sequences", sceneList );
    m_report.AddInfo( m_sourceName, sceneStem, CORE::UInt32ToString( (UInt32) m_files.size() ) + " sequence file(s)" );
    return ok;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSequenceCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

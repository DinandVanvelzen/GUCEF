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

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#ifndef GUCEF_AUDIO_CFILTEREFFECT_H
#include "gucefAUDIO_CFilterEffect.h"
#define GUCEF_AUDIO_CFILTEREFFECT_H
#endif /* GUCEF_AUDIO_CFILTEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H
#include "gucefAUDIO_CDynamicsLimiterEffect.h"
#define GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H
#endif /* GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CAUDIOEMITTER_H
#include "gucefAUDIO_CAudioEmitter.h"
#define GUCEF_AUDIO_CAUDIOEMITTER_H
#endif /* GUCEF_AUDIO_CAUDIOEMITTER_H ? */


#include "gucefAUDIO_CAudioFxPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataStoreCodecType = "json";

/*-------------------------------------------------------------------------*/

bool
LookupJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( DataStoreCodecType, codec, false ) && !codec.IsNULL() )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: No data store codec for \"" << DataStoreCodecType << "\" is registered" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** The first node of the tree, the given one included, that has the format member with this value */
const CORE::CDataNode*
FindDocumentNode( const CORE::CDataNode& node, const CString& format )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CString::Empty, true ) == format )
        return &node;

    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        const CORE::CDataNode* found = FindDocumentNode( *(*i), format );
        if ( GUCEF_NULL != found )
            return found;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
IsEnded( const TAudioVoicePtr& voice )
{GUCEF_TRACE;

    return voice.IsNULL() || AUDIOVOICESTATE_ENDED == voice->GetState();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CIAudioFxClipLoader                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CIAudioFxClipLoader::~CIAudioFxClipLoader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIAudioFxClipLoader::GetClipLength( const CString& path, Float32& seconds )
{GUCEF_TRACE;

    TAudioClipPtr clip;
    if ( !LoadClip( path, clip ) || clip.IsNULL() )
        return false;
    seconds = (Float32) clip->GetDurationInSeconds();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxFileClipLoader                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAudioFxFileClipLoader::LoadClip( const CString& path, TAudioClipPtr& clip )
{GUCEF_TRACE;

    CString codecType = CORE::ExtractFileExtention( path ).Lowercase();
    if ( codecType.Length() > 0 && '.' == codecType.C_String()[ 0 ] )
        codecType = codecType.CutChars( 1, true );
    if ( codecType.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " has no extension to pick a codec by" );
        return false;
    }

    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " cannot be opened" );
        return false;
    }
    TAudioClipPtr decoded;
    if ( !CAudioClip::Decode( codecType, file, decoded, CORE::CValueList(), path ) || decoded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " cannot be decoded as \"" << codecType << "\"" );
        return false;
    }
    clip = decoded;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CIAudioFxOcclusionSource                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

CIAudioFxOcclusionSource::~CIAudioFxOcclusionSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxPlayer: the runtime state                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = 3.14159265358979f;
const Float32 NoEvent = 1.0e9f;
const Float32 EventEpsilon = 1.0e-5f;
const UInt32 MaxSettleRounds = 4096;
const UInt32 MaxSimulationSteps = 200000;
const Float32 MaxSimulatedLength = 86400.0f;

typedef MATH::TFloat32Vector3D V3;

/** The unit vector of 'v', or 'fallback' for a vector too short to have a direction */
V3
NormalizedOr( const V3& v, const V3& fallback )
{GUCEF_TRACE;

    V3 unit;
    return v.TryNormalize( unit, 1.0e-6f ) ? unit : fallback;
}

/*-------------------------------------------------------------------------*/

V3
ToV3( const CAudioFxPlayer::TPoint3& p )
{GUCEF_TRACE;

    return V3( p.x, p.y, p.z );
}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::TPoint3
ToPoint( const V3& v )
{GUCEF_TRACE;

    return CAudioFxPlayer::TPoint3( v.x, v.y, v.z );
}

/*-------------------------------------------------------------------------*/

Float32
Clamp01( Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

Float32
Lerp( Float32 a, Float32 b, Float32 t )
{GUCEF_TRACE;

    return a + ( b - a ) * t;
}

/*-------------------------------------------------------------------------*/

/** Where 'value' is between 'low' and 'high', 0 .. 1; a span of 0 is a step at 'high' */
Float32
Fraction( Float32 value, Float32 low, Float32 high )
{GUCEF_TRACE;

    if ( high <= low )
        return value >= high ? 1.0f : 0.0f;
    return Clamp01( ( value - low ) / ( high - low ) );
}

/*-------------------------------------------------------------------------*/

/** 0 .. 1, excluding 1 */
Float32
NextUnit( MATH::CPcg32& generator )
{GUCEF_TRACE;

    return (Float32) ( generator.NextUInt32() >> 8 ) * 5.9604644775390625e-8f;
}

}

/*-------------------------------------------------------------------------*/

/** What the subtrees of an ATTENUATION or DOPPLER node, or the whole play, are heard through */
struct CAudioFxPlayer::SContext
{
    Int32 attenuationNode;                      /**< -1: the attenuation of the effect */
    Int32 dopplerNode;                          /**< -1: the doppler factor of the effect */
    bool spatial;
    SAudioFxAttenuation attenuation;
    Float32 dopplerFactor;
    TAudioEmitterPtr emitter;                   /**< spatial contexts, once the play sounds */
    V3 heard;                                   /**< where the sound is heard from: the shape point, after focus */
    Float32 distance;                           /**< listener to the shape */
    Float32 gain;                               /**< focus, and the distance gain of a source that is not spatialized */
    Float32 priorityScale;
    Float32 occlusion;                          /**< smoothed, 0 .. 1 */
    Float32 lowPassCutoff;                      /**< Hz; 0: no low pass */
    Float32 reverbLevel;

    SContext( void )
        : attenuationNode( -1 ), dopplerNode( -1 ), spatial( false ), attenuation(), dopplerFactor( 1.0f ), emitter(), heard()
        , distance( 0.0f ), gain( 1.0f ), priorityScale( 1.0f ), occlusion( 0.0f ), lowPassCutoff( 0.0f ), reverbLevel( 0.0f )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** A node of the graph while it plays */
struct CAudioFxPlayer::SInstance
{
    UInt32 node;
    Int32 parent;                               /**< instance index, -1 for the root */
    Int32 context;
    bool live;                                  /**< the slot is in use */
    Float32 age;                                /**< seconds since the node started */
    UInt32 position;                            /**< SEQUENCE: the child that plays; LOOPING: the passes done */
    Int32 selected;                             /**< RANDOM, BRANCH, SWITCH, QUALITY_LEVEL: the child that plays; -1: none */
    bool waiting;                               /**< DELAY: the child did not start yet */
    GUCEF::vector< Int32 > children;            /**< per child of the node: its instance, -1 when it is not playing */
    UInt32 liveChildren;
    Float32 delay;
    Float32 volume;                             /**< MODULATOR, ENVELOPER: the picked factors */
    Float32 pitch;
    Float32 amplitude, center, frequency, offset;   /**< OSCILLATOR */
    TAudioClipPtr clip;                         /**< CLIP */
    Float32 length;                             /**< CLIP: seconds of one pass at pitch 1 */
    bool started;                               /**< CLIP: its voices were started (a clip that sounds) */
    GUCEF::vector< TAudioVoicePtr > voices;     /**< CLIP: one, or two for a stereo spread */
    GUCEF::vector< TAudioEmitterPtr > spreadEmitters;
    GUCEF::vector< TAudioEffectPtr > lowPasses;
    GUCEF::vector< GUCEF::vector< TAudioEffectPtr > > limiters; /**< CLIP: per voice, the effects of the LIMITER ancestors, innermost first */

    SInstance( void )
        : node( 0 ), parent( -1 ), context( 0 ), live( false ), age( 0.0f ), position( 0 ), selected( -1 ), waiting( false ), children()
        , liveChildren( 0 ), delay( 0.0f ), volume( 1.0f ), pitch( 1.0f ), amplitude( 0.0f ), center( 1.0f ), frequency( 0.0f ), offset( 0.0f )
        , clip(), length( 0.0f ), started( false ), voices(), spreadEmitters(), lowPasses(), limiters()
    {
    }
};

/*-------------------------------------------------------------------------*/

/** A concurrency group as one play is in it: the key counts the plays together (group id, plus the owner for a group that is per owner) */
struct SAudioFxPlayGroup
{
    CString key;
    UInt32 maxInstances;
    TAudioFxResolution resolution;
    Float32 volumeScale;
    Float32 retriggerTime;

    SAudioFxPlayGroup( void ) : key(), maxInstances( 0 ), resolution( AUDIOFXRESOLUTION_STOP_OLDEST ), volumeScale( 1.0f ), retriggerTime( 0.0f ) {}
};

typedef GUCEF::vector< SAudioFxPlayGroup > TAudioFxPlayGroupVector;

/*-------------------------------------------------------------------------*/

/** The groups of an effect for a play of 'owner'; a key that occurs twice counts once */
static void
BuildPlayGroups( const CAudioFxDefinition& definition, UInt64 owner, TAudioFxPlayGroupVector& groups )
{GUCEF_TRACE;

    groups.clear();
    CAudioFxDefinition::TConcurrencyGroupVector defined;
    definition.GetConcurrencyGroups( defined );
    for ( size_t g=0; g<defined.size(); ++g )
    {
        SAudioFxPlayGroup group;
        group.key = defined[ g ].id.IsNULLOrEmpty() ? CString( "#" ) + definition.id : defined[ g ].id;
        if ( defined[ g ].perOwner )
            group.key += CString( "@" ) + CORE::UInt64ToString( owner );
        bool known = false;
        for ( size_t k=0; k<groups.size() && !known; ++k )
            known = groups[ k ].key == group.key;
        if ( known )
            continue;
        group.maxInstances = defined[ g ].maxInstances;
        group.resolution = defined[ g ].resolution;
        group.volumeScale = defined[ g ].volumeScale;
        group.retriggerTime = defined[ g ].retriggerTime;
        groups.push_back( group );
    }
}

/*-------------------------------------------------------------------------*/

static bool
IsInPlayGroup( const TAudioFxPlayGroupVector& groups, const CString& key )
{GUCEF_TRACE;

    for ( size_t g=0; g<groups.size(); ++g )
        if ( groups[ g ].key == key )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

struct CAudioFxPlayer::SPlay
{
    TAudioFxDefinitionPtr definition;
    CAudioFxDefinition::TNodeVector graph;
    SPlayParams params;
    Float32 age;
    UInt64 order;
    TAudioFxPlayGroupVector groups;             /**< the concurrency groups the play is in */
    bool simulating;                            /**< running ahead without sound (a seek, or GetLength()) */
    CIAudioFxClipLoader* lengthsFrom;           /**< GetLength(): the clips are only lengths, from this loader */
    bool ended;
    Int32 root;
    GUCEF::vector< SInstance > instances;
    GUCEF::vector< Int32 > freeInstances;
    GUCEF::vector< SContext > contexts;
    GUCEF::vector< UInt32 > picks;              /**< per node: the times it started */
    GUCEF::map< UInt32, GUCEF::vector< UInt8 > > used;  /**< RANDOM without replacement: per node, the children picked */
    Int32 firstRandomNode;
    Int32 firstRandomPick;
    Float32 occlusion;                          /**< SetOcclusion() */
    Float32 concurrencyGain;
    Float32 volumeNow;
    Float32 priorityNow;
    Float32 distanceNow;

    SPlay( void )
        : definition(), graph(), params(), age( 0.0f ), order( 0 ), groups(), simulating( false ), lengthsFrom( GUCEF_NULL ), ended( false ), root( -1 ), instances()
        , freeInstances(), contexts(), picks(), used(), firstRandomNode( -1 ), firstRandomPick( -1 ), occlusion( 0.0f ), concurrencyGain( 1.0f )
        , volumeNow( 0.0f ), priorityNow( 0.0f ), distanceNow( 0.0f )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxPlayer                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioFxPlayer::SPlayParams::SPlayParams( void )
    : startAge( 0.0f )
    , seed( 0 )
    , volume( 1.0f )
    , pitch( 1.0f )
    , hasPosition( false )
    , position( 0.0f, 0.0f, 0.0f )
    , hasOrientation( false )
    , forward( 0.0f, 0.0f, -1.0f )
    , up( 0.0f, 1.0f, 0.0f )
    , parameters()
    , owner( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::SStats::SStats( void )
    : plays( 0 )
    , voices( 0 )
    , refused( 0 )
    , stolen( 0 )
    , failedClips( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::CAudioFxPlayer( void )
    : m_engine( GUCEF_NULL )
    , m_loader( GUCEF_NULL )
    , m_fileLoader()
    , m_bus( GUCEF_NULL )
    , m_reverbBus( GUCEF_NULL )
    , m_occlusionSource( GUCEF_NULL )
    , m_qualityLevel( 0 )
    , m_plays()
    , m_clips()
    , m_failedClips()
    , m_clipLengths()
    , m_globalParameters()
    , m_lastStarts()
    , m_time( 0.0 )
    , m_nextHandle( 1 )
    , m_nextOrder( 0 )
    , m_muted( false )
    , m_stats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::~CAudioFxPlayer()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::Initialize( CAudioEngine* engine, CIAudioFxClipLoader* loader, CAudioBus* bus )
{GUCEF_TRACE;

    if ( GUCEF_NULL == engine )
        return false;

    Shutdown();
    m_engine = engine;
    m_loader = GUCEF_NULL != loader ? loader : &m_fileLoader;
    m_bus = bus;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Shutdown( void )
{GUCEF_TRACE;

    StopAll();
    m_engine = GUCEF_NULL;
    m_loader = GUCEF_NULL;
    m_bus = GUCEF_NULL;
    m_reverbBus = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_engine;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetReverbBus( CAudioBus* bus )
{GUCEF_TRACE;

    m_reverbBus = bus;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetOcclusionSource( CIAudioFxOcclusionSource* source )
{GUCEF_TRACE;

    m_occlusionSource = source;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetQualityLevel( UInt32 level )
{GUCEF_TRACE;

    m_qualityLevel = level;
}

/*-------------------------------------------------------------------------*/

UInt32
CAudioFxPlayer::GetQualityLevel( void ) const
{GUCEF_TRACE;

    return m_qualityLevel;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::GetClip( const CString& path, TAudioClipPtr& clip )
{GUCEF_TRACE;

    TClipMap::const_iterator i = m_clips.find( path );
    if ( i != m_clips.end() )
    {
        clip = (*i).second;
        return true;
    }
    if ( m_failedClips.find( path ) != m_failedClips.end() || GUCEF_NULL == m_loader )
        return false;

    TAudioClipPtr loaded;
    if ( !m_loader->LoadClip( path, loaded ) || loaded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: The clip " << path << " cannot be loaded" );
        m_failedClips.insert( path );
        return false;
    }
    m_clips[ path ] = loaded;
    clip = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::GetChannelClip( const CString& path, const TAudioClipPtr& clip, UInt32 channel, TAudioClipPtr& mono )
{GUCEF_TRACE;

    const CString key = path + "#channel" + CORE::UInt32ToString( channel );
    TClipMap::const_iterator i = m_clips.find( key );
    if ( i != m_clips.end() )
    {
        mono = (*i).second;
        return true;
    }
    const CAudioBuffer& source = clip->GetBuffer();
    const CAudioFormat& format = source.GetFormat();
    if ( channel >= format.GetChannelCount() )
        return false;
    CAudioBuffer buffer( CAudioFormat( format.GetSampleRate(), 1, format.GetSampleType() ), source.GetFrameCount() );
    for ( UInt32 f=0; f<source.GetFrameCount(); ++f )
        buffer.SetSampleFromFloat( f, 0, source.GetSampleAsFloat( f, channel ) );
    mono = TAudioClipPtr( GUCEF_NEW CAudioClip( buffer, key ) );
    m_clips[ key ] = mono;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::Unit( const SPlay& play, UInt32 node, UInt32 counter, UInt32 salt ) const
{GUCEF_TRACE;

    MATH::CPcg32 generator( ( (UInt64) play.params.seed << 32 ) | (UInt64) node, ( (UInt64) counter << 8 ) | (UInt64) salt );
    return NextUnit( generator );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::GetParameter( const SPlay& play, const CString& name, Float32& value ) const
{GUCEF_TRACE;

    TParameterMap::const_iterator i = play.params.parameters.find( name );
    if ( i != play.params.parameters.end() )
    {
        value = (*i).second;
        return true;
    }
    i = m_globalParameters.find( name );
    if ( i != m_globalParameters.end() )
    {
        value = (*i).second;
        return true;
    }
    const SAudioFxParameter* declared = play.definition->FindParameter( name );
    if ( GUCEF_NULL != declared && declared->hasDefault )
    {
        value = declared->defaultValue;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxPlayer::Select( const SPlay& play, const SInstance& instance ) const
{GUCEF_TRACE;

    const SAudioFxNode& node = play.graph[ instance.node ];
    const Int32 count = (Int32) node.children.size();
    Float32 value = 0.0f;
    switch ( node.kind )
    {
        case AUDIOFXNODE_BRANCH:
        {
            Int32 child = 2;
            if ( GetParameter( play, node.parameter, value ) )
                child = 0.0f != value ? 0 : 1;
            return child < count ? child : -1;
        }
        case AUDIOFXNODE_SWITCH:
        {
            Int32 child = 0;
            if ( GetParameter( play, node.parameter, value ) )
            {
                child = (Int32) floor( (Float64) value + 0.5 ) + 1;
                if ( child < 1 || child >= count )
                    child = 0;
            }
            return child < count ? child : -1;
        }
        case AUDIOFXNODE_QUALITY_LEVEL:
        {
            if ( 0 == count )
                return -1;
            return (Int32) m_qualityLevel < count ? (Int32) m_qualityLevel : count - 1;
        }
        default:
            return -1;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxPlayer::ContextOf( SPlay& play, UInt32 node, Int32 parentContext )
{GUCEF_TRACE;

    const SAudioFxNode& n = play.graph[ node ];
    if ( AUDIOFXNODE_ATTENUATION != n.kind && AUDIOFXNODE_DOPPLER != n.kind )
        return parentContext;

    const SContext& parent = play.contexts[ parentContext ];
    const Int32 attenuationNode = AUDIOFXNODE_ATTENUATION == n.kind ? (Int32) node : parent.attenuationNode;
    const Int32 dopplerNode = AUDIOFXNODE_DOPPLER == n.kind ? (Int32) node : parent.dopplerNode;
    for ( size_t c=0; c<play.contexts.size(); ++c )
        if ( play.contexts[ c ].attenuationNode == attenuationNode && play.contexts[ c ].dopplerNode == dopplerNode )
            return (Int32) c;

    SContext context;
    context.attenuationNode = attenuationNode;
    context.dopplerNode = dopplerNode;
    context.spatial = parent.spatial;
    context.attenuation = parent.attenuation;
    context.dopplerFactor = parent.dopplerFactor;
    if ( AUDIOFXNODE_ATTENUATION == n.kind )
    {
        context.spatial = n.spatial && play.params.hasPosition;
        context.attenuation = n.attenuation;
    }
    else
        context.dopplerFactor = n.dopplerFactor;
    play.contexts.push_back( context );
    return (Int32) play.contexts.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxPlayer::StartInstance( SPlay& play, UInt32 node, Int32 parent, Int32 parentContext )
{GUCEF_TRACE;

    Int32 index = -1;
    if ( !play.freeInstances.empty() )
    {
        index = play.freeInstances.back();
        play.freeInstances.pop_back();
        play.instances[ index ] = SInstance();
    }
    else
    {
        index = (Int32) play.instances.size();
        play.instances.push_back( SInstance() );
    }

    const Int32 context = ContextOf( play, node, parentContext );
    const UInt32 counter = play.picks[ node ]++;
    const SAudioFxNode& n = play.graph[ node ];
    const bool flat = !play.definition->HasGraph();
    {
        SInstance& instance = play.instances[ index ];
        instance.node = node;
        instance.parent = parent;
        instance.context = context;
        instance.live = true;
        instance.children.assign( n.children.size(), -1 );
    }

    switch ( n.kind )
    {
        case AUDIOFXNODE_CLIP:
        {
            StartClip( play, index );
            break;
        }
        case AUDIOFXNODE_RANDOM:
        {
            Int32 pick = -1;
            if ( flat && 0 == counter && !n.children.empty() )
            {
                // the flat form picks as CAudioFxDefinition::PickVariation() does
                pick = play.definition->PickVariation( play.params.seed );
            }
            else
            {
                GUCEF::vector< UInt8 >& used = play.used[ node ];
                if ( n.withoutReplacement )
                {
                    used.resize( n.children.size(), 0 );
                    bool any = false;
                    for ( size_t c=0; c<n.children.size(); ++c )
                        any = any || ( 0 == used[ c ] && n.ChildWeight( c ) > 0.0f );
                    if ( !any )
                        used.assign( n.children.size(), 0 );
                }
                Float32 total = 0.0f;
                for ( size_t c=0; c<n.children.size(); ++c )
                    if ( !n.withoutReplacement || 0 == used[ c ] )
                        total += n.ChildWeight( c );
                if ( total > 0.0f )
                {
                    const Float32 target = Unit( play, node, counter, 0 ) * total;
                    Float32 accumulated = 0.0f;
                    for ( size_t c=0; c<n.children.size() && pick < 0; ++c )
                    {
                        if ( n.withoutReplacement && 0 != used[ c ] )
                            continue;
                        accumulated += n.ChildWeight( c );
                        if ( target < accumulated && n.ChildWeight( c ) > 0.0f )
                            pick = (Int32) c;
                    }
                    for ( Int32 c=(Int32) n.children.size()-1; c>=0 && pick < 0; --c )
                        if ( ( !n.withoutReplacement || 0 == used[ c ] ) && n.ChildWeight( c ) > 0.0f )
                            pick = c;
                }
                if ( pick >= 0 && n.withoutReplacement )
                    used[ pick ] = 1;
            }
            play.instances[ index ].selected = pick;
            if ( play.firstRandomNode < 0 || play.firstRandomNode == (Int32) node )
            {
                if ( play.firstRandomNode < 0 )
                    play.firstRandomPick = pick;
                play.firstRandomNode = (Int32) node;
            }
            if ( pick >= 0 )
                StartChild( play, index, (size_t) pick );
            break;
        }
        case AUDIOFXNODE_MIXER:
        case AUDIOFXNODE_PARAM_CROSSFADE:
        case AUDIOFXNODE_DISTANCE_CROSSFADE:
        {
            for ( size_t c=0; c<n.children.size(); ++c )
                StartChild( play, index, c );
            break;
        }
        case AUDIOFXNODE_SEQUENCE:
        {
            if ( !n.children.empty() )
                StartChild( play, index, 0 );
            break;
        }
        case AUDIOFXNODE_MODULATOR:
        {
            Float32 volume = 1.0f;
            Float32 pitch = 1.0f;
            if ( flat && 0 == counter )
                play.definition->PickVolumeAndPitch( play.params.seed, volume, pitch );
            else
            {
                volume = Lerp( n.volumeMin, n.volumeMax, Unit( play, node, counter, 1 ) );
                pitch = Lerp( n.pitchMin, n.pitchMax, Unit( play, node, counter, 2 ) );
            }
            play.instances[ index ].volume = volume;
            play.instances[ index ].pitch = pitch;
            if ( !n.children.empty() )
                StartChild( play, index, 0 );
            break;
        }
        case AUDIOFXNODE_ENVELOPER:
        {
            play.instances[ index ].volume = Lerp( n.envelope.volumeMin, n.envelope.volumeMax, Unit( play, node, counter, 1 ) );
            play.instances[ index ].pitch = Lerp( n.envelope.pitchMin, n.envelope.pitchMax, Unit( play, node, counter, 2 ) );
            if ( !n.children.empty() )
                StartChild( play, index, 0 );
            break;
        }
        case AUDIOFXNODE_OSCILLATOR:
        {
            SInstance& instance = play.instances[ index ];
            instance.amplitude = Lerp( n.oscillator.amplitudeMin, n.oscillator.amplitudeMax, Unit( play, node, counter, 1 ) );
            instance.center = Lerp( n.oscillator.centerMin, n.oscillator.centerMax, Unit( play, node, counter, 2 ) );
            instance.frequency = Lerp( n.oscillator.frequencyMin, n.oscillator.frequencyMax, Unit( play, node, counter, 3 ) );
            instance.offset = Lerp( n.oscillator.offsetMin, n.oscillator.offsetMax, Unit( play, node, counter, 4 ) );
            if ( !n.children.empty() )
                StartChild( play, index, 0 );
            break;
        }
        case AUDIOFXNODE_DELAY:
        {
            const Float32 delay = Lerp( n.delayMin, n.delayMax, Unit( play, node, counter, 1 ) );
            play.instances[ index ].delay = delay;
            play.instances[ index ].waiting = !n.children.empty();
            if ( delay <= 0.0f && !n.children.empty() )
            {
                play.instances[ index ].waiting = false;
                StartChild( play, index, 0 );
            }
            break;
        }
        case AUDIOFXNODE_BRANCH:
        case AUDIOFXNODE_SWITCH:
        case AUDIOFXNODE_QUALITY_LEVEL:
        {
            const Int32 selected = Select( play, play.instances[ index ] );
            play.instances[ index ].selected = selected;
            if ( selected >= 0 )
                StartChild( play, index, (size_t) selected );
            break;
        }
        default:
        {
            // LOOPING, CONTINUOUS_MODULATOR, ATTENUATION, DOPPLER, LIMITER: the one child
            if ( !n.children.empty() )
                StartChild( play, index, 0 );
            break;
        }
    }
    return index;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StartChild( SPlay& play, Int32 instance, size_t childPosition )
{GUCEF_TRACE;

    const UInt32 node = play.graph[ play.instances[ instance ].node ].children[ childPosition ];
    const Int32 context = play.instances[ instance ].context;
    const Int32 child = StartInstance( play, node, instance, context );
    SInstance& parent = play.instances[ instance ];
    parent.children[ childPosition ] = child;
    ++parent.liveChildren;
    if ( AUDIOFXNODE_SEQUENCE == play.graph[ parent.node ].kind )
        parent.position = (UInt32) childPosition;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StartClip( SPlay& play, Int32 instance )
{GUCEF_TRACE;

    const SAudioFxNode& node = play.graph[ play.instances[ instance ].node ];
    if ( GUCEF_NULL != play.lengthsFrom )
    {
        GUCEF::map< CString, Float32 >::const_iterator known = m_clipLengths.find( node.clip );
        Float32 seconds = 0.0f;
        if ( known != m_clipLengths.end() )
            seconds = (*known).second;
        else
        {
            if ( !play.lengthsFrom->GetClipLength( node.clip, seconds ) || !( seconds > 0.0f ) )
                seconds = 0.0f;
            m_clipLengths[ node.clip ] = seconds;
        }
        play.instances[ instance ].length = seconds;
        return;
    }
    TAudioClipPtr clip;
    if ( !GetClip( node.clip, clip ) || clip.IsNULL() )
        return;
    if ( node.channel >= 0 && clip->GetFormat().GetChannelCount() > 1 )
    {
        TAudioClipPtr channel;
        if ( !GetChannelClip( node.clip, clip, (UInt32) node.channel, channel ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: The clip " << node.clip << " has no channel " << node.channel );
            return;
        }
        clip = channel;
    }
    SInstance& leaf = play.instances[ instance ];
    leaf.clip = clip;
    leaf.length = (Float32) clip->GetDurationInSeconds();
    if ( !play.simulating )
        StartVoices( play, instance, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StartVoices( SPlay& play, Int32 instance, Float32 offsetSeconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
        return;
    SInstance& leaf = play.instances[ instance ];
    leaf.started = true;
    if ( leaf.clip.IsNULL() )
        return;
    const SAudioFxNode& node = play.graph[ leaf.node ];
    const UInt64 length = leaf.clip->GetFrameCount();
    if ( 0 == length )
        return;

    // the repeats that are over at the offset are not played, and the first one starts part way in
    UInt64 frame = 0;
    UInt32 plays = node.loopCount;
    if ( offsetSeconds > 0.0f )
    {
        frame = (UInt64) ( (Float64) offsetSeconds * (Float64) leaf.clip->GetFormat().GetSampleRate() );
        const UInt64 pass = frame / length;
        if ( 0 != node.loopCount && pass >= node.loopCount )
            return;
        frame %= length;
        if ( 0 != node.loopCount )
            plays = node.loopCount - (UInt32) pass;
    }

    SContext& context = play.contexts[ leaf.context ];
    if ( context.spatial && context.emitter.IsNULL() )
    {
        context.emitter = m_engine->CreateEmitter();
        if ( !context.emitter.IsNULL() )
        {
            const SAudioFxAttenuation& attenuation = context.attenuation;
            context.emitter->SetMode( AUDIOSPATIAL_3D );
            context.emitter->SetDeriveVelocity( true );
            context.emitter->SetDopplerFactor( context.dopplerFactor );
            CAudioAttenuation distance = attenuation.distance;
            if ( !attenuation.attenuate || !attenuation.spatialize )
                distance.SetModel( MATH::DISTANCEMODEL_NONE );
            context.emitter->SetAttenuation( distance );
            const Float32 spread = attenuation.spreadRadius > attenuation.nonSpatializedRadius ? attenuation.spreadRadius : attenuation.nonSpatializedRadius;
            if ( spread > 0.0f )
                context.emitter->SetSpreadRadius( spread );
            if ( attenuation.occlusion )
            {
                const Float32 gain = attenuation.occlusionVolume > 1.0e-5f ? 20.0f * (Float32) log10( (Float64) attenuation.occlusionVolume ) : -96.0f;
                context.emitter->SetOcclusionResponse( gain < -96.0f ? -96.0f : gain, attenuation.occlusionCutoff < 20000.0f ? attenuation.occlusionCutoff : 0.0f );
            }
            if ( AUDIOFXSHAPE_CONE == attenuation.shape )
                context.emitter->SetCone( 2.0f * attenuation.extents.y, 2.0f * ( attenuation.extents.y + attenuation.extents.z ), 0.0f, 0.0f );
            if ( !attenuation.spatialize )
            {
                context.emitter->SetListenerRelative( true );
                context.emitter->SetPosition( TPoint3( 0.0f, 0.0f, 0.0f ) );
            }
        }
    }

    // a stereo clip with a spread plays as two sources, one per channel
    GUCEF::vector< TAudioClipPtr > sources;
    const bool spread = context.spatial && !context.emitter.IsNULL() && context.attenuation.spatialize && context.attenuation.stereoSpread > 0.0f &&
                        2 == leaf.clip->GetFormat().GetChannelCount();
    if ( spread )
    {
        TAudioClipPtr left, right;
        if ( GetChannelClip( node.clip, leaf.clip, 0, left ) && GetChannelClip( node.clip, leaf.clip, 1, right ) )
        {
            sources.push_back( left );
            sources.push_back( right );
        }
    }
    if ( sources.empty() )
        sources.push_back( leaf.clip );

    Float32 pitch = 1.0f;
    GUCEF::vector< Float32 > segments;
    const Float32 gain = InstanceGain( play, instance, pitch, &segments );
    for ( size_t s=0; s<sources.size(); ++s )
    {
        TAudioSourcePtr audioSource = sources[ s ]->CreateSource();
        if ( audioSource.IsNULL() )
            continue;
        if ( frame > 0 )
            audioSource->SeekToFrame( frame );
        TAudioVoicePtr voice = m_engine->CreateVoice( audioSource, m_bus );
        if ( voice.IsNULL() )
            continue;
        GUCEF::vector< TAudioEffectPtr > limiters;
        AddLimiters( play, instance, *voice, segments, limiters );
        voice->SetVolume( m_muted ? 0.0f : UnlimitedGain( gain, segments, limiters.size() ) );
        voice->SetPlaybackRate( pitch );
        voice->SetLoopCount( plays );
        if ( context.spatial && !context.emitter.IsNULL() )
        {
            if ( sources.size() > 1 )
            {
                TAudioEmitterPtr emitter = m_engine->CreateEmitter();
                if ( !emitter.IsNULL() )
                {
                    SEmitterState state;
                    context.emitter->GetState( state );
                    emitter->SetState( state );
                    play.instances[ instance ].spreadEmitters.push_back( emitter );
                    voice->SetEmitter( emitter );
                }
            }
            else
                voice->SetEmitter( context.emitter );
            if ( context.attenuation.lowPass )
            {
                CFilterEffect* filter = GUCEF_NEW CFilterEffect();
                filter->SetFilterType( FILTERBANDTYPE_LOWPASS );
                filter->SetFrequency( context.lowPassCutoff > 0.0f ? context.lowPassCutoff : context.attenuation.lowPassCutoffAtMin );
                TAudioEffectPtr effect( filter );
                if ( voice->AddEffect( effect ) )
                    play.instances[ instance ].lowPasses.push_back( effect );
            }
            if ( context.attenuation.reverbSend && GUCEF_NULL != m_reverbBus )
                voice->SetSend( 0, m_reverbBus, context.reverbLevel );
        }
        m_engine->Start( voice );
        play.instances[ instance ].voices.push_back( voice );
        play.instances[ instance ].limiters.push_back( limiters );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StopInstance( SPlay& play, Int32 instance )
{GUCEF_TRACE;

    if ( instance < 0 || !play.instances[ instance ].live )
        return;
    for ( size_t c=0; c<play.instances[ instance ].children.size(); ++c )
    {
        const Int32 child = play.instances[ instance ].children[ c ];
        if ( child >= 0 )
            StopInstance( play, child );
    }
    SInstance& doomed = play.instances[ instance ];
    if ( GUCEF_NULL != m_engine )
    {
        for ( size_t v=0; v<doomed.voices.size(); ++v )
            if ( !IsEnded( doomed.voices[ v ] ) )
                m_engine->Stop( doomed.voices[ v ] );
    }
    doomed = SInstance();
    play.freeInstances.push_back( instance );
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::EndInstance( SPlay& play, Int32 instance )
{GUCEF_TRACE;

    const Int32 parent = play.instances[ instance ].parent;
    const Float32 age = play.instances[ instance ].age;
    StopInstance( play, instance );
    if ( parent < 0 )
    {
        play.ended = true;
        play.root = -1;
        return;
    }
    SInstance& owner = play.instances[ parent ];
    size_t position = 0;
    for ( size_t c=0; c<owner.children.size(); ++c )
    {
        if ( owner.children[ c ] == instance )
        {
            owner.children[ c ] = -1;
            position = c;
            break;
        }
    }
    if ( owner.liveChildren > 0 )
        --owner.liveChildren;

    const SAudioFxNode& node = play.graph[ owner.node ];
    switch ( node.kind )
    {
        case AUDIOFXNODE_SEQUENCE:
        {
            const size_t next = position + 1;
            if ( next < node.children.size() )
                StartChild( play, parent, next );
            else
                EndInstance( play, parent );
            break;
        }
        case AUDIOFXNODE_LOOPING:
        {
            ++owner.position;
            // a child that ends the moment it starts would loop on the spot: the loop ends with it
            if ( ( 0 == node.loopCount || owner.position < node.loopCount ) && age > 0.0f )
                StartChild( play, parent, 0 );
            else
                EndInstance( play, parent );
            break;
        }
        default:
        {
            if ( 0 == owner.liveChildren && !owner.waiting )
                EndInstance( play, parent );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::UnlimitedGain( Float32 gain, const GUCEF::vector< Float32 >& segments, size_t limiterCount )
{GUCEF_TRACE;

    // the gains below a limiter that has no effect on the voice are applied to the voice itself
    for ( size_t k=limiterCount; k<segments.size(); ++k )
        gain *= segments[ k ];
    return gain;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::AddLimiters( const SPlay& play, Int32 instance, CAudioVoice& voice, const GUCEF::vector< Float32 >& segments, GUCEF::vector< TAudioEffectPtr >& limiters ) const
{GUCEF_TRACE;

    // the LIMITER ancestors of the clip, innermost first: the same order as the segments of InstanceGain()
    Int32 current = instance;
    size_t k = 0;
    while ( current >= 0 && k < segments.size() )
    {
        const SInstance& here = play.instances[ current ];
        const SAudioFxNode& node = play.graph[ here.node ];
        if ( AUDIOFXNODE_LIMITER == node.kind )
        {
            CDynamicsLimiterEffect* limiter = GUCEF_NEW CDynamicsLimiterEffect();
            limiter->Configure( node.limiter );
            limiter->SetPreGain( segments[ k ] );
            TAudioEffectPtr effect( limiter );
            if ( !voice.AddEffect( effect ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: The voice has no room for the limiter \"" << node.name << "\": the audio is not limited there" );
                return;
            }
            limiters.push_back( effect );
            ++k;
        }
        current = here.parent;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::InstanceGain( const SPlay& play, Int32 instance, Float32& pitch, GUCEF::vector< Float32 >* limiterGains ) const
{GUCEF_TRACE;

    Float32 volume = 1.0f;
    pitch = 1.0f;
    Int32 current = instance;
    while ( current >= 0 )
    {
        const SInstance& here = play.instances[ current ];
        const SAudioFxNode& node = play.graph[ here.node ];
        switch ( node.kind )
        {
            case AUDIOFXNODE_CLIP:
                volume *= node.volume;
                pitch *= node.pitch;
                break;
            case AUDIOFXNODE_MODULATOR:
                volume *= here.volume;
                pitch *= here.pitch;
                break;
            case AUDIOFXNODE_CONTINUOUS_MODULATOR:
            {
                Float32 value = 0.0f;
                volume *= node.volumeParam.Map( !node.volumeParam.parameter.IsNULLOrEmpty() && GetParameter( play, node.volumeParam.parameter, value ) ? value : node.volumeParam.defaultValue );
                pitch *= node.pitchParam.Map( !node.pitchParam.parameter.IsNULLOrEmpty() && GetParameter( play, node.pitchParam.parameter, value ) ? value : node.pitchParam.defaultValue );
                break;
            }
            case AUDIOFXNODE_ENVELOPER:
            {
                const Float32 time = node.envelope.CurveTime( here.age );
                if ( node.envelope.volume.GetKeyCount() > 0 )
                    volume *= node.envelope.volume.Evaluate( time ) * here.volume;
                if ( node.envelope.pitch.GetKeyCount() > 0 )
                    pitch *= node.envelope.pitch.Evaluate( time ) * here.pitch;
                break;
            }
            case AUDIOFXNODE_OSCILLATOR:
            {
                const Float32 wave = here.center + here.amplitude * (Float32) sin( (Float64) ( here.offset + 2.0f * Pi * here.frequency * here.age ) );
                if ( node.oscillator.modulateVolume )
                    volume *= wave;
                if ( node.oscillator.modulatePitch )
                    pitch *= wave;
                break;
            }
            case AUDIOFXNODE_LIMITER:
            {
                if ( GUCEF_NULL != limiterGains )
                {
                    // what is gathered below the limiter is applied before it, the rest after it
                    limiterGains->push_back( volume );
                    volume = 1.0f;
                }
                else
                    volume *= (Float32) pow( 10.0, (Float64) ( node.limiter.inputGainDb + node.limiter.outputGainDb ) / 20.0 );
                break;
            }
            default:
                break;
        }

        // what the parent does to this child
        if ( here.parent >= 0 )
        {
            const SInstance& owner = play.instances[ here.parent ];
            const SAudioFxNode& ownerNode = play.graph[ owner.node ];
            size_t position = 0;
            for ( size_t c=0; c<owner.children.size(); ++c )
                if ( owner.children[ c ] == current )
                    position = c;
            switch ( ownerNode.kind )
            {
                case AUDIOFXNODE_MIXER:
                case AUDIOFXNODE_SEQUENCE:
                    volume *= ownerNode.ChildWeight( position );
                    break;
                case AUDIOFXNODE_PARAM_CROSSFADE:
                {
                    Float32 value = 0.0f;
                    if ( !GetParameter( play, ownerNode.parameter, value ) )
                        value = 0.0f;
                    if ( position < ownerNode.crossFades.size() )
                        volume *= ownerNode.crossFades[ position ].Gain( value );
                    break;
                }
                case AUDIOFXNODE_DISTANCE_CROSSFADE:
                {
                    if ( position < ownerNode.crossFades.size() )
                        volume *= ownerNode.crossFades[ position ].Gain( play.contexts[ owner.context ].distance );
                    break;
                }
                default:
                    break;
            }
        }
        current = here.parent;
    }

    const SContext& context = play.contexts[ play.instances[ instance ].context ];
    volume *= play.definition->volume * play.params.volume * play.concurrencyGain * context.gain;
    pitch *= play.definition->pitch * play.params.pitch;
    if ( volume < 0.0f )
        volume = 0.0f;
    if ( !( pitch > 0.001f ) )
        pitch = 0.001f;
    return volume;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::NextEvent( const SPlay& play ) const
{GUCEF_TRACE;

    Float32 next = NoEvent;
    for ( size_t i=0; i<play.instances.size(); ++i )
    {
        const SInstance& instance = play.instances[ i ];
        if ( !instance.live )
            continue;
        const SAudioFxNode& node = play.graph[ instance.node ];
        Float32 due = NoEvent;
        if ( AUDIOFXNODE_DELAY == node.kind && instance.waiting )
            due = instance.delay - instance.age;
        else
        if ( AUDIOFXNODE_CLIP == node.kind )
        {
            if ( instance.length <= 0.0f )
                due = 0.0f;
            else
            if ( 0 != node.loopCount )
            {
                Float32 pitch = 1.0f;
                InstanceGain( play, (Int32) i, pitch );
                due = instance.length * (Float32) node.loopCount / pitch - instance.age;
            }
        }
        if ( due < next )
            next = due;
    }
    return next < 0.0f ? 0.0f : next;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Advance( SPlay& play, Float32 deltaSeconds )
{GUCEF_TRACE;

    for ( size_t i=0; i<play.instances.size(); ++i )
        if ( play.instances[ i ].live )
            play.instances[ i ].age += deltaSeconds;

    // the delays that are over, the clips that ended and what follows from them, until nothing changes
    for ( UInt32 round=0; round<MaxSettleRounds && !play.ended; ++round )
    {
        Int32 due = -1;
        bool start = false;
        for ( size_t i=0; i<play.instances.size() && due < 0; ++i )
        {
            const SInstance& instance = play.instances[ i ];
            if ( !instance.live )
                continue;
            const SAudioFxNode& node = play.graph[ instance.node ];
            if ( AUDIOFXNODE_DELAY == node.kind && instance.waiting )
            {
                if ( instance.age + EventEpsilon >= instance.delay )
                {
                    due = (Int32) i;
                    start = true;
                }
                continue;
            }
            if ( AUDIOFXNODE_CLIP == node.kind )
            {
                bool over = false;
                if ( play.simulating || !instance.started )
                {
                    if ( instance.length <= 0.0f )
                        over = true;
                    else
                    if ( 0 != node.loopCount && play.simulating )
                    {
                        Float32 pitch = 1.0f;
                        InstanceGain( play, (Int32) i, pitch );
                        over = instance.age + EventEpsilon >= instance.length * (Float32) node.loopCount / pitch;
                    }
                }
                else
                {
                    over = true;
                    for ( size_t v=0; v<instance.voices.size(); ++v )
                        over = over && IsEnded( instance.voices[ v ] );
                }
                if ( over )
                    due = (Int32) i;
                continue;
            }
            // a node with nothing playing under it and nothing to wait for
            if ( 0 == instance.liveChildren && !instance.waiting )
                due = (Int32) i;
        }
        if ( due < 0 )
            break;
        if ( start )
        {
            SInstance& waiting = play.instances[ due ];
            const Float32 overshoot = waiting.age - waiting.delay;
            waiting.waiting = false;
            StartChild( play, due, 0 );
            const Int32 child = play.instances[ due ].children[ 0 ];
            if ( child >= 0 && overshoot > 0.0f && play.simulating )
                play.instances[ child ].age = overshoot;
        }
        else
            EndInstance( play, due );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Reselect( SPlay& play )
{GUCEF_TRACE;

    for ( size_t i=0; i<play.instances.size() && !play.ended; ++i )
    {
        if ( !play.instances[ i ].live )
            continue;
        const SAudioFxNode& node = play.graph[ play.instances[ i ].node ];
        if ( AUDIOFXNODE_BRANCH != node.kind && AUDIOFXNODE_SWITCH != node.kind && AUDIOFXNODE_QUALITY_LEVEL != node.kind )
            continue;
        const Int32 selected = Select( play, play.instances[ i ] );
        if ( selected == play.instances[ i ].selected )
            continue;
        const Int32 old = play.instances[ i ].selected;
        if ( old >= 0 && play.instances[ i ].children[ old ] >= 0 )
        {
            StopInstance( play, play.instances[ i ].children[ old ] );
            play.instances[ i ].children[ old ] = -1;
            if ( play.instances[ i ].liveChildren > 0 )
                --play.instances[ i ].liveChildren;
        }
        play.instances[ i ].selected = selected;
        if ( selected >= 0 )
            StartChild( play, (Int32) i, (size_t) selected );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Place( SPlay& play, Float32 deltaSeconds )
{GUCEF_TRACE;

    play.distanceNow = 0.0f;
    Float32 priorityScale = 1.0f;
    bool anySpatial = false;
    for ( size_t c=0; c<play.contexts.size(); ++c )
        anySpatial = anySpatial || play.contexts[ c ].spatial;
    if ( !anySpatial || GUCEF_NULL == m_engine )
    {
        play.priorityNow = (Float32) play.definition->priority;
        return;
    }

    SListenerState listener;
    m_engine->GetListener().GetState( listener );
    const V3 L = ToV3( listener.position );
    const V3 listenerForward = NormalizedOr( listener.forward, V3( 0.0f, 0.0f, -1.0f ) );
    const V3 listenerUp = NormalizedOr( listener.up, V3( 0.0f, 1.0f, 0.0f ) );
    const V3 P = ToV3( play.params.position );
    const V3 F = NormalizedOr( play.params.forward, V3( 0.0f, 0.0f, -1.0f ) );
    const V3 U = NormalizedOr( play.params.up, V3( 0.0f, 1.0f, 0.0f ) );
    const V3 R = NormalizedOr( F.Cross( U ), V3( 1.0f, 0.0f, 0.0f ) );

    for ( size_t c=0; c<play.contexts.size(); ++c )
    {
        SContext& context = play.contexts[ c ];
        if ( !context.spatial )
            continue;
        const SAudioFxAttenuation& a = context.attenuation;

        // the point of the shape nearest to the listener
        V3 Q = P;
        const V3 d = L - P;
        switch ( a.shape )
        {
            case AUDIOFXSHAPE_BOX:
            {
                Float32 x = d.Dot( R ), y = d.Dot( U ), z = d.Dot( F );
                x = x < -a.extents.x ? -a.extents.x : ( x > a.extents.x ? a.extents.x : x );
                y = y < -a.extents.y ? -a.extents.y : ( y > a.extents.y ? a.extents.y : y );
                z = z < -a.extents.z ? -a.extents.z : ( z > a.extents.z ? a.extents.z : z );
                Q = P + R * x + U * y + F * z;
                break;
            }
            case AUDIOFXSHAPE_CAPSULE:
            {
                Float32 h = d.Dot( U );
                h = h < -a.extents.x ? -a.extents.x : ( h > a.extents.x ? a.extents.x : h );
                const V3 S = P + U * h;
                const V3 toListener = L - S;
                const Float32 length = toListener.GetLength();
                Q = length > a.extents.y ? S + toListener * ( a.extents.y / length ) : L;
                break;
            }
            case AUDIOFXSHAPE_CONE:
            {
                Q = P - F * a.coneOffset;
                break;
            }
            default:
                break;
        }
        context.distance = ( L - Q ).GetLength();

        // listener focus
        Float32 focus = 1.0f;
        Float32 distanceScale = 1.0f;
        context.gain = 1.0f;
        context.priorityScale = 1.0f;
        if ( a.focus )
        {
            const V3 direction = NormalizedOr( Q - L, listenerForward );
            const Float32 azimuth = MATH::TFloat32Degree( V3::Angle( direction, listenerForward ) ).GetValue();
            focus = 1.0f - Fraction( azimuth, a.focusAzimuth, a.nonFocusAzimuth );
            distanceScale = Lerp( a.nonFocusDistanceScale, a.focusDistanceScale, focus );
            context.gain = Lerp( a.nonFocusVolume, a.focusVolume, focus );
            context.priorityScale = Lerp( a.nonFocusPriorityScale, a.focusPriorityScale, focus );
        }
        const Float32 distance = context.distance * distanceScale;
        context.heard = L + ( Q - L ) * distanceScale;

        // a source that is not spatialized is heard at the listener, its distance loss applied to its volume
        if ( !a.spatialize && a.attenuate )
            context.gain *= a.distance.Evaluate( distance );

        if ( a.lowPass )
        {
            const Float32 t = Fraction( distance, a.lowPassRadiusMin, a.lowPassRadiusMax );
            if ( a.lowPassLogScale )
                context.lowPassCutoff = (Float32) exp( (Float64) Lerp( (Float32) log( (Float64) a.lowPassCutoffAtMin ), (Float32) log( (Float64) a.lowPassCutoffAtMax ), t ) );
            else
                context.lowPassCutoff = Lerp( a.lowPassCutoffAtMin, a.lowPassCutoffAtMax, t );
        }
        if ( a.reverbSend )
            context.reverbLevel = Lerp( a.reverbWetMin, a.reverbWetMax, Fraction( distance, a.reverbDistanceMin, a.reverbDistanceMax ) );
        if ( a.priorityAttenuation )
            context.priorityScale *= Lerp( a.priorityMax, a.priorityMin, Fraction( distance, a.priorityDistanceMin, a.priorityDistanceMax ) );
        if ( a.occlusion )
        {
            const Float32 target = GUCEF_NULL != m_occlusionSource ? Clamp01( m_occlusionSource->GetOcclusion( ToPoint( L ), ToPoint( Q ) ) ) : play.occlusion;
            const Float32 step = a.occlusionInterpolationTime > 0.0f ? Clamp01( deltaSeconds / a.occlusionInterpolationTime ) : 1.0f;
            context.occlusion += ( target - context.occlusion ) * step;
        }

        if ( 0 == c || distance < play.distanceNow )
            play.distanceNow = distance;
        if ( 0 == c )
            priorityScale = context.priorityScale;

        if ( context.emitter.IsNULL() )
            continue;
        if ( a.spatialize )
        {
            context.emitter->SetPosition( ToPoint( context.heard ) );
            if ( AUDIOFXSHAPE_CONE == a.shape )
                context.emitter->SetDirection( F );
        }
        if ( a.occlusion )
            context.emitter->SetOcclusion( context.occlusion );
    }

    // the two sources of a stereo spread, apart across the direction to the listener
    for ( size_t i=0; i<play.instances.size(); ++i )
    {
        SInstance& leaf = play.instances[ i ];
        if ( !leaf.live || leaf.spreadEmitters.size() < 2 )
            continue;
        const SContext& context = play.contexts[ leaf.context ];
        const V3 side = NormalizedOr( ( context.heard - L ).Cross( listenerUp ), R );
        const Float32 half = 0.5f * context.attenuation.stereoSpread;
        leaf.spreadEmitters[ 0 ]->SetPosition( ToPoint( context.heard - side * half ) );
        leaf.spreadEmitters[ 1 ]->SetPosition( ToPoint( context.heard + side * half ) );
        if ( context.attenuation.occlusion )
        {
            leaf.spreadEmitters[ 0 ]->SetOcclusion( context.occlusion );
            leaf.spreadEmitters[ 1 ]->SetOcclusion( context.occlusion );
        }
    }
    play.priorityNow = (Float32) play.definition->priority * priorityScale;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::ApplyVoices( SPlay& play )
{GUCEF_TRACE;

    play.volumeNow = 0.0f;
    for ( size_t i=0; i<play.instances.size(); ++i )
    {
        SInstance& leaf = play.instances[ i ];
        if ( !leaf.live || leaf.voices.empty() )
            continue;
        Float32 pitch = 1.0f;
        const Float32 level = InstanceGain( play, (Int32) i, pitch );
        if ( level > play.volumeNow )
            play.volumeNow = level;
        GUCEF::vector< Float32 > segments;
        const Float32 gain = InstanceGain( play, (Int32) i, pitch, &segments );
        const SContext& context = play.contexts[ leaf.context ];
        for ( size_t v=0; v<leaf.voices.size(); ++v )
        {
            if ( IsEnded( leaf.voices[ v ] ) )
                continue;
            const size_t limiterCount = v < leaf.limiters.size() ? leaf.limiters[ v ].size() : 0;
            for ( size_t k=0; k<limiterCount && k<segments.size(); ++k )
            {
                CDynamicsLimiterEffect* limiter = static_cast< CDynamicsLimiterEffect* >( leaf.limiters[ v ][ k ].GetPointerAlways() );
                if ( GUCEF_NULL != limiter )
                    limiter->SetPreGain( segments[ k ] );
            }
            leaf.voices[ v ]->SetVolume( m_muted ? 0.0f : UnlimitedGain( gain, segments, limiterCount ) );
            leaf.voices[ v ]->SetPlaybackRate( pitch );
            if ( context.attenuation.reverbSend && GUCEF_NULL != m_reverbBus )
                leaf.voices[ v ]->SetSendLevel( 0, context.reverbLevel );
        }
        for ( size_t f=0; f<leaf.lowPasses.size(); ++f )
        {
            CFilterEffect* filter = static_cast< CFilterEffect* >( leaf.lowPasses[ f ].GetPointerAlways() );
            if ( GUCEF_NULL != filter && context.lowPassCutoff > 0.0f )
                filter->SetFrequency( context.lowPassCutoff );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::DeletePlay( SPlay* play )
{GUCEF_TRACE;

    if ( GUCEF_NULL == play )
        return;
    if ( play->root >= 0 )
        StopInstance( *play, play->root );
    GUCEF_DELETE play;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::ResolveConcurrency( const CAudioFxDefinition& definition, const SPlayParams& params )
{GUCEF_TRACE;

    TAudioFxPlayGroupVector groups;
    BuildPlayGroups( definition, params.owner, groups );

    // the new play must be admitted by every group; nothing is stopped before all of them have admitted it
    for ( size_t g=0; g<groups.size(); ++g )
    {
        if ( groups[ g ].retriggerTime <= 0.0f )
            continue;
        GUCEF::map< CString, Float64 >::const_iterator last = m_lastStarts.find( groups[ g ].key );
        if ( last != m_lastStarts.end() && m_time - (*last).second < (Float64) groups[ g ].retriggerTime )
        {
            ++m_stats.refused;
            return false;
        }
    }

    Float32 newDistance = 0.0f;
    bool haveDistance = false;
    GUCEF::set< THandle > victims;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        const SAudioFxPlayGroup& group = groups[ g ];
        if ( 0 == group.maxInstances )
            continue;

        // a play stopped for another group frees its place here too
        GUCEF::vector< THandle > members;
        for ( TPlayMap::const_iterator i = m_plays.begin(); i != m_plays.end(); ++i )
            if ( victims.find( (*i).first ) == victims.end() && IsInPlayGroup( (*i).second->groups, group.key ) )
                members.push_back( (*i).first );
        if ( members.size() < group.maxInstances )
            continue;

        if ( !haveDistance )
        {
            haveDistance = true;
            if ( params.hasPosition && GUCEF_NULL != m_engine )
            {
                SListenerState listener;
                m_engine->GetListener().GetState( listener );
                newDistance = ( ToV3( params.position ) - ToV3( listener.position ) ).GetLength();
            }
        }

        THandle victim = 0;
        const SPlay* chosen = GUCEF_NULL;
        for ( size_t m=0; m<members.size(); ++m )
        {
            const SPlay* candidate = m_plays[ members[ m ] ];
            bool better = GUCEF_NULL == chosen;
            if ( !better )
            {
                switch ( group.resolution )
                {
                    case AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_PREVENT_NEW:
                    case AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_OLDEST:
                        better = candidate->distanceNow > chosen->distanceNow || ( candidate->distanceNow == chosen->distanceNow && candidate->order < chosen->order );
                        break;
                    case AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY:
                    case AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY_THEN_PREVENT_NEW:
                        better = candidate->priorityNow < chosen->priorityNow || ( candidate->priorityNow == chosen->priorityNow && candidate->order < chosen->order );
                        break;
                    case AUDIOFXRESOLUTION_STOP_QUIETEST:
                        better = candidate->volumeNow < chosen->volumeNow || ( candidate->volumeNow == chosen->volumeNow && candidate->order < chosen->order );
                        break;
                    default:
                        better = candidate->order < chosen->order;
                        break;
                }
            }
            if ( better )
            {
                chosen = candidate;
                victim = members[ m ];
            }
        }

        bool refuse = AUDIOFXRESOLUTION_PREVENT_NEW == group.resolution || GUCEF_NULL == chosen;
        if ( !refuse && AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_PREVENT_NEW == group.resolution )
            refuse = !( chosen->distanceNow > newDistance );
        if ( !refuse && AUDIOFXRESOLUTION_STOP_LOWEST_PRIORITY_THEN_PREVENT_NEW == group.resolution )
            refuse = (Float32) definition.priority < chosen->priorityNow;
        if ( refuse )
        {
            ++m_stats.refused;
            return false;
        }
        victims.insert( victim );
    }

    for ( GUCEF::set< THandle >::const_iterator v = victims.begin(); v != victims.end(); ++v )
    {
        TPlayMap::iterator doomed = m_plays.find( *v );
        if ( doomed != m_plays.end() )
        {
            DeletePlay( (*doomed).second );
            m_plays.erase( doomed );
            ++m_stats.stolen;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::ApplyConcurrencyVolumes( void )
{GUCEF_TRACE;

    // each play of a group is scaled once for every newer play of its group
    for ( TPlayMap::iterator i = m_plays.begin(); i != m_plays.end(); ++i )
    {
        SPlay& play = *(*i).second;
        play.concurrencyGain = 1.0f;
        for ( size_t g=0; g<play.groups.size(); ++g )
        {
            const Float32 scale = play.groups[ g ].volumeScale;
            if ( 1.0f == scale )
                continue;
            for ( TPlayMap::const_iterator j = m_plays.begin(); j != m_plays.end(); ++j )
                if ( (*j).second->order > play.order && IsInPlayGroup( (*j).second->groups, play.groups[ g ].key ) )
                    play.concurrencyGain *= scale;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::PlayEnded( const SPlay& play ) const
{GUCEF_TRACE;

    return play.ended || play.root < 0;
}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::THandle
CAudioFxPlayer::Play( const TAudioFxDefinitionPtr& definition, const SPlayParams& params )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine || definition.IsNULL() )
        return 0;

    CString problem;
    if ( !definition->Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: Not played, invalid " << problem );
        return 0;
    }

    // the clips the play needs are loaded first: a play without sound is no play, and does not steal one
    GUCEF::vector< CString > clips;
    definition->GetClips( clips );
    bool anyClip = false;
    for ( size_t c=0; c<clips.size(); ++c )
    {
        TAudioClipPtr clip;
        if ( GetClip( clips[ c ], clip ) )
            anyClip = true;
    }
    if ( !anyClip )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: Not played, no clip of audio effect \"" << definition->id << "\" could be loaded" );
        return 0;
    }
    if ( !ResolveConcurrency( *definition, params ) )
        return 0;

    SPlay* play = GUCEF_NEW SPlay();
    play->definition = definition;
    definition->ToGraph( play->graph );
    play->params = params;
    play->order = m_nextOrder++;
    BuildPlayGroups( *definition, params.owner, play->groups );
    play->picks.assign( play->graph.size(), 0 );
    SContext root;
    root.spatial = definition->spatial && params.hasPosition;
    root.attenuation = definition->attenuation;
    root.dopplerFactor = definition->dopplerFactor;
    play->contexts.push_back( root );

    const Float32 startAge = params.startAge > 0.0f ? params.startAge : 0.0f;
    play->simulating = startAge > 0.0f;
    play->root = StartInstance( *play, 0, -1, 0 );
    if ( startAge > 0.0f )
    {
        // run ahead without sound, then start the clips that sound at that moment where they are
        Float32 remaining = startAge;
        for ( UInt32 step=0; step<MaxSimulationSteps && remaining > 0.0f && !PlayEnded( *play ); ++step )
        {
            Float32 delta = NextEvent( *play );
            if ( delta > remaining )
                delta = remaining;
            Advance( *play, delta );
            remaining -= delta;
        }
        play->simulating = false;
        for ( size_t i=0; i<play->instances.size(); ++i )
        {
            if ( !play->instances[ i ].live || AUDIOFXNODE_CLIP != play->graph[ play->instances[ i ].node ].kind )
                continue;
            Float32 pitch = 1.0f;
            InstanceGain( *play, (Int32) i, pitch );
            StartVoices( *play, (Int32) i, play->instances[ i ].age * pitch );
        }
    }
    else
        Advance( *play, 0.0f );
    play->age = startAge;

    const THandle handle = m_nextHandle++;
    m_plays[ handle ] = play;
    for ( size_t g=0; g<play->groups.size(); ++g )
        m_lastStarts[ play->groups[ g ].key ] = m_time;
    ApplyConcurrencyVolumes();
    Place( *play, 0.0f );
    ApplyVoices( *play );
    return handle;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetPosition( THandle handle, const TPoint3& position )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || !(*i).second->params.hasPosition )
        return false;
    (*i).second->params.position = position;
    Place( *(*i).second, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetPlacement( THandle handle, const TPoint3& position, const TVector3& forward, const TVector3& up )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || !(*i).second->params.hasPosition )
        return false;
    SPlayParams& params = (*i).second->params;
    params.position = position;
    params.forward = forward;
    params.up = up;
    params.hasOrientation = true;
    Place( *(*i).second, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetParameter( THandle handle, const CString& name, Float32 value )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    (*i).second->params.parameters[ name ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::ClearParameter( THandle handle, const CString& name )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    (*i).second->params.parameters.erase( name );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetGlobalParameter( const CString& name, Float32 value )
{GUCEF_TRACE;

    m_globalParameters[ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::ClearGlobalParameter( const CString& name )
{GUCEF_TRACE;

    m_globalParameters.erase( name );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetVolume( THandle handle, Float32 volume )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || !( volume >= 0.0f ) )
        return false;
    (*i).second->params.volume = volume;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetPitch( THandle handle, Float32 pitch )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || !( pitch > 0.0f ) )
        return false;
    (*i).second->params.pitch = pitch;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetOcclusion( THandle handle, Float32 occlusion )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    (*i).second->occlusion = Clamp01( occlusion );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::Stop( THandle handle )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    DeletePlay( (*i).second );
    m_plays.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StopAll( void )
{GUCEF_TRACE;

    for ( TPlayMap::iterator i = m_plays.begin(); i != m_plays.end(); ++i )
        DeletePlay( (*i).second );
    m_plays.clear();
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetMuted( bool muted )
{GUCEF_TRACE;

    m_muted = muted;
    for ( TPlayMap::iterator i = m_plays.begin(); i != m_plays.end(); ++i )
        ApplyVoices( *(*i).second );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsMuted( void ) const
{GUCEF_TRACE;

    return m_muted;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( deltaSeconds < 0.0f )
        deltaSeconds = 0.0f;
    m_time += (Float64) deltaSeconds;
    ApplyConcurrencyVolumes();

    TPlayMap::iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        SPlay& play = *(*i).second;
        play.age += deltaSeconds;
        Advance( play, deltaSeconds );
        if ( !PlayEnded( play ) )
            Reselect( play );
        if ( PlayEnded( play ) )
        {
            DeletePlay( (*i).second );
            TPlayMap::iterator done = i;
            ++i;
            m_plays.erase( done );
            continue;
        }
        Place( play, deltaSeconds );
        ApplyVoices( play );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsPlaying( THandle handle ) const
{GUCEF_TRACE;

    return m_plays.find( handle ) != m_plays.end();
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetAge( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    return i == m_plays.end() ? -1.0f : (*i).second->age;
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxPlayer::GetVariation( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return -1;
    return (*i).second->firstRandomPick;
}

/*-------------------------------------------------------------------------*/

UInt32
CAudioFxPlayer::GetVoices( THandle handle, GUCEF::vector< TAudioVoicePtr >& voices ) const
{GUCEF_TRACE;

    voices.clear();
    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return 0;
    const SPlay& play = *(*i).second;
    for ( size_t n=0; n<play.instances.size(); ++n )
    {
        const SInstance& leaf = play.instances[ n ];
        if ( !leaf.live )
            continue;
        for ( size_t v=0; v<leaf.voices.size(); ++v )
            if ( !IsEnded( leaf.voices[ v ] ) )
                voices.push_back( leaf.voices[ v ] );
    }
    return (UInt32) voices.size();
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetVolume( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    return i == m_plays.end() ? -1.0f : (*i).second->volumeNow;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetPriority( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    return i == m_plays.end() ? 0.0f : (*i).second->priorityNow;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetLength( const TAudioFxDefinitionPtr& definition, UInt32 seed, CIAudioFxClipLoader* loader )
{GUCEF_TRACE;

    CString problem;
    if ( definition.IsNULL() || !definition->Validate( problem ) )
        return 0.0f;

    SPlay play;
    play.definition = definition;
    definition->ToGraph( play.graph );
    play.params.seed = seed;
    play.simulating = true;
    play.lengthsFrom = GUCEF_NULL != loader ? loader : ( GUCEF_NULL != m_loader ? m_loader : &m_fileLoader );
    play.picks.assign( play.graph.size(), 0 );
    SContext root;
    root.attenuation = definition->attenuation;
    play.contexts.push_back( root );
    play.root = StartInstance( play, 0, -1, 0 );

    Float32 length = 0.0f;
    for ( UInt32 step=0; step<MaxSimulationSteps && !PlayEnded( play ); ++step )
    {
        const Float32 delta = NextEvent( play );
        if ( delta >= NoEvent || length + delta > MaxSimulatedLength )
            return -1.0f;
        Advance( play, delta );
        length += delta;
    }
    return PlayEnded( play ) ? length : -1.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetLongestLength( const TAudioFxDefinitionPtr& definition, UInt32 seeds, CIAudioFxClipLoader* loader )
{GUCEF_TRACE;

    Float32 longest = 0.0f;
    for ( UInt32 seed=0; seed<seeds || 0 == seed; ++seed )
    {
        const Float32 length = GetLength( definition, seed, loader );
        if ( length < 0.0f )
            return -1.0f;
        if ( length > longest )
            longest = length;
    }
    return longest;
}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::SStats
CAudioFxPlayer::GetStats( void ) const
{GUCEF_TRACE;

    SStats stats = m_stats;
    stats.plays = (UInt32) m_plays.size();
    stats.voices = 0;
    for ( TPlayMap::const_iterator i = m_plays.begin(); i != m_plays.end(); ++i )
    {
        GUCEF::vector< TAudioVoicePtr > voices;
        stats.voices += GetVoices( (*i).first, voices );
    }
    stats.failedClips = (UInt32) m_failedClips.size();
    return stats;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::ClearClipCache( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_failedClips.clear();
    m_clipLengths.clear();
}



/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxLibrary                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioFxLibrary::CAudioFxLibrary( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxLibrary::~CAudioFxLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Add( const CAudioFxDefinition& definition, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: Not added, invalid " << problem );
        return false;
    }

    // the shared pointer of a const type is made from one of the plain type
    CORE::CTSharedPtr< CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW CAudioFxDefinition( definition ) );
    if ( GUCEF_NULL != replaced )
        *replaced = Contains( definition.id );
    m_definitions[ definition.id ] = TAudioFxDefinitionPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Remove( const CString& id )
{GUCEF_TRACE;

    TDefinitionMap::iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return false;
    m_definitions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::Clear( void )
{GUCEF_TRACE;

    m_definitions.clear();
}

/*-------------------------------------------------------------------------*/

TAudioFxDefinitionPtr
CAudioFxLibrary::Find( const CString& id ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return TAudioFxDefinitionPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Contains( const CString& id ) const
{GUCEF_TRACE;

    return m_definitions.find( id ) != m_definitions.end();
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::GetIds( TStringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TDefinitionMap::const_iterator i = m_definitions.begin();
    while ( i != m_definitions.end() )
    {
        ids.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::LoadFile( const CString& path, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    {
        CORE::CFileAccess file( path, "rb" );
        if ( !file.IsValid() || !codec->BuildDataTree( &tree, &file ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The file " << path << " cannot be read as " << DataStoreCodecType );
            return false;
        }
    }

    CAudioFxDefinition definition;
    if ( !ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The file " << path << " is no valid audio effect definition" );
        return false;
    }
    ResolveClips( definition, CORE::StripFilename( path ) );

    bool existed = false;
    if ( !Add( definition, &existed ) )
        return false;
    if ( GUCEF_NULL != replaced )
        *replaced = existed;
    if ( existed )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "AudioFxLibrary: The file " << path << " replaced the audio effect \"" << definition.id << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::ReadDefinition( const CORE::CDataNode& document, CAudioFxDefinition& definition )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindDocumentNode( document, CString( CAudioFxDefinition::FormatName ) );
    if ( GUCEF_NULL == node )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The data is no audio effect definition, no member \"format\" with value \"" << CAudioFxDefinition::FormatName << "\"" );
        return false;
    }

    CAudioFxDefinition parsed;
    CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( *node, settings ) )
        return false;
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::ReadDefinitionFromJson( const CString& json, CAudioFxDefinition& definition )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( json.ByteSize() - 1, json.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The text is not valid JSON" );
        return false;
    }
    return ReadDefinition( tree, definition );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::WriteDefinitionToJson( const CAudioFxDefinition& definition, CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( document, settings ) )
        return false;

    CORE::CDynamicBuffer buffer;
    {
        CORE::CDynamicBufferAccess access( &buffer, false );
        if ( !codec->StoreDataTree( &document, &access ) )
            return false;
    }

    UInt32 size = buffer.GetDataSize();
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    while ( size > 0 && '\0' == data[ size-1 ] )
        --size;
    json = CString( data, size );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::ResolveClips( CAudioFxDefinition& definition, const CString& folder )
{GUCEF_TRACE;

    definition.ResolveClips( folder );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

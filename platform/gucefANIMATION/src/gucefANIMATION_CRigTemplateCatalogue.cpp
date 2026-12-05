/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#include "gucefANIMATION_CRigAutoMapper.h"
#define GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#endif /* GUCEF_ANIMATION_CRIGAUTOMAPPER_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#include "gucefANIMATION_CAnimationTagVocabulary.h"
#define GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#include "gucefANIMATION_CAnimationTagBuiltInData.h"
#define GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H ? */

#include "gucefANIMATION_CRigTemplateCatalogue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/* FNV-1a, 64 bit, written in 32 bit halves for C++98 compilers */
const UInt64 FnvOffset = ( static_cast< UInt64 >( 0xCBF29CE4U ) << 32 ) | 0x84222325U;
const UInt64 FnvPrime = ( static_cast< UInt64 >( 0x00000100U ) << 32 ) | 0x000001B3U;

void
HashBytes( UInt64& hash, const void* data, UInt32 size )
{
    const UInt8* bytes = static_cast< const UInt8* >( data );
    for ( UInt32 i=0; i<size; ++i )
    {
        hash ^= bytes[ i ];
        hash *= FnvPrime;
    }
}

/** A value rounded to 1e-4 as a little-endian integer, the same on every platform */
void
HashValue( UInt64& hash, Float32 value )
{
    const Float64 scaled = floor( (Float64) value * 10000.0 + 0.5 );
    const Int64 quantised = scaled == scaled ? (Int64) scaled : 0;
    UInt8 bytes[ 8 ];
    for ( UInt32 i=0; i<8; ++i )
        bytes[ i ] = (UInt8) ( ( (UInt64) quantised >> ( 8 * i ) ) & 0xFF );
    HashBytes( hash, bytes, 8 );
}

void
HashText( UInt64& hash, const CORE::CString& text )
{
    if ( text.ByteSize() > 1 )
        HashBytes( hash, text.C_String(), text.ByteSize() - 1 );
    const UInt8 terminator = 0;
    HashBytes( hash, &terminator, 1 );
}

/** The rotation on the hemisphere of w >= 0 */
MATH::TFloat32Quaternion
Canonical( const MATH::TFloat32Quaternion& q )
{
    if ( q.w < 0.0f || ( q.w == 0.0f && ( q.x < 0.0f || ( q.x == 0.0f && ( q.y < 0.0f || ( q.y == 0.0f && q.z < 0.0f ) ) ) ) ) )
        return MATH::TFloat32Quaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
    return q;
}

/** Orders members of a template: most clips first, then most bones, then the order of adding */
struct SRepresentativeOrder
{
    const CRigTemplateCatalogue::TMemberVector* members;

    explicit SRepresentativeOrder( const CRigTemplateCatalogue::TMemberVector* memberList ) : members( memberList ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const CRigTemplateCatalogue::SMember& ma = (*members)[ a ];
        const CRigTemplateCatalogue::SMember& mb = (*members)[ b ];
        if ( ma.clips.size() != mb.clips.size() )
            return ma.clips.size() > mb.clips.size();
        if ( ma.skeleton.GetBoneCount() != mb.skeleton.GetBoneCount() )
            return ma.skeleton.GetBoneCount() > mb.skeleton.GetBoneCount();
        return a < b;
    }
};

bool
BetterNeighbour( const CRigTemplateCatalogue::SNeighbour& a, const CRigTemplateCatalogue::SNeighbour& b )
{
    if ( a.score != b.score )
        return a.score > b.score;
    return a.templateIndex < b.templateIndex;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigTemplateCatalogue::SClip::SClip( void )
    : name()
    , source()
    , licence()
    , duration( 0.0f )
    , loop( false )
    , rootMotion( "none" )
    , contentHash( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigTemplateCatalogue::SMember::SMember( void )
    : pack()
    , resource()
    , skeleton()
    , signature()
    , clips()
    , templateIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigTemplateCatalogue::SCandidate::SCandidate( void )
    : name()
    , contentHash( 0 )
    , duration( 0.0f )
    , loop( false )
    , rootMotion( "none" )
    , proposedTag()
    , sources()
    , licences()
    , members()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigTemplateCatalogue::STemplate::STemplate( void )
    : members()
    , representative( 0 )
    , profileId()
    , profileFit( 0.0f )
    , customProfileSeed( false )
    , candidates()
    , neighbours()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigTemplateCatalogue::CRigTemplateCatalogue( void )
    : m_similarity()
    , m_customProfileFit( 0.5f )
    , m_members()
    , m_templates()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigTemplateCatalogue::CRigTemplateCatalogue( const CSkeletonSimilarity::SSettings& settings )
    : m_similarity( settings )
    , m_customProfileFit( 0.5f )
    , m_members()
    , m_templates()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigTemplateCatalogue::Clear( void )
{GUCEF_TRACE;

    m_members.clear();
    m_templates.clear();
}

/*-------------------------------------------------------------------------*/

CSkeletonSimilarity&
CRigTemplateCatalogue::GetSimilarity( void )
{GUCEF_TRACE;

    return m_similarity;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateCatalogue::SetCustomProfileFit( Float32 fit )
{GUCEF_TRACE;

    m_customProfileFit = fit;
}

/*-------------------------------------------------------------------------*/

Float32
CRigTemplateCatalogue::GetCustomProfileFit( void ) const
{GUCEF_TRACE;

    return m_customProfileFit;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigTemplateCatalogue::AddMember( const CORE::CString& pack                ,
                                  const CORE::CString& resource            ,
                                  const CSkeletonDefinition& skeleton      ,
                                  const CRigMappingProposal* roles         )
{GUCEF_TRACE;

    m_members.push_back( SMember() );
    SMember& member = m_members.back();
    member.pack = pack;
    member.resource = resource;
    member.skeleton = skeleton;
    member.signature.Compute( skeleton, roles );
    return (UInt32) ( m_members.size() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateCatalogue::AddClip( UInt32 member, const SClip& clip )
{GUCEF_TRACE;

    if ( member >= m_members.size() )
        return false;
    m_members[ member ].clips.push_back( clip );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateCatalogue::Build( const CRigAutoMapper* mapper )
{GUCEF_TRACE;

    m_templates.clear();

    // templates of identical and structurally equal skeletons
    CSkeletonSimilarity::SResult comparison;
    for ( UInt32 m=0; m<m_members.size(); ++m )
    {
        SMember& member = m_members[ m ];
        member.templateIndex = -1;
        for ( UInt32 t=0; t<m_templates.size() && member.templateIndex < 0; ++t )
        {
            m_similarity.Compare( m_members[ m_templates[ t ].members[ 0 ] ].signature, member.signature, comparison );
            if ( CSkeletonSimilarity::RELATION_IDENTICAL == comparison.relation || CSkeletonSimilarity::RELATION_STRUCTURALLY_EQUAL == comparison.relation )
            {
                m_templates[ t ].members.push_back( m );
                member.templateIndex = (Int32) t;
            }
        }
        if ( member.templateIndex < 0 )
        {
            m_templates.push_back( STemplate() );
            m_templates.back().members.push_back( m );
            member.templateIndex = (Int32) ( m_templates.size() - 1 );
        }
    }

    for ( UInt32 t=0; t<m_templates.size(); ++t )
    {
        STemplate& entry = m_templates[ t ];

        // the representative
        TUInt32Vector order = entry.members;
        std::sort( order.begin(), order.end(), SRepresentativeOrder( &m_members ) );
        entry.representative = order[ 0 ];

        // the profile
        if ( GUCEF_NULL != mapper )
        {
            CRigMappingProposal proposal;
            if ( mapper->Propose( m_members[ entry.representative ].skeleton, proposal ) && !proposal.mapping.bindings.empty() )
            {
                entry.profileId = proposal.mapping.bindings[ 0 ].profileId;
                entry.profileFit = proposal.fit;
            }
            entry.customProfileSeed = entry.profileId.IsNULLOrEmpty() || entry.profileFit < m_customProfileFit;
        }

        // the candidates, one per content hash
        CAnimationTagVocabulary vocabulary;
        const bool hasVocabulary = !entry.profileId.IsNULLOrEmpty() && CAnimationTagBuiltInData::CreateVocabulary( entry.profileId, vocabulary );
        GUCEF::map< UInt64, UInt32 > candidateOfHash;
        for ( size_t i=0; i<entry.members.size(); ++i )
        {
            const UInt32 m = entry.members[ i ];
            const SMember& member = m_members[ m ];
            for ( size_t c=0; c<member.clips.size(); ++c )
            {
                const SClip& clip = member.clips[ c ];
                SCandidate* candidate = GUCEF_NULL;
                if ( 0 != clip.contentHash )
                {
                    GUCEF::map< UInt64, UInt32 >::const_iterator found = candidateOfHash.find( clip.contentHash );
                    if ( found != candidateOfHash.end() )
                        candidate = &entry.candidates[ (*found).second ];
                }
                if ( GUCEF_NULL == candidate )
                {
                    if ( 0 != clip.contentHash )
                        candidateOfHash[ clip.contentHash ] = (UInt32) entry.candidates.size();
                    entry.candidates.push_back( SCandidate() );
                    candidate = &entry.candidates.back();
                    candidate->name = clip.name;
                    candidate->contentHash = clip.contentHash;
                    candidate->duration = clip.duration;
                    candidate->loop = clip.loop;
                    candidate->rootMotion = clip.rootMotion;
                    if ( hasVocabulary )
                    {
                        TStringVector tags;
                        vocabulary.SuggestTags( clip.name, tags );
                        if ( !tags.empty() )
                            candidate->proposedTag = tags[ 0 ];
                    }
                }
                candidate->sources.push_back( clip.source.IsNULLOrEmpty() ? member.pack + "/" + member.resource : clip.source );
                candidate->licences.push_back( clip.licence );
                candidate->members.push_back( m );
            }
        }
    }

    // neighbours: similar representatives
    for ( UInt32 t=0; t<m_templates.size(); ++t )
    {
        for ( UInt32 u=t+1; u<m_templates.size(); ++u )
        {
            m_similarity.Compare( m_members[ m_templates[ t ].representative ].signature, m_members[ m_templates[ u ].representative ].signature, comparison );
            if ( comparison.relation == CSkeletonSimilarity::RELATION_DIFFERENT )
                continue;
            SNeighbour neighbour;
            neighbour.score = comparison.score;
            neighbour.templateIndex = u;
            m_templates[ t ].neighbours.push_back( neighbour );
            neighbour.templateIndex = t;
            m_templates[ u ].neighbours.push_back( neighbour );
        }
    }
    for ( UInt32 t=0; t<m_templates.size(); ++t )
        std::sort( m_templates[ t ].neighbours.begin(), m_templates[ t ].neighbours.end(), BetterNeighbour );

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "RigTemplateCatalogue: " << (UInt32) m_members.size() << " model(s) in " << (UInt32) m_templates.size() << " template(s)" );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigTemplateCatalogue::GetMemberCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_members.size();
}

/*-------------------------------------------------------------------------*/

const CRigTemplateCatalogue::SMember&
CRigTemplateCatalogue::GetMember( UInt32 index ) const
{GUCEF_TRACE;

    return m_members[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CRigTemplateCatalogue::GetTemplateCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_templates.size();
}

/*-------------------------------------------------------------------------*/

const CRigTemplateCatalogue::STemplate&
CRigTemplateCatalogue::GetTemplate( UInt32 index ) const
{GUCEF_TRACE;

    return m_templates[ index ];
}

/*-------------------------------------------------------------------------*/

UInt64
CRigTemplateCatalogue::ComputeClipHash( const CAnimationClip& clip, Float32 sampleRate )
{GUCEF_TRACE;

    const UInt32 tracks = clip.GetTrackCount();
    if ( 0 == tracks )
        return 0;
    const Float32 rate = sampleRate > 0.0f ? sampleRate : 30.0f;
    const Float32 duration = clip.GetInfo().duration > 0.0f ? clip.GetInfo().duration : 0.0f;
    const UInt32 intervals = (UInt32) floor( duration * rate + 0.5f );
    UInt64 hash = FnvOffset;
    HashValue( hash, duration );
    for ( UInt32 e=0; e<tracks; ++e )
    {
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( e );
        HashText( hash, entry.target );
        const UInt8 channel = (UInt8) entry.channel;
        HashBytes( hash, &channel, 1 );
        HashValue( hash, (Float32) entry.chainSample );
        UInt32 cursor = 0;
        for ( UInt32 s=0; s<=intervals; ++s )
        {
            const Float32 time = intervals > 0 ? duration * (Float32) s / (Float32) intervals : 0.0f;
            if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
            {
                const CRotationTrack* track = clip.GetRotationTrack( e );
                if ( GUCEF_NULL == track )
                    break;
                const MATH::TFloat32Quaternion q = Canonical( CTrackSampler::SampleRotation( *track, time, cursor ) );
                HashValue( hash, q.x );
                HashValue( hash, q.y );
                HashValue( hash, q.z );
                HashValue( hash, q.w );
            }
            else
            if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
            {
                const CScalarTrack* track = clip.GetScalarTrack( e );
                if ( GUCEF_NULL == track )
                    break;
                HashValue( hash, CTrackSampler::SampleScalar( *track, time, cursor ) );
            }
            else
            {
                const CVectorTrack* track = clip.GetVectorTrack( e );
                if ( GUCEF_NULL == track )
                    break;
                const MATH::TFloat32Vector3D v = CTrackSampler::SampleVector( *track, time, cursor );
                HashValue( hash, v.x );
                HashValue( hash, v.y );
                HashValue( hash, v.z );
            }
        }
    }
    return 0 == hash ? 1 : hash;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateCatalogue::DescribeClip( const CAnimationClip& clip, SClip& description, Float32 loopTolerance )
{GUCEF_TRACE;

    const CAnimationClipInfo& info = clip.GetInfo();
    if ( description.name.IsNULLOrEmpty() )
        description.name = info.name;
    description.duration = info.duration;
    description.contentHash = ComputeClipHash( clip );

    // loop: every track ends where it starts
    bool loop = clip.GetTrackCount() > 0 && info.duration > 0.0f;
    for ( UInt32 e=0; e<clip.GetTrackCount() && loop; ++e )
    {
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( e );
        if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
        {
            const CRotationTrack* track = clip.GetRotationTrack( e );
            if ( GUCEF_NULL == track )
                continue;
            const MATH::TFloat32Quaternion a = CTrackSampler::SampleRotation( *track, 0.0f );
            const MATH::TFloat32Quaternion b = CTrackSampler::SampleRotation( *track, info.duration );
            Float32 dot = fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w );
            dot = dot > 1.0f ? 1.0f : dot;
            loop = 2.0f * acosf( dot ) <= loopTolerance;
        }
        else
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
        {
            const CScalarTrack* track = clip.GetScalarTrack( e );
            if ( GUCEF_NULL != track )
                loop = fabsf( CTrackSampler::SampleScalar( *track, 0.0f ) - CTrackSampler::SampleScalar( *track, info.duration ) ) <= loopTolerance;
        }
        else
        if ( ANIMATIONTRACKCHANNEL_SCALE == entry.channel )
        {
            const CVectorTrack* track = clip.GetVectorTrack( e );
            if ( GUCEF_NULL != track )
                loop = ( CTrackSampler::SampleVector( *track, 0.0f ) - CTrackSampler::SampleVector( *track, info.duration ) ).GetLength() <= loopTolerance;
        }
        // translations are left out: a clip that moves its root still loops when its pose repeats
    }
    description.loop = loop;

    // root motion
    description.rootMotion = "none";
    const CRootMotionTrack& root = clip.GetRootMotion();
    if ( !root.IsEmpty() )
    {
        const SRootMotionSample first = root.Sample( 0.0f );
        const SRootMotionSample last = root.Sample( info.duration );
        const Float32 planar = sqrtf( ( last.x - first.x ) * ( last.x - first.x ) + ( last.z - first.z ) * ( last.z - first.z ) );
        const Float32 vertical = fabsf( last.y - first.y );
        const Float32 yaw = fabsf( last.yaw - first.yaw );
        if ( vertical > loopTolerance )
            description.rootMotion = "full";
        else
        if ( yaw > loopTolerance )
            description.rootMotion = "xz+yaw";
        else
        if ( planar > loopTolerance )
            description.rootMotion = "xz";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

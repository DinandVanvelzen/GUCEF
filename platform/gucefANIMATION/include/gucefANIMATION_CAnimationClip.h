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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#define GUCEF_ANIMATION_CANIMATIONCLIP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#include "gucefANIMATION_CAnimationClipInfo.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPINFO_H ? */

#ifndef GUCEF_ANIMATION_CROTATIONTRACK_H
#include "gucefANIMATION_CRotationTrack.h"
#define GUCEF_ANIMATION_CROTATIONTRACK_H
#endif /* GUCEF_ANIMATION_CROTATIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CVECTORTRACK_H
#include "gucefANIMATION_CVectorTrack.h"
#define GUCEF_ANIMATION_CVECTORTRACK_H
#endif /* GUCEF_ANIMATION_CVECTORTRACK_H ? */

#ifndef GUCEF_ANIMATION_CSCALARTRACK_H
#include "gucefANIMATION_CScalarTrack.h"
#define GUCEF_ANIMATION_CSCALARTRACK_H
#endif /* GUCEF_ANIMATION_CSCALARTRACK_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H
#include "gucefANIMATION_CAnimationEventTrack.h"
#define GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H
#endif /* GUCEF_ANIMATION_CANIMATIONEVENTTRACK_H ? */

#ifndef GUCEF_ANIMATION_CSYNCMARKERTRACK_H
#include "gucefANIMATION_CSyncMarkerTrack.h"
#define GUCEF_ANIMATION_CSYNCMARKERTRACK_H
#endif /* GUCEF_ANIMATION_CSYNCMARKERTRACK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An animation clip: its information, the tracks with their directory, root motion, events and sync markers.
 *
 *  The directory lists the tracks sorted by target name, chain sample and channel; a target has at most one track per
 *  channel. The targets of rotation, translation and scale tracks are bones (skeleton space) or roles of a profile
 *  (role space, where a chain role has one track per chain sample); the targets of scalar tracks are curve names.
 *  Binding a clip to a skeleton resolves the names to indices once; sampling then uses the entry indices only.
 *
 *  A clip is built or loaded, after which it does not change and can be shared between threads through
 *  TAnimationClipPtr. Building allocates; the queries used for sampling are realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClip : public CORE::CIDataNodeSerializable
{
    public:

    class STrackEntry
    {
        public:

        CORE::CString target;           /**< bone, role or curve name */
        UInt32 targetId;                /**< of the target in the module's name table */
        Int32 chainSample;              /**< the sample of a chain role, -1 for none */
        TAnimationTrackChannel channel;
        UInt32 trackIndex;              /**< into the tracks of the kind of the channel */

        STrackEntry( void ) : target(), targetId( 0 ), chainSample( -1 ), channel( ANIMATIONTRACKCHANNEL_ROTATION ), trackIndex( 0 ) {}
    };

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    /** The sampling of a chain role in a role space clip */
    class SChain
    {
        public:

        CORE::CString role;
        TFloat32Vector arcFractions;    /**< per chain sample the fraction of the chain length at which it lies */

        SChain( void ) : role(), arcFractions() {}
    };

    /** A chunk of a binary file that this version does not know, kept so that rewriting the clip does not lose it */
    class SOpaqueChunk
    {
        public:

        UInt32 fourCC;
        UInt32 flags;
        CORE::CDynamicBuffer data;

        SOpaqueChunk( void ) : fourCC( 0 ), flags( 0 ), data() {}
    };

    /** The value of the format member of the DataNode form */
    static const char* const FormatName;

    /** The version of the DataNode form that is written, and the highest that is read */
    static const UInt32 FormatVersion = 1;

    CAnimationClip( void );

    CAnimationClip( const CAnimationClip& src );

    virtual ~CAnimationClip() GUCEF_VIRTUAL_OVERRIDE;

    CAnimationClip& operator=( const CAnimationClip& src );

    void Clear( void );

    CAnimationClipInfo& GetInfo( void );
    const CAnimationClipInfo& GetInfo( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Tracks                                                             */
    /*---------------------------------------------------------------------*/

    /** Adding a track fails for an empty target, a track without keys or a second track for the same target and channel */
    bool AddRotationTrack( const CORE::CString& target, const CRotationTrack& track, Int32 chainSample = -1 );

    bool AddTranslationTrack( const CORE::CString& target, const CVectorTrack& track, Int32 chainSample = -1 );

    bool AddScaleTrack( const CORE::CString& target, const CVectorTrack& track, Int32 chainSample = -1 );

    bool AddScalarTrack( const CORE::CString& curveName, const CScalarTrack& track );

    /** Gives the scalar track of an entry other keys; false for an entry of another channel or a track without keys */
    bool SetScalarTrack( UInt32 entry, const CScalarTrack& track );

    UInt32 GetTrackCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'entry' must be below GetTrackCount() */
    const STrackEntry& GetTrackEntry( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The track of an entry, NULL when the entry is out of range or of another channel */
    const CRotationTrack* GetRotationTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The track of a translation or scale entry, NULL otherwise */
    const CVectorTrack* GetVectorTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CScalarTrack* GetScalarTrack( UInt32 entry ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The entry of the track of a target and channel, -1 when there is none */
    Int32 FindTrack( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample = -1 ) const;

    /*---------------------------------------------------------------------*/
    /*  Root motion, events, markers, chains                                */
    /*---------------------------------------------------------------------*/

    CRootMotionTrack& GetRootMotion( void );
    const CRootMotionTrack& GetRootMotion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    CAnimationEventTrack& GetEvents( void );
    const CAnimationEventTrack& GetEvents( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    CSyncMarkerTrack& GetSyncMarkers( void );
    const CSyncMarkerTrack& GetSyncMarkers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False for an empty or repeated role, no samples or a fraction outside [ 0, 1 ] */
    bool AddChain( const CORE::CString& role, const Float32* arcFractions, UInt32 sampleCount );

    UInt32 GetChainCount( void ) const;

    /** 'index' must be below GetChainCount() */
    const SChain& GetChain( UInt32 index ) const;

    /*---------------------------------------------------------------------*/
    /*  Data that is not modelled                                          */
    /*---------------------------------------------------------------------*/

    /** Data this version does not model, kept on round trips */
    CORE::CDataNode& GetExtras( void );
    const CORE::CDataNode& GetExtras( void ) const;

    bool HasExtras( void ) const;

    void AddOpaqueChunk( UInt32 fourCC, UInt32 flags, const void* data, UInt32 size );

    UInt32 GetOpaqueChunkCount( void ) const;

    /** 'index' must be below GetOpaqueChunkCount() */
    const SOpaqueChunk& GetOpaqueChunk( UInt32 index ) const;

    /**
     *  Whether the parts of the clip fit together: finite duration and frame rate, no key, event or marker after the
     *  duration (with a tolerance of a millisecond), a valid additive reference, chain samples only in role space.
     *
     *  @param reason receives why not, when given
     */
    bool Validate( CORE::CString* reason = GUCEF_NULL ) const;

    /** Writes the JSON form (the members format, version, info, tracks and the optional parts) */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the form Serialize() writes. Invalid data fails and leaves this clip unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< STrackEntry > TTrackEntryVector;
    typedef GUCEF::vector< CRotationTrack > TRotationTrackVector;
    typedef GUCEF::vector< CVectorTrack > TVectorTrackVector;
    typedef GUCEF::vector< CScalarTrack > TScalarTrackVector;
    typedef GUCEF::vector< SChain > TChainVector;
    typedef GUCEF::vector< SOpaqueChunk > TOpaqueChunkVector;

    /** Where a new entry goes in the sorted directory; false when the target already has a track of the channel */
    bool FindInsertPosition( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, size_t& position ) const;

    bool InsertEntry( const CORE::CString& target, TAnimationTrackChannel channel, Int32 chainSample, UInt32 trackIndex );

    bool AddVectorTrack( const CORE::CString& target, TAnimationTrackChannel channel, const CVectorTrack& track, Int32 chainSample );

    bool SerializeTrack( CORE::CDataNode& trackNode, const STrackEntry& entry ) const;
    bool DeserializeTrack( const CORE::CDataNode& trackNode );

    private:

    CAnimationClipInfo m_info;
    TTrackEntryVector m_entries;
    TRotationTrackVector m_rotationTracks;
    TVectorTrackVector m_vectorTracks;
    TScalarTrackVector m_scalarTracks;
    CRootMotionTrack m_rootMotion;
    CAnimationEventTrack m_events;
    CSyncMarkerTrack m_syncMarkers;
    TChainVector m_chains;
    CORE::CDataNode m_extras;
    TOpaqueChunkVector m_opaqueChunks;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable clip */
typedef CORE::CTSharedPtr< const CAnimationClip, MT::CMutex > TAnimationClipPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

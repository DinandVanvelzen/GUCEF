/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <utility>

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#include "animpluginOGRE_ogreline.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION { class CAnimationEventBuffer; class CAnimationClip; }
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns animation events into effects on one registered target of an effect player.
 *
 *  Event convention (authored on clips as CAnimationEventTrack events)
 *    - name "fx.play": plays an effect. String payload "<effectId>" or "<effectId>@<socket>"; the socket, when given,
 *      overrides the sockets of the effect's SOCKET layers. Int payload: a slot, 0 for none. Playing into a slot that
 *      has an effect stops that one first (fading).
 *    - name "fx.stop": stops the effect in the slot of the int payload (fading, or immediately when the float payload
 *      is > 0). Without a slot, "fx.play" effects end by their own duration.
 *    Slots belong to an event source (the source id of the record: a clip of a blend or graph), so two clips using
 *    slot 1 do not collide. Effects of slots stop when their source's clip changes or ends (OnClipEnded) or on Reset().
 *    Records below the minimum weight (a clip fading out) start nothing; "fx.stop" records always apply.
 *
 *  Live play: Consume() the event buffer the player or graph filled for the frame, with the clip time the frame ended
 *  at; each effect starts with the age clipTime - event time, so it matches a seek. Scrubbing: SeekTo() stops the
 *  bridge's effects and replays the clip's "fx.play" and "fx.stop" events before the time in order, with ages and
 *  seeds from the clip and event index, so a scrub shows what continuous play shows (world-space history excepted).
 */
class GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP CAnimationEffectBridge
{
    public:

    static const char* const PlayEventName;     /**< "fx.play" */
    static const char* const StopEventName;     /**< "fx.stop" */

    CAnimationEffectBridge( void );
    ~CAnimationEffectBridge();

    void SetPlayer( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer* player );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer* GetPlayer( void ) const;

    void SetTarget( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId target );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId GetTarget( void ) const;

    /** Records with a lower weight start nothing; default 0.5 */
    void SetMinimumWeight( Float32 weight );

    /** Plays and stops for the "fx.*" records of the buffer; returns the number of effects started */
    UInt32 Consume( const ANIMATION::CAnimationEventBuffer& events, Float32 clipTime );

    /** Stops the effects of the slots of a source (all sources for -1) */
    void OnClipEnded( Int32 source = -1, bool immediate = false );

    /**
     *  Stops every effect the bridge started, then replays the clip's "fx.*" events at or before 'clipTime' in order
     *  (plays with startAge = clipTime - event time, stops of slots), skipping effects that would have finished.
     *  Looping clips are not unrolled: only the events of the current cycle count. Returns the effects started.
     */
    UInt32 SeekTo( const ANIMATION::CAnimationClip& clip, Float32 clipTime, Int32 source = 0 );

    /** Stops every effect the bridge started */
    void Reset( bool immediate = true );

    /** Splits "<effectId>@<socket>"; false for an empty effect id */
    static bool ParsePayload( const CORE::CString& payload, CORE::CString& effectId, CORE::CString& socket );

    /** The seed of the effect of an event: the same for every replay of that event */
    static UInt32 MakeSeed( const CORE::CString& clipName, UInt32 eventIndex );

    private:

    CAnimationEffectBridge( const CAnimationEffectBridge& src );              /**< not implemented */
    CAnimationEffectBridge& operator=( const CAnimationEffectBridge& src );   /**< not implemented */

    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle PlayFromPayload( const CORE::CString& payload, Int32 source, Int32 slot, Float32 startAge, UInt32 seed );
    void StopSlot( Int32 source, Int32 slot, bool immediate );
    void Prune( void );

    typedef std::pair< Int32, Int32 > TSlotKey;                                     /**< source, slot */
    typedef GUCEF::map< TSlotKey, PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle > TSlotMap;
    typedef GUCEF::vector< PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle > THandleVector;

    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer* m_player;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId m_target;
    Float32 m_minimumWeight;
    TSlotMap m_slots;
    THandleVector m_started;                    /**< pruned of ended effects on every Consume() and SeekTo() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

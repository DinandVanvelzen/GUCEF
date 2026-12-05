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

#include "gucefANIMATION_CAnimationTagBuiltInData.h"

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

struct STag
{
    const char* profile;
    const char* path;       /**< below the profile */
    const char* aliases;    /**< separated by ',' */
};

const STag Tags[] =
{
    { "humanoid", "idle", "idling" },
    { "humanoid", "idle/look-around", "lookaround,look" },
    { "humanoid", "gait", "gaits" },
    { "humanoid", "locomotion", "loco" },
    { "humanoid", "locomotion/walk", "walking,walks" },
    { "humanoid", "locomotion/run", "running,runs,jog,jogging" },
    { "humanoid", "locomotion/sprint", "sprinting,dash" },
    { "humanoid", "locomotion/crouch", "crouching,sneak,sneaking" },
    { "humanoid", "locomotion/crawl", "crawling,prone" },
    { "humanoid", "locomotion/strafe", "strafing" },
    { "humanoid", "locomotion/turn", "turning,pivot" },
    { "humanoid", "locomotion/start", "" },
    { "humanoid", "locomotion/stop", "stopping" },
    { "humanoid", "locomotion/climb", "climbing,ladder" },
    { "humanoid", "locomotion/swim", "swimming" },
    { "humanoid", "locomotion/jump", "jumping,leap" },
    { "humanoid", "locomotion/fall", "falling" },
    { "humanoid", "locomotion/land", "landing" },
    { "humanoid", "locomotion/vault", "vaulting,mantle" },
    { "humanoid", "combat", "fight,fighting" },
    { "humanoid", "combat/attack", "attacking,swing,slash,stab" },
    { "humanoid", "combat/punch", "punching,jab,hook" },
    { "humanoid", "combat/kick", "kicking" },
    { "humanoid", "combat/block", "blocking,guard" },
    { "humanoid", "combat/parry", "parrying" },
    { "humanoid", "combat/dodge", "dodging,evade,sidestep" },
    { "humanoid", "combat/dodge-roll", "roll,rolling" },
    { "humanoid", "combat/aim", "aiming" },
    { "humanoid", "combat/shoot", "shooting,fire,firing" },
    { "humanoid", "combat/reload", "reloading" },
    { "humanoid", "combat/throw", "throwing" },
    { "humanoid", "combat/cast", "casting,spell" },
    { "humanoid", "combat/draw-weapon", "draw,unsheathe,equip" },
    { "humanoid", "combat/hit-reaction", "hit,damage,hurt,flinch,get-hit" },
    { "humanoid", "combat/death", "die,dies,dying,dead" },
    { "humanoid", "emote", "emotes,gesture" },
    { "humanoid", "emote/wave", "waving" },
    { "humanoid", "emote/cheer", "cheering,victory" },
    { "humanoid", "emote/dance", "dancing" },
    { "humanoid", "emote/clap", "clapping,applause" },
    { "humanoid", "emote/bow", "bowing" },
    { "humanoid", "emote/laugh", "laughing" },
    { "humanoid", "emote/point", "pointing" },
    { "humanoid", "emote/salute", "saluting" },
    { "humanoid", "interaction", "interact" },
    { "humanoid", "interaction/pick-up", "pickup,loot" },
    { "humanoid", "interaction/push", "pushing" },
    { "humanoid", "interaction/pull", "pulling" },
    { "humanoid", "interaction/open", "opening" },
    { "humanoid", "interaction/use", "using" },
    { "humanoid", "interaction/carry", "carrying" },
    { "humanoid", "interaction/sit", "sitting,sit-down" },
    { "humanoid", "interaction/stand-up", "get-up" },
    { "quadruped", "idle", "idling" },
    { "quadruped", "idle/sniff", "sniffing" },
    { "quadruped", "idle/graze", "grazing,eat,eating" },
    { "quadruped", "idle/sleep", "sleeping" },
    { "quadruped", "gait", "gaits,locomotion" },
    { "quadruped", "gait/walk", "walking,walks" },
    { "quadruped", "gait/trot", "trotting" },
    { "quadruped", "gait/pace", "pacing" },
    { "quadruped", "gait/canter", "cantering" },
    { "quadruped", "gait/gallop", "galloping,run,running" },
    { "quadruped", "movement", "" },
    { "quadruped", "movement/turn", "turning" },
    { "quadruped", "movement/jump", "jumping,leap" },
    { "quadruped", "movement/swim", "swimming" },
    { "quadruped", "movement/crawl", "crawling,stalk" },
    { "quadruped", "combat", "fight,fighting" },
    { "quadruped", "combat/attack", "attacking" },
    { "quadruped", "combat/bite", "biting" },
    { "quadruped", "combat/claw", "clawing,swipe" },
    { "quadruped", "combat/charge", "charging" },
    { "quadruped", "combat/hit-reaction", "hit,damage,hurt,flinch,get-hit" },
    { "quadruped", "combat/death", "die,dies,dying,dead" },
    { "quadruped", "emote", "emotes" },
    { "quadruped", "emote/sit", "sitting" },
    { "quadruped", "emote/lie-down", "lie,lying" },
    { "quadruped", "emote/howl", "howling" },
    { "quadruped", "emote/bark", "barking" },
    { "quadruped", "emote/shake", "shaking" },
    { "bird", "idle", "idling" },
    { "bird", "idle/perch", "perching" },
    { "bird", "idle/preen", "preening" },
    { "bird", "flight", "fly,flying" },
    { "bird", "flight/flap", "flapping" },
    { "bird", "flight/glide", "gliding" },
    { "bird", "flight/soar", "soaring" },
    { "bird", "flight/take-off", "takeoff" },
    { "bird", "flight/land", "landing" },
    { "bird", "flight/dive", "diving" },
    { "bird", "flight/hover", "hovering" },
    { "bird", "gait", "gaits,locomotion" },
    { "bird", "gait/walk", "walking,walks" },
    { "bird", "gait/hop", "hopping" },
    { "bird", "gait/run", "running,runs" },
    { "bird", "combat", "fight,fighting" },
    { "bird", "combat/attack", "attacking" },
    { "bird", "combat/peck", "pecking" },
    { "bird", "combat/hit-reaction", "hit,damage,hurt,flinch,get-hit" },
    { "bird", "combat/death", "die,dies,dying,dead" },
    { "bird", "emote", "emotes" },
    { "bird", "emote/sing", "singing" },
    { "bird", "emote/call", "calling,screech" },
    { "serpent", "idle", "idling" },
    { "serpent", "idle/coil", "coiled,coiling" },
    { "serpent", "idle/rattle", "rattling" },
    { "serpent", "locomotion", "gait,gaits" },
    { "serpent", "locomotion/slither", "slithering,crawl" },
    { "serpent", "locomotion/sidewind", "sidewinding" },
    { "serpent", "locomotion/swim", "swimming" },
    { "serpent", "locomotion/climb", "climbing" },
    { "serpent", "locomotion/turn", "turning" },
    { "serpent", "combat", "fight,fighting" },
    { "serpent", "combat/strike", "striking,attack" },
    { "serpent", "combat/bite", "biting" },
    { "serpent", "combat/constrict", "constricting" },
    { "serpent", "combat/hit-reaction", "hit,damage,hurt,flinch,get-hit" },
    { "serpent", "combat/death", "die,dies,dying,dead" },
};

const size_t TagCount = sizeof( Tags ) / sizeof( Tags[ 0 ] );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAnimationTagBuiltInData::ObtainProfileIds( CORE::CString::StringVector& profileIds )
{GUCEF_TRACE;

    profileIds.clear();
    for ( size_t i=0; i<TagCount; ++i )
        if ( profileIds.empty() || profileIds.back() != CORE::CString( Tags[ i ].profile ) )
            profileIds.push_back( Tags[ i ].profile );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagBuiltInData::CreateVocabulary( const CORE::CString& profileId, CAnimationTagVocabulary& vocabulary )
{GUCEF_TRACE;

    vocabulary.SetProfileId( profileId );
    for ( size_t i=0; i<TagCount; ++i )
        if ( vocabulary.GetProfileId() == CORE::CString( Tags[ i ].profile ) )
            vocabulary.AddTag( Tags[ i ].path, CORE::CString( Tags[ i ].aliases ).ParseElements( ',', false ) );
    return vocabulary.GetTagCount() > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

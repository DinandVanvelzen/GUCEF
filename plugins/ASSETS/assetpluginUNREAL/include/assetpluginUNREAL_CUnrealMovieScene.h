/*
 *  assetpluginUNREAL: A movie scene as the source states it: bindings, tracks, sections and channels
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The movie scene of a LevelSequence export: the object bindings (spawnables with their template, possessables that point at objects
 *  of a level) with their tracks and the sections of the tracks, the tick resolution and display rate, the playback range and the
 *  camera cuts. The channels of a section are keyed by name ("Translation.0", "Rotation.1", "Scale.2", or the property name of a
 *  float track); times are in ticks of the tick resolution.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMovieScene
{
    public:

    enum EBindingKind
    {
        BINDING_SPAWNABLE = 0,
        BINDING_POSSESSABLE
    };

    class SSection
    {
        public:

        Int64 rangeStart;                   /**< ticks */
        Int64 rangeEnd;
        bool rangeStartOpen;                /**< the range has no start */
        bool rangeEndOpen;                  /**< the range has no end */
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel > channels;
        CORE::CString cameraBindingGuid;    /**< the object binding a camera cut section cuts to */
        CORE::CString assetPath;            /**< the asset a section plays (an animation or a sound) or the sequence a shot plays, empty when none */

        // bool channel (spawn, visibility, other bool tracks): the key ticks and values; the default holds when the channel has no keys
        GUCEF::vector< Int64 > boolTimes;
        GUCEF::vector< UInt8 > boolValues;
        bool boolDefault;
        bool hasBoolDefault;
        bool boolExternallyInverted;        /**< bIsExternallyInverted: the property receives the inverse of the channel value (the channel of a bHidden track holds the visibility) */

        // event sections: the keys (a repeater has none, it fires on every frame of its range)
        class SEventKey
        {
            public:

            Int64 tick;
            CORE::CString name;
            SEventKey( void ) : tick( 0 ), name() {}
        };
        GUCEF::vector< SEventKey > eventKeys;
        bool eventRepeater;
        CORE::CString eventName;            /**< the function of a repeater */

        // sections that play something: audio, skeletal animation, sub-sequences and shots
        Int64 startOffset;                  /**< ticks into the played asset at the start of the section */
        Float64 playRate;                   /**< the rate of a skeletal animation, the time scale of a shot */
        bool reverse;
        bool hasFadeColour;
        Float64 fadeColour[ 4 ];
        bool fadeAudio;

        SSection( void );
    };

    typedef GUCEF::vector< SSection > TSectionVector;

    class STrack
    {
        public:

        CORE::CString className;            /**< for example MovieScene3DTransformTrack */
        bool fireEventsForwards;            /**< event tracks: whether the events fire when the time runs forwards */
        bool fireEventsBackwards;
        CORE::CString propertyName;         /**< the property a property track drives, for example CurrentFocalLength */
        TSectionVector sections;

        STrack( void );
    };

    typedef GUCEF::vector< STrack > TTrackVector;

    class SBinding
    {
        public:

        CORE::CString guid;
        CORE::CString name;
        EBindingKind kind;
        Int32 templateExport;               /**< the object template of a spawnable, -1 when none */
        CORE::CString possessedPath;        /**< the path of the object a possessable is bound to, empty when unknown */
        CORE::CString parentGuid;           /**< a possessable that is a component of another binding: the guid of that binding, else empty */
        GUCEF::vector< CORE::CString > references;  /**< every object the possessable is bound to: object paths (the first one is possessedPath) */
        TTrackVector tracks;

        SBinding( void );
    };

    typedef GUCEF::vector< SBinding > TBindingVector;

    class SCameraCut
    {
        public:

        Int64 tick;                         /**< where the cut starts, in ticks */
        CORE::CString bindingGuid;

        SCameraCut( void );
    };

    typedef GUCEF::vector< SCameraCut > TCameraCutVector;

    CORE::CString name;
    TBindingVector bindings;
    TCameraCutVector cameraCuts;
    Int32 tickNumerator;                    /**< ticks per second: numerator / denominator */
    Int32 tickDenominator;
    Int32 displayNumerator;                 /**< frames per second shown in the editor */
    Int32 displayDenominator;
    Int64 playbackStart;                    /**< ticks */
    Int64 playbackEnd;
    UInt32 masterTrackCount;                /**< tracks that belong to no binding, counted and reported */
    TTrackVector masterTracks;              /**< the tracks that belong to no binding except the camera cut track (shots, fades, events, audio ...) */

    CUnrealMovieScene( void );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H ? */

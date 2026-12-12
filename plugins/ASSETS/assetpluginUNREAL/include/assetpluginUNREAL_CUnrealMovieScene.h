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

    struct SSection
    {
        Int64 rangeStart;                   /**< ticks */
        Int64 rangeEnd;
        bool rangeStartOpen;                /**< the range has no start */
        bool rangeEndOpen;                  /**< the range has no end */
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel > channels;
        CORE::CString cameraBindingGuid;    /**< the object binding a camera cut section cuts to */
        CORE::CString assetPath;            /**< the asset a section plays (an animation or a sound), empty when none */

        SSection( void );
    };

    typedef GUCEF::vector< SSection > TSectionVector;

    struct STrack
    {
        CORE::CString className;            /**< for example MovieScene3DTransformTrack */
        CORE::CString propertyName;         /**< the property a property track drives, for example CurrentFocalLength */
        TSectionVector sections;

        STrack( void );
    };

    typedef GUCEF::vector< STrack > TTrackVector;

    struct SBinding
    {
        CORE::CString guid;
        CORE::CString name;
        EBindingKind kind;
        Int32 templateExport;               /**< the object template of a spawnable, -1 when none */
        CORE::CString possessedPath;        /**< the path of the object a possessable is bound to, empty when unknown */
        TTrackVector tracks;

        SBinding( void );
    };

    typedef GUCEF::vector< SBinding > TBindingVector;

    struct SCameraCut
    {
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

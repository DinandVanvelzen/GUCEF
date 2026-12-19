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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#include "assetpluginUNREAL_CUnrealMovieScene.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMovieScene::SSection::SSection( void )
    : rangeStart( 0 )
    , rangeEnd( 0 )
    , rangeStartOpen( true )
    , rangeEndOpen( true )
    , channels()
    , cameraBindingGuid()
    , assetPath()
    , boolTimes()
    , boolValues()
    , boolDefault( false )
    , hasBoolDefault( false )
    , boolExternallyInverted( false )
    , eventKeys()
    , eventRepeater( false )
    , eventName()
    , startOffset( 0 )
    , playRate( 1.0 )
    , reverse( false )
    , hasFadeColour( false )
    , fadeAudio( false )
{GUCEF_TRACE;

    fadeColour[ 0 ] = fadeColour[ 1 ] = fadeColour[ 2 ] = 0.0;
    fadeColour[ 3 ] = 1.0;

}

/*-------------------------------------------------------------------------*/

CUnrealMovieScene::STrack::STrack( void )
    : className()
    , fireEventsForwards( true )
    , fireEventsBackwards( false )
    , propertyName()
    , sections()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealMovieScene::SBinding::SBinding( void )
    : guid()
    , name()
    , kind( BINDING_POSSESSABLE )
    , templateExport( -1 )
    , possessedPath()
    , parentGuid()
    , references()
    , tracks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealMovieScene::SCameraCut::SCameraCut( void )
    : tick( 0 )
    , bindingGuid()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealMovieScene::CUnrealMovieScene( void )
    : name()
    , bindings()
    , cameraCuts()
    , tickNumerator( 24000 )
    , tickDenominator( 1 )
    , displayNumerator( 30 )
    , displayDenominator( 1 )
    , playbackStart( 0 )
    , playbackEnd( 0 )
    , masterTrackCount( 0 )
    , masterTracks()
{GUCEF_TRACE;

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

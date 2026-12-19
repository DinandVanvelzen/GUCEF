/*
 *  AssetConverterLib: an event of an animation clip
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

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H
#define ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An event of an animation: a named time (seconds from the start of the clip) with an integer, a float and a string
 *  payload (a footstep with the foot as integer, a sound with the name of the cue). A duration above zero marks a notify
 *  state: the exporters write it as the events "<name>.begin" at 'time' and "<name>.end" at 'time' + 'duration'.
 *  CAssetAnimation carries them in 'events'; the exporters copy them into ANIMATION::CAnimationClip.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetAnimationEvent
{
    public:

    typedef GUCEF::vector< CAssetAnimationEvent > TEventVector;

    Float32 time;               /**< seconds from the start of the clip */
    CORE::CString name;
    Int32 intValue;
    Float32 floatValue;
    CORE::CString stringValue;
    Float32 duration;           /**< seconds, zero for an event at one moment */

    CAssetAnimationEvent( void );

    CAssetAnimationEvent( Float32 eventTime, const CORE::CString& eventName );

    /** Whether the event is a state with a begin and an end */
    bool IsState( void ) const;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H ? */

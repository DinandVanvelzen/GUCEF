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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H
#include "AssetConverterLib_CAssetAnimationEvent.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetAnimationEvent::CAssetAnimationEvent( void )
    : time( 0.0f )
    , name()
    , intValue( 0 )
    , floatValue( 0.0f )
    , stringValue()
    , duration( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAnimationEvent::CAssetAnimationEvent( Float32 eventTime, const CORE::CString& eventName )
    : time( eventTime )
    , name( eventName )
    , intValue( 0 )
    , floatValue( 0.0f )
    , stringValue()
    , duration( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationEvent::IsState( void ) const
{GUCEF_TRACE;

    return duration > 0.0f;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

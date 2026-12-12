/*
 *  AssetConverterLib: A camera of a scene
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

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

CAssetCamera::CAssetCamera( void )
    : name()
    , projection( PROJECTION_PERSPECTIVE )
    , horizontalFov( 1.57079633f )
    , aspectRatio( 1.777778f )
    , constrainAspectRatio( false )
    , nearClip( 0.1f )
    , farClip( 0.0f )
    , orthoWidth( 1.0f )
    , focalLength( 0.0f )
    , sensorWidth( 0.0f )
    , sensorHeight( 0.0f )
    , aperture( 0.0f )
    , focusDistance( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CAssetCamera::GetVerticalFov( Float32 viewportAspect ) const
{GUCEF_TRACE;

    if ( viewportAspect <= 0.0f )
        return horizontalFov;
    return (Float32) ( 2.0 * atan( tan( (Float64) horizontalFov * 0.5 ) / (Float64) viewportAspect ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetCamera::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    nearClip *= scale;
    farClip *= scale;
    orthoWidth *= scale;
    focusDistance *= scale;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCamera::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    (void) node;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CAssetCamera::Serialize: not implemented yet (WS22g)" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCamera::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    (void) node;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CAssetCamera::Deserialize: not implemented yet (WS22g)" );
    return false;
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

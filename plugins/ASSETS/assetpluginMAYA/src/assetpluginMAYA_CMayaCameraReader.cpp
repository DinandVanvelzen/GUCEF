/*
 *  assetpluginMAYA: CMayaCameraReader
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

#include "assetpluginMAYA_CMayaCameraReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaCameraReader::CMayaCameraReader( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaCameraReader::~CMayaCameraReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaCameraReader::Read( const CMayaNode& node, ASSETCONVERTER::CAssetCamera& camera ) const
{GUCEF_TRACE;

    // the defaults of the camera node of Maya: 35 mm lens, film of 1.417 by 0.945 inches
    const Float64 focalLength = node.GetNumber( "fl", 35.0 );
    const Float64 filmWidth = node.GetNumber( "hfa", 1.417 ) * 25.4;
    const Float64 filmHeight = node.GetNumber( "vfa", 0.945 ) * 25.4;
    camera.name = node.GetName();
    camera.nearClip = (Float32) node.GetNumber( "ncp", 0.1 );
    camera.farClip = (Float32) node.GetNumber( "fcp", 10000.0 );
    camera.focalLength = (Float32) focalLength;
    camera.sensorWidth = (Float32) filmWidth;
    camera.sensorHeight = (Float32) filmHeight;
    camera.aperture = (Float32) node.GetNumber( "fs", 5.6 );
    camera.focusDistance = (Float32) node.GetNumber( "fd", 5.0 );
    if ( filmHeight > 0.0 )
        camera.aspectRatio = (Float32) ( filmWidth / filmHeight );
    camera.constrainAspectRatio = false;
    if ( node.GetBool( "o", false ) )
    {
        camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC;
        camera.orthoWidth = (Float32) node.GetNumber( "ow", 30.0 );
        camera.focalLength = 0.0f;
        return camera.orthoWidth > 0.0f;
    }
    if ( focalLength <= 0.0 || filmWidth <= 0.0 )
        return false;
    camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;
    camera.horizontalFov = (Float32) ( 2.0 * atan( filmWidth / ( 2.0 * focalLength ) ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

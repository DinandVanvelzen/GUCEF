/*
 *  assetpluginUNREAL: The parameters of a SplineMeshComponent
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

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

CUnrealSplineMeshParams::CUnrealSplineMeshParams( void )
    : startRoll( 0.0 )
    , endRoll( 0.0 )
    , forwardAxis( AXIS_X )
    , smoothInterpRollScale( false )
    , splineBoundaryMin( 0.0 )
    , splineBoundaryMax( 0.0 )
{GUCEF_TRACE;

    startPos[ 0 ] = startPos[ 1 ] = startPos[ 2 ] = 0.0;
    startTangent[ 0 ] = 100.0; startTangent[ 1 ] = 0.0; startTangent[ 2 ] = 0.0;
    startScale[ 0 ] = startScale[ 1 ] = 1.0;
    startOffset[ 0 ] = startOffset[ 1 ] = 0.0;
    endPos[ 0 ] = 100.0; endPos[ 1 ] = 0.0; endPos[ 2 ] = 0.0;
    endTangent[ 0 ] = 100.0; endTangent[ 1 ] = 0.0; endTangent[ 2 ] = 0.0;
    endScale[ 0 ] = endScale[ 1 ] = 1.0;
    endOffset[ 0 ] = endOffset[ 1 ] = 0.0;
    splineUpDir[ 0 ] = 0.0; splineUpDir[ 1 ] = 0.0; splineUpDir[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshParams::Read( const CUnrealObjectProperties& properties, UInt32 ue4Version )
{GUCEF_TRACE;

    (void) properties;
    (void) ue4Version;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealSplineMeshParams::GetKey( void ) const
{GUCEF_TRACE;

    return CORE::CString::Empty;
}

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

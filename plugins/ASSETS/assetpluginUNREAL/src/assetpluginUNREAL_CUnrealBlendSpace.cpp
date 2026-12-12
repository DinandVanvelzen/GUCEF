/*
 *  assetpluginUNREAL: A blend space asset of Unreal as the reader gives it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H
#include "assetpluginUNREAL_CUnrealBlendSpace.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

CUnrealBlendSpace::SAxis::SAxis( void )
    : name()
    , minimum( 0.0 )
    , maximum( 100.0 )
    , gridDivisions( 4 )
    , snapToGrid( false )
    , wrap( false )
    , smoothingType()
    , smoothingTime( 0.0 )
    , dampingRatio( 1.0 )
    , maxSpeed( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBlendSpace::SSample::SSample( void )
    : animationPath()
    , rateScale( 1.0 )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0;
}

/*-------------------------------------------------------------------------*/

CUnrealBlendSpace::SGridElement::SGridElement( void )
{GUCEF_TRACE;

    samples[ 0 ] = samples[ 1 ] = samples[ 2 ] = -1;
    weights[ 0 ] = weights[ 1 ] = weights[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealBlendSpace::CUnrealBlendSpace( void )
    : name()
    , skeletonPath()
    , twoDimensions( false )
    , additive( false )
    , loop( true )
    , samples()
    , grid()
    , useGrid( false )
    , triangles()
    , segments()
    , weightSpeed( 0.0 )
    , weightEaseInOut( true )
    , notes()
{GUCEF_TRACE;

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

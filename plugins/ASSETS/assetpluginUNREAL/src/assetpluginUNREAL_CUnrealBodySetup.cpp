/*
 *  assetpluginUNREAL: The simple collision of a body setup as the source states it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#include "assetpluginUNREAL_CUnrealBodySetup.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H ? */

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

CUnrealBodySetup::SShape::SShape( void )
    : kind( SHAPE_SPHERE )
    , radius( 0.0 )
    , radius1( 0.0 )
    , length( 0.0 )
    , vertices()
    , indices()
    , name()
    , collisionEnabled( -1 )
{GUCEF_TRACE;

    center[ 0 ] = 0.0; center[ 1 ] = 0.0; center[ 2 ] = 0.0;
    quat[ 0 ] = 0.0; quat[ 1 ] = 0.0; quat[ 2 ] = 0.0; quat[ 3 ] = 1.0;
    halfExtents[ 0 ] = 0.0; halfExtents[ 1 ] = 0.0; halfExtents[ 2 ] = 0.0;
    convexTranslation[ 0 ] = 0.0; convexTranslation[ 1 ] = 0.0; convexTranslation[ 2 ] = 0.0;
    convexQuat[ 0 ] = 0.0; convexQuat[ 1 ] = 0.0; convexQuat[ 2 ] = 0.0; convexQuat[ 3 ] = 1.0;
    convexScale[ 0 ] = 1.0; convexScale[ 1 ] = 1.0; convexScale[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

CUnrealBodySetup::CUnrealBodySetup( void )
    : shapes()
    , boneName()
    , collisionTraceFlag( 0 )
    , physicsType( 0 )
    , collisionProfile()
    , physMaterial()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealBodySetup::Clear( void )
{GUCEF_TRACE;

    *this = CUnrealBodySetup();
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

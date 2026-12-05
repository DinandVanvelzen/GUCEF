/*
 *  AssetWorkbenchLib: what a task of a photo is asked to do, and what came of it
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


#include "AssetWorkbenchLib_CPhotoboothTaskData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothTaskData::CPhotoboothTaskData( void )
    : CORE::CICloneable()
    , kind( KIND_TILE )
    , shot()
    , control()
    , writeLock( GUCEF_NULL )
    , tileIndex( 0 )
    , overBlack()
    , overWhite()
    , succeeded( false )
    , problem()
    , glowPixels( 0 )
    , processMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothTaskData::CPhotoboothTaskData( const CPhotoboothTaskData& src )
    : CORE::CICloneable()
    , kind( src.kind )
    , shot( src.shot )
    , control( src.control )
    , writeLock( src.writeLock )
    , tileIndex( src.tileIndex )
    , overBlack( src.overBlack )
    , overWhite( src.overWhite )
    , succeeded( src.succeeded )
    , problem( src.problem )
    , glowPixels( src.glowPixels )
    , processMs( src.processMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothTaskData::~CPhotoboothTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothTaskData&
CPhotoboothTaskData::operator=( const CPhotoboothTaskData& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        kind = src.kind;
        shot = src.shot;
        control = src.control;
        writeLock = src.writeLock;
        tileIndex = src.tileIndex;
        overBlack = src.overBlack;
        overWhite = src.overWhite;
        succeeded = src.succeeded;
        problem = src.problem;
        glowPixels = src.glowPixels;
        processMs = src.processMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPhotoboothTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPhotoboothTaskData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CAnimationUpdateTaskData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationUpdateTaskData::CAnimationUpdateTaskData( void )
    : CORE::CICloneable()
    , batch( GUCEF_NULL )
    , dt( 0.0f )
    , ran( false )
    , success( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateTaskData::CAnimationUpdateTaskData( CAnimationUpdateBatch* updateBatch, Float32 deltaTime )
    : CORE::CICloneable()
    , batch( updateBatch )
    , dt( deltaTime )
    , ran( false )
    , success( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateTaskData::CAnimationUpdateTaskData( const CAnimationUpdateTaskData& src )
    : CORE::CICloneable( src )
    , batch( src.batch )
    , dt( src.dt )
    , ran( src.ran )
    , success( src.success )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateTaskData::~CAnimationUpdateTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateTaskData&
CAnimationUpdateTaskData::operator=( const CAnimationUpdateTaskData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        batch = src.batch;
        dt = src.dt;
        ran = src.ran;
        success = src.success;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationUpdateTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationUpdateTaskData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "gucefANIMATION_CAnimationLoadTaskData.h"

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

CAnimationLoadTaskData::CAnimationLoadTaskData( void )
    : CORE::CICloneable()
    , vfsPath()
    , kind( ANIMATIONDEFINITIONKIND_CLIP )
    , success( false )
    , reason()
    , skeleton()
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationLoadTaskData::CAnimationLoadTaskData( const CORE::CString& path, TAnimationDefinitionKind definitionKind )
    : CORE::CICloneable()
    , vfsPath( path )
    , kind( definitionKind )
    , success( false )
    , reason()
    , skeleton()
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationLoadTaskData::CAnimationLoadTaskData( const CAnimationLoadTaskData& src )
    : CORE::CICloneable( src )
    , vfsPath( src.vfsPath )
    , kind( src.kind )
    , success( src.success )
    , reason( src.reason )
    , skeleton( src.skeleton )
    , clip( src.clip )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationLoadTaskData::~CAnimationLoadTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationLoadTaskData&
CAnimationLoadTaskData::operator=( const CAnimationLoadTaskData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        vfsPath = src.vfsPath;
        kind = src.kind;
        success = src.success;
        reason = src.reason;
        skeleton = src.skeleton;
        clip = src.clip;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationLoadTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationLoadTaskData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

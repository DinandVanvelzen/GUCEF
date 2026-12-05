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

#include <math.h>

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#include "gucefANIMATION_CAnimGraphJsonCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAnimGraphJsonCodec::TypeName = "animgraph-json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimGraphJsonCodec::CAnimGraphJsonCodec( void )
    : CIAnimationCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimGraphJsonCodec::~CAnimGraphJsonCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimGraphJsonCodec::GetType( void ) const
{GUCEF_TRACE;

    return CORE::CString( TypeName );
}

/*-------------------------------------------------------------------------*/

bool
CAnimGraphJsonCodec::CanHandle( TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    return ANIMATIONDEFINITIONKIND_GRAPH == kind;
}

/*-------------------------------------------------------------------------*/

bool
CAnimGraphJsonCodec::CanRead( const void* header, UInt32 headerSize ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec::IsDocumentOfFormat( header, headerSize, CAnimationGraphDefinition::FormatName );
}

/*-------------------------------------------------------------------------*/

bool
CAnimGraphJsonCodec::ReadGraph( CORE::CIOAccess& in, CAnimationGraphDefinition& graph ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().ReadGraph( in, graph );
}

/*-------------------------------------------------------------------------*/

bool
CAnimGraphJsonCodec::WriteGraph( const CAnimationGraphDefinition& graph, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().WriteGraph( graph, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

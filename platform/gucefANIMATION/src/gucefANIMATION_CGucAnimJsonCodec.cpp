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

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#include "gucefANIMATION_CGucAnimJsonCodec.h"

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

const char* const CGucAnimJsonCodec::TypeName = "gucanim-json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGucAnimJsonCodec::CGucAnimJsonCodec( void )
    : CIAnimationCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucAnimJsonCodec::~CGucAnimJsonCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGucAnimJsonCodec::GetType( void ) const
{GUCEF_TRACE;

    return CORE::CString( TypeName );
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimJsonCodec::CanHandle( TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    return ANIMATIONDEFINITIONKIND_CLIP == kind;
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimJsonCodec::CanRead( const void* header, UInt32 headerSize ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec::IsDocumentOfFormat( header, headerSize, CAnimationClip::FormatName );
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimJsonCodec::ReadClip( CORE::CIOAccess& in, CAnimationClip& definition ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().ReadClip( in, definition );
}

/*-------------------------------------------------------------------------*/

bool
CGucAnimJsonCodec::WriteClip( const CAnimationClip& definition, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().WriteClip( definition, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

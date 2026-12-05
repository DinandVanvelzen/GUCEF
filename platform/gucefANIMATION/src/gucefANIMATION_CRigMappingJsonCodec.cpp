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

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#include "gucefANIMATION_CRigMappingJsonCodec.h"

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

const char* const CRigMappingJsonCodec::TypeName = "rigmap-json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigMappingJsonCodec::CRigMappingJsonCodec( void )
    : CIAnimationCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigMappingJsonCodec::~CRigMappingJsonCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigMappingJsonCodec::GetType( void ) const
{GUCEF_TRACE;

    return CORE::CString( TypeName );
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingJsonCodec::CanHandle( TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    return ANIMATIONDEFINITIONKIND_RIGMAPPING == kind;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingJsonCodec::CanRead( const void* header, UInt32 headerSize ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec::IsDocumentOfFormat( header, headerSize, CRigMapping::FormatName );
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingJsonCodec::ReadRigMapping( CORE::CIOAccess& in, CRigMapping& mapping ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().ReadRigMapping( in, mapping );
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingJsonCodec::WriteRigMapping( const CRigMapping& mapping, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return CAnimationJsonCodec().WriteRigMapping( mapping, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

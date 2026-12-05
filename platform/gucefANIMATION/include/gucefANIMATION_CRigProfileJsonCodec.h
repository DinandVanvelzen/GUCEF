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

#ifndef GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H
#define GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#include "gucefANIMATION_CIAnimationCodec.h"
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H
#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The codec "rigprofile-json": rig profiles as JSON (.rigprofile.json), see CAnimationJsonCodec */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProfileJsonCodec : public CIAnimationCodec
{
    public:

    static const char* const TypeName;

    CRigProfileJsonCodec( void );

    virtual ~CRigProfileJsonCodec() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanHandle( TAnimationDefinitionKind kind ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanRead( const void* header, UInt32 headerSize ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadRigProfile( CORE::CIOAccess& in, CRigProfile& profile ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool WriteRigProfile( const CRigProfile& profile, CORE::CIOAccess& out ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H ? */

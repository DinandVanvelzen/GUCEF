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

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CAnimationClip;
class CRigMapping;
class CRigProfile;
class CSkeletonDefinition;
class CAnimationGraphDefinition;

/*-------------------------------------------------------------------------*/

/**
 *  Reads and writes one file form of animation definitions. A codec handles one or more kinds of definitions; the
 *  functions of the kinds it does not handle return false. Codecs are registered with the CAnimationCodecRegistry
 *  through a factory, plugins add their own. A codec keeps no state between calls.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIAnimationCodec
{
    public:

    CIAnimationCodec( void );

    virtual ~CIAnimationCodec();

    /** The type name the codec is registered under */
    virtual CORE::CString GetType( void ) const = 0;

    virtual bool CanHandle( TAnimationDefinitionKind kind ) const = 0;

    /**
     *  Whether the data starts like a file of this codec. 'header' holds the first bytes of the data, possibly the
     *  whole of it. False when the codec cannot tell.
     */
    virtual bool CanRead( const void* header, UInt32 headerSize ) const = 0;

    /** Reads from the current position of 'in'. False, leaving 'skeleton' unchanged, for data that is not valid */
    virtual bool ReadSkeleton( CORE::CIOAccess& in, CSkeletonDefinition& skeleton ) const;

    virtual bool WriteSkeleton( const CSkeletonDefinition& skeleton, CORE::CIOAccess& out ) const;

    /** Reads from the current position of 'in'. False, leaving 'clip' unchanged, for data that is not valid */
    virtual bool ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const;

    virtual bool WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const;

    /** Reads from the current position of 'in'. False, leaving 'profile' unchanged, for data that is not valid */
    virtual bool ReadRigProfile( CORE::CIOAccess& in, CRigProfile& profile ) const;

    virtual bool WriteRigProfile( const CRigProfile& profile, CORE::CIOAccess& out ) const;

    /** Reads from the current position of 'in'. False, leaving 'mapping' unchanged, for data that is not valid */
    virtual bool ReadRigMapping( CORE::CIOAccess& in, CRigMapping& mapping ) const;

    virtual bool WriteRigMapping( const CRigMapping& mapping, CORE::CIOAccess& out ) const;

    /** Reads from the current position of 'in'. False, leaving 'graph' unchanged, for data that is not valid */
    virtual bool ReadGraph( CORE::CIOAccess& in, CAnimationGraphDefinition& graph ) const;

    virtual bool WriteGraph( const CAnimationGraphDefinition& graph, CORE::CIOAccess& out ) const;

    private:

    CIAnimationCodec( const CIAnimationCodec& src );              /**< not implemented */
    CIAnimationCodec& operator=( const CIAnimationCodec& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

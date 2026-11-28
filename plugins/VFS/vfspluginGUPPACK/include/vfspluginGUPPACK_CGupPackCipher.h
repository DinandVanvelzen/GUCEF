/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The AEAD of the pack, made once for a key and used for every block and section that is sealed or opened with it:
 *  making the codec instance costs allocations and a copy of the key, which a read of one block should not pay.
 *  It also owns the buffer that the associated data of a block is built in, so that building it does not allocate either.
 *  One thread uses an object at a time; use one object per thread (see CGupPackObjectPool).
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackCipher
{
    public:

    CGupPackCipher( void );
    ~CGupPackCipher();

    /** makes the codec instance for the key, false if there is no codec for the cipher */
    bool Init( const UInt8* encKey32 );

    bool IsReady( void ) const;

    /** opens nonce, ciphertext and tag into the output, which is put back and wiped on a failure */
    bool Open( const void* aad, UInt32 aadSize, const void* sealed, UInt32 sealedSize, CORE::CDynamicBuffer& output );

    /** seals the bytes with the nonce that MakeSivNonce makes from the key and the bytes: the output is nonce, ciphertext and tag */
    bool Seal( const UInt8* sivKey32, const void* aad, UInt32 aadSize, const void* plain, UInt32 plainSize, CORE::CDynamicBuffer& output );

    /** a buffer for the associated data, kept between calls */
    CORE::CDynamicBuffer& GetAadScratch( void );

    private:

    CGupPackCipher( const CGupPackCipher& src );
    CGupPackCipher& operator=( const CGupPackCipher& src );

    CORE::CICodecInstancePtr m_instance;
    CORE::CDynamicBuffer m_aad;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H ? */

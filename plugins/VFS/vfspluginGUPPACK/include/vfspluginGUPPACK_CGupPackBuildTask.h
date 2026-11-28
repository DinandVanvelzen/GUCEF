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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTREFCOUNTEDPOOL_H
#include "gucefCORE_CTRefCountedPool.h"
#define GUCEF_CORE_CTREFCOUNTEDPOOL_H
#endif /* GUCEF_CORE_CTREFCOUNTEDPOOL_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H
#include "vfspluginGUPPACK_CGupPackCipher.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A row of the codec table of a pack that is built, as the tasks that make blocks need it. The builder owns the
 *  rows and they do not move, so a task can point to one while the table grows.
 */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackBuildCodec
{
    SGupPackBuildCodec( void );

    CORE::CString family;
    CORE::CString type;
    CORE::CString::StringMap params;
    CORE::CString name;             /**< family/type, as the associated data of a block has it */
    UInt8 paramsDigest[ 32 ];
};

/**
 *  What a thread needs to make blocks and what is costly to make: the compressor of the codec it used last and the
 *  cipher. Contexts are pooled, so after the first blocks making one costs nothing.
 */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackBuildContext
{
    SGupPackBuildContext( void );

    CGupPackCipher cipher;
    CORE::CICodecInstancePtr compressor;
    const SGupPackBuildCodec* compressorFor;
};

typedef CORE::CTRefCountedPool< SGupPackBuildContext >  TGupPackBuildContextPool;

/** What the tasks of one builder share and only read; a task is not run after its builder is gone */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackBuildShared
{
    SGupPackBuildShared( void );

    const SGupPackKeySet* keys;     /**< the keys when blocks are sealed, else NULL */
    TGupPackBuildContextPool* contexts;
};

/**
 *  One block that is made: compressed when that pays off, sealed when the pack is protected, and hashed. The input
 *  is in 'plain'; the result, in the task itself, is what the builder writes. A task is claimed by one thread, the
 *  worker that takes it or the builder that needs it, and run once. The buffers are kept when the task is pooled.
 */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackBuildTask
{
    SGupPackBuildTask( void );

    /** makes the task ready to be claimed; the builder does this when it hands the task out */
    void Prepare( void );

    /** claims the task for the caller: true for exactly one caller */
    bool TryClaim( void );

    /** makes the block; the caller has claimed the task */
    void Execute( void );

    /** a worker has run the task: tells the one that waits */
    void SignalDone( void );

    /** waits until the worker that claimed the task is done */
    void WaitForWorker( void );

    /** compresses with the codec, using and keeping the compressor of the context */
    static bool Compress( SGupPackBuildContext& context, const SGupPackBuildCodec& codec, const void* data, UInt32 size, CORE::CDynamicBuffer& output, CORE::CString& error );

    // input
    CORE::CDynamicBuffer plain;
    const SGupPackBuildCodec* compressWith;     /**< try to compress with this codec, NULL = store as is */
    UInt16 codecIdx;                            /**< the row of the codec table of compressWith */
    UInt32 flags;                               /**< block flags */
    bool aligned;
    const SGupPackBuildShared* shared;

    // output
    bool ok;
    CORE::CString error;
    UInt16 outCodecIdx;
    UInt16 cipherIdx;
    UInt16 keyIdx;
    UInt32 outSize;
    const void* outData;                        /**< points into this task */
    UInt8 blockId[ 32 ];
    CORE::CDynamicBuffer compressed;
    CORE::CDynamicBuffer sealed;

    private:

    MT::CTAtomic< Int32 > m_state;              /**< 0 free, 1 claimed, 2 done */
    MT::CSemaphore m_done;
};

typedef CORE::CTRefCountedPool< SGupPackBuildTask >     TGupPackBuildTaskPool;
typedef CORE::CTPooledRef< SGupPackBuildTask >          TGupPackBuildTaskRef;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H ? */

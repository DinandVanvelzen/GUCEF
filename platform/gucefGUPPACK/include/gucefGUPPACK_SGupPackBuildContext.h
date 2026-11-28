/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_SGUPPACKBUILDCONTEXT_H
#define GUCEF_GUPPACK_SGUPPACKBUILDCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTREFCOUNTEDPOOL_H
#include "gucefCORE_CTRefCountedPool.h"
#define GUCEF_CORE_CTREFCOUNTEDPOOL_H
#endif /* GUCEF_CORE_CTREFCOUNTEDPOOL_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCIPHER_H
#include "gucefGUPPACK_CGupPackCipher.h"
#define GUCEF_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKBUILDCODEC_H
#include "gucefGUPPACK_SGupPackBuildCodec.h"
#define GUCEF_GUPPACK_SGUPPACKBUILDCODEC_H
#endif /* GUCEF_GUPPACK_SGUPPACKBUILDCODEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a thread needs to make blocks and what is costly to make: the compressor of the codec it used last and the
 *  cipher. Contexts are pooled, so after the first blocks making one costs nothing.
 */
struct GUCEF_GUPPACK_EXPORT_CPP SGupPackBuildContext
{
    SGupPackBuildContext( void );

    CGupPackCipher cipher;
    CORE::CICodecInstancePtr compressor;
    const SGupPackBuildCodec* compressorFor;
};

typedef CORE::CTRefCountedPool< SGupPackBuildContext >  TGupPackBuildContextPool;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKBUILDCONTEXT_H ? */

/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A look at every read of CTransferStage from a source before it is made, for fault injection in tests and for
 *  diagnostics: the hook may fail the read, which the stage then treats as a transient read error of that source
 *  (retried with backoff, another source first). The hook is called from the threads of the I/O pool, so an
 *  implementation is thread-safe and does not block for long.
 */
class GUCEF_PATCHER_EXPORT_CPP ITransferReadHook
{
    public:

    ITransferReadHook( void );

    virtual ~ITransferReadHook();

    /**
     *  Called before each chunk is read from a source
     *
     *  @param sourcePrefix the VFS path prefix of the source in the settings
     *  @param path         the file, relative to the release
     *  @param offset       where in the file the chunk starts
     *  @param bytes        the size of the read
     *  @return false to fail the read
     */
    virtual bool OnSourceRead( const CORE::CString& sourcePrefix ,
                               const CORE::CString& path         ,
                               UInt64 offset                     ,
                               UInt32 bytes                      ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

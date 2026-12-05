/*
 *  AssetStoreConverterHook: one capture process, run with a bound on its time and output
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

#ifndef ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H
#define ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs a capture process on the calling thread (CORE::CProcess) and ends it when it takes too long, when the work is
 *  cancelled or when the program stops: the process never outlives the call.
 *
 *  The child has nothing of this process but what is given to it: its standard streams are discarded (so its output
 *  has no bound to exceed here), no file descriptor or socket of this process is open in it, and its environment is
 *  exactly the one given. Where the platform has them (CORE::CProcess::AreLimitsSupported()) the processor time and the
 *  size of the files it writes are bounded as well, which holds also when this process is gone.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CCaptureProcess
{
    public:

    enum EOutcome
    {
        OUTCOME_RAN         ,   /**< the process ran and ended by itself; see the exit code */
        OUTCOME_NOT_STARTED ,   /**< it could not be started */
        OUTCOME_TIMED_OUT   ,   /**< it was ended after its time */
        OUTCOME_CANCELLED       /**< it was ended on a cancellation or a stop */
    };

    typedef GUCEF::map< CORE::CString, CORE::CString > TEnvironment;

    static const UInt64 MaxOutputFileBytes = 1024 * 1024 * 1024;    /**< the largest file the process may write */

    CORE::CString executable;
    CORE::CString::StringVector arguments;
    CORE::CString workingDirectory;
    TEnvironment environment;
    UInt32 timeoutInMs;

    CCaptureProcess( void );

    /**
     *  Runs the process and waits for its end. 'observer' (may be GUCEF_NULL) and 'stop' (may be GUCEF_NULL, ends it
     *  when it is not 0) are looked at while it runs. 'exitCode' is of a process that ran
     */
    EOutcome Run( const ASSETSTORE::CIAssetConversionObserver* observer, const MT::CTAtomic< UInt32 >* stop, Int32& exitCode ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCAPTUREPROCESS_H ? */

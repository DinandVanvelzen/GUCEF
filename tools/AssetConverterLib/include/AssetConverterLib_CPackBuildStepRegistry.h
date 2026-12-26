/*
 *  AssetConverterLib: the executors of build steps by operation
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::vector< TIPackBuildStepExecutorPtr > TPackBuildStepExecutorVector;

/**
 *  The executors of build steps by operation. Of two executors for one operation the last one registered is the one used,
 *  so a plugin can replace an operation. Owned by CAssetConverterGlobal; safe to use from several threads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStepRegistry
{
    public:

    CPackBuildStepRegistry( void );

    ~CPackBuildStepRegistry();

    /** Registers the executors of this library */
    void RegisterBuiltIns( void );

    void Register( const TIPackBuildStepExecutorPtr& executor );

    /** The executor registered before it for the operation is used again */
    bool Unregister( const TIPackBuildStepExecutorPtr& executor );

    /** NULL when there is none */
    TIPackBuildStepExecutorPtr Find( const CORE::CString& operation ) const;

    private:

    CPackBuildStepRegistry( const CPackBuildStepRegistry& src );              /**< not implemented */
    CPackBuildStepRegistry& operator=( const CPackBuildStepRegistry& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    TPackBuildStepExecutorVector m_executors;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

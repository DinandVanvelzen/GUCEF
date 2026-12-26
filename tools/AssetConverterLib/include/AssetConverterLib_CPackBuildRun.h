/*
 *  AssetConverterLib: runs the plan of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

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

class CIPackBuildOutput;
class CPackBuildRunRequest;

/*-------------------------------------------------------------------------*/

/**
 *  Runs a plan: checks problems and keys first, runs the steps as tasks in the order they need each other, hands the
 *  staged content to the outputs, has them verified and writes the records. A failed step stops what needs it and nothing
 *  else. Run() blocks; a host calls it from a job.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildRun
{
    public:

    CPackBuildRun( void );

    ~CPackBuildRun();

    /** A record for each output that was asked for; false when one was not made */
    bool Run( const CPackBuildRunRequest& request, TPackBuildRecordVector& records, TPackProjectProblemVector& problems );

    /** A finished output against its record, and the references of the index files in it */
    bool Verify( const CPackBuildRunRequest& request, const CORE::CString& recordVfsPath, TPackProjectProblemVector& problems );

    /** The build record of an output, beside it */
    static CORE::CString MakeRecordPath( const CORE::CString& outputVfsPath );

    /** "guppack" or "folder", to delete by the caller; NULL for another name */
    static CIPackBuildOutput* CreateOutput( const CORE::CString& kind );

    private:

    CPackBuildRun( const CPackBuildRun& src );              /**< not implemented */
    CPackBuildRun& operator=( const CPackBuildRun& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

/*
 *  AssetStoreConverterHook: carries out the operations on pack projects for the store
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

#ifndef ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H
#define ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

namespace GUCEF { namespace CORE { class CDataNode; } }
namespace GUCEF { namespace ASSETCONVERTER { class CIPackProjectHost; class CPackProject; } }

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

class CPackProjectHookHost;
class CPipelineOperationCall;

/*-------------------------------------------------------------------------*/

/**
 *  Carries out the operations on pack projects that the asset store service hands to the converter hook, with
 *  CPackProjectOperations: allowed folders from the roots of the tools (CPackProjectHookHost), the store of the service as the
 *  source of assets, the keys of the settings, progress and cancelling through the observer of the job.
 *
 *  Paths of projects and files are rooted paths "<root id>:<path>" or names below the roots for projects; answers have
 *  rooted paths. The text of people and stores (notes, descriptions of candidates) is marked as untrusted. An answer with an
 *  error has the error code of the tools in "errorCode", that of the operation in "code" and what there is of the result.
 *
 *  One build of a project runs at a time, another one is refused as busy. Thread safe.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CPackProjectHookOperations
{
    public:

    CPackProjectHookOperations( void );

    ~CPackProjectHookOperations();

    /** Whether the converter library has the operation */
    static bool IsSupported( const CORE::CString& operation );

    ASSETSTORE::TAssetStoreStatus Run( CPipelineOperationCall& call );

    /**
     *  The projects that are open in the program, before those in files; not owned, NULL for none. Only LoadProject() and
     *  StoreProject() of it are called, from any thread and one at a time: false without a problem says that the project is not
     *  open. The call returns when no call to the earlier one runs any more, so it must not come from a thread those wait for.
     */
    void SetOpenProjects( ASSETCONVERTER::CIPackProjectHost* projects );

    /** 'isOpen' false: the project is not open and nothing was read */
    bool LoadOpenProject( const CORE::CString& vfsPath, ASSETCONVERTER::CPackProject& project, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems, bool& isOpen );

    /** To the open project, else to the file. The check of the revision and the write are one step for all callers */
    bool StoreProject( const CORE::CString& vfsPath, const ASSETCONVERTER::CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems );

    private:

    CPackProjectHookOperations( const CPackProjectHookOperations& src );              /**< not implemented */
    CPackProjectHookOperations& operator=( const CPackProjectHookOperations& src );   /**< not implemented */

    /** Writes a publication that a client of the service sent (CPackPublishTransfer::Receive()) */
    ASSETSTORE::TAssetStoreStatus Receive( CPipelineOperationCall& call );

    ASSETSTORE::TAssetStoreStatus RunOperation( CPipelineOperationCall& call, CPackProjectHookHost& host, const CORE::CDataNode& arguments );

    MT::CMutex m_projectLock;
    ASSETCONVERTER::CIPackProjectHost* m_openProjects;
    MT::CMutex m_buildLock;
    CORE::CString::StringSet m_buildingProjects;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H ? */

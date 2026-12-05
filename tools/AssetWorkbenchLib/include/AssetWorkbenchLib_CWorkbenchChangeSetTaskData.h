/*
 *  AssetWorkbenchLib: what a thread of a pool is asked to do with the working copies of store assets, and what came of it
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#include "AssetWorkbenchLib_CWorkbenchChangeSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The task data of the Async forms of CWorkbenchChangeSet (CWorkbenchChangeSetTaskConsumer): the change set and the service
 *  the task keeps while it runs, what it is asked, and what came of it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchChangeSetTaskData : public CORE::CICloneable
{
    public:

    enum EKind
    {
        KIND_PUBLISH = 0    ,   /**< Publish() with 'request' */
        KIND_REFRESH        ,   /**< Refresh() */
        KIND_RESOLVE        ,   /**< ResolvePending() */
        KIND_REBASE         ,   /**< Rebase() of the copy of 'serviceKey' and 'servicePath' */
        KIND_FETCH          ,   /**< FetchRevision() of 'assetId', 'revision' into 'vfsFolder'; needs no change set */
        KIND_MAKE_CURRENT   ,   /**< MakeCurrent() of 'assetId', 'revision' with the notes and the author of 'request'; needs no change set */
        KIND_COMPARE        ,   /**< FetchComparison() of 'assetId', 'revision' and the current revision into 'vfsFolder'; needs no change set */
        KIND_EDIT_FROM          /**< StartFromRevision() of the copy of 'serviceKey', 'servicePath', 'assetPath' at 'assetId', 'revision' */
    };
    typedef enum EKind TKind;

    TKind kind;
    TWorkbenchChangeSetPtr changes;
    ASSETSTORE::TAssetStoreServicePtr service;
    CWorkbenchChangeSet::SPublishRequest request;
    CORE::CString serviceKey;
    CORE::CString servicePath;
    CORE::CString assetId;
    Int64 revision;
    CORE::CString vfsFolder;
    CORE::CString assetPath;
    bool replacePending;                        /**< of an edit from a revision: changes of the copy may be replaced */

    /** @name Filled by the task */
    ///@{
    bool done;                                  /**< the task ran to its end */
    bool succeeded;
    CORE::CString problem;                      /**< in words, when it did not succeed */
    CWorkbenchChangeSet::SPublishResult result; /**< of a publication */
    bool ended;                                 /**< of a refresh: a publication ended */
    CORE::CString::StringVector written;        /**< of a fetch: the VFS paths of the files; of a comparison: those of 'revision' */
    CORE::CString::StringVector currentWritten; /**< of a comparison: the VFS paths of the files of the current revision */
    Int64 currentRevision;                      /**< of a comparison and of an edit from a revision: the current revision */
    UInt32 pendingChanges;                      /**< of an edit from a revision that was not started for them */
    ///@}

    CWorkbenchChangeSetTaskData( void );
    CWorkbenchChangeSetTaskData( const CWorkbenchChangeSetTaskData& src );
    virtual ~CWorkbenchChangeSetTaskData() GUCEF_VIRTUAL_OVERRIDE;
    CWorkbenchChangeSetTaskData& operator=( const CWorkbenchChangeSetTaskData& src );

    /** The task data of a future that is ready, GUCEF_NULL while it is not or when it has none */
    static const CWorkbenchChangeSetTaskData* FromFuture( const CORE::CFutureResult& future );

    static const char* GetKindName( TKind kind );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    static const char* CloneableTypeName( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H ? */

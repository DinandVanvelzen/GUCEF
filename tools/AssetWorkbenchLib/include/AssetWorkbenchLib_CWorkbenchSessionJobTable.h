/*
 *  AssetWorkbenchLib: the progress and the results of the session jobs of the workbench tools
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COM_CMCPTOOLRESULT_H
#include "gucefCOM_CMcpToolResult.h"
#define GUCEF_COM_CMCPTOOLRESULT_H
#endif /* GUCEF_COM_CMCPTOOLRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  What the session jobs of the workbench tools leave for their callers, by the result key a job carries in its task data:
 *  the progress the main thread reports while the job runs (read by the task consumer of the job, which reports it into the
 *  run), and the final tool result (kept by the task consumer when the work ended, read by the result builder of the job
 *  bridge). The handle of the job bridge is bound to the result key when the job started.
 *
 *  Thread safe. Bounded: at most MaxEntries entries are kept, the oldest go first.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobTable
{
    public:

    static const UInt32 MaxEntries;     /**< 64 */

    CWorkbenchSessionJobTable( void );
    ~CWorkbenchSessionJobTable();

    /** The job handle of the job bridge that stands for a result key */
    void Bind( const CORE::CString& jobId, const CORE::CString& resultKey );

    void SetProgress( const CORE::CString& resultKey, UInt64 done, UInt64 total, const CORE::CString& note );

    /** False when no progress was set */
    bool GetProgress( const CORE::CString& resultKey, UInt64& done, UInt64& total, CORE::CString& note ) const;

    void SetResult( const CORE::CString& resultKey, const COM::CMcpToolResult& result );

    /** The final result of the job with the handle; false when the job is not bound or has no result */
    bool GetResultOfJob( const CORE::CString& jobId, COM::CMcpToolResult& result ) const;

    UInt32 GetCount( void ) const;

    void Clear( void );

    private:

    CWorkbenchSessionJobTable( const CWorkbenchSessionJobTable& src );
    CWorkbenchSessionJobTable& operator=( const CWorkbenchSessionJobTable& src );

    class SEntry
    {
        public:

        CORE::CString jobId;
        bool hasProgress;
        UInt64 done;
        UInt64 total;
        CORE::CString note;
        bool hasResult;
        COM::CMcpToolResult result;

        SEntry( void );
    };

    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TKeyMap;

    SEntry& Touch( const CORE::CString& resultKey );

    TEntryMap m_entries;
    TKeyMap m_keyOfJob;
    CORE::CString::StringVector m_order;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTABLE_H ? */

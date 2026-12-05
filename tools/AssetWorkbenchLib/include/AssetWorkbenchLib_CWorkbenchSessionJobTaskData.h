/*
 *  AssetWorkbenchLib: the task data of a session job of the workbench tools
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CIDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  The task data of a session job of the workbench tools on the job scheduler of the asset tools: the kind (the name of the
 *  tool that started it), the result key under which CWorkbenchSessionJobTable keeps its progress and result, the client
 *  name and channel of the call that started it (the seat of the session and the author of its edits), the arguments of
 *  the call and the state its preparation on the pool left (CWorkbenchTool::SCall::state). The task type name is that of
 *  the tool set the job belongs to (TaskTypePrefix + the name of the tool set).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobTaskData : public CORE::CIDataNodeSerializableTaskData
{
    public:

    static const CORE::CString TaskTypePrefix;      /**< "AssetWorkbench.SessionJob." */
    static const CORE::CString LaneName;            /**< "workbench.session": one session job runs at a time */

    CORE::CString kind;
    CORE::CString resultKey;
    CORE::CString clientName;
    UInt64 channelId;
    UInt64 seatId;
    CORE::CString requestId;
    CORE::CDataNode arguments;
    CORE::CDataNode state;

    explicit CWorkbenchSessionJobTaskData( const CORE::CString& taskTypeName = CORE::CString::Empty );

    CWorkbenchSessionJobTaskData( const CWorkbenchSessionJobTaskData& src );

    virtual ~CWorkbenchSessionJobTaskData() GUCEF_VIRTUAL_OVERRIDE;

    void SetTaskTypeName( const CORE::CString& taskTypeName );

    /** The payload of a job definition with these members */
    void ToPayload( CORE::CDataNode& payload ) const;

    virtual const CORE::CString& GetTaskTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetThreadPoolName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetOnlyUseExistingThreadPool( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetTaskCanBeQueued( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTaskId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* CloneableTypeName( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchSessionJobTaskData& operator=( const CWorkbenchSessionJobTaskData& src );

    CORE::CString m_taskTypeName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H ? */

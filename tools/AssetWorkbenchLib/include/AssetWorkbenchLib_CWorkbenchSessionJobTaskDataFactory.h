/*
 *  AssetWorkbenchLib: the task data factory of the session jobs of a workbench tool set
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskData.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H ? */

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

/** The task data factory of the session jobs of one workbench tool set: the data it makes carries the task type name of the set */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobTaskDataFactory : public CORE::CTFactory< CORE::CIDataNodeSerializableTaskData, CWorkbenchSessionJobTaskData, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< CORE::CIDataNodeSerializableTaskData, CWorkbenchSessionJobTaskData, MT::CMutex >   TBaseFactory;

    explicit CWorkbenchSessionJobTaskDataFactory( const CORE::CString& taskTypeName );

    virtual ~CWorkbenchSessionJobTaskDataFactory() GUCEF_VIRTUAL_OVERRIDE;

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchSessionJobTaskDataFactory( const CWorkbenchSessionJobTaskDataFactory& src );
    CWorkbenchSessionJobTaskDataFactory& operator=( const CWorkbenchSessionJobTaskDataFactory& src );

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

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATAFACTORY_H ? */

/*
 *  AssetWorkbenchLib: the task consumer factory of the session jobs of a workbench tool set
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskConsumer.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H ? */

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
 *  The task consumer factory of the session jobs of one workbench tool set: every consumer it makes works for the runtime of
 *  that tool set. Registered with the task manager under the task type name of the set by CWorkbenchToolSet::AttachJobs().
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobTaskConsumerFactory : public CORE::CTFactory< CORE::CTaskConsumer, CWorkbenchSessionJobTaskConsumer, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< CORE::CTaskConsumer, CWorkbenchSessionJobTaskConsumer, MT::CMutex >    TBaseFactory;

    CWorkbenchSessionJobTaskConsumerFactory( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& taskTypeName );

    virtual ~CWorkbenchSessionJobTaskConsumerFactory() GUCEF_VIRTUAL_OVERRIDE;

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchSessionJobTaskConsumerFactory( const CWorkbenchSessionJobTaskConsumerFactory& src );
    CWorkbenchSessionJobTaskConsumerFactory& operator=( const CWorkbenchSessionJobTaskConsumerFactory& src );

    CWorkbenchToolRuntimePtr m_runtime;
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

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMERFACTORY_H ? */

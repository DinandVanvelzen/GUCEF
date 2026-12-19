/*
 *  pluginglueOGRE: The task consumer that runs grass cell jobs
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


#include <exception>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H
#include "pluginglueOGRE_CGrassCellJob.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H
#include "pluginglueOGRE_CGrassCellTaskData.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H ? */

#include "pluginglueOGRE_CGrassCellTaskConsumer.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

const CORE::CString CGrassCellTaskConsumer::TaskType = "GUCEF::PLUGINGLUE::OGRE::CGrassCellTaskConsumer";

/*-------------------------------------------------------------------------*/

CGrassCellTaskConsumer::CGrassCellTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassCellTaskConsumer::~CGrassCellTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGrassCellTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGrassCellTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::CGrassCellTaskConsumer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CGrassCellTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    const CGrassCellTaskData* data = MT::CICloneable::CloneableAs< CGrassCellTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data || GUCEF_NULL == data->GetJob() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGrassCellTaskConsumer: The task has no grass cell job" );
        return true;
    }
    try
    {
        data->GetJob()->Run();
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGrassCellTaskConsumer: A grass cell job failed: " << e.what() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGrassCellTaskConsumer: A grass cell job failed" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGrassCellTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

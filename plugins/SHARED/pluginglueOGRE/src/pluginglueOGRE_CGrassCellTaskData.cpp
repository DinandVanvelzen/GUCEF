/*
 *  pluginglueOGRE: A grass cell job as the data of a task of the task manager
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


#include "pluginglueOGRE_CGrassCellTaskData.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

CGrassCellTaskData::CGrassCellTaskData( CGrassCellJob* job )
    : MT::CICloneable()
    , m_job( job )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassCellTaskData::CGrassCellTaskData( const CGrassCellTaskData& src )
    : MT::CICloneable( src )
    , m_job( src.m_job )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassCellTaskData::~CGrassCellTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassCellTaskData&
CGrassCellTaskData::operator=( const CGrassCellTaskData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        MT::CICloneable::operator=( src );
        m_job = src.m_job;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

MT::CICloneable*
CGrassCellTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGrassCellTaskData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CGrassCellTaskData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CGrassCellTaskData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::PLUGINGLUE::OGRE::CGrassCellTaskData";
}

/*-------------------------------------------------------------------------*/

CGrassCellJob*
CGrassCellTaskData::GetJob( void ) const
{GUCEF_TRACE;

    return m_job;
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefBEHAVETREE_CBehaveTaskRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveTaskRegistry::CBehaveTaskRegistry( void )
    : m_tasks()
    , m_decorators()
    , m_services()
    , m_composites()
    , m_builtInTasks()
    , m_reportedMissing()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveTaskRegistry::~CBehaveTaskRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::MarkMissingReported( const CString& kind, const CString& className )
{GUCEF_TRACE;

    return m_reportedMissing.insert( kind + ":" + className ).second;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::RegisterTask( const CString& className, CIExternalTaskHandler* handler )
{GUCEF_TRACE;

    if ( className.IsNULLOrEmpty() || GUCEF_NULL == handler )
        return false;
    m_tasks[ className ] = handler;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::UnregisterTask( const CString& className )
{GUCEF_TRACE;

    return 0 != m_tasks.erase( className );
}

/*-------------------------------------------------------------------------*/

CIExternalTaskHandler*
CBehaveTaskRegistry::FindTask( const CString& className ) const
{GUCEF_TRACE;

    TTaskHandlerMap::const_iterator i = m_tasks.find( className );
    if ( i != m_tasks.end() )
        return (*i).second;
    return CBehaveBuiltInTasks::IsTaskClass( className ) ? &m_builtInTasks : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::RegisterDecorator( const CString& className, CIExternalDecoratorHandler* handler )
{GUCEF_TRACE;

    if ( className.IsNULLOrEmpty() || GUCEF_NULL == handler )
        return false;
    m_decorators[ className ] = handler;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::UnregisterDecorator( const CString& className )
{GUCEF_TRACE;

    return 0 != m_decorators.erase( className );
}

/*-------------------------------------------------------------------------*/

CIExternalDecoratorHandler*
CBehaveTaskRegistry::FindDecorator( const CString& className ) const
{GUCEF_TRACE;

    TDecoratorHandlerMap::const_iterator i = m_decorators.find( className );
    if ( i != m_decorators.end() )
        return (*i).second;
    return CBehaveBuiltInTasks::IsDecoratorClass( className ) ? &m_builtInTasks : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::RegisterService( const CString& className, CIExternalServiceHandler* handler )
{GUCEF_TRACE;

    if ( className.IsNULLOrEmpty() || GUCEF_NULL == handler )
        return false;
    m_services[ className ] = handler;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::UnregisterService( const CString& className )
{GUCEF_TRACE;

    return 0 != m_services.erase( className );
}

/*-------------------------------------------------------------------------*/

CIExternalServiceHandler*
CBehaveTaskRegistry::FindService( const CString& className ) const
{GUCEF_TRACE;

    TServiceHandlerMap::const_iterator i = m_services.find( className );
    return i == m_services.end() ? GUCEF_NULL : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::RegisterComposite( const CString& className, CIExternalCompositeHandler* handler )
{GUCEF_TRACE;

    if ( className.IsNULLOrEmpty() || GUCEF_NULL == handler )
        return false;
    m_composites[ className ] = handler;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTaskRegistry::UnregisterComposite( const CString& className )
{GUCEF_TRACE;

    return 0 != m_composites.erase( className );
}

/*-------------------------------------------------------------------------*/

CIExternalCompositeHandler*
CBehaveTaskRegistry::FindComposite( const CString& className ) const
{GUCEF_TRACE;

    TCompositeHandlerMap::const_iterator i = m_composites.find( className );
    return i == m_composites.end() ? GUCEF_NULL : (*i).second;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

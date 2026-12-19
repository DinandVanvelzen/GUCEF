/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreNextEntryScope.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextEntryScope::COgreNextEntryScope( const COgreNextSupportEntries& scopes, EKind kind )
    : m_scopes( scopes )
    , m_kind( kind )
{GUCEF_TRACE;

    memset( m_storage, 0, sizeof( m_storage ) );
    if ( KIND_RENDERCONTEXTSCOPE == m_kind )
        m_scopes.m_makeRenderContextScope( m_storage );
    else
        m_scopes.m_makeLineLockScope( m_storage );
}

/*-------------------------------------------------------------------------*/

COgreNextEntryScope::~COgreNextEntryScope()
{GUCEF_TRACE;

    if ( KIND_RENDERCONTEXTSCOPE == m_kind )
        m_scopes.m_destroyRenderContextScope( m_storage );
    else
        m_scopes.m_destroyLineLockScope( m_storage );
}

/*-------------------------------------------------------------------------*/

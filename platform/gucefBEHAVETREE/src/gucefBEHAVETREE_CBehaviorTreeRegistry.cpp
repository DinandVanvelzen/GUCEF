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

#include "gucefBEHAVETREE_CBehaviorTreeRegistry.h"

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

CBehaviorTreeRegistry::CBehaviorTreeRegistry( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeRegistry::~CBehaviorTreeRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeRegistry::Register( const TBehaviorTreeDefinitionNoLockPtr& definition )
{GUCEF_TRACE;

    if ( definition.IsNULL() || definition->GetName().IsNULLOrEmpty() )
        return false;
    m_definitions[ definition->GetName() ] = definition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeRegistry::Unregister( const CString& name )
{GUCEF_TRACE;

    return 0 != m_definitions.erase( name );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeRegistry::Find( const CString& name, TBehaviorTreeDefinitionNoLockPtr& definition ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( name );
    if ( i == m_definitions.end() )
        return false;
    definition = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

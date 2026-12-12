/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "assetcookerOGRE_CDataObjectCookStepRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDataObjectCookStepRegistry::CDataObjectCookStepRegistry( void )
    : m_lock()
    , m_steps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDataObjectCookStepRegistry::~CDataObjectCookStepRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDataObjectCookStepRegistry&
CDataObjectCookStepRegistry::GetGlobal( void )
{GUCEF_TRACE;

    static CDataObjectCookStepRegistry registry;
    return registry;
}

/*-------------------------------------------------------------------------*/

bool
CDataObjectCookStepRegistry::Register( CIDataObjectCookStep* step )
{GUCEF_TRACE;

    if ( GUCEF_NULL == step || step->GetKind().IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_steps[ step->GetKind() ] = step;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataObjectCookStepRegistry::Unregister( CIDataObjectCookStep* step )
{GUCEF_TRACE;

    if ( GUCEF_NULL == step )
        return false;
    MT::CScopeMutex lock( m_lock );
    TStepMap::iterator i = m_steps.find( step->GetKind() );
    if ( i == m_steps.end() || i->second != step )
        return false;
    m_steps.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

const CIDataObjectCookStep*
CDataObjectCookStepRegistry::Find( const CORE::CString& kind ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStepMap::const_iterator i = m_steps.find( kind );
    return i == m_steps.end() ? GUCEF_NULL : i->second;
}

/*-------------------------------------------------------------------------*/

CIDataObjectCookStep*
CDataObjectCookStepRegistry::Find( const CORE::CString& kind )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStepMap::iterator i = m_steps.find( kind );
    return i == m_steps.end() ? GUCEF_NULL : i->second;
}

/*-------------------------------------------------------------------------*/

UInt32
CDataObjectCookStepRegistry::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_steps.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

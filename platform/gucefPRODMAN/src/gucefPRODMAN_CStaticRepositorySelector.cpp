/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include "gucefPRODMAN_CStaticRepositorySelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStaticRepositorySelector::CStaticRepositorySelector( void )
    : CIRepositorySelector()
    , m_sources()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStaticRepositorySelector::~CStaticRepositorySelector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStaticRepositorySelector::SetSources( const CORE::CString& productId, const CORE::CString::StringVector& sources )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( sources.empty() )
        m_sources.erase( productId );
    else
        m_sources[ productId ] = sources;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStaticRepositorySelector::GetSelectorId( void ) const
{GUCEF_TRACE;

    static const CORE::CString selectorId = "static";
    return selectorId;
}

/*-------------------------------------------------------------------------*/

bool
CStaticRepositorySelector::SelectSources( const CProductDefinition& product, const CORE::CString& channel, CORE::CString::StringVector& sources )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TSourceMap::const_iterator i = m_sources.find( product.GetId() );
        if ( i != m_sources.end() )
        {
            sources = (*i).second;
            return true;
        }
    }
    product.GetSourcePrefixes( sources );
    return !sources.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

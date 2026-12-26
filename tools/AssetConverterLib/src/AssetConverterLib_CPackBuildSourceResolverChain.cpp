/*
 *  AssetConverterLib: the sources of a pack project with a resolver per mount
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

#include <algorithm>

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#include "AssetConverterLib_CPackBuildSourceCandidate.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

#include "AssetConverterLib_CPackBuildSourceResolverChain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsBetter( const CPackBuildSourceCandidate& first, const CPackBuildSourceCandidate& second )
{GUCEF_TRACE;

    return first.GetScore() > second.GetScore();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildSourceResolverChain::CPackBuildSourceResolverChain( void )
    : CIPackBuildSourceResolver()
    , m_resolvers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildSourceResolverChain::~CPackBuildSourceResolverChain()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildSourceResolverChain::AddResolver( const CORE::CString& mountName, const TIPackBuildSourceResolverPtr& resolver )
{GUCEF_TRACE;

    if ( !resolver.IsNULL() )
        m_resolvers[ mountName ] = resolver;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildSourceResolverChain::GetName( void ) const
{GUCEF_TRACE;

    return "chain";
}

/*-------------------------------------------------------------------------*/

CIPackBuildSourceResolver*
CPackBuildSourceResolverChain::Find( const CORE::CString& mountName, CORE::CString& reason )
{GUCEF_TRACE;

    TResolverMap::iterator found = m_resolvers.find( mountName );
    if ( m_resolvers.end() != found )
        return (*found).second.GetPointerAlways();
    reason = "There is no source for the mount \"" + mountName + "\" here";
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceResolverChain::Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, CPackProjectLink& link, CORE::CString& reason )
{GUCEF_TRACE;

    CIPackBuildSourceResolver* resolver = Find( mount, reason );
    return GUCEF_NULL != resolver && resolver->Trace( mount, path, exactFile, link, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceResolverChain::Resolve( const CPackProjectLink& link, CPackBuildSource& source )
{GUCEF_TRACE;

    CIPackBuildSourceResolver* resolver = Find( link.GetMount(), source.GetReason() );
    return GUCEF_NULL != resolver && resolver->Resolve( link, source );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceResolverChain::Fetch( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source )
{GUCEF_TRACE;

    CIPackBuildSourceResolver* resolver = Find( link.GetMount(), source.GetReason() );
    return GUCEF_NULL != resolver && resolver->Fetch( link, observer, source );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceResolverChain::MakeIntermediate( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source )
{GUCEF_TRACE;

    CIPackBuildSourceResolver* resolver = Find( link.GetMount(), source.GetReason() );
    return GUCEF_NULL != resolver && resolver->MakeIntermediate( link, observer, source );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceResolverChain::Suggest( const CPackProjectItem& item, UInt32 maxCount, TPackBuildSourceCandidateVector& candidates )
{GUCEF_TRACE;

    candidates.clear();
    bool isAnswered = false;
    for ( TResolverMap::iterator r = m_resolvers.begin(); r != m_resolvers.end(); ++r )
    {
        bool isAsked = false;
        for ( TResolverMap::iterator b = m_resolvers.begin(); b != r; ++b )
            isAsked = isAsked || (*b).second == (*r).second;
        TPackBuildSourceCandidateVector found;
        if ( isAsked || !(*r).second->Suggest( item, maxCount, found ) )
            continue;
        candidates.insert( candidates.end(), found.begin(), found.end() );
        isAnswered = true;
    }
    std::stable_sort( candidates.begin(), candidates.end(), IsBetter );
    if ( candidates.size() > maxCount )
        candidates.resize( maxCount );
    return isAnswered;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

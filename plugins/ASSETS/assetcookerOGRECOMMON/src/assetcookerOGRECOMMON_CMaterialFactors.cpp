/*
 *  assetcookerOGRECOMMON: The plain values of the cooked materials that a sequence can move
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#include "assetcookerOGRECOMMON_CMaterialFactors.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialFactors::CTarget::CTarget( const CORE::CString& cookedMaterial, const CORE::CString& parameter, Float32 scale )
    : m_cookedMaterial( cookedMaterial )
    , m_parameter( parameter )
    , m_scale( scale )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialFactors::CTarget::GetCookedMaterial( void ) const
{GUCEF_TRACE;

    return m_cookedMaterial;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialFactors::CTarget::GetParameter( void ) const
{GUCEF_TRACE;

    return m_parameter;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialFactors::CTarget::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

CMaterialFactors::CMaterialFactors( void )
    : m_targets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialFactors::GetKey( Int32 material, const CORE::CString& factor, UInt32 component )
{GUCEF_TRACE;

    return CORE::Int32ToString( material ) + "." + CORE::UInt32ToString( component ) + "." + factor;
}

/*-------------------------------------------------------------------------*/

void
CMaterialFactors::Add( Int32 material, const CORE::CString& factor, UInt32 first, UInt32 count, const CORE::CString& cookedMaterial, const CORE::CString& parameter, Float32 scale )
{GUCEF_TRACE;

    for ( UInt32 c=first; c<first + count; ++c )
        m_targets[ GetKey( material, factor, c ) ].push_back( CTarget( cookedMaterial, parameter, scale ) );
}

/*-------------------------------------------------------------------------*/

const CMaterialFactors::TTargetVector*
CMaterialFactors::Find( Int32 material, const CORE::CString& factor, UInt32 component ) const
{GUCEF_TRACE;

    const TTargetMap::const_iterator found = m_targets.find( GetKey( material, factor, component ) );
    return found != m_targets.end() ? &(*found).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

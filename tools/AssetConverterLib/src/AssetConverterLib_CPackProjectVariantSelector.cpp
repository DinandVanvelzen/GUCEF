/*
 *  AssetConverterLib: selects variants of the targets of a pack project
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetConverterLib_CPackProjectVariantSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectVariantSelector::CPackProjectVariantSelector( const CORE::CString& selector)
    : m_text( selector )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectVariantSelector::Matches( const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    if ( m_text.IsNULLOrEmpty() )
        return true;
    const CORE::CString::StringVector terms = m_text.ParseElements( ' ', false );
    for ( size_t i=0; i<terms.size(); ++i )
    {
        CORE::CString wantedTarget;
        CORE::CString wantedVariant;
        if ( SplitVariantName( terms[ i ], wantedTarget, wantedVariant ) &&
             ( wantedTarget == "*" || wantedTarget == target ) && ( wantedVariant == "*" || wantedVariant == variant ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackProjectVariantSelector::GetSpecificity( void ) const
{GUCEF_TRACE;

    // a named target counts for more than a named variant
    UInt32 specificity = 0;
    const CORE::CString::StringVector terms = m_text.ParseElements( ' ', false );
    for ( size_t i=0; i<terms.size(); ++i )
    {
        CORE::CString target;
        CORE::CString variant;
        if ( !SplitVariantName( terms[ i ], target, variant ) )
            continue;
        const UInt32 value = ( target == "*" ? 0 : 2 ) + ( variant == "*" ? 0 : 1 );
        if ( value > specificity )
            specificity = value;
    }
    return specificity;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectVariantSelector::IsValid( const CORE::CString& selector )
{GUCEF_TRACE;

    const CORE::CString::StringVector terms = selector.ParseElements( ' ', false );
    for ( size_t i=0; i<terms.size(); ++i )
    {
        CORE::CString target;
        CORE::CString variant;
        if ( !SplitVariantName( terms[ i ], target, variant ) )
            return false;
        if ( ( target != "*" && target.HasSubstr( "*", true ) >= 0 ) || ( variant != "*" && variant.HasSubstr( "*", true ) >= 0 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectVariantSelector::MakeVariantName( const CORE::CString& target, const CORE::CString& variant )
{GUCEF_TRACE;

    return target + "/" + variant;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectVariantSelector::SplitVariantName( const CORE::CString& name, CORE::CString& target, CORE::CString& variant )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = name.ParseElements( '/', true );
    if ( 2 != parts.size() || parts[ 0 ].IsNULLOrEmpty() || parts[ 1 ].IsNULLOrEmpty() )
        return false;
    target = parts[ 0 ];
    variant = parts[ 1 ];
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

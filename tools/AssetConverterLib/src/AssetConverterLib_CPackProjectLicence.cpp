/*
 *  AssetConverterLib: the licence of the files that a pack project has in folders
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackProjectLicence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectLicence::MemberName = "licence";
const CORE::CString CPackProjectLicence::NoMachineLearning = "noMachineLearning";
const CORE::CString CPackProjectLicence::AttributionRequired = "attributionRequired";
const CORE::CString CPackProjectLicence::NoCommercialUse = "noCommercialUse";
const CORE::CString CPackProjectLicence::NoRedistribution = "noRedistribution";
const CORE::CString CPackProjectLicence::EditorialOnly = "editorialOnly";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectLicence::CPackProjectLicence( void )
    : m_name()
    , m_restrictions()
    , m_isStated( false )
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectLicence::~CPackProjectLicence()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackProjectLicence::GetKnownRestrictions( CORE::CString::StringSet& flags )
{GUCEF_TRACE;

    flags.clear();
    flags.insert( NoMachineLearning );
    flags.insert( AttributionRequired );
    flags.insert( NoCommercialUse );
    flags.insert( NoRedistribution );
    flags.insert( EditorialOnly );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectLicence::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CString::StringSet known;
    GetKnownRestrictions( known );
    for ( size_t r=0; r<m_restrictions.size(); ++r )
        if ( known.end() == known.find( m_restrictions[ r ] ) )
        {
            reason = "A licence has no restriction \"" + m_restrictions[ r ] + "\": there are";
            for ( CORE::CString::StringSet::const_iterator k = known.begin(); k != known.end(); ++k )
                reason += ( k == known.begin() ? " " : ", " ) + (*k);
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectLicence::WriteTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( !m_isStated && m_name.IsNULLOrEmpty() && !CPackProject::HasMembers( m_unknownMembers ) )
        return;
    CORE::CDataNode* licence = node.AddChild( MemberName, GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteText( *licence, "name", m_name );
    if ( m_isStated && m_restrictions.empty() )
        licence->AddChild( "restrictions", GUCEF_DATATYPE_ARRAY );     // an empty list says something here
    else
        CPackProject::WriteTextList( *licence, "restrictions", m_restrictions );
    CPackProject::WriteUnknown( *licence, m_unknownMembers );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectLicence::ReadFrom( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackProjectLicence();
    const CORE::CDataNode* licence = node.FindChild( MemberName );
    if ( GUCEF_NULL == licence )
        return;
    m_name = CPackProject::ReadText( *licence, "name" );
    CPackProject::ReadTextList( *licence, "restrictions", m_restrictions );
    m_isStated = GUCEF_NULL != licence->FindChild( "restrictions" );
    CPackProject::ReadUnknown( *licence, "name,restrictions", m_unknownMembers );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

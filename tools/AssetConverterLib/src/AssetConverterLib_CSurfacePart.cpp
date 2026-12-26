/*
 *  AssetConverterLib: a named part of a model and how much its detail matters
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#include "AssetConverterLib_CSurfacePart.h"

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

const Float32 CSurfacePart::MaxImportance = 4.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** By EKind */
const char* const KindNames[] = { "node", "submesh", "material", "joint" };
const UInt32 KindCount = sizeof( KindNames ) / sizeof( KindNames[ 0 ] );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfacePart::CSurfacePart( void )
    : m_kind( KIND_NODE )
    , m_name()
    , m_importance( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfacePart::CSurfacePart( TKind theKind, const CORE::CString& theName, Float32 theImportance )
    : m_kind( theKind )
    , m_name( theName )
    , m_importance( theImportance )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfacePart::~CSurfacePart()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfacePart::Matches( const CORE::CString& text ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty() && text.WildcardEquals( m_name, '*', false );
}

/*-------------------------------------------------------------------------*/

void
CSurfacePart::Serialize( const TPartVector& parts, CORE::CDataNode& list )
{GUCEF_TRACE;

    for ( size_t p=0; p<parts.size(); ++p )
    {
        CORE::CDataNode* const entry = list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "kind", KindToString( parts[ p ].m_kind ) );
        entry->SetAttribute( "name", parts[ p ].m_name );
        entry->SetAttribute( "importance", parts[ p ].m_importance );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSurfacePart::Deserialize( const CORE::CDataNode& list, TPartVector& parts, CORE::CString& problem )
{GUCEF_TRACE;

    parts.clear();
    for ( const CORE::CDataNode* entry = list.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CSurfacePart part;
        part.m_name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        const CORE::CString kindName = entry->GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
        CORE::CString why;
        if ( part.m_name.IsNULLOrEmpty() )
            why = "a part has no name";
        else
        if ( !StringToKind( kindName, part.m_kind ) )
            why = "the part " + part.m_name + " has the kind \"" + kindName + "\": it is node, submesh, material or joint";
        else
            CMeshSimplifyWeights::ReadNumber( *entry, "importance", 0.0f, MaxImportance, part.m_importance, why );
        if ( !why.IsNULLOrEmpty() )
        {
            problem = why;
            parts.clear();
            return false;
        }
        parts.push_back( part );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfacePart::KindToString( TKind kind )
{GUCEF_TRACE;

    return (UInt32) kind < KindCount ? KindNames[ kind ] : KindNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CSurfacePart::StringToKind( const CORE::CString& text, TKind& kind )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<KindCount; ++k )
        if ( text == KindNames[ k ] )
        {
            kind = (TKind) k;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

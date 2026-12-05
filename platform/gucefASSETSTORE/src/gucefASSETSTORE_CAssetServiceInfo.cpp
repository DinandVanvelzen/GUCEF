/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#include "gucefASSETSTORE_CAssetServiceInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetServiceInfo::FirstVersionWithAssetTags = "1.2.0";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetServiceInfo::CAssetServiceInfo( void )
    : CORE::CIDataNodeSerializable()
    , implementationId()
    , version()
    , inProcess( false )
    , capabilities()
    , operations()
    , hasOperations( false )
    , roles()
    , maxPageEntries( 0 )
    , catalogueRevision( 0 )
    , keyringState()
    , locations()
    , stores()
    , sources()
    , converterName()
    , converterProfile()
    , hasRenderer( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetServiceInfo::~CAssetServiceInfo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetServiceInfo::Clear( void )
{GUCEF_TRACE;

    *this = CAssetServiceInfo();
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::HasCapability( const CORE::CString& capability ) const
{GUCEF_TRACE;

    return capabilities.find( capability ) != capabilities.end();
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::HasOperation( const CORE::CString& operation ) const
{GUCEF_TRACE;

    return hasOperations && operations.find( operation ) != operations.end();
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::CanUseRevisionOperation( const CORE::CString& operation, CORE::CString& refusal ) const
{GUCEF_TRACE;

    refusal.Clear();
    if ( !hasOperations )
    {
        refusal = "The server (version " + ( version.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : version ) +
                  ") is too old for revisions; publishing is not available until the service is updated";
        return false;
    }
    if ( operations.find( operation ) == operations.end() )
    {
        refusal = "The server does not carry out " + operation + " for this device";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::CanUseOperation( const CORE::CString& operation, CORE::CString& refusal ) const
{GUCEF_TRACE;

    if ( CAssetServiceOperations::IsRevisionOperation( operation ) )
        return CanUseRevisionOperation( operation, refusal );
    refusal.Clear();
    if ( !CAssetServiceOperations::NeedsListedOperation( operation ) || ( hasOperations && operations.find( operation ) != operations.end() ) )
        return true;
    if ( !hasOperations || IsVersionBefore( version, FirstVersionWithAssetTags ) )
    {
        refusal = "The server (version " + ( version.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : version ) +
                  ") is too old for " + operation + "; it is not available until the service is updated";
        return false;
    }
    refusal = "The server does not carry out " + operation + " for this device";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::IsVersionBefore( const CORE::CString& version, const CORE::CString& other )
{GUCEF_TRACE;

    // dotted numbers, compared part by part; a missing part is 0, a version that is not a number is before every other
    const CORE::CString::StringVector mine = version.ParseElements( '.', false );
    const CORE::CString::StringVector theirs = other.ParseElements( '.', false );
    if ( mine.empty() )
        return true;
    const size_t parts = mine.size() > theirs.size() ? mine.size() : theirs.size();
    for ( size_t i=0; i<parts; ++i )
    {
        const Int64 a = i < mine.size() ? CORE::StringToInt64( mine[ i ], -1 ) : 0;
        const Int64 b = i < theirs.size() ? CORE::StringToInt64( theirs[ i ], -1 ) : 0;
        if ( a != b )
            return a < b;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "implementationId", implementationId ) && success;
    success = domRootNode.SetAttribute( "version", version ) && success;
    success = domRootNode.SetAttribute( "inProcess", inProcess ) && success;
    success = domRootNode.SetValuesOfChildByName( "capabilities", capabilities ) && success;
    if ( hasOperations )
        success = domRootNode.SetValuesOfChildByName( "operations", operations ) && success;
    success = domRootNode.SetValuesOfChildByName( "roles", roles ) && success;
    success = domRootNode.SetAttribute( "maxPageEntries", maxPageEntries ) && success;
    success = domRootNode.SetAttribute( "catalogueRevision", catalogueRevision ) && success;
    success = domRootNode.SetAttribute( "keyringState", keyringState ) && success;
    CORE::CDataNode* locationsNode = domRootNode.AddChild( "locations", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != locationsNode && i<locations.size(); ++i )
        success = locations[ i ].Serialize( *locationsNode->AddChild( "location", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    CORE::CDataNode* storesNode = domRootNode.AddChild( "stores", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != storesNode && i<stores.size(); ++i )
        success = stores[ i ].Serialize( *storesNode->AddChild( "store", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    CORE::CDataNode* sourcesNode = domRootNode.AddChild( "sources", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != sourcesNode && i<sources.size(); ++i )
        success = sources[ i ].Serialize( *sourcesNode->AddChild( "source", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    success = domRootNode.SetAttribute( "converterName", converterName ) && success;
    success = domRootNode.SetAttribute( "converterProfile", converterProfile ) && success;
    success = domRootNode.SetAttribute( "hasRenderer", hasRenderer ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetServiceInfo::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    Clear();
    implementationId = domRootNode.GetAttributeValueOrChildValueByName( "implementationId" ).AsString( implementationId );
    version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsString( version );
    inProcess = domRootNode.GetAttributeValueOrChildValueByName( "inProcess" ).AsBool( inProcess, true );
    domRootNode.GetValuesOfChildByName( "capabilities", capabilities );
    hasOperations = GUCEF_NULL != domRootNode.FindChild( "operations" );
    if ( hasOperations )
        domRootNode.GetValuesOfChildByName( "operations", operations );
    domRootNode.GetValuesOfChildByName( "roles", roles );
    maxPageEntries = domRootNode.GetAttributeValueOrChildValueByName( "maxPageEntries" ).AsUInt32( maxPageEntries, true );
    catalogueRevision = domRootNode.GetAttributeValueOrChildValueByName( "catalogueRevision" ).AsUInt64( catalogueRevision, true );
    keyringState = domRootNode.GetAttributeValueOrChildValueByName( "keyringState" ).AsString( keyringState );
    const CORE::CDataNode* locationsNode = domRootNode.FindChild( "locations" );
    if ( GUCEF_NULL != locationsNode )
    {
        CORE::CDataNode::const_iterator i = locationsNode->ConstBegin();
        while ( i != locationsNode->ConstEnd() )
        {
            CAssetLocationInfo entry;
            if ( entry.Deserialize( *(*i), settings ) )
                locations.push_back( entry );
            ++i;
        }
    }
    const CORE::CDataNode* storesNode = domRootNode.FindChild( "stores" );
    if ( GUCEF_NULL != storesNode )
    {
        CORE::CDataNode::const_iterator i = storesNode->ConstBegin();
        while ( i != storesNode->ConstEnd() )
        {
            CAssetStoreInfo entry;
            if ( entry.Deserialize( *(*i), settings ) )
                stores.push_back( entry );
            ++i;
        }
    }
    const CORE::CDataNode* sourcesNode = domRootNode.FindChild( "sources" );
    if ( GUCEF_NULL != sourcesNode )
    {
        CORE::CDataNode::const_iterator i = sourcesNode->ConstBegin();
        while ( i != sourcesNode->ConstEnd() )
        {
            CAssetSourcePolicy entry;
            if ( entry.Deserialize( *(*i), settings ) )
                sources.push_back( entry );
            ++i;
        }
    }
    converterName = domRootNode.GetAttributeValueOrChildValueByName( "converterName" ).AsString( converterName );
    converterProfile = domRootNode.GetAttributeValueOrChildValueByName( "converterProfile" ).AsString( converterProfile );
    hasRenderer = domRootNode.GetAttributeValueOrChildValueByName( "hasRenderer" ).AsBool( hasRenderer, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetServiceInfo::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetServiceInfo( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CAssetServiceInfo::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CAssetServiceInfo::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CAssetServiceInfo";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetServiceInfo::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetServiceInfo";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

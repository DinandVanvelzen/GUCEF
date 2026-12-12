/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#include "gucefProjectGen_CPackageReference.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackageReference::ClassTypeName = "GUCEF::PROJECTGEN::CPackageReference";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackageReference::CPackageReference( void )
    : CORE::CIDataNodeSerializable()
    , feedName()
    , externalPackageName()
    , version()
    , options()
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CPackageReference::CPackageReference( const CPackageReference& src )
    : CORE::CIDataNodeSerializable( src )
    , feedName( src.feedName )
    , externalPackageName( src.externalPackageName )
    , version( src.version )
    , options( src.options )
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CPackageReference::~CPackageReference()
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CPackageReference&
CPackageReference::operator=( const CPackageReference& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        feedName = src.feedName;
        externalPackageName = src.externalPackageName;
        version = src.version;
        options = src.options;
    }
    return *this;
}

/*---------------------------------------------------------------------------*/

bool
CPackageReference::IsSet( void ) const
{GUCEF_TRACE;

    return !feedName.IsNULLOrEmpty() && !externalPackageName.IsNULLOrEmpty();
}

/*---------------------------------------------------------------------------*/

void
CPackageReference::Clear( void )
{GUCEF_TRACE;

    feedName.Clear();
    externalPackageName.Clear();
    version.Clear();
    options.clear();
}

/*---------------------------------------------------------------------------*/

bool
CPackageReference::Merge( const CPackageReference& referenceToMergeIn ,
                          bool onConflictOriginalInfoStays            )
{GUCEF_TRACE;

    if ( !referenceToMergeIn.IsSet() )
        return true;

    if ( IsSet() && onConflictOriginalInfoStays )
        return true;

    *this = referenceToMergeIn;
    return true;
}

/*---------------------------------------------------------------------------*/

bool
CPackageReference::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !IsSet() )
        return true;

    CORE::CDataNode packageNode;
    packageNode.SetName( "Package" );
    packageNode.SetAttribute( "Feed", feedName );
    packageNode.SetAttribute( "ExternalPackageName", externalPackageName );
    if ( !version.IsNULLOrEmpty() )
        packageNode.SetAttribute( "Version", version );

    CORE::CStringMap::const_iterator i = options.begin();
    while ( i != options.end() )
    {
        packageNode.SetAttribute( (*i).first, (*i).second );
        ++i;
    }

    domRootNode.AddChild( packageNode );
    return true;
}

/*---------------------------------------------------------------------------*/

bool
CPackageReference::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* packageNode = domRootNode.Find( "Package" );
    if ( GUCEF_NULL == packageNode )
        return true;

    feedName = packageNode->GetAttributeValue( "Feed" ).AsString( CORE::CString::Empty, true );
    externalPackageName = packageNode->GetAttributeValue( "ExternalPackageName" ).AsString( CORE::CString::Empty, true );
    version = packageNode->GetAttributeValue( "Version" ).AsString( CORE::CString::Empty, true );
    options.clear();

    UInt32 index = 0;
    const CORE::CDataNode::TKeyValuePair* attribute = packageNode->GetAttribute( index );
    while ( GUCEF_NULL != attribute )
    {
        const CORE::CString& name = attribute->first;
        if ( name != "Feed" && name != "ExternalPackageName" && name != "Version" )
            options[ name ] = attribute->second.AsString( CORE::CString::Empty, true );
        ++index;
        attribute = packageNode->GetAttribute( index );
    }

    if ( feedName.IsNULLOrEmpty() || externalPackageName.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPackageReference: <Package> element without a Feed and an ExternalPackageName" );
        Clear();
    }
    return true;
}

/*---------------------------------------------------------------------------*/

CORE::CICloneable*
CPackageReference::Clone( void ) const
{GUCEF_TRACE;

    return new CPackageReference( *this );
}

/*---------------------------------------------------------------------------*/

const CORE::CString&
CPackageReference::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

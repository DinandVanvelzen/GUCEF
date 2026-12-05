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

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#include "gucefASSETSTORE_CAssetTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetTarget::CAssetTarget( void )
    : CORE::CIDataNodeSerializable()
    , targetId()
    , area()
    , cookerId()
    , enabled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetTarget::~CAssetTarget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetTarget::Clear( void )
{GUCEF_TRACE;

    *this = CAssetTarget();
}

/*-------------------------------------------------------------------------*/

bool
CAssetTarget::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( targetId.IsNULLOrEmpty() )
        problem = "the target has no id";
    else
    if ( cookerId.IsNULLOrEmpty() )
        problem = "the target " + targetId + " names no cooker";
    else
    if ( area.IsNULLOrEmpty() || area.HasChar( '/' ) >= 0 || area.HasChar( '\\' ) >= 0 || !CAssetStoreSafeNames::IsSafeRelativeName( area ) )
        problem = "the target " + targetId + " has no area that is a single safe folder name";
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetTarget::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "targetId", targetId ) && success;
    success = domRootNode.SetAttribute( "area", area ) && success;
    success = domRootNode.SetAttribute( "cookerId", cookerId ) && success;
    success = domRootNode.SetAttribute( "enabled", enabled ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTarget::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetTarget defaults;
    targetId = domRootNode.GetAttributeValueOrChildValueByName( "targetId" ).AsString( defaults.targetId );
    area = domRootNode.GetAttributeValueOrChildValueByName( "area" ).AsString( defaults.area );
    cookerId = domRootNode.GetAttributeValueOrChildValueByName( "cookerId" ).AsString( defaults.cookerId );
    enabled = domRootNode.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( defaults.enabled, true );
    return !targetId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetTarget::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetTarget( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetTarget::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetTarget";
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

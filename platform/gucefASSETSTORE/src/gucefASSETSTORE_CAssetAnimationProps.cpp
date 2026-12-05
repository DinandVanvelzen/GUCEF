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

#include "gucefASSETSTORE_CAssetAnimationProps.h"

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

CAssetAnimationProps::CAssetAnimationProps( void )
    : CORE::CIDataNodeSerializable()
    , isSet( false )
    , lengthSeconds( 0.0 )
    , frameRate( 0.0 )
    , skeleton()
    , clipSpace()
    , rigProfile()
    , tags()
    , loop( false )
    , rootMotion()
    , additive()
    , sourceAssetId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAnimationProps::~CAssetAnimationProps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetAnimationProps::Clear( void )
{GUCEF_TRACE;

    *this = CAssetAnimationProps();
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationProps::Serialize( CORE::CDataNode& domRootNode                        ,
                                const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "isSet", isSet ) && success;
    success = domRootNode.SetAttribute( "lengthSeconds", CORE::CVariant( lengthSeconds ) ) && success;
    success = domRootNode.SetAttribute( "frameRate", CORE::CVariant( frameRate ) ) && success;
    success = domRootNode.SetAttribute( "skeleton", skeleton ) && success;
    if ( !clipSpace.IsNULLOrEmpty() )
    {
        success = domRootNode.SetAttribute( "clipSpace", clipSpace ) && success;
        success = domRootNode.SetAttribute( "rigProfile", rigProfile ) && success;
        success = domRootNode.SetValuesOfChildByName( "tags", tags ) && success;
        success = domRootNode.SetAttribute( "loop", loop ) && success;
        success = domRootNode.SetAttribute( "rootMotion", rootMotion ) && success;
        success = domRootNode.SetAttribute( "additive", additive ) && success;
        success = domRootNode.SetAttribute( "sourceAssetId", sourceAssetId ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationProps::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                  const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetAnimationProps defaults;
    isSet = domRootNode.GetAttributeValueOrChildValueByName( "isSet" ).AsBool( defaults.isSet, true );
    lengthSeconds = domRootNode.GetAttributeValueOrChildValueByName( "lengthSeconds" ).AsFloat64( defaults.lengthSeconds, true );
    frameRate = domRootNode.GetAttributeValueOrChildValueByName( "frameRate" ).AsFloat64( defaults.frameRate, true );
    skeleton = domRootNode.GetAttributeValueOrChildValueByName( "skeleton" ).AsString( defaults.skeleton );
    clipSpace = domRootNode.GetAttributeValueOrChildValueByName( "clipSpace" ).AsString( defaults.clipSpace );
    rigProfile = domRootNode.GetAttributeValueOrChildValueByName( "rigProfile" ).AsString( defaults.rigProfile );
    tags.clear();
    domRootNode.GetValuesOfChildByName( "tags", tags );
    loop = domRootNode.GetAttributeValueOrChildValueByName( "loop" ).AsBool( defaults.loop, true );
    rootMotion = domRootNode.GetAttributeValueOrChildValueByName( "rootMotion" ).AsString( defaults.rootMotion );
    additive = domRootNode.GetAttributeValueOrChildValueByName( "additive" ).AsString( defaults.additive );
    sourceAssetId = domRootNode.GetAttributeValueOrChildValueByName( "sourceAssetId" ).AsString( defaults.sourceAssetId );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetAnimationProps::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetAnimationProps( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetAnimationProps::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetAnimationProps";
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

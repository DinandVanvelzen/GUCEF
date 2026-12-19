/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#include "AssetConverterLib_CAssetPhysicalMaterial.h"
#define ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H ? */

#include "assetcookerOGRE_CPhysicalMaterialCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------*/

CPhysicalMaterialCook::CPhysicalMaterialCook( void )
    : CIDataObjectCookStep()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicalMaterialCook::~CPhysicalMaterialCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhysicalMaterialCook::GetKind( void ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CAssetDataObject::KindPhysicalMaterial;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhysicalMaterialCook::GetFileExtension( void ) const
{GUCEF_TRACE;

    return "gupphysmat";
}

/*-------------------------------------------------------------------------*/

bool
CPhysicalMaterialCook::Cook( const ASSETCONVERTER::CAssetDataObject& object, const CORE::CString& fileName, const CORE::CString::StringVector& references, CDataObjectCookContext& context )
{GUCEF_TRACE;

    if ( "gupphysmat" != object.payload.GetAttributeValueOrChildValueByName( "format" ).AsString() )
    {
        context.GetReport().AddError( SourceName, object.name, "the payload is not a physical material document" );
        return false;
    }
    ASSETCONVERTER::CAssetPhysicalMaterial material;
    material.Deserialize( object.payload );
    if ( material.name.IsNULLOrEmpty() )
        material.name = object.name;
    CORE::CString problem;
    if ( !material.IsValid( problem ) )
    {
        context.GetReport().AddError( SourceName, object.name, "the physical material is not valid: " + problem );
        return false;
    }
    CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );
    material.Serialize( document );
    return context.WriteDocument( fileName, document, references );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL: PhysicalMaterial assets as physical material data objects of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H ? */

#include "assetpluginUNREAL_CUnrealPhysicalMaterialConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealPhysicalMaterialConverter::AddToScene( CUnrealPackage& package                     ,
                                              UInt32 exportIndex                          ,
                                              const CORE::CString& sourcePath             ,
                                              ASSETCONVERTER::CAssetScene& scene          ,
                                              ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;
    CUnrealPhysicalMaterialReader reader;
    ASSETCONVERTER::CAssetPhysicalMaterial material;
    if ( !reader.Read( package, exportIndex, material ) )
    {
        report.AddError( "unreal", name, reader.GetError() );
        return false;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", name, reader.GetNotes()[ n ] );

    ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindPhysicalMaterial );
    object.m_className = "PhysicalMaterial";
    object.m_sourcePath = sourcePath;
    material.Serialize( object.m_payload );
    scene.m_dataObjects.push_back( object );
    report.AddInfo( "unreal", name, "Physical material: friction " + CORE::ToString( material.staticFriction ) + " static, " + CORE::ToString( material.dynamicFriction ) + " dynamic, restitution " +
                    CORE::ToString( material.restitution ) + ", density " + CORE::ToString( material.density ) + " kg/m3" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

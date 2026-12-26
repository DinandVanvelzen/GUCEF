/*
 *  assetpluginUNREAL: Enhanced Input assets as input binding data objects of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H
#include "assetpluginUNREAL_CUnrealInputConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H
#include "assetpluginUNREAL_CUnrealInputReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H ? */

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
CUnrealInputConverter::AddToScene( CUnrealPackage& package                     ,
                                   UInt32 exportIndex                          ,
                                   const CORE::CString& className              ,
                                   const CUnrealObjectPathResolver& resolver   ,
                                   const CORE::CString& sourcePath             ,
                                   ASSETCONVERTER::CAssetScene& scene          ,
                                   ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;
    CUnrealInputReader reader( package, resolver );
    INPUT::CInputBindingSet set;
    CORE::CString summary;

    if ( "InputAction" == className )
    {
        INPUT::CInputActionDefinition action;
        if ( !reader.ReadAction( exportIndex, action, set ) )
        {
            report.AddError( "unreal", name, reader.GetError() );
            return false;
        }
        set.AddAction( action );
        summary = "Input action " + INPUT::CInputActionDefinition::ValueTypeToString( action.valueType ) + " with " + CORE::UInt32ToString( (UInt32) action.modifiers.size() ) +
                  " modifiers and " + CORE::UInt32ToString( (UInt32) action.triggers.size() ) + " triggers";
    }
    else
    {
        INPUT::CInputMappingContext context;
        if ( !reader.ReadContext( exportIndex, context, set ) )
        {
            report.AddError( "unreal", name, reader.GetError() );
            return false;
        }
        set.AddContext( context );
        summary = "Input mapping context with " + CORE::UInt32ToString( (UInt32) context.mappings.size() ) + " mappings of " + CORE::UInt32ToString( (UInt32) set.GetActions().size() ) + " actions";
    }

    ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindInputActions );
    object.m_className = className;
    object.m_sourcePath = sourcePath;
    if ( !set.SaveConfig( object.m_payload ) )
    {
        report.AddError( "unreal", name, "The input bindings are not consistent and cannot be written" );
        return false;
    }
    object.m_references = reader.GetReferences();

    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", name, reader.GetNotes()[ n ] );
    if ( reader.GetUnknownKeyCount() > 0 )
        report.AddWarning( "unreal", name, CORE::UInt32ToString( reader.GetUnknownKeyCount() ) + " mappings have a key that is not known: kept as control paths of the device unreal" );
    if ( reader.GetDevicelessKeyCount() > 0 )
        report.AddInfo( "unreal", name, CORE::UInt32ToString( reader.GetDevicelessKeyCount() ) + " mappings have a key of a device that has no input driver yet (xr, gestures): kept as control paths" );
    report.AddInfo( "unreal", name, summary );
    scene.m_dataObjects.push_back( object );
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

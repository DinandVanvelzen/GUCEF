/*
 *  assetpluginUNREAL: Reads a RigVMLink export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H
#include "assetpluginUNREAL_CUnrealRigVMLinkReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H ? */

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
CUnrealRigVMLinkReader::Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& source, CORE::CString& target )
{GUCEF_TRACE;

    source = CORE::CString::Empty;
    target = CORE::CString::Empty;
    if ( exportIndex >= package.GetExports().size() )
        return false;

    // the stored form is the two strings from the first byte of the export; a form with a tag list in front of them is
    // tried when the first one does not use the export exactly
    for ( UInt32 attempt=0; attempt<2; ++attempt )
    {
        CUnrealArchiveReader reader;
        if ( !package.OpenExportRange( exportIndex, reader ) )
            return false;
        const UInt64 end = reader.GetEnd();
        if ( 1 == attempt )
        {
            if ( package.GetVersions().IsAtLeast( UE5_PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION ) )
            {
                const UInt8 control = reader.ReadUInt8();
                if ( control & UE_TAGEXT_OVERRIDABLE_INFORMATION )
                    reader.ReadUInt8();
            }
            CORE::CDataNode ignored( "link" );
            CUnrealPropertyReader properties( package );
            if ( reader.HasError() || !properties.ReadTagList( reader, ignored ) )
                return false;
        }
        CORE::CString from;
        CORE::CString to;
        const bool ok = reader.ReadString( from ) && reader.ReadString( to ) && !reader.HasError();
        if ( ok && reader.GetPosition() == end && !from.IsNULLOrEmpty() && !to.IsNULLOrEmpty() )
        {
            source = from;
            target = to;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

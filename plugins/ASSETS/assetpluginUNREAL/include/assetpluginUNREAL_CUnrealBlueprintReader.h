/*
 *  assetpluginUNREAL: Reads a Blueprint export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a Blueprint: the properties of the Blueprint export, its SimpleConstructionScript (the component tree, parent first), the
 *  templates of the components, the class default object and the counts of the graph nodes.
 *
 *  STUB: filled in by the sub work package WS3f. Until then Read() fails with the error "not implemented".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlueprintReader
{
    public:

    CUnrealBlueprintReader( void );

    bool Read( CUnrealPackage& package, UInt32 blueprintExport, CUnrealBlueprint& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealBlueprintReader( const CUnrealBlueprintReader& src );            /**< not implemented */
    CUnrealBlueprintReader& operator=( const CUnrealBlueprintReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

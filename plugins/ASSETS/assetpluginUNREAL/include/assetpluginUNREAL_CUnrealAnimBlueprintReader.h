/*
 *  assetpluginUNREAL: Reads an AnimBlueprint export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealAnimBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H ? */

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
 *  Reads an AnimBlueprint: the variables and the values of the class default object, the AnimGraph with its pose nodes, the state machines with their states and transitions, the rule graphs of the transitions and the compiled state machines of the generated class.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimBlueprintReader
{
    public:

    CUnrealAnimBlueprintReader( void );

    bool Read( CUnrealPackage& package, UInt32 animBlueprintExport, CUnrealAnimBlueprint& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealAnimBlueprintReader( const CUnrealAnimBlueprintReader& src );            /**< not implemented */
    CUnrealAnimBlueprintReader& operator=( const CUnrealAnimBlueprintReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H ? */

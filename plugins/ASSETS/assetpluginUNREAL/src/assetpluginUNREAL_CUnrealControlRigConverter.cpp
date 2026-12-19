/*
 *  assetpluginUNREAL: Converts a Control Rig of Unreal into a rig program of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H
#include "assetpluginUNREAL_CUnrealControlRigConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#include "assetpluginUNREAL_CUnrealRigProgramCompiler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#include "assetpluginUNREAL_CUnrealRigConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H ? */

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

/** The number of children of a member of the document, 0 when it is absent */
static UInt32
CountMembers( const CORE::CDataNode& document, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* member = document.FindChild( name );
    return GUCEF_NULL == member ? 0 : member->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealControlRigConverter::AddToScene( CUnrealPackage& package, const CUnrealRigVMModel& model, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    (void) package;
    ASSETCONVERTER::CAssetRigDocument program;
    CORE::CString::StringVector unsupported;
    CORE::CString::StringVector notes;
    CORE::CString error;
    if ( !CUnrealRigProgramCompiler::Compile( model, program, unsupported, notes, error ) )
    {
        report.AddSkipped( "unreal", model.name, "Class ControlRigBlueprint: " + error );
        return false;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( "unreal", model.name, notes[ n ] );
    if ( !unsupported.empty() )
    {
        CORE::CString list;
        for ( size_t u=0; u<unsupported.size(); ++u )
            list += ( 0 == u ? CORE::CString::Empty : CORE::CString( ", " ) ) + unsupported[ u ];
        report.AddApproximation( "unreal", model.name, "the Control Rig uses " + CORE::UInt32ToString( (UInt32) unsupported.size() ) + " units that the runtime does not have: " + list + "; the nodes stay in the program and the rig does not run until they exist" );
    }
    if ( !CUnrealRigConverter::AddToScene( program, resolver, scene, report ) )
        return false;
    const CORE::CDataNode* events = program.document.FindChild( "events" );
    CORE::CString runs;
    if ( GUCEF_NULL != events )
        for ( const CORE::CDataNode* event = events->GetFirstChild(); GUCEF_NULL != event; event = event->GetNext() )
            runs += ( runs.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + event->GetName() + " " + CORE::UInt32ToString( event->GetNrOfDirectChildNodes() ) + " nodes";
    report.AddInfo( "unreal", model.name, "Control Rig: " + CORE::UInt32ToString( CountMembers( program.document, "nodes" ) ) + " program nodes, " +
                    CORE::UInt32ToString( CountMembers( program.document, "variables" ) ) + " variables, events " + ( runs.IsNULLOrEmpty() ? CORE::CString( "none" ) : runs ) );
    return true;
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

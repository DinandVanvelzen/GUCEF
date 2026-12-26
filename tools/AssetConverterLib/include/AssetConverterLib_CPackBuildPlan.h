/*
 *  AssetConverterLib: the plan of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H
#include "AssetConverterLib_CPackBuildPlanOutput.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a build does and why. The user interface shows the plan that a build runs, so both say the same. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlan
{
    public:

    CPackBuildPlan( void );

    const CORE::CString& GetProjectRevision( void ) const { return m_projectRevision; }
    void SetProjectRevision( const CORE::CString& value ) { m_projectRevision = value; }

    UInt32 GetPlannerVersion( void ) const { return m_plannerVersion; }
    void SetPlannerVersion( UInt32 value ) { m_plannerVersion = value; }

    /** Each after the steps it needs */
    const TPackBuildStepVector& GetSteps( void ) const { return m_steps; }
    TPackBuildStepVector& GetSteps( void ) { return m_steps; }

    const TPackBuildPlanOutputVector& GetOutputs( void ) const { return m_outputs; }
    TPackBuildPlanOutputVector& GetOutputs( void ) { return m_outputs; }

    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }

    /** An attribute per item: its status */
    const CORE::CDataNode& GetItemStates( void ) const { return m_itemStates; }
    CORE::CDataNode& GetItemStates( void ) { return m_itemStates; }
    void SetItemStates( const CORE::CDataNode& value ) { m_itemStates = value; }

    const CPackBuildStep* FindStep( const CORE::CString& stepId ) const;

    /** Whether there is no problem that stops the build */
    bool CanRun( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_projectRevision;
    UInt32 m_plannerVersion;
    TPackBuildStepVector m_steps;
    TPackBuildPlanOutputVector m_outputs;
    TPackProjectProblemVector m_problems;
    CORE::CDataNode m_itemStates;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

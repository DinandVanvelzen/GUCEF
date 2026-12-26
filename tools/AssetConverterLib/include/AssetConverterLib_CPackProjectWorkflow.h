/*
 *  AssetConverterLib: the projected workflow of an item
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H
#define ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H
#include "AssetConverterLib_CPackProjectWorkflowStep.h"
#define ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWBRANCH_H
#include "AssetConverterLib_CPackProjectWorkflowBranch.h"
#define ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWBRANCH_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWBRANCH_H ? */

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

/**
 *  The projected workflow of an item: the steps that all variants share, and a branch for each group of variants with
 *  equal further steps. It holds no state of a machine.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectWorkflow : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectWorkflow" */

    CPackProjectWorkflow( void );

    UInt32 GetPlannerVersion( void ) const { return m_plannerVersion; }
    void SetPlannerVersion( UInt32 value ) { m_plannerVersion = value; }

    const TPackProjectWorkflowStepVector& GetTrunk( void ) const { return m_trunk; }
    TPackProjectWorkflowStepVector& GetTrunk( void ) { return m_trunk; }

    const TPackProjectWorkflowBranchVector& GetBranches( void ) const { return m_branches; }
    TPackProjectWorkflowBranchVector& GetBranches( void ) { return m_branches; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectWorkflow() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    UInt32 m_plannerVersion;
    TPackProjectWorkflowStepVector m_trunk;
    TPackProjectWorkflowBranchVector m_branches;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H ? */

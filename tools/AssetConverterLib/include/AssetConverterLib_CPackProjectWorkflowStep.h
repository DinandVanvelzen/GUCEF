/*
 *  AssetConverterLib: a projected step of the workflow of an item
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H
#define ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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

/** a projected step of the workflow of an item */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectWorkflowStep : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectWorkflowStep" */

    CPackProjectWorkflowStep( void );

    /** Unique in the workflow */
    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    /** "op": one of the names of CPackBuildStep */
    const CORE::CString& GetOperation( void ) const { return m_operation; }
    void SetOperation( const CORE::CString& value ) { m_operation = value; }

    /** The ids of the steps whose results it takes */
    const CORE::CString::StringVector& GetInputs( void ) const { return m_inputs; }
    CORE::CString::StringVector& GetInputs( void ) { return m_inputs; }

    /** The members of the step that belong to its operation */
    const CORE::CDataNode& GetSettings( void ) const { return m_settings; }
    CORE::CDataNode& GetSettings( void ) { return m_settings; }
    void SetSettings( const CORE::CDataNode& value ) { m_settings = value; }

    /** A person set the settings; planning keeps them */
    bool IsPinned( void ) const { return m_pinned; }
    void SetIsPinned( bool value ) { m_pinned = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectWorkflowStep() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_operation;
    CORE::CString::StringVector m_inputs;
    CORE::CDataNode m_settings;
    bool m_pinned;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectWorkflowStep > TPackProjectWorkflowStepVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTWORKFLOWSTEP_H ? */

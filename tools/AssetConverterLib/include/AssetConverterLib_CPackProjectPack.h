/*
 *  AssetConverterLib: a pack of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#define ASSETCONVERTERLIB_CPACKPROJECTPACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H
#include "AssetConverterLib_CPackProjectOutput.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H ? */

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

/** a pack of a pack project */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectPack : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectPack" */

    CPackProjectPack( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    /** Selectors of the variants the pack is built for */
    const CORE::CString::StringVector& GetVariants( void ) const { return m_variants; }
    CORE::CString::StringVector& GetVariants( void ) { return m_variants; }

    /** The name of the file, with {project}, {pack}, {target} and {variant} */
    const CORE::CString& GetOutputName( void ) const { return m_outputName; }
    void SetOutputName( const CORE::CString& value ) { m_outputName = value; }

    /** The pack configuration as it stands in the project, with "extends" for a preset (CPackBuildConfigurationResolver) */
    const CORE::CDataNode& GetConfiguration( void ) const { return m_configuration; }
    CORE::CDataNode& GetConfiguration( void ) { return m_configuration; }
    void SetConfiguration( const CORE::CDataNode& value ) { m_configuration = value; }

    const TPackProjectOutputVector& GetOutputs( void ) const { return m_outputs; }
    TPackProjectOutputVector& GetOutputs( void ) { return m_outputs; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectPack() GUCEF_VIRTUAL_OVERRIDE;

    bool IsBuiltFor( const CORE::CString& target, const CORE::CString& variant ) const;

    CORE::CString MakeOutputName( const CORE::CString& project, const CORE::CString& target, const CORE::CString& variant ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString::StringVector m_variants;
    CORE::CString m_outputName;
    CORE::CDataNode m_configuration;
    TPackProjectOutputVector m_outputs;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectPack > TPackProjectPackVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTPACK_H ? */

/*
 *  AssetConverterLib: where an item of a pack project goes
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#define ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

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
 *  Where an item goes: a pack, a path in it and the wanted format, for all variants or for those the selector names. For
 *  one pack the most specific selector that matches applies.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectPlacement : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatAuto;   /**< the profile decides */
    static const CORE::CString FormatCopy;   /**< the bytes of the picked stage */
    static const CORE::CString FormatEngine;   /**< the native output of the cooker of the variant's engine */
    static const CORE::CString FormatIntermediate;   /**< a file of the intermediate that the engine reads as it is: the one with the name or, when there is only one, the ending of the place */
    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectPlacement" */

    CPackProjectPlacement( void );

    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    const CORE::CString& GetPath( void ) const { return m_path; }
    CORE::CString& GetPath( void ) { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    /** "auto", "copy", "engine", "intermediate", "<codec>" or "<container>:<encoding>" */
    const CORE::CString& GetFormat( void ) const { return m_format; }
    CORE::CString& GetFormat( void ) { return m_format; }
    void SetFormat( const CORE::CString& value ) { m_format = value; }

    const CPackProjectVariantSelector& GetVariants( void ) const { return m_variants; }
    CPackProjectVariantSelector& GetVariants( void ) { return m_variants; }
    void SetVariants( const CPackProjectVariantSelector& value ) { m_variants = value; }

    /** Leaves the item out of the variants */
    bool IsExcluded( void ) const { return m_exclude; }
    void SetIsExcluded( bool value ) { m_exclude = value; }

    /** Of several placements of one source, the one that references lead to */
    bool IsPrimary( void ) const { return m_primary; }
    void SetIsPrimary( bool value ) { m_primary = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectPlacement() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_packId;
    CORE::CString m_path;
    CORE::CString m_format;
    CPackProjectVariantSelector m_variants;
    bool m_exclude;
    bool m_primary;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectPlacement > TPackProjectPlacementVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H ? */

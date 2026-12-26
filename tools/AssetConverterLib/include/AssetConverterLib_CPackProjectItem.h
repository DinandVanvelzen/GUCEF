/*
 *  AssetConverterLib: an item of the list of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#include "AssetConverterLib_CPackProjectPlacement.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEPART_H
#include "AssetConverterLib_CSurfacePart.h"
#define ASSETCONVERTERLIB_CSURFACEPART_H
#endif /* ASSETCONVERTERLIB_CSURFACEPART_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H
#include "AssetConverterLib_CPackProjectWorkflow.h"
#define ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTWORKFLOW_H ? */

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

/** Something the product needs: its type, where it goes, and its source once one is chosen. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectItem : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectItem" */

    CPackProjectItem( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    /** A kind id of CAssetKindRegistry */
    const CORE::CString& GetType( void ) const { return m_type; }
    void SetType( const CORE::CString& value ) { m_type = value; }

    bool IsRequired( void ) const { return m_required; }
    void SetIsRequired( bool value ) { m_required = value; }

    /** A hint for the conversion: "ui", "normalmap", "music", "effect", "speech"; empty for none */
    const CORE::CString& GetUsage( void ) const { return m_usage; }
    void SetUsage( const CORE::CString& value ) { m_usage = value; }

    const CORE::CString& GetNotes( void ) const { return m_notes; }
    void SetNotes( const CORE::CString& value ) { m_notes = value; }

    const TPackProjectPlacementVector& GetPlacements( void ) const { return m_placements; }
    TPackProjectPlacementVector& GetPlacements( void ) { return m_placements; }
    void SetPlacements( const TPackProjectPlacementVector& value ) { m_placements = value; }

    const CPackProjectLink& GetLink( void ) const { return m_link; }
    CPackProjectLink& GetLink( void ) { return m_link; }
    void SetLink( const CPackProjectLink& value ) { m_link = value; }

    const CPackProjectWorkflow& GetWorkflow( void ) const { return m_workflow; }
    CPackProjectWorkflow& GetWorkflow( void ) { return m_workflow; }
    void SetWorkflow( const CPackProjectWorkflow& value ) { m_workflow = value; }

    /** The parts of a model with their importance, for a conversion that reduces it or bakes its surface (CSurfaceImportance); empty for the usual ones */
    const CSurfacePart::TPartVector& GetParts( void ) const { return m_parts; }
    void SetParts( const CSurfacePart::TPartVector& value ) { m_parts = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectItem() GUCEF_VIRTUAL_OVERRIDE;

    /** The placement that applies for a pack and a variant, NULL when there is none or it is excluded */
    const CPackProjectPlacement* FindPlacement( const CORE::CString& packId, const CORE::CString& target, const CORE::CString& variant ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_type;
    bool m_required;
    CORE::CString m_usage;
    CORE::CString m_notes;
    TPackProjectPlacementVector m_placements;
    CPackProjectLink m_link;
    CPackProjectWorkflow m_workflow;
    CSurfacePart::TPartVector m_parts;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectItem > TPackProjectItemVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

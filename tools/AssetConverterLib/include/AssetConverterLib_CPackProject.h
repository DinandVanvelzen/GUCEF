/*
 *  AssetConverterLib: a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#define ASSETCONVERTERLIB_CPACKPROJECT_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#include "AssetConverterLib_CPackProjectLicence.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H
#include "AssetConverterLib_CPackProjectMount.h"
#define ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTARGET_H
#include "AssetConverterLib_CPackProjectTarget.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTARGET_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTARGET_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#include "AssetConverterLib_CPackProjectPack.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPACK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#include "AssetConverterLib_CPackProjectIndex.h"
#define ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#include "AssetConverterLib_CPackProjectSavedLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSAVEDLINK_H ? */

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

class CPackProjectVariant;

/*-------------------------------------------------------------------------*/

/**
 *  The project of the packs of a product: targets with variants, packs, the list of items with their places and sources,
 *  declared index files and links saved for later. An output is a pack for a variant.
 *
 *  The document is JSON ("format": "gucef-pack-project"). Members that this version does not know are kept and written
 *  back. Members are written in the order of their names, the entries of 'items' in the order of their ids.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProject : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 FormatVersion = 1;
    static const CORE::CString FileExtension;
    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProject" */

    CPackProject( void );

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    /** 32 hex digits */
    const CORE::CString& GetTitleId( void ) const { return m_titleId; }
    CORE::CString& GetTitleId( void ) { return m_titleId; }
    void SetTitleId( const CORE::CString& value ) { m_titleId = value; }

    /** 0 takes the limit of the user */
    UInt64 GetCacheLimitInBytes( void ) const { return m_cacheLimitInBytes; }
    void SetCacheLimitInBytes( UInt64 value ) { m_cacheLimitInBytes = value; }

    /** Of the files of the folder mounts, for a publication */
    const CPackProjectLicence& GetLicence( void ) const { return m_licence; }
    CPackProjectLicence& GetLicence( void ) { return m_licence; }

    const TPackProjectMountVector& GetMounts( void ) const { return m_mounts; }
    TPackProjectMountVector& GetMounts( void ) { return m_mounts; }
    void SetMounts( const TPackProjectMountVector& value ) { m_mounts = value; }

    const TPackProjectTargetVector& GetTargets( void ) const { return m_targets; }
    TPackProjectTargetVector& GetTargets( void ) { return m_targets; }
    void SetTargets( const TPackProjectTargetVector& value ) { m_targets = value; }

    const TPackProjectPackVector& GetPacks( void ) const { return m_packs; }
    TPackProjectPackVector& GetPacks( void ) { return m_packs; }
    void SetPacks( const TPackProjectPackVector& value ) { m_packs = value; }

    const TPackProjectItemVector& GetItems( void ) const { return m_items; }
    TPackProjectItemVector& GetItems( void ) { return m_items; }

    const TPackProjectIndexVector& GetIndexes( void ) const { return m_indexes; }
    TPackProjectIndexVector& GetIndexes( void ) { return m_indexes; }
    void SetIndexes( const TPackProjectIndexVector& value ) { m_indexes = value; }

    const TPackProjectSavedLinkVector& GetSaved( void ) const { return m_saved; }
    TPackProjectSavedLinkVector& GetSaved( void ) { return m_saved; }
    void SetSaved( const TPackProjectSavedLinkVector& value ) { m_saved = value; }

    /** Per item id the moved nodes and notes of its diagram; not read by a build */
    const CORE::CDataNode& GetDiagrams( void ) const { return m_diagrams; }
    CORE::CDataNode& GetDiagrams( void ) { return m_diagrams; }
    void SetDiagrams( const CORE::CDataNode& value ) { m_diagrams = value; }

    /** How the product looks at its models: "pixelSizeAtNearest" in metres (CCookProfile::pixelSizeAtNearest), for every cook that has no value of its own */
    const CORE::CDataNode& GetView( void ) const { return m_view; }
    CORE::CDataNode& GetView( void ) { return m_view; }
    void SetView( const CORE::CDataNode& value ) { m_view = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    CORE::CDataNode& GetUnknownMembers( void ) { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProject() GUCEF_VIRTUAL_OVERRIDE;

    void Clear( void );

    const CPackProjectItem* FindItem( const CORE::CString& itemId ) const;

    CPackProjectItem* FindItem( const CORE::CString& itemId );

    const CPackProjectPack* FindPack( const CORE::CString& packId ) const;

    const CPackProjectVariant* FindVariant( const CORE::CString& target, const CORE::CString& variant ) const;

    /** "<target>/<variant>" of every variant, in the order of the document */
    void GetVariantNames( CORE::CString::StringVector& names ) const;

    /** Ids, selectors, paths and conflicts of places; what a schema cannot say */
    void Validate( TPackProjectProblemVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  How the classes of the project document read and write their members. A member that is absent reads as the fallback,
     *  and an empty text, list or object is not written.
     */

    static CORE::CString ReadText( const CORE::CDataNode& node, const CORE::CString& name );

    static bool ReadFlag( const CORE::CDataNode& node, const CORE::CString& name, bool fallback );

    static UInt64 ReadNumber( const CORE::CDataNode& node, const CORE::CString& name, UInt64 fallback );

    static void ReadTextList( const CORE::CDataNode& node, const CORE::CString& name, CORE::CString::StringVector& values );

    static void ReadObject( const CORE::CDataNode& node, const CORE::CString& name, CORE::CDataNode& object );

    /** 'knownNames' lists the members of the version, separated by commas; every other member ends up in 'unknownMembers' */
    static void ReadUnknown( const CORE::CDataNode& node, const CORE::CString& knownNames, CORE::CDataNode& unknownMembers );

    static void WriteText( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString& value );

    static void WriteTextList( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values );

    static void WriteObject( CORE::CDataNode& node, const CORE::CString& name, const CORE::CDataNode& object );

    static void WriteUnknown( CORE::CDataNode& node, const CORE::CDataNode& unknownMembers, const CORE::CString& exceptNames = CORE::CString::Empty );

    static bool HasMembers( const CORE::CDataNode& object );

    template < class T >
    static bool
    ReadArray( const CORE::CDataNode& node, const CORE::CString& name, GUCEF::vector< T >& entries, const CORE::CDataNodeSerializableSettings& settings )
    {
        entries.clear();
        const CORE::CDataNode* array = node.FindChild( name );
        if ( GUCEF_NULL == array )
            return true;
        bool success = true;
        CORE::CDataNode::const_iterator i = array->ConstBegin();
        while ( i != array->ConstEnd() )
        {
            entries.push_back( T() );
            success = entries.back().Deserialize( *(*i), settings ) && success;
            ++i;
        }
        return success;
    }

    template < class T >
    static bool
    WriteArray( CORE::CDataNode& node, const CORE::CString& name, const GUCEF::vector< T >& entries, const CORE::CDataNodeSerializableSettings& settings )
    {
        if ( entries.empty() )
            return true;
        CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
        bool success = true;
        for ( size_t i=0; i<entries.size(); ++i )
            success = entries[ i ].Serialize( *array->AddChild( CORE::CString::Empty ), settings ) && success;
        return success;
    }

    private:

    CORE::CString m_name;
    CORE::CString m_titleId;
    UInt64 m_cacheLimitInBytes;
    CPackProjectLicence m_licence;
    TPackProjectMountVector m_mounts;
    TPackProjectTargetVector m_targets;
    TPackProjectPackVector m_packs;
    TPackProjectItemVector m_items;
    TPackProjectIndexVector m_indexes;
    TPackProjectSavedLinkVector m_saved;
    CORE::CDataNode m_diagrams;
    CORE::CDataNode m_view;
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

#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

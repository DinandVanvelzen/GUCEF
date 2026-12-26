/*
 *  AssetConverterLib: the source of an item of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H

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

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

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
 *  The source of an item: the original it was traced to, and what the person picked. The original decides the build; what
 *  was picked tells which asset was meant.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectLink : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPackProjectLink" */

    CPackProjectLink( void );

    /** The mount of the original */
    const CORE::CString& GetMount( void ) const { return m_mount; }
    void SetMount( const CORE::CString& value ) { m_mount = value; }

    /** The pack in a store, empty for a file outside of one */
    const CORE::CString& GetSourcePack( void ) const { return m_sourcePack; }
    CORE::CString& GetSourcePack( void ) { return m_sourcePack; }
    void SetSourcePack( const CORE::CString& value ) { m_sourcePack = value; }

    /** The path of the original below the source pack or the mount */
    const CORE::CString& GetAssetPath( void ) const { return m_assetPath; }
    CORE::CString& GetAssetPath( void ) { return m_assetPath; }
    void SetAssetPath( const CORE::CString& value ) { m_assetPath = value; }

    /** 64 lower case hex digits */
    const CORE::CString& GetSha256( void ) const { return m_sha256; }
    CORE::CString& GetSha256( void ) { return m_sha256; }
    void SetSha256( const CORE::CString& value ) { m_sha256 = value; }

    /** The revision in the store, 0 for none */
    UInt64 GetRevision( void ) const { return m_revision; }
    void SetRevision( UInt64 value ) { m_revision = value; }

    TPackAssetStage GetPickedStage( void ) const { return m_pickedStage; }
    void SetPickedStage( TPackAssetStage value ) { m_pickedStage = value; }

    /** The cook target of a cooked pick */
    const CORE::CString& GetPickedTarget( void ) const { return m_pickedTarget; }
    CORE::CString& GetPickedTarget( void ) { return m_pickedTarget; }
    void SetPickedTarget( const CORE::CString& value ) { m_pickedTarget = value; }

    const CORE::CString& GetPickedPath( void ) const { return m_pickedPath; }
    void SetPickedPath( const CORE::CString& value ) { m_pickedPath = value; }

    /** The picked bytes are used as they are */
    bool IsExactFile( void ) const { return m_exactFile; }
    void SetIsExactFile( bool value ) { m_exactFile = value; }

    /** The mount of the picked file when that is another one than that of the original: the file is made from the original by something outside of the project. Empty for the same mount */
    const CORE::CString& GetPickedMount( void ) const { return m_pickedMount; }
    void SetPickedMount( const CORE::CString& value ) { m_pickedMount = value; }

    /** The digest of the picked content when it is in another mount; that of the original is GetSha256() */
    const CORE::CString& GetPickedSha256( void ) const { return m_pickedSha256; }
    void SetPickedSha256( const CORE::CString& value ) { m_pickedSha256 = value; }

    /** What is picked is a folder with everything in it. Its digest is that of the names and the digests of its files */
    bool IsFolder( void ) const { return m_folder; }
    void SetIsFolder( bool value ) { m_folder = value; }

    /** The files that are left out of a folder: names or paths below it, "*" and "?" free */
    const CORE::CString::StringVector& GetWithout( void ) const { return m_without; }
    void SetWithout( const CORE::CString::StringVector& value ) { m_without = value; }

    /** The picked content of another mount as a link of its own; false when it is in the mount of the original */
    bool GetPickedLink( CPackProjectLink& link ) const;

    /** The source path of a table that could not be resolved on this machine */
    const CORE::CString& GetUnresolvedPath( void ) const { return m_unresolvedPath; }
    void SetUnresolvedPath( const CORE::CString& value ) { m_unresolvedPath = value; }

    /** Information, never a condition */
    const CORE::CString& GetLicence( void ) const { return m_licence; }
    void SetLicence( const CORE::CString& value ) { m_licence = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPackProjectLink() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether there is a traced original */
    bool IsLinked( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_mount;
    CORE::CString m_sourcePack;
    CORE::CString m_assetPath;
    CORE::CString m_sha256;
    UInt64 m_revision;
    TPackAssetStage m_pickedStage;
    CORE::CString m_pickedTarget;
    CORE::CString m_pickedPath;
    bool m_exactFile;
    CORE::CString m_pickedMount;
    CORE::CString m_pickedSha256;
    bool m_folder;
    CORE::CString::StringVector m_without;
    CORE::CString m_unresolvedPath;
    CORE::CString m_licence;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectLink > TPackProjectLinkVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

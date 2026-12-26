/*
 *  AssetConverterLib: the description of a class of devices for pack builds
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

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H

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

/**
 *  What a class of devices is and which formats suit it. 'facts', 'defaults', 'ratios' and 'sources' are the members of
 *  the document as they stand; CPlatformProfileResolver gives effective values.
 *
 *  The document is JSON ("format": "gucef-platform-profile") with the ending .platformprofile.json.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPlatformProfile : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 FormatVersion = 1;
    static const CORE::CString FileExtension;
    static const CORE::CString EngineNone;   /**< an engine for which nothing is cooked */
    static const CORE::CString ClassTypeName;   /**< "GUCEF::ASSETCONVERTER::CPlatformProfile" */

    CPlatformProfile( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    /** The id of the parent, empty for none */
    const CORE::CString& GetExtends( void ) const { return m_extends; }
    void SetExtends( const CORE::CString& value ) { m_extends = value; }

    const CORE::CString& GetDisplayName( void ) const { return m_displayName; }
    void SetDisplayName( const CORE::CString& value ) { m_displayName = value; }

    /** "class": phone, tablet, web, pc, handheld, console, headless */
    const CORE::CString& GetDeviceClass( void ) const { return m_deviceClass; }
    void SetDeviceClass( const CORE::CString& value ) { m_deviceClass = value; }

    /** Low, mid, high; empty for a fixed device */
    const CORE::CString& GetTier( void ) const { return m_tier; }
    void SetTier( const CORE::CString& value ) { m_tier = value; }

    UInt32 GetYear( void ) const { return m_year; }
    void SetYear( UInt32 value ) { m_year = value; }

    const CORE::CString::StringVector& GetPlatforms( void ) const { return m_platforms; }
    void SetPlatforms( const CORE::CString::StringVector& value ) { m_platforms = value; }

    const CORE::CString::StringVector& GetArchitectures( void ) const { return m_architectures; }
    void SetArchitectures( const CORE::CString::StringVector& value ) { m_architectures = value; }

    /** There is no port of the framework for the platform */
    bool IsAuthoringOnly( void ) const { return m_authoringOnly; }
    void SetIsAuthoringOnly( bool value ) { m_authoringOnly = value; }

    /** A profile that others extend and that cannot be selected */
    bool IsBase( void ) const { return m_isBase; }
    void SetIsBase( bool value ) { m_isBase = value; }

    const CORE::CDataNode& GetFacts( void ) const { return m_facts; }
    CORE::CDataNode& GetFacts( void ) { return m_facts; }
    void SetFacts( const CORE::CDataNode& value ) { m_facts = value; }

    const CORE::CDataNode& GetDefaults( void ) const { return m_defaults; }
    CORE::CDataNode& GetDefaults( void ) { return m_defaults; }
    void SetDefaults( const CORE::CDataNode& value ) { m_defaults = value; }

    const CORE::CDataNode& GetRatios( void ) const { return m_ratios; }
    CORE::CDataNode& GetRatios( void ) { return m_ratios; }
    void SetRatios( const CORE::CDataNode& value ) { m_ratios = value; }

    const CORE::CDataNode& GetSources( void ) const { return m_sources; }
    CORE::CDataNode& GetSources( void ) { return m_sources; }
    void SetSources( const CORE::CDataNode& value ) { m_sources = value; }

    /** The file it was loaded from; not part of the document */
    const CORE::CString& GetFile( void ) const { return m_file; }
    void SetFile( const CORE::CString& value ) { m_file = value; }

    const CORE::CDataNode& GetUnknownMembers( void ) const { return m_unknownMembers; }
    CORE::CDataNode& GetUnknownMembers( void ) { return m_unknownMembers; }
    void SetUnknownMembers( const CORE::CDataNode& value ) { m_unknownMembers = value; }

    virtual ~CPlatformProfile() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_extends;
    CORE::CString m_displayName;
    CORE::CString m_deviceClass;
    CORE::CString m_tier;
    UInt32 m_year;
    CORE::CString::StringVector m_platforms;
    CORE::CString::StringVector m_architectures;
    bool m_authoringOnly;
    bool m_isBase;
    CORE::CDataNode m_facts;
    CORE::CDataNode m_defaults;
    CORE::CDataNode m_ratios;
    CORE::CDataNode m_sources;
    CORE::CString m_file;
    CORE::CDataNode m_unknownMembers;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPlatformProfile > TPlatformProfileVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

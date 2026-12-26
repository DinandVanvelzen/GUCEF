/*
 *  AssetConverterLib: the resolved configuration of an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H
#include "AssetConverterLib_CPackBuildCompressionRule.h"
#define ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#include "AssetConverterLib_CPackBuildSecurityConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H ? */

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
 *  The settings of an output that do not depend on the list of items. The names are neutral: only the class that writes a
 *  pack format knows how they map to it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildConfiguration
{
    public:

    CPackBuildConfiguration( void );

    const CORE::CString& GetPackName( void ) const { return m_packName; }
    void SetPackName( const CORE::CString& value ) { m_packName = value; }

    /** 32 hex digits */
    const CORE::CString& GetTitleId( void ) const { return m_titleId; }
    void SetTitleId( const CORE::CString& value ) { m_titleId = value; }

    /** 32 hex digits */
    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    UInt64 GetGeneration( void ) const { return m_generation; }
    void SetGeneration( UInt64 value ) { m_generation = value; }

    const CORE::CString& GetCreator( void ) const { return m_creator; }
    void SetCreator( const CORE::CString& value ) { m_creator = value; }

    /** A name of an output (CPackBuildRun::CreateOutput()): "guppack" or "folder" */
    const CORE::CString& GetOutputKind( void ) const { return m_outputKind; }
    void SetOutputKind( const CORE::CString& value ) { m_outputKind = value; }

    /** 0 for one file */
    UInt64 GetMaxVolumeSize( void ) const { return m_maxVolumeSize; }
    void SetMaxVolumeSize( UInt64 value ) { m_maxVolumeSize = value; }

    /** 14 to 20 */
    UInt32 GetBlockSizeLog2( void ) const { return m_blockSizeLog2; }
    void SetBlockSizeLog2( UInt32 value ) { m_blockSizeLog2 = value; }

    /** In bytes, a power of two from 512 to 2097152; 0 takes that of the format */
    UInt32 GetAlignment( void ) const { return m_alignment; }
    void SetAlignment( UInt32 value ) { m_alignment = value; }

    bool UsesSolidSmallEntries( void ) const { return m_solidSmallEntries; }
    void SetUsesSolidSmallEntries( bool value ) { m_solidSmallEntries = value; }

    bool UsesContentDefinedChunks( void ) const { return m_contentDefinedChunks; }
    void SetUsesContentDefinedChunks( bool value ) { m_contentDefinedChunks = value; }

    const CORE::CString& GetDefaultCodec( void ) const { return m_defaultCodec; }
    void SetDefaultCodec( const CORE::CString& value ) { m_defaultCodec = value; }

    Int32 GetDefaultLevel( void ) const { return m_defaultLevel; }
    void SetDefaultLevel( Int32 value ) { m_defaultLevel = value; }

    /** Default compression scope: "block" (default) or "stream" */
    const CORE::CString& GetDefaultScope( void ) const { return m_defaultScope; }
    void SetDefaultScope( const CORE::CString& value ) { m_defaultScope = value; }

    /** The last one that matches applies */
    const TPackBuildCompressionRuleVector& GetCompressionRules( void ) const { return m_compressionRules; }
    TPackBuildCompressionRuleVector& GetCompressionRules( void ) { return m_compressionRules; }

    const CPackBuildSecurityConfiguration& GetSecurity( void ) const { return m_security; }
    CPackBuildSecurityConfiguration& GetSecurity( void ) { return m_security; }
    void SetSecurity( const CPackBuildSecurityConfiguration& value ) { m_security = value; }

    /** The VFS path of the build record of the base output, empty for none; the base has to be in the folder of the output */
    const CORE::CString& GetOverlayBase( void ) const { return m_overlayBase; }
    void SetOverlayBase( const CORE::CString& value ) { m_overlayBase = value; }

    const CORE::CString& GetOverlayRootDigest( void ) const { return m_overlayRootDigest; }
    CORE::CString& GetOverlayRootDigest( void ) { return m_overlayRootDigest; }
    void SetOverlayRootDigest( const CORE::CString& value ) { m_overlayRootDigest = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    /**
     *  Lays the document over the values that are there: a member that is absent keeps its value, and compression rules are
     *  added after the present ones, so that they go before those. The members are those of "configuration" of a pack in a
     *  project, with "packName", "titleId", "packId" and "generation".
     */
    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_packName;
    CORE::CString m_titleId;
    CORE::CString m_packId;
    UInt64 m_generation;
    CORE::CString m_creator;
    CORE::CString m_outputKind;
    UInt64 m_maxVolumeSize;
    UInt32 m_blockSizeLog2;
    UInt32 m_alignment;
    bool m_solidSmallEntries;
    bool m_contentDefinedChunks;
    CORE::CString m_defaultCodec;
    Int32 m_defaultLevel;
    CORE::CString m_defaultScope;
    TPackBuildCompressionRuleVector m_compressionRules;
    CPackBuildSecurityConfiguration m_security;
    CORE::CString m_overlayBase;
    CORE::CString m_overlayRootDigest;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

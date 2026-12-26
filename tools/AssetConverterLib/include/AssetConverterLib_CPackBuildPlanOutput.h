/*
 *  AssetConverterLib: an output of a build plan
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H
#define ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H
#include "AssetConverterLib_CPackBuildPlanEntry.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H ? */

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

/** an output of a build plan */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlanOutput
{
    public:

    CPackBuildPlanOutput( void );

    /** The id of the pack in the project */
    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    /** "<target>/<variant>" */
    const CORE::CString& GetVariant( void ) const { return m_variant; }
    void SetVariant( const CORE::CString& value ) { m_variant = value; }

    const CORE::CString& GetFileName( void ) const { return m_fileName; }
    void SetFileName( const CORE::CString& value ) { m_fileName = value; }

    const CORE::CString& GetProfileId( void ) const { return m_profileId; }
    void SetProfileId( const CORE::CString& value ) { m_profileId = value; }

    const CORE::CString& GetProfileDigest( void ) const { return m_profileDigest; }
    void SetProfileDigest( const CORE::CString& value ) { m_profileDigest = value; }

    const CPackBuildConfiguration& GetConfiguration( void ) const { return m_configuration; }
    CPackBuildConfiguration& GetConfiguration( void ) { return m_configuration; }
    void SetConfiguration( const CPackBuildConfiguration& value ) { m_configuration = value; }

    const TPackBuildPlanEntryVector& GetEntries( void ) const { return m_entries; }
    TPackBuildPlanEntryVector& GetEntries( void ) { return m_entries; }

    /** False while a model has not been cooked yet */
    bool AreDependenciesKnown( void ) const { return m_dependenciesKnown; }
    void SetAreDependenciesKnown( bool value ) { m_dependenciesKnown = value; }

    UInt64 GetKnownSize( void ) const { return m_knownSize; }
    void SetKnownSize( UInt64 value ) { m_knownSize = value; }

    UInt32 GetUnknownSizeCount( void ) const { return m_unknownSizeCount; }
    void SetUnknownSizeCount( UInt32 value ) { m_unknownSizeCount = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_fileName;
    CORE::CString m_profileId;
    CORE::CString m_profileDigest;
    CPackBuildConfiguration m_configuration;
    TPackBuildPlanEntryVector m_entries;
    bool m_dependenciesKnown;
    UInt64 m_knownSize;
    UInt32 m_unknownSizeCount;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildPlanOutput > TPackBuildPlanOutputVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H ? */

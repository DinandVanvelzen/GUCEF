/*
 *  AssetConverterLib: the record of a build of an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#include "AssetConverterLib_CPackBuildOutputResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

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
 *  What an output was made from and how: written beside it as "<name>.build.json". It holds no secret and no path of the
 *  machine; what differs from run to run is in 'timing' only.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildRecord
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 FormatVersion = 1;

    CPackBuildRecord( void );

    const CORE::CString& GetProjectName( void ) const { return m_projectName; }
    void SetProjectName( const CORE::CString& value ) { m_projectName = value; }

    const CORE::CString& GetProjectDigest( void ) const { return m_projectDigest; }
    void SetProjectDigest( const CORE::CString& value ) { m_projectDigest = value; }

    /** The id of the pack in the project */
    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    const CORE::CString& GetVariant( void ) const { return m_variant; }
    void SetVariant( const CORE::CString& value ) { m_variant = value; }

    const CORE::CString& GetProfileId( void ) const { return m_profileId; }
    void SetProfileId( const CORE::CString& value ) { m_profileId = value; }

    const CORE::CDataNode& GetProfileFacts( void ) const { return m_profileFacts; }
    void SetProfileFacts( const CORE::CDataNode& value ) { m_profileFacts = value; }

    const CORE::CDataNode& GetToolVersions( void ) const { return m_toolVersions; }
    CORE::CDataNode& GetToolVersions( void ) { return m_toolVersions; }
    void SetToolVersions( const CORE::CDataNode& value ) { m_toolVersions = value; }

    /** An entry per item: original, steps with keys, final digest and size, licence */
    const CORE::CDataNode& GetItems( void ) const { return m_items; }
    CORE::CDataNode& GetItems( void ) { return m_items; }
    void SetItems( const CORE::CDataNode& value ) { m_items = value; }

    /** Per content class: files, size and reached rate */
    const CORE::CDataNode& GetContentClasses( void ) const { return m_contentClasses; }
    CORE::CDataNode& GetContentClasses( void ) { return m_contentClasses; }
    void SetContentClasses( const CORE::CDataNode& value ) { m_contentClasses = value; }

    const CPackBuildOutputResult& GetOutput( void ) const { return m_output; }
    CPackBuildOutputResult& GetOutput( void ) { return m_output; }
    void SetOutput( const CPackBuildOutputResult& value ) { m_output = value; }

    bool IsDevelopment( void ) const { return m_isDevelopment; }
    void SetIsDevelopment( bool value ) { m_isDevelopment = value; }

    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }

    const CORE::CDataNode& GetTiming( void ) const { return m_timing; }
    CORE::CDataNode& GetTiming( void ) { return m_timing; }
    void SetTiming( const CORE::CDataNode& value ) { m_timing = value; }

    bool Load( const CORE::CString& vfsPath );

    bool Store( const CORE::CString& vfsPath ) const;

    /** Sizes, rates and changed items; not the timing */
    static bool Compare( const CPackBuildRecord& first, const CPackBuildRecord& second, CORE::CDataNode& differences );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_projectName;
    CORE::CString m_projectDigest;
    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_profileId;
    CORE::CDataNode m_profileFacts;
    CORE::CDataNode m_toolVersions;
    CORE::CDataNode m_items;
    CORE::CDataNode m_contentClasses;
    CPackBuildOutputResult m_output;
    bool m_isDevelopment;
    TPackProjectProblemVector m_problems;
    CORE::CDataNode m_timing;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildRecord > TPackBuildRecordVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

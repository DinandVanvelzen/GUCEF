/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#include "assetpluginUSD_CUsdPath.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H
#include "assetpluginUSD_CUsdSpec.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One USD layer as its file states it, from a crate or a text file: the specs by path with their fields, in file order.
 *  Composition is not applied: the sublayers, references, payloads, inherits, specializes and variant sets are fields
 *  holding data (see CUsdSpec). The text reader and the crate reader fill the layer the same way, so the same content
 *  from either format compares equal.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdLayer
{
    public:

    CUsdLayer( void );

    void Clear( void );

    /** True when the layer was read from a crate file */
    bool IsCrate( void ) const;

    void SetIsCrate( bool isCrate );

    void GetCrateVersion( UInt8& major, UInt8& minor, UInt8& patch ) const;

    void SetCrateVersion( UInt8 major, UInt8 minor, UInt8 patch );

    /** The version a text file names in its "#usda 1.0" header, 0 for a crate */
    const CORE::CString& GetTextVersion( void ) const;

    void SetTextVersion( const CORE::CString& version );

    UInt32 GetSpecCount( void ) const;

    const CUsdPath& GetSpecPathAt( UInt32 index ) const;

    const CUsdSpec& GetSpecAt( UInt32 index ) const;

    bool HasSpec( const CUsdPath& path ) const;

    const CUsdSpec* FindSpec( const CUsdPath& path ) const;

    /** The spec at the path, made when the layer has none (with 'specType' then) */
    CUsdSpec& GetOrAddSpec( const CUsdPath& path, CUsdSpec::ESpecType specType );

    /** The value of a field of a spec; false when the layer has no such spec or field */
    bool GetField( const CUsdPath& path, const CORE::CString& field, CUsdValue& out ) const;

    /** The names of the child prims of a prim ("/" for the root prims), in the order of the layer */
    void GetChildren( const CUsdPath& prim, CORE::CString::StringVector& primChildren ) const;

    /** Findings of a reader that did not stop the read: a value it could not interpret, a field it keeps without a known meaning */
    const CORE::CString::StringVector& GetWarnings( void ) const;

    void AddWarning( const CORE::CString& warning );

    /** True when both layers hold the same specs with the same fields; 'difference' says where they differ. Crate version, text version and warnings are not compared. */
    bool IsEquivalentTo( const CUsdLayer& other, CORE::CString& difference ) const;

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TPathIndexMap;

    private:

    bool m_isCrate;
    UInt8 m_crateMajor;
    UInt8 m_crateMinor;
    UInt8 m_cratePatch;
    CORE::CString m_textVersion;
    GUCEF::vector< CUsdPath > m_paths;
    GUCEF::vector< CUsdSpec > m_specs;
    TPathIndexMap m_pathIndex;
    CORE::CString::StringVector m_warnings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

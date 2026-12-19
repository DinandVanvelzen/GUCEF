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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#include "assetpluginUSD_CUsdStage.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#include "assetpluginUSD_CUsdPrim.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#include "assetpluginUSD_CUsdAttributeReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  What the readers of one import share: the stage that is read, the scene that is written, the report, and what was
 *  converted already (meshes, materials, skins, nodes and textures by the prim or file they came from) so that what
 *  several prims use is converted once.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdImportContext
{
    public:

    enum ECache
    {
        CACHE_MESH = 0,
        CACHE_MATERIAL,
        CACHE_SKIN,
        CACHE_NODE,
        CACHE_TEXTURE,
        CACHE_COUNT
    };

    CUsdImportContext( const CUsdStage& stage, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath );

    const CUsdStage& GetStage( void ) const;

    ASSETCONVERTER::CAssetScene& GetScene( void );

    ASSETCONVERTER::CConversionReport& GetReport( void );

    /** The VFS path of the file that is imported */
    const CORE::CString& GetSourcePath( void ) const;

    /** The index remembered under the key, -1 when none */
    Int32 Lookup( ECache cache, const CORE::CString& key ) const;

    void Remember( ECache cache, const CORE::CString& key, Int32 index );

    /**
     *  The number of the texture coordinate set that a primvar of the meshes is: the sets are numbered by first use.
     *  The materials and the meshes ask the same, so a texture reads the set the mesh stores the primvar in.
     */
    UInt32 GetUvSetIndex( const CORE::CString& primvarName );

    /** Findings: what was converted with a difference, what was left out and why */
    void Info( const CORE::CString& subject, const CORE::CString& message );

    void Approximated( const CORE::CString& subject, const CORE::CString& message );

    void Skipped( const CORE::CString& subject, const CORE::CString& message );

    void Warning( const CORE::CString& subject, const CORE::CString& message );

    /** Says once per kind of finding: the same message for many prims is reported for the first one with the count in the subject of the last report */
    void ApproximatedOnce( const CORE::CString& kind, const CORE::CString& subject, const CORE::CString& message );

    void SkippedOnce( const CORE::CString& kind, const CORE::CString& subject, const CORE::CString& message );

    /** The factor from the units of the stage to metres */
    Float64 GetMetersPerUnit( void ) const;

    private:

    CUsdImportContext( const CUsdImportContext& src );              /**< not implemented */
    CUsdImportContext& operator=( const CUsdImportContext& src );   /**< not implemented */

    typedef GUCEF::map< CORE::CString, Int32 > TIndexMap;

    const CUsdStage* m_stage;
    ASSETCONVERTER::CAssetScene* m_scene;
    ASSETCONVERTER::CConversionReport* m_report;
    CORE::CString m_sourcePath;
    TIndexMap m_caches[ CACHE_COUNT ];
    CORE::CString::StringVector m_uvNames;
    CORE::CString::StringVector m_reportedKinds;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

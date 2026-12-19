/*
 *  assetpluginUNREAL: The meshes that particle systems draw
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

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
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

class CIUnrealOodleProvider;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Puts the static meshes that particle systems draw into the scene, once per object path and level of detail. A mesh goes
 *  into the meshes of the scene without a node: only the particle systems draw it. A mesh of the pack is read from its package
 *  (the package of the system itself or the one the resolver gives) with the materials of its slots; a mesh of the engine
 *  content comes from CUnrealEngineMeshes, which names what it made in the report.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealParticleMeshCache
{
    public:

    CUnrealParticleMeshCache( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  The index in the meshes of the scene of the static mesh of the object path, -1 when there is none (the reason is in the
     *  report under 'subject'). 'package' is the package of the particle system: it is searched first. 'slotMaterials' receives
     *  the scene material of every slot of the mesh (the materials of the sub meshes follow it).
     */
    Int32 GetMesh( CUnrealPackage& package, const CORE::CString& objectPath, UInt32 lodLevel, const CORE::CString& subject, GUCEF::vector< Int32 >* slotMaterials = GUCEF_NULL );

    private:

    struct SEntry
    {
        Int32 index;
        GUCEF::vector< Int32 > slotMaterials;
    };
    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;

    CUnrealParticleMeshCache( const CUnrealParticleMeshCache& src );
    CUnrealParticleMeshCache& operator=( const CUnrealParticleMeshCache& src );

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TEntryMap m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H ? */

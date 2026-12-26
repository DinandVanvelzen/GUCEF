/*
 *  AssetConverterLib: the post-processor that reduces the meshes of an asset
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

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#include "AssetConverterLib_CHiddenTriangleFinder.h"
#define ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#endif /* ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#include "AssetConverterLib_CMeshSimplifyLevel.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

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

class CSurfaceTransferSettings;

/**
 *  "SimplifyMeshes": reduces the meshes of an asset to fewer triangles (CMeshSimplifier). It is in every stack, behind the rig edits, and active
 *  for an asset whose settings ask for a reduction (CMeshSimplifySettings::HasTarget()) or name levels of detail (CMeshSimplifySettings::levels): in the rules, a preset or an override of the pack, or with
 *  --simplify on the command line. The source is only read: what is smaller is the intermediate, and what is cooked from it.
 *
 *  An asset whose settings have "TransferSurface", with another method than "leave", keeps every mesh that was reduced as it was before
 *  (CAssetScene::surfaceTransferSource), for the step that brings its surface onto the reduced one and then clears it. The reduction then goes by the view of
 *  those settings ("seenFrom"): triangles that no view shows go first, the vertices of the outlines stay longer, and a mesh that is certain to get a new
 *  texture layout loses the old one and may move its vertices (CMeshSimplifyGuide).
 *
 *  Parts of the model that the rule "SurfaceImportance" gives more than 1 keep more of their vertices (CSurfaceImportance).
 *
 *  The number of triangles that the settings ask for is that of what is seen at once: of an asset with levels of detail of its own it is that of the first
 *  level, and every further level is reduced by the same part. Meshes that are only the shape of a collider do not count and stay as they are.
 *
 *  The render mesh of a cloth stays as it is, since the cloth has its vertices by number.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSimplifyMeshesPostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "SimplifyMeshes" */
    static const CORE::CString ExtrasName;  /**< "reducedMeshes": the member of the extras of the sidecar with a line per mesh that was reduced */

    CSimplifyMeshesPostProcessor( void );

    virtual ~CSimplifyMeshesPostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reduces the meshes of the scene; the number of meshes that have fewer triangles */
    static UInt32 SimplifyScene( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report );

    /**
     *  Reduces a mesh for the later step that takes its surface.
     *  @param mesh the index in the scene, for the nodes that show it
     *  @param shown what is reduced: that mesh, without the triangles that are left out
     *  @param hidden per submesh per triangle of 'shown' whether no view shows it; empty for none
     *  @param isLaidOutAgain as of CMeshSimplifyGuide
     *  @param reduced as of CMeshSimplifier::Simplify(), like the returned value
     */
    static bool ReduceForTransfer( const CAssetScene& scene, UInt32 mesh, const CAssetMesh& shown, const CHiddenTriangleFinder::TTrianglesVector& hidden, const CMeshSimplifySettings& settings, const CSurfaceTransferSettings& transfer, UInt32 targetTriangles, bool isLaidOutAgain, CAssetMesh& reduced, CMeshSimplifyLevel& level );

    /** Whether the settings of the asset have a later step that takes the surface of the meshes before their reduction */
    static bool KeepsSource( const CAssetScene& scene );

    /** States the levels of detail of the settings for the nodes with a mesh that have none of their own: the cooker makes them. The number of nodes that have them */
    static UInt32 AddLevels( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report );

    /** What a mesh of an asset is to the number of triangles of that asset */
    enum EMeshShare
    {
        MESHSHARE_COUNTED = 0,      /**< it is seen with the others */
        MESHSHARE_LOWERLEVEL,       /**< it is only seen in the place of a better level of detail */
        MESHSHARE_COLLISION         /**< it is only the shape of a collider */
    };
    typedef enum EMeshShare TMeshShare;
    typedef GUCEF::vector< TMeshShare > TMeshShareVector;

    /** The triangles that are seen at once, with every mesh once, and what each mesh is to that number. All triangles when no mesh counts */
    static UInt32 GetAssetTriangles( const CAssetScene& scene, TMeshShareVector& shares );

    /**
     *  Gives the meshes of the further levels of detail that the asset has itself the triangles of the settings: the first number is for the level after the finest.
     *  @param shares as of GetAssetTriangles()
     *  @param targets receives per mesh its triangles, 0 when the settings have none for it
     *  @return the number of further levels that the asset has, 0 when the settings have no levels
     */
    static UInt32 GetLevelTargets( const CAssetScene& scene, const CMeshSimplifySettings& settings, const TMeshShareVector& shares, CAssetSubMesh::TUInt32Vector& targets );

    /**
     *  Puts an option of a command line into the settings: "simplify" with a number of triangles (2 or more), a part (0.25) or a percentage (25%),
     *  "simplify-error" with a deviation, "simplify-set" with <name>=<value>. False, with the problem, for a value that is not allowed
     */
    static bool ReadOption( const CORE::CString& option, const CORE::CString& value, CORE::CDataNode& settings, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

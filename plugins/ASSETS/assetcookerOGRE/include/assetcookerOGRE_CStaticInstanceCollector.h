/*
 *  assetcookerOGRE: the repeated objects of a scene that stand still, as instance batches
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CSTATICINSTANCECOLLECTOR_H
#define GUCEF_ASSETCOOKER_OGRE_CSTATICINSTANCECOLLECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#include "assetcookerOGRE_CDotSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Finds the objects of a scene that stand still and show the same mesh, and writes them as instance batches
 *  (SFX::CInstanceBatchFile), which are drawn with a draw call per cell in the place of one per object.
 *
 *  Objects belong to one batch when they are below the same root node and have the same mesh and shadow setting. A mesh with
 *  fewer objects than the minimum count keeps its entities, except a tree (AddTree()): only a batch fades between its levels. An object keeps its entity as well when
 *
 *    - it or a node above it moves: a clip animates it, the source says that it is movable ("mobility" of the extras) or that
 *      physics moves it ("rigidbody");
 *    - its mesh is skinned, has morph targets or blended materials (these are drawn from far to near, object by object);
 *    - something is written for its entity: user data, material overrides, a property of its node that names other data;
 *    - it is not visible, mirrored, or not a position, rotation and scale below its root.
 *
 *  The nodes of the objects stay in the scene with all they have but the entity. Every batch has a node of its own below its root,
 *  with the user data "instanceBatchFile" and "instanceBatch", as the batches of foliage have, and "instanceBatchStatic", by which
 *  CInstanceBatchBuilder draws the objects as entities where they cannot be drawn as instances.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CStaticInstanceCollector
{
    public:

    static const UInt32 DefaultMinimumCount = 8;
    static const UInt32 MaxLocalLights = 4;             /**< a scene with more point and spot lights keeps its entities: the lights are chosen per drawn object */
    static const char* const MinimumCountSetting;       /**< "staticInstanceMinimum": the cook setting of the minimum count, 0 turns the collection off */

    CStaticInstanceCollector( const ASSETCONVERTER::CAssetScene& scene     ,
                              OGRECOMMON::COutputNames& names              ,
                              ASSETCONVERTER::CConversionReport& report    );

    /** 0: nothing is collected */
    void SetMinimumCount( UInt32 count );

    UInt32 GetMinimumCount( void ) const;

    /** A mesh of the scene that is drawn in a batch however few objects show it */
    void AddTree( UInt32 mesh );

    /**
     *  Collects the objects of the scene of the asset (not those of its prefab files), takes their entities out of 'dotScene' and
     *  writes the batches through 'addFile'. Call it when 'dotScene' has everything but the text. 'prefab' is the prefab that is the whole
     *  asset, null for none. False when the file cannot be made.
     */
    bool Collect( const ASSETCONVERTER::CAssetPrefab* prefab, CDotSceneWriter& dotScene, OGRECOMMON::CFoliageCook::TFileCallback addFile, void* context );

    /** The resource name of the file that the last Collect() wrote; empty when it wrote none */
    const CORE::CString& GetFile( void ) const;

    private:

    typedef SFX::CInstanceBatchFile::SBatch TBatch;

    /** The objects of one batch */
    class CGroup
    {
        public:

        CGroup( void );

        UInt32 root;
        bool isTree;
        TBatch batch;
        GUCEF::vector< UInt32 > nodes;
    };
    typedef GUCEF::map< CORE::CString, CGroup > TGroupMap;

    void FindMovedNodes( void );

    bool CanShareMesh( UInt32 node ) const;

    void CollectBelow( UInt32 root, UInt32 node, const MATH::TFloat32Matrix4D& toRoot, const ASSETCONVERTER::CAssetPrefab* prefab, const CDotSceneWriter& dotScene, TGroupMap& groups ) const;

    CStaticInstanceCollector( const CStaticInstanceCollector& src );             /**< not implemented */
    CStaticInstanceCollector& operator=( const CStaticInstanceCollector& src );  /**< not implemented */

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    ASSETCONVERTER::CConversionReport& m_report;
    UInt32 m_minimumCount;
    GUCEF::set< UInt32 > m_trees;
    GUCEF::set< UInt32 > m_moved;       /**< the nodes that a clip, the source or physics moves */
    CORE::CString m_file;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CSTATICINSTANCECOLLECTOR_H ? */

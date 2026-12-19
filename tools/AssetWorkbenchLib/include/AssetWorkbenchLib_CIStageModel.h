/*
 *  AssetWorkbenchLib: the engine half of a model shown in a stage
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

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#include "AssetWorkbenchLib_CIStageObject.h"
#define ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#endif /* ASSETWORKBENCHLIB_CISTAGEOBJECT_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H
#include "AssetWorkbenchLib_CStageVertexColours.h"
#define ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#include "AssetWorkbenchLib_EStageDisplayMode.h"
#define ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H
#include "AssetWorkbenchLib_EStageJointSpace.h"
#define ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX4D_H
#include "gucefMATH_CTMatrix4D.h"
#define GUCEF_MATH_CTMATRIX4D_H
#endif /* GUCEF_MATH_CTMATRIX4D_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {
class CAssetScene;
}
namespace ANIMATION {
class CAnimationClipLibrary;
class CPose;
}

namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine half of a model in a stage (the engine half of CModelView, CMeshInspector, COgreSkinWeightDisplay and the engine half of
 *  CModelAnimator): loading, the facts of the mesh, the sub meshes and their materials, the display modes, the level of detail, and
 *  the skeleton with its pose. Made by CIWorkbenchStage::CreateModel() and given back with DestroyObject().
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageModel : public CIStageObject
{
    public:

    virtual ~CIStageModel();

    /*
     *  Loading
     */

    /** Shows the model of a resource group; 'prepared' is what PrepareModel() made, or NULL to load without the preparation */
    virtual bool Load( const CORE::CString& group, const CORE::CString& name, CIStagePreparedModel* prepared, CORE::CString& problem ) = 0;

    /** Shows a model built in memory by the cooker of the target (CIAssetCooker::BuildInMemory()) */
    virtual bool LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CString& problem ) = 0;

    virtual void Unload( void ) = 0;

    /** The next Unload() keeps what was loaded until ReleaseHeld(), so that what the shown model uses stays valid meanwhile */
    virtual void HoldOnUnload( void ) = 0;

    virtual void ReleaseHeld( void ) = 0;

    virtual bool HasHeld( void ) const = 0;

    virtual bool IsLoaded( void ) const = 0;

    /** Whether the loaded model was made by the application (a prefab, a converted manual object) and not read from a file */
    virtual bool IsMadeByApplication( void ) const = 0;

    /** Where the model came from: "quick look: ... Assimp codec ..." or "built in memory by assetcookerOGRENEXT" */
    virtual CORE::CString GetSourceDescription( void ) const = 0;

    /*
     *  Facts
     */

    /** The counts and features as the inspector lists them; the sub mesh counts are read from the model as it is now */
    virtual void GetStatistics( SMeshStatistics& statistics ) const = 0;

    /** Counts the materials and textures of the statistics again from those the sub meshes have, after they were given others */
    virtual void RefreshMaterialStatistics( void ) = 0;

    /** The bounds of the vertex positions of all sub meshes, without padding; false without positions */
    virtual bool GetGeometryBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                    CORE::CString::StringVector* partNames ) const = 0;

    virtual bool ReadSubMesh( UInt32 subMeshIndex, SSubMeshGeometry& geometry ) const = 0;

    virtual bool ReadBoneAssignments( UInt32 subMeshIndex, CStageBoneAssignments& assignments ) const = 0;

    /*
     *  Sub meshes and materials
     */

    virtual UInt32 GetSubMeshCount( void ) const = 0;

    virtual void SetSubMeshVisible( UInt32 index, bool visible ) = 0;

    virtual CORE::CString GetSubMeshMaterial( UInt32 index ) const = 0;

    virtual bool SetSubMeshMaterial( UInt32 index, const CORE::CString& material, const CORE::CString& group ) = 0;

    virtual void GetMaterialChoices( CORE::CString::StringVector& names ) const = 0;

    virtual void RemoveMissingTextures( CORE::CString::StringVector& removed ) = 0;

    virtual void ApplySourceColourSpace( void ) = 0;

    /*
     *  Display
     */

    /** shaded, wireframe, uv checker, vertex colours or weight colours; false with the reason when the model cannot be shown so */
    virtual bool SetDisplayMode( EStageDisplayMode mode, CORE::CString& problem ) = 0;

    virtual bool SetWeightColours( const CStageVertexColours& colours, CORE::CString& problem ) = 0;

    /*
     *  Level of detail
     */

    virtual UInt32 GetLodLevelCount( void ) const = 0;

    /** -1 is automatic */
    virtual void SetForcedLod( Int32 level ) = 0;

    virtual UInt32 GetCurrentLod( void ) const = 0;

    /*
     *  Skeleton and pose
     */

    virtual ANIMATION::TSkeletonDefinitionPtr GetSkeletonDefinition( void ) const = 0;

    virtual bool ImportClips( ANIMATION::CAnimationClipLibrary& clips, CORE::CString& problem ) const = 0;

    /** From here on the engine animates nothing of its own: the pose of ApplyPose() is what is shown */
    virtual bool BindPose( CORE::CString& problem ) = 0;

    virtual void UnbindPose( bool resetJoints ) = 0;

    /** Allocates nothing once the pose is bound */
    virtual bool ApplyPose( const ANIMATION::CPose& pose ) = 0;

    virtual bool GetJointTransform( UInt32 joint, EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const = 0;

    /** A preview edit of a joint */
    virtual bool SetJointTransform( UInt32 joint, EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform ) = 0;

    virtual void ResetJoints( void ) = 0;

    virtual bool GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const = 0;

    virtual bool AttachToJoint( const CORE::CString& joint, CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset ) = 0;

    protected:

    CIStageModel( void );

    private:

    CIStageModel( const CIStageModel& src );
    CIStageModel& operator=( const CIStageModel& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

/*
 *  AssetWorkbenchLib: the cloth, the hair and the rig logic of the model that is shown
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

#ifndef ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#define ASSETWORKBENCHLIB_CMODELRIGFEATURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CCLOTHSOLVER_H
#include "gucefANIMATION_CClothSolver.h"
#define GUCEF_ANIMATION_CCLOTHSOLVER_H
#endif /* GUCEF_ANIMATION_CCLOTHSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#include "gucefANIMATION_CHairStrandsDefinition.h"
#define GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#endif /* GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#include "gucefANIMATION_CRigLogicPoseModifier.h"
#define GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#include "gucefANIMATION_CIRigLogicWeightSink.h"
#define GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#endif /* GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a cooked model has besides its mesh and its skeleton, each with a switch: the cloth (CClothDefinition documents, ".gupcloth"), the
 *  hair (CHairStrandsDefinition documents, ".guphair") and the rig logic (CRigLogicDefinition documents, ".guprig"). The documents are found
 *  in the folder of the mesh, in its resource group: a cloth or groom by the mesh it names, the rig logic by the joints and morph targets it
 *  drives. Everything works on the interfaces of the stage, so it is the same for every cook target.
 *
 *  The cloth is simulated by CClothSolver on the skinned vertices and shown by the deformed surface of the model (CIStageDeformedSurface).
 *  The hair is drawn as one line per strand, moved by the joints the strands are bound to; a groom of more points than MaximumHairPoints is
 *  drawn with every n-th strand. The rig logic adds its joint deltas to the pose and sets the weights of the morph targets it names, from the
 *  controls: those that the clip has scalar tracks for, and those set with SetControl(). Without a control that was set it changes nothing.
 *
 *  Attach() and Detach() with the model; OnPose() after every change of the pose. OnPose() allocates nothing once the features are shown.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CModelRigFeatures : private ANIMATION::CIRigLogicWeightSink
{
    public:

    enum EFeature
    {
        FEATURE_CLOTH = 0   ,
        FEATURE_HAIR        ,
        FEATURE_RIG_LOGIC   ,

        FEATURE_COUNT
    };

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    /** The most points of all strands together that are drawn */
    static const UInt32 MaximumHairPoints = 200000;

    /** The longest time in seconds the cloth is stepped for in one OnPose() */
    static const Float32 LongestStep;

    /** The name of the line set of the hair */
    static const CORE::CString HairLines;

    explicit CModelRigFeatures( CIWorkbenchStage& stage );

    virtual ~CModelRigFeatures() GUCEF_VIRTUAL_OVERRIDE;

    /** "Cloth", "Hair" or "Rig logic" */
    static const char* GetFeatureName( EFeature feature );

    /**
     *  Reads the documents beside the mesh of a loaded model; the model must outlive the features or be detached first. What cannot be used
     *  is logged and is in GetProblems()
     */
    void Attach( CIStageModel& model, const CORE::CString& meshName );

    void Detach( void );

    /** Whether the model has the feature */
    bool Has( EFeature feature ) const;

    /** The names of what the feature is made of, for the inspector: "skirt, cape"; empty without the feature */
    CORE::CString Describe( EFeature feature ) const;

    const CORE::CString::StringVector& GetProblems( void ) const;

    /** Every feature is on until it is switched off; the switches stay when another model is attached. The caller shows the pose again (OnPose()) */
    void SetEnabled( EFeature feature, bool enabled );

    bool IsEnabled( EFeature feature ) const;

    /** Hides the cloth and the hair while the model is shown in another way than with its materials */
    void SetShown( bool shown );

    /** Where the space of the model is in the world: gravity pulls the cloth down in the world. The cloth starts again from the pose */
    void SetWorld( const MATH::CTTransform3D< Float32 >& world );

    /**
     *  The model has a new pose: the rig logic adds to it ('names' and 'values' are the scalar tracks of the clip now, 'pose' the local
     *  transforms the rig logic starts from), then the cloth runs on for 'seconds' and the hair follows. 'jump': the pose has nothing to do
     *  with the one before, so the cloth starts again from it
     */
    void OnPose( Float32 seconds, bool jump, const ANIMATION::CPose* pose, const CORE::CString::StringVector& names, const TFloat32Vector& values );

    /** A raw or GUI control of the rig logic by name; shown by the next OnPose(). False for a name that is not a control */
    bool SetControl( const CORE::CString& name, Float32 value );

    /** The value a control was given; 0 for one that was not set */
    Float32 GetControl( const CORE::CString& name ) const;

    /** The names of the GUI controls, then the raw controls */
    void GetControlNames( CORE::CString::StringVector& names ) const;

    /** All controls back to their start: the rig logic changes nothing until a control is set again */
    void ResetControls( void );

    /** Whether the rig logic is on and has a control that was set, so that OnPose() changes the pose it is given */
    bool IsRigLogicActive( void ) const;

    /** The vertices of the cloth as they were written last, 3 floats each; empty while no cloth is shown */
    const TFloat32Vector& GetClothPositions( void ) const;

    /** The points of the hair that are drawn */
    UInt32 GetHairPointCount( void ) const;

    private:

    /** A cloth and the skinned vertices it works on */
    class CCloth
    {
        public:

        ANIMATION::CClothDefinition definition;
        ANIMATION::CClothSolver solver;
        TFloat32Vector restPositions;
        TFloat32Vector restNormals;
        GUCEF::vector< CStageBoneAssignments > assignments;     /**< per sub mesh */
        GUCEF::vector< UInt32 > firstVertices;                  /**< per sub mesh: its first vertex among those of this cloth */
        TFloat32Vector skinnedPositions;
        TFloat32Vector skinnedNormals;
        TFloat32Vector positions;
        TFloat32Vector normals;
    };

    /** A strand point that is drawn */
    class CHairPoint
    {
        public:

        Float32 position[ 3 ];
        Float32 colour[ 3 ];
        UInt32 binding;         /**< the first of the influences of its strand in m_hairJoints */
        bool isFirst;           /**< the root of a strand: no line comes from the point before */
    };

    typedef GUCEF::vector< CCloth* > TClothVector;

    CModelRigFeatures( const CModelRigFeatures& src );
    CModelRigFeatures& operator=( const CModelRigFeatures& src );

    /** Reads the documents of a kind of the folder: their names and trees */
    void ReadDocuments( const char* kind, CORE::CString::StringVector& names, GUCEF::vector< CORE::CDataNode >& documents );

    void ReadCloths( void );
    bool AddCloth( const CORE::CString& name, const ANIMATION::CClothDefinition& definition, CORE::CString& problem );
    void ReadHair( void );
    void AddGroom( const ANIMATION::CHairStrandsDefinition& definition, UInt32 stride );
    void ReadRigLogic( void );

    /** The number of joints and morph targets of the model that the rig logic drives */
    UInt32 CountDriven( const ANIMATION::CRigLogicDefinition& definition ) const;

    void AddProblem( const CORE::CString& problem );

    void ApplyRigLogic( Float32 seconds, const ANIMATION::CPose* pose, const CORE::CString::StringVector& names, const TFloat32Vector& values );
    void UpdateCloth( Float32 seconds, bool jump );
    void UpdateHair( void );
    void Skin( CCloth& cloth ) const;
    void ClearHair( void );

    virtual void OnRigLogicWeights( const ANIMATION::CRigLogicDefinition& definition   ,
                                    const Float32* blendShapeWeights                   ,
                                    UInt32 blendShapeCount                             ,
                                    const Float32* animatedMapWeights                  ,
                                    UInt32 animatedMapCount                            ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CIWorkbenchStage& m_stage;
    CIStageModel* m_model;
    CORE::CString m_meshName;
    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    bool m_enabled[ FEATURE_COUNT ];
    bool m_shown;
    CORE::CString::StringVector m_problems;
    MATH::CTTransform3D< Float32 > m_world;
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > m_matrices;    /**< per joint from the bind pose to the pose, in the space of the model */

    TClothVector m_cloths;
    CIStageDeformedSurface::TUInt32Vector m_clothSubMeshes;
    ANIMATION::CModelSpacePose m_clothPose;
    TFloat32Vector m_clothPositions;
    TFloat32Vector m_clothNormals;
    bool m_clothFailed;                                         /**< the surface cannot be made for this model: it is not tried again */
    bool m_clothStarts;                                         /**< the next step starts from the pose */

    CORE::CString::StringVector m_hairNames;
    GUCEF::vector< CHairPoint > m_hairPoints;
    GUCEF::vector< UInt32 > m_hairJoints;                       /**< per influence of a strand the joint of the skeleton */
    TFloat32Vector m_hairWeights;                               /**< the weights of m_hairJoints; a weight below 0 ends the influences of a strand */
    TStageLineVertexVector m_hairLines;
    bool m_hairDrawn;

    ANIMATION::CRigLogicPoseModifier m_rigLogic;
    ANIMATION::CAnimationParameterBlock m_parameters;
    CORE::CString m_rigLogicName;
    bool m_hasRigLogic;
    bool m_controlsSet;
    GUCEF::map< CORE::CString, Float32 > m_controls;            /**< the controls set with SetControl() */
    GUCEF::vector< Int32 > m_weightOfShape;                     /**< per blend shape of the rig logic the morph target, -1 for none */
    ANIMATION::CPose m_localPose;
    ANIMATION::CModelSpacePose m_modelPose;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMODELRIGFEATURES_H ? */
